"""Verify the current barrier crossing routine against US code and the edge model."""
import csv
import hashlib
import json
from pathlib import Path
import shlex
import struct
import subprocess
import tempfile

from verify_ido_slots import GAME, payload
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset, symbol_rows
from tools.experiments.game_path_heading_turn_roles import bound_blob
from tools.experiments import game_barrier_crossing_layout as layout
from tools.tests import test_game_barrier_crossing_match as model

NAME = "func_15086D94"
ENTRY = 0x15086D94
SOURCE = "src/game/generated_B3020.c"
OBJECT = "build/" + SOURCE + ".o"


def verify(tmp, source, raw, fitted, table):
    code, refs = payload(raw, NAME)
    output, bindings = payload(fitted, NAME)
    assert len(code) == len(output) == 828 and refs == bindings == layout.BINDINGS
    assert hashlib.sha256(code).hexdigest() == "3157888d13f87df248cd1f1e8616466e17a1e2c391ff01e780c0822c951c7acb"
    assert hashlib.sha256(output).hexdigest() == layout.NORMALIZED_SHA256
    assert struct.unpack_from(">I", code, 0xA4)[0] == 0x13E30080
    with table.open() as stream:
        rows = [r for r in csv.DictReader(stream) if r["function"] == NAME]
    changes = {int(row["offset"], 0): row for row in rows}
    assert len(changes) == len(rows) == 49 and 0xA4 not in changes
    replay = []
    for offset in range(0, len(code), 4):
        word, = struct.unpack_from(">I", code, offset)
        row = changes.pop(offset, None)
        if row is None:
            replay.append(word)
            continue
        assert row["expected_relocations"] == row["replacement_relocations"] == "-"
        assert offset not in refs and int(row["expected"], 0) == word
        assert row["omit"] == ("true" if offset == 0x154 else "false")
        assert bool(row["insert_after"]) == (offset == 0x1C8)
        if row["omit"] == "false":
            replay.append(int(row["replacement"], 0))
        if row["insert_after"]:
            assert row["insert_after_relocations"] == "-"
            replay.append(int(row["insert_after"], 0))
    assert not changes and struct.pack(">207I", *replay) == output

    elf = (GAME / "build/conker.us.elf").read_bytes()
    symbols = {n: row[1] for _, n, row, _ in symbol_rows(elf) if n}
    rom = (GAME / "conker.us.bin").read_bytes()

    def linked(addr, count):
        pos = elf_slot_offset(elf, addr, count * 4)
        start = addr - 0x15000000 + 0x2D4B0
        assert elf[pos:pos+4*count] == rom[start:start+4*count]
        return list(struct.unpack_from(f">{count}I", rom, start))

    case = model.BarrierCrossingMatchTests()
    case.root, case.out = GAME.parent, tmp
    case.values = {"conker/conker.us.bin": rom}
    case.raw_words = list(bound_blob(code, refs, symbols))
    case.normalized_words = list(bound_blob(output, bindings, symbols))
    case.retail = linked(ENTRY, 207)
    assert case.normalized_words == case.retail
    linked(0x15085EC8, 10)
    linked(model.guest.HEIGHT, 20)
    case.words = {"raw": case.raw_words, "normalized": case.normalized_words}
    case.corpus, case.receipts = tuple(model.guest.cases()), {}
    text = source.read_text()
    start = text.index("f32 " + NAME + "(f32 x,")
    case.selected = text[start:text.index("\n}", start)+2]
    case.initial = case.selected.replace(
        "u8 id; /* Neighbor indices use 0xFF for an empty slot. */", "s32 id;")
    assert case.initial != case.selected
    case.test_02_public_reference_literal_private_memory_and_states()
    case.test_03_fired_literal_private_prefixes()
    case.test_04_native32_and_semantic_negative_controls()
    case.test_05_actual_height_helper()
    case.test_06_actual_returning_caller_prefix()
    print(json.dumps(case.receipts, indent=2))


if __name__ == "__main__":
    plan = subprocess.check_output(["make", "-Bn", OBJECT], cwd=GAME, text=True).splitlines()
    cmd, = [shlex.split(line) for line in plan if f" -o {OBJECT}.compact " in line]
    prep, = [line for line in plan if line.endswith(" > " + cmd[-1])]
    with tempfile.TemporaryDirectory(dir="/tmp") as directory:
        folder = Path(directory)
        raw = folder / "crossing.o"
        with (folder / "unit.c").open("wb") as out:
            subprocess.run(shlex.split(prep.split(" > ")[0]), cwd=GAME, stdout=out, check=True)
        subprocess.run([*cmd[:-2], raw, folder / "unit.c"], cwd=GAME, check=True)
        verify(folder, GAME / SOURCE, raw, GAME / OBJECT, GAME / "retail_word_patches.us.csv")
