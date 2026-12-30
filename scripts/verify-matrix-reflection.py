"""Verify matrix reflection scheduling from fresh IDO output and US fixtures."""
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

NAME = "func_15034F30"
SOURCE = "src/game/generated_61D10.c"
OBJECT = "build/" + SOURCE + ".o"


def verify(raw, fitted, ledger, source, folder):
    code, refs = payload(raw, NAME)
    output, bindings = payload(fitted, NAME)
    assert len(code) == len(output) == 1944 and refs == bindings and len(refs) == 16
    assert hashlib.sha256(code).hexdigest() == "4b7bb4dbf4d5a3e73cd0401afa5e8e827fc1f48747221752bff43f595aecd320"

    def ref(entries, pos):
        return ";".join(":".join(pair) for pair in entries.get(pos, [])) or "-"

    with ledger.open() as stream:
        rows = [r for r in csv.DictReader(stream) if r["function"] == NAME]
    changed = [i for i in range(0, len(code), 4)
               if code[i:i+4] != output[i:i+4] or refs.get(i) != bindings.get(i)]
    assert len(rows) == 153 and [int(r["offset"], 0) for r in rows] == changed
    for pos, row in zip(changed, rows):
        assert not row["insert_after"] and row["omit"] == "false"
        for key, data, entries in (("expected", code, refs), ("replacement", output, bindings)):
            assert int(row[key], 0) == struct.unpack_from(">I", data, pos)[0]
            assert row[key + "_relocations"] == ref(entries, pos)

    elf = (GAME / "build/conker.us.elf").read_bytes()
    rom = (GAME / "conker.us.bin").read_bytes()
    symbols = {n: row[1] for _, n, row, _ in symbol_rows(elf) if n}
    assert symbols[NAME] == 0x15034F30
    pos = elf_slot_offset(elf, symbols[NAME], len(code))
    retail = rom[0x623E0:0x62B78]
    assert elf[pos:pos+1944] == retail
    truth = struct.unpack(">486I", retail)
    assert tuple(bound_blob(output, bindings, symbols)) == truth
    from tools.tests.test_game_matrix_reflection_match import GameMatrixReflectionMatchTests

    check = GameMatrixReflectionMatchTests()
    check.root, check.out = GAME.parent, folder
    check.retail = list(truth)
    check.words = bound_blob(output, bindings, symbols)
    check.raw = bound_blob(code, refs, symbols)
    text = source.read_text()
    start = text.index("void " + NAME + "(")
    check.body = text[start:text.index("\n}", start)+2]
    check.test_10_original_caller_windows_forward_all19_slots()
    check.test_07_native32_actual_body_and_effective_controls()
    check.test_04_live_count_output_and_post_callback_actor_homes()
    check.test_03_in_place_and_cross_matrix_aliases()
    check.test_02_complete_modes_flags_counts_falloff_and_callback()
    for name, count in (("guest", 4800), ("aliases", 48), ("homes", 18)):
        report = json.loads((folder / (name+".json")).read_text())
        assert report["cases"] == count
        print(name, count, "cases passed")


if __name__ == "__main__":
    plan = subprocess.check_output(["make", "-Bn", OBJECT], cwd=GAME, text=True).splitlines()
    cmd, = [shlex.split(line) for line in plan if f" -o {OBJECT}.compact " in line]
    with tempfile.TemporaryDirectory(dir="/tmp") as folder:
        raw = Path(folder) / "reflection.o"
        subprocess.run([*cmd[:-2], raw, SOURCE], cwd=GAME, check=True)
        verify(raw, GAME / OBJECT, GAME / "retail_word_patches.us.csv", GAME / SOURCE, Path(folder))
