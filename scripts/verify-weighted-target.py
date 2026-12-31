"""Check the current weighted selector against the US slot and the two-helper model."""
import csv
import hashlib
import json
from pathlib import Path
import shlex
import struct
import subprocess
import tempfile
from unittest.mock import patch

from verify_ido_slots import GAME, payload
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset, symbol_rows
from tools.experiments.game_path_heading_turn_roles import bound_blob
from tools.tests import test_game_weighted_target_selection_match as model

NAME = "func_1508B9BC"
ENTRY = 0x1508B9BC
SOURCE = "src/game/generated_B3020.c"
OBJECT = "build/" + SOURCE + ".o"


def verify(tmp, source, raw, fitted, table):
    code, refs = payload(raw, NAME)
    output, bindings = payload(fitted, NAME)
    assert len(code) == 612 and len(output) == 612 and len(refs) == len(bindings) == 16
    assert hashlib.sha256(code).hexdigest() == "570f6961ff6fb45cc090ab095d2d6e9613840ea47cab0a4c6b04192121259f74"
    with table.open() as stream:
        rows = [r for r in csv.DictReader(stream) if r["function"] == NAME]
    assert [int(r["offset"], 0)//4 for r in rows] == [112, 113, 114, 115]
    assert all(row["omit"] == "false" for row in rows)
    # Both distance stores and their separate returns now come from IDO.
    words = list(struct.unpack(">153I", code))
    assert words[110] == 0x13E7001E
    assert words[136:141] == [0x44194000, 0, 0xADF9045C, 0x10000006, 0x00001025]
    words[112:116] = words[114:116] + words[112:114]
    assert struct.pack(">153I", *words) == output
    moved = {i-8 if i in (456, 460) else i: v for i, v in refs.items()}
    assert moved == bindings
    def describe(records):
        return ";".join(f"{kind}:{symbol}" for kind, symbol in records) or "-"

    for row in rows:
        offset = int(row["offset"], 0)
        assert struct.unpack_from(">I", code, offset)[0] == int(row["expected"], 0)
        assert row["expected_relocations"] == describe(refs.get(offset, []))
        assert row["replacement_relocations"] == describe(bindings.get(offset, []))
        assert int(row["replacement"], 0) == words[offset//4]
        assert not row["insert_after"] and not row["insert_after_relocations"]

    elf = (GAME / "build/conker.us.elf").read_bytes()
    symbols = {n: row[1] for _, n, row, _ in symbol_rows(elf) if n}
    case = model.WeightedTargetSelectionMatchTests()
    case.root, case.out = GAME.parent, tmp
    case.cases = list(model.oracle.cases())
    case.rom = (GAME / "conker.us.bin").read_bytes()
    case.words = list(bound_blob(code, refs, symbols))
    case.normalized_words = list(bound_blob(output, bindings, symbols))
    case.retail = list(struct.unpack_from(">153I", case.rom, 0xB8E6C))
    assert case.normalized_words == case.retail
    for addr, size in [(ENTRY, 612), (0x1509E12C, 16), (0x1509E3CC, 16)]:
        pos = elf_slot_offset(elf, addr, size)
        start = addr - 0x15000000 + 0x2D4B0
        assert elf[pos:pos+size] == case.rom[start:start+size]

    text = source.read_text()
    start = text.index("s32 " + NAME + "(void) {")
    body = text[start:text.index("\n}", start)+2]
    case.test_02_public_reference_private_states_and_all_selected_cuts()
    case.test_05_target_publication_alias_requires_fresh_distance_context()
    case.test_06_actual_no_argument_returning_caller()
    with patch.object(model.source, "SELECTED", body):
        case.test_04_native_profiles_and_effective_semantic_negatives()
    for path in sorted(tmp.glob("*.json")):
        print(path.stem, json.loads(path.read_text()))


if __name__ == "__main__":
    plan = subprocess.check_output(["make", "-Bn", OBJECT], cwd=GAME, text=True).splitlines()
    cmd, = [shlex.split(line) for line in plan if f" -o {OBJECT}.compact " in line]
    prep, = [line for line in plan if line.endswith(" > " + cmd[-1])]
    with tempfile.TemporaryDirectory(dir="/tmp") as directory:
        folder = Path(directory)
        raw = folder / "selector.o"
        with (folder / "unit.c").open("wb") as out:
            subprocess.run(shlex.split(prep.split(" > ")[0]), cwd=GAME, stdout=out, check=True)
        subprocess.run([*cmd[:-2], raw, folder / "unit.c"], cwd=GAME, check=True)
        verify(folder, GAME / SOURCE, raw, GAME / OBJECT, GAME / "retail_word_patches.us.csv")
