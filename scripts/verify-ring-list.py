"""Verify the three-list ring callback against the installed build and US image."""
import csv
from pathlib import Path
import shlex
import struct
import subprocess
import sys
import tempfile
import unittest

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT))
from tools.tests import test_game_ring_list_callback as guest
from tools.check_actor_ring_proximity_151987cc_pool import verify as verify_pool
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset, symbol_rows
from tools.experiments.game_paired_ground_constructor_match import payload
from tools.experiments.game_path_heading_turn_roles import bound_blob

GAME = ROOT / "conker"
OWNER = "build/src/game/generated_1C2C60.c.o"
NAME = "func_1519897C"


def verify(tmp):
    plan = subprocess.check_output(["make", "-Bn", OWNER], cwd=GAME, text=True)
    cmd, = [shlex.split(line) for line in plan.splitlines() if f" -o {OWNER}.compact " in line]
    obj = tmp / "owner.o"
    subprocess.run([*cmd[:-2], obj, cmd[-1]], cwd=GAME, check=True)
    raw, refs = payload(obj, NAME)
    fitted, bindings = payload(GAME / OWNER, NAME)
    assert len(raw) == len(fitted) == 740 and refs == bindings and len(refs) == 23
    verify_pool(obj, GAME / "game_flamethrower_15198570_owner.json")
    assert 192 in refs and 196 not in refs
    indices = [52, 53, 87, 92, 94, 96, 162, 164]
    with (GAME / "retail_word_patches.us.csv").open() as table:
        rows = [r for r in csv.DictReader(table) if r["function"] == NAME]
    assert [int(r["offset"], 0) for r in rows] == [i * 4 for i in indices]
    before = struct.unpack(">185I", raw)
    ordered = list(before)
    # Exchange s3/s4 for the stride and point, then t4/t3 at the list end.
    ordered[52] = before[53] ^ (7 << 16)
    ordered[53] = before[52] ^ (7 << 16)
    ordered[87] ^= 7 << 16
    for i in (92, 94, 96):
        ordered[i] ^= 7 << 21
    ordered[162] ^= 7 << 16
    ordered[164] ^= 7 << 16
    for row, i in zip(rows, indices):
        assert i * 4 not in refs and not row["insert_after"] and row["omit"] == "false"
        assert row["expected_relocations"] == row["replacement_relocations"] == "-"
        assert int(row["expected"], 0) == before[i]
        assert int(row["replacement"], 0) == ordered[i]
    assert struct.pack(">185I", *ordered) == fitted

    rom = (GAME / "conker.us.bin").read_bytes()
    elf = (GAME / "build/conker.us.elf").read_bytes()
    symbols = {n: r[1] for _, n, r, _ in symbol_rows(elf) if n}
    assert symbols[NAME] == guest.ENTRY
    for addr, count in [(guest.START, 13), (guest.ENTRY, 185)]:
        offset = addr - 0x14FD2B50
        pos = elf_slot_offset(elf, addr, count * 4)
        assert elf[pos:pos+count*4] == rom[offset:offset+count*4]
    truth = list(struct.unpack_from(">185I", rom, guest.ENTRY - 0x14FD2B50))
    code = list(bound_blob(raw, refs, symbols))
    linked = list(bound_blob(fitted, bindings, symbols))
    assert linked == truth
    for body in (code, linked, truth):
        for case in guest.cases():
            for window in (False, True):
                guest.check(rom, body, *case, window=window)
    suite = unittest.TestSuite([guest.RingListTests("test_native")])
    result = unittest.TextTestRunner().run(suite)
    assert result.wasSuccessful() and not result.skipped
    print("Ring callback passed 144 direct and 144 tick cases per stream and native tests")


if __name__ == "__main__":
    with tempfile.TemporaryDirectory(dir="/tmp") as tmp:
        verify(Path(tmp))
