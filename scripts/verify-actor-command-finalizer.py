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
    # The step update changes temporary registers only. Restore the previous
    # register fields to check every other bit against the qualified stream.
    previous = bytearray(code)
    for pos, old, new in (
        (0x5A4, 0x84AB0204, 0x84A20204),
        (0x5A8, 0x0163C821, 0x00435821),
        (0x5B0, 0xA4B90204, 0xA4AB0204),
        (0x5D4, 0x90AD0206, 0x90AC0206),
        (0x600, 0x240CFF01, 0x2419FF01),
        (0x604, 0xA4AC0204, 0xA4B90204),
        (0x608, 0x90AD0206, 0x90AC0206),
        (0x614, 0x55A1000B, 0x5581000B),
        (0x62C, 0x00627023, 0x00626823),
        (0x634, 0xA0AE0207, 0xA0AD0207),
    ):
        assert struct.unpack_from(">I", code, pos)[0] == new
        struct.pack_into(">I", previous, pos, old)
    assert hashlib.sha256(previous).hexdigest() == "095885a4593c1ab4b0a143884b36e818f48847893d2a4867ec43143e2ab6299a"

    def ref(entries, pos):
        return ";".join(":".join(pair) for pair in entries.get(pos, [])) or "-"

    with ledger.open() as stream:
        rows = [r for r in csv.DictReader(stream) if r["function"] == NAME]
    changed = [i for i in range(0, len(code), 4)
               if code[i:i+4] != output[i:i+4] or refs.get(i) != bindings.get(i)]
    assert len(rows) == 51 and [int(r["offset"], 0) for r in rows] == changed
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
