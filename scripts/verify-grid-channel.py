"""Verify the object grid channel updater against the installed build and US image."""
import csv
from pathlib import Path
import shlex
import struct
import subprocess
import sys
import tempfile

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT))
from tools.tests import test_game_grid_channel_updater_match as guest
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset, symbol_rows
from tools.experiments.game_paired_ground_constructor_match import payload
from tools.experiments.game_path_heading_turn_roles import bound_blob

GAME = ROOT / "conker"
OWNER = "build/src/game_16DC80.c.o"
NAME = "func_151412BC"


def verify(tmp):
    plan = subprocess.check_output(["make", "-Bn", OWNER], cwd=GAME, text=True)
    cmd, = [shlex.split(line) for line in plan.splitlines() if f" -o {OWNER}.paired.compact " in line]
    assert "-Wo,-nordstore" in cmd and f"--function-object {NAME}={OWNER}.paired.compact" in plan
    obj = tmp / "owner.o"
    subprocess.run([*cmd[:-2], obj, cmd[-1]], cwd=GAME, check=True)
    raw, refs = payload(obj, NAME)
    fitted, bindings = payload(GAME / OWNER, NAME)
    assert len(raw) == len(fitted) == 384 and refs == bindings and len(refs) == 14
    # Apply the two closed register cycles without moving any instruction.
    register_map = {2: 4, 4: 3, 3: 2, 6: 10, 10: 8, 8: 6}
    before = struct.unpack(">96I", raw)
    after = []
    for word in before:
        op = word >> 26
        fields = (21, 16, 11) if op == 0 else (21,) if op == 1 else (21, 16)
        for shift in fields:
            reg = (word >> shift) & 31
            word ^= (reg ^ register_map.get(reg, reg)) << shift
        after.append(word)
    assert struct.pack(">96I", *after) == fitted
    indices = [i for i in range(96) if before[i] != after[i]]
    with (GAME / "retail_word_patches.us.csv").open() as table:
        rows = [r for r in csv.DictReader(table) if r["function"] == NAME]
    assert len(rows) == 31 and [int(r["offset"], 0) for r in rows] == [i * 4 for i in indices]
    for row, i in zip(rows, indices):
        reloc = ";".join("%s:%s" % item for item in refs.get(i * 4, [])) or "-"
        assert row["expected_relocations"] == row["replacement_relocations"] == reloc
        assert not row["insert_after"] and row["omit"] == "false"
        assert int(row["expected"], 0) == before[i]
        assert int(row["replacement"], 0) == after[i]

    rom = (GAME / "conker.us.bin").read_bytes()
    elf = (GAME / "build/conker.us.elf").read_bytes()
    symbols = {n: r[1] for _, n, r, _ in symbol_rows(elf) if n}
    assert symbols[NAME] == guest.ENTRY
    for addr, count in [(0x1501878C, 40), (guest.ENTRY, 96)]:
        offset = addr - 0x14FD2B50
        pos = elf_slot_offset(elf, addr, count * 4)
        assert elf[pos:pos+count*4] == rom[offset:offset+count*4]
    truth = list(struct.unpack_from(">96I", rom, guest.ENTRY - 0x14FD2B50))
    code = list(bound_blob(raw, refs, symbols))
    linked = list(bound_blob(fitted, bindings, symbols))
    assert linked == truth
    caller = struct.unpack_from(">40I", rom, 0x1501878C - 0x14FD2B50)
    assert caller[37] == (0x0C000000 | ((guest.ENTRY >> 2) & 0x03FFFFFF))
    assert caller[39] == 0x3C02800C  # Discard the void routine's residual v0.
    case = guest.GameGridChannelUpdaterMatchTests()
    case.raw, case.normalized, case.retail = code, linked, truth
    case.path = tmp
    src = (GAME / "src/game_16DC80.c").read_text()
    start = src.index("void " + NAME + "(void) {")
    body = src[start:src.index("\n}", start) + 2]
    fixture = guest.native_fixture()
    assert fixture.count(guest.screen.OWNER_BODY) == 1
    case.fixture = fixture.replace(guest.screen.OWNER_BODY, body)
    case.test_native_actual_body_complete_storage_aliases_and_bounds()
    case.test_signed_bounds_and_live_byte_wrap_without_native_invalid_access()
    case.test_guest_storage_ordered_accesses_saved_state_and_normalized_return()
    print("Grid channels passed 1728 guest cases per stream, wrap tests and 864 native cases")


if __name__ == "__main__":
    with tempfile.TemporaryDirectory(dir="/tmp") as tmp:
        verify(Path(tmp))
