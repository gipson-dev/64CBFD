"""Check both session reset loops, guard sites, caller and native behavior."""
import csv
from pathlib import Path
import shlex
import struct
import subprocess
import sys
import tempfile
from unittest.mock import patch

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
from verify_ido_slots import GAME, payload
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset, symbol_rows
from tools.experiments.game_path_heading_turn_roles import bound_blob

from tools.tests import test_game_session_reset_match as suite
from tools.tests import game_session_reset_native as native

UNIT = "src/game_3BA70.c"
NAME = "func_1500E5C0"


def verify(tmp):
    obj = "build/" + UNIT + ".o"
    plan = subprocess.check_output(["make", "-Bn", obj], cwd=GAME, text=True)
    assert ".reset.compact" not in plan and "--function-object " + NAME not in plan
    cmd, = [shlex.split(line) for line in plan.splitlines() if f" -o {obj}.compact " in line]
    raw = tmp / "session.o"
    subprocess.run([*cmd[:-2], raw, UNIT], cwd=GAME, check=True)
    code, refs = payload(raw, NAME)
    fitted, bindings = payload(GAME / obj, NAME)
    assert len(code) == len(fitted) == 332
    with (GAME / "retail_word_patches.us.csv").open() as ledger:
        rows = [r for r in csv.DictReader(ledger) if r["function"] == NAME]
    offsets = [i for i in range(0, 332, 4)
               if code[i:i+4] != fitted[i:i+4] or refs.get(i) != bindings.get(i)]
    assert [int(row["offset"], 0) for row in rows] == offsets
    assert [i//4 for i in offsets] == [9, 10, *range(31, 36), *range(47, 53),
                                     *range(63, 68), 69, *range(71, 75)]
    for row, i in zip(rows, offsets):
        for data, relocs, key in ((code, refs, "expected"), (fitted, bindings, "replacement")):
            assert int(row[key], 0) == struct.unpack_from(">I", data, i)[0]
            assert row[key + "_relocations"] == (",".join(":".join(r) for r in relocs.get(i, [])) or "-")
    elf = (GAME / "build/conker.us.elf").read_bytes()
    rom = (GAME / "conker.us.bin").read_bytes()
    symbols = {n: r[1] for _, n, r, _ in symbol_rows(elf) if n}
    at = elf_slot_offset(elf, suite.ENTRY, 332)
    assert elf[at:at+332] == rom[0x3BA70:0x3BA70+332]
    test = suite.GameSessionResetTests()
    test.retail = list(struct.unpack_from(">83I", rom, 0x3BA70))
    assert list(bound_blob(fitted, bindings, symbols, elf_order=True)) == test.retail
    test.candidate = list(bound_blob(code, refs, symbols, elf_order=True))
    test.test_02_guest_access_and_controls()
    test.test_03_access_prefixes()
    test.test_04_original_caller_window()
    source = (GAME / UNIT).read_text()
    start = source.index("void " + NAME + "(void) {")
    body = source[start:source.index("\n}", start)+2]
    with patch.object(suite.match, "OUT", tmp), patch.dict(suite.match.MANIFEST, body=body):
        native.main()
    print("83 words, 23 guards, 24 guest cases, 882 prefixes and caller checked")


if __name__ == "__main__":
    with tempfile.TemporaryDirectory() as folder:
        verify(Path(folder))
