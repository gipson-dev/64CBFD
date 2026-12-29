"""Check the sine selector's saved mask, cursor, callbacks and native behavior."""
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
from tools.tests import test_game_actor_sine_selector_match as model

NAME = "func_15089F9C"
ENTRY = 0x15089F9C
SOURCE = "src/game/generated_B3020.c"
OBJECT = "build/" + SOURCE + ".o"


def verify(tmp, source, raw, fitted, table):
    code, refs = payload(raw, NAME)
    output, bindings = payload(fitted, NAME)
    assert len(code) == 552 and len(output) == 544 and len(refs) == len(bindings) == 19
    assert hashlib.sha256(code).hexdigest() == "2d3a11fdd92707be579624e00497a0c3df4f446ea837079cba041e8e6ffe5440"
    assert hashlib.sha256(output).hexdigest() == "d700e03ab127756ccfcb925d990cc167c093674913bcda10b137db54785b3394"
    with table.open() as stream:
        rows = [r for r in csv.DictReader(stream) if r["function"] == NAME]
    changes = {int(row["offset"], 0): row for row in rows}
    assert len(changes) == len(rows) == 26

    def describe(entries):
        return ";".join(f"{kind}:{name}" for kind, name in entries) or "-"

    replay = []
    for offset in range(0, len(code), 4):
        word, = struct.unpack_from(">I", code, offset)
        row = changes.pop(offset, None)
        old = describe(refs.get(offset, []))
        new = describe(bindings.get(len(replay)*4, []))
        if row is None:
            assert old == new
            replay.append(word)
            continue
        assert row["expected_relocations"] == old and int(row["expected"], 0) == word
        assert row["omit"] == ("true" if offset//4 in (50, 103, 109) else "false")
        assert bool(row["insert_after"]) == (offset == 0x110)
        if row["omit"] == "false":
            assert row["replacement_relocations"] == new
            replay.append(int(row["replacement"], 0))
        if row["insert_after"]:
            assert row["insert_after_relocations"] == describe(bindings[len(replay)*4])
            replay.append(int(row["insert_after"], 0))
    assert not changes and struct.pack(">136I", *replay) == output

    elf = (GAME / "build/conker.us.elf").read_bytes()
    symbols = {n: row[1] for _, n, row, _ in symbol_rows(elf) if n}
    rom = (GAME / "conker.us.bin").read_bytes()

    def linked(addr, count):
        pos = elf_slot_offset(elf, addr, count * 4)
        start = addr - 0x15000000 + 0x2D4B0
        assert elf[pos:pos+4*count] == rom[start:start+4*count]
        return list(struct.unpack_from(f">{count}I", rom, start))

    case = model.ActorSineSelectorMatchTests()
    case.root, case.out, case.rom = GAME.parent, tmp, rom
    case.words = list(bound_blob(code, refs, symbols))
    case.normalized_words = list(bound_blob(output, bindings, symbols))
    case.retail = linked(ENTRY, 136)
    assert case.normalized_words == case.retail
    linked(0x1509E4B8, 4)
    linked(0x1509E62C, 3)
    sine = model.oracle.SINE
    case.connected = {sine+i*4: w for i, w in enumerate(linked(sine, 104))}
    case.cases = list(model.oracle.cases())
    case.test_02_complete_private_states_and_fired_access_cuts()
    case.test_03_frame_only_patch_is_an_effective_negative()
    case.test_04_connected_actual_sine_private_identity()
    case.test_06_actual_returning_caller_private_identity()
    for path in sorted(tmp.glob("*.json")):
        print(path.stem, json.loads(path.read_text()))

    text = source.read_text()
    start = text.index("s32 " + NAME + "(s32 slot) {")
    body = text[start:text.index("\n}", start)+2]
    helper = (GAME / "src/libultra/gu/sinf.c").read_text()

    def run(candidate, opt="-O2", sanitize=False):
        unit, exe = tmp / "selector.c", tmp / "selector"
        unit.write_text(model.oracle.native_harness(candidate, case.cases, helper))
        subprocess.run([*model.recovery.native_command(opt, sanitize), "-mstackrealign",
                        "-fno-strict-aliasing", unit, "-o", exe], cwd=GAME.parent, check=True)
        return subprocess.run([exe], timeout=30).returncode

    for opt, sanitize in [("-O0", False), ("-O2", False), ("-O2", True)]:
        assert run(body, opt, sanitize) == 0
    controls = [
        ("best < score", "best <= score"),
        ("*states != 3", "*states != 2"),
        ("(bit << 16)", "bit"),
        ("++i < count", "++i < *(s32 *)((u8 *)D_800D23B0 + 0x10)"),
        ("*states != 3", "((s32 *)((u8 *)D_800D23B0 + 0xE64))[i] != 3"),
        (" * factor + phase", " * factor + D_8009DA54"),
        ("states++;", "states += 0;"),
    ]
    for old, new in controls:
        mutant = body.replace(old, new)
        if old.endswith("phase"):
            mutant = mutant.replace("    f32 phase;\n", "").replace("        phase = D_8009DA54;\n", "")
        assert mutant != body and run(mutant) in range(21, 27), old
    print(len(case.cases), "fixtures per native profile,", len(controls), "effective controls")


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
