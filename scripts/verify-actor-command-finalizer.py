"""Verify actor command finalizer scheduling from fresh IDO output and US fixtures."""
import csv
import json
import hashlib
from pathlib import Path
import shlex
import struct
import subprocess
import tempfile

from verify_ido_slots import GAME, payload
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset, symbol_rows
from tools.experiments.game_path_heading_turn_roles import bound_blob

NAME = "func_15034860"
SOURCE = "src/game/generated_61D10.c"
OBJECT = "build/" + SOURCE + ".o"


def verify(raw, fitted, ledger, source, folder):
    code, refs = payload(raw, NAME)
    output, bindings = payload(fitted, NAME)
    assert len(code) == len(output) == 1620 and refs == bindings and len(refs) == 25
    assert hashlib.sha256(code).hexdigest() == "efe123dae6c4ffffdbd6d535361a5356219052c42057352d7bc3ad5cb8e5d0ec"

    def ref(entries, pos):
        return ";".join(":".join(pair) for pair in entries.get(pos, [])) or "-"

    with ledger.open() as stream:
        rows = [r for r in csv.DictReader(stream) if r["function"] == NAME]
    changed = [i for i in range(0, len(code), 4)
               if code[i:i+4] != output[i:i+4] or refs.get(i) != bindings.get(i)]
    assert len(rows) == 61 and [int(r["offset"], 0) for r in rows] == changed
    for pos, row in zip(changed, rows):
        assert not row["insert_after"] and row["omit"] == "false"
        for key, data, entries in (("expected", code, refs), ("replacement", output, bindings)):
            assert int(row[key], 0) == struct.unpack_from(">I", data, pos)[0]
            assert row[key + "_relocations"] == ref(entries, pos)

    elf = (GAME / "build/conker.us.elf").read_bytes()
    rom = (GAME / "conker.us.bin").read_bytes()
    symbols = {n: row[1] for _, n, row, _ in symbol_rows(elf) if n}
    assert symbols[NAME] == 0x15034860
    pos = elf_slot_offset(elf, symbols[NAME], len(code))
    retail = rom[0x61D10:0x62364]
    assert elf[pos:pos+1620] == retail
    truth = struct.unpack(">405I", retail)
    assert tuple(bound_blob(output, bindings, symbols)) == truth
    from tools.tests import test_game_actor_command_finalizer_recovery as tests

    check = tests.GameActorCommandFinalizerRecoveryTests()
    check.root, check.out = GAME.parent, folder
    check.before, check.retail = elf, list(truth)
    check.words = bound_blob(code, refs, symbols)
    text = source.read_text()
    start = text.index("s32 " + NAME + "(u8 *output")
    body = text[start:text.index("\n}", start)+2]
    native = check.native_source(body)
    for opt in ("-O0", "-O2", "-O3"):
        assert check.run_native("actor"+opt, native, opt)[0] == 0
    check.test_10_actual_parent_calls_complete_finalizer()
    check.test_03_full_word_selectors_and_output_aliases()
    check.test_02_all_types_channels_field_boundaries_and_call_mutations()
    for name, count in (("guest", 15288), ("aliases", 385), ("connected", 200)):
        report = json.loads((folder / (name+".json")).read_text())
        assert report["cases"] == count
        print(name, count, "cases passed")


if __name__ == "__main__":
    plan = subprocess.check_output(["make", "-Bn", OBJECT], cwd=GAME, text=True).splitlines()
    cmd, = [shlex.split(line) for line in plan if f" -o {OBJECT}.compact " in line]
    with tempfile.TemporaryDirectory(dir="/tmp") as folder:
        raw = Path(folder) / "actor.o"
        subprocess.run([*cmd[:-2], raw, SOURCE], cwd=GAME, check=True)
        verify(raw, GAME / OBJECT, GAME / "retail_word_patches.us.csv", GAME / SOURCE, Path(folder))
