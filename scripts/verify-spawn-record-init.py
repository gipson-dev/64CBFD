"""Check the actor spawn initializer against its linked and retail US slots."""
import csv
from pathlib import Path
import shlex
import struct
import subprocess
import sys
import tempfile

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT))
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset, symbol_rows
from tools.experiments.game_paired_ground_constructor_match import payload
from tools.experiments.game_path_heading_turn_roles import bound_blob

GAME = ROOT / "conker"
NAME = "func_15082A44"
OWNER = "build/src/game/generated_AEB40.c.o"


def relocations(table, offset):
    return "|".join(f"{kind}:{symbol}" for kind, symbol in table.get(offset, ())) or "-"


def verify(tmp):
    plan = subprocess.check_output(["make", "-Bn", OWNER], cwd=GAME, text=True)
    cmd, = [shlex.split(line) for line in plan.splitlines()
            if "/cc -c " in line and f" -o {OWNER}.compact " in line]
    obj = tmp / "spawn.o"
    subprocess.run([*cmd[:-2], obj, cmd[-1]], cwd=GAME, check=True)
    raw, refs = payload(obj, NAME)
    fitted, bindings = payload(GAME / OWNER, NAME)
    assert len(raw) == len(fitted) == 2152 and len(refs) == len(bindings) == 68
    with (GAME / "retail_word_patches.us.csv").open() as stream:
        rows = [row for row in csv.DictReader(stream) if row["function"] == NAME]
    offsets = [i for i in range(0, 2152, 4) if raw[i:i+4] != fitted[i:i+4] or refs.get(i) != bindings.get(i)]
    assert len(offsets) == 74 and offsets == [int(row["offset"], 0) for row in rows]
    # Both slot-override paths set the constant before testing the player index.
    assert not set(offsets).intersection((0x36C, 0x380, 0x384, 0x388))
    assert struct.unpack_from(">I", raw)[0] == 0x27BDFF98
    assert struct.unpack_from(">I", raw, 0x36C)[0] == 0x24070001
    assert struct.unpack_from(">3I", raw, 0x380) == (0x24070001, 0x92060127, 0x240100FF)
    for i, row in zip(offsets, rows):
        assert row["expected_relocations"] == relocations(refs, i)
        assert row["replacement_relocations"] == relocations(bindings, i)
        assert row["omit"] == "false" and not row["insert_after"] and not row["insert_after_relocations"]
        assert int(row["expected"], 0) == struct.unpack_from(">I", raw, i)[0]
        assert int(row["replacement"], 0) == struct.unpack_from(">I", fitted, i)[0]

    elf = (GAME / "build/conker.us.elf").read_bytes()
    symbols = {name: row[1] for _, name, row, _ in symbol_rows(elf) if name}
    assert symbols[NAME] == 0x15082A44
    at = elf_slot_offset(elf, symbols[NAME], 2152)
    rom = (GAME / "conker.us.bin").read_bytes()
    retail = rom[0xAFEF4:0xB075C]
    assert struct.pack(">538I", *bound_blob(fitted, bindings, symbols)) == elf[at:at+2152] == retail
    # Check each direct call together with the instruction in its delay slot.
    for offset in (0x4F960, 0x907B4, 0x9F994, 0xA14B8, 0xAA800, 0xAFDE8, 0xC4E30, 0x215524):
        address = symbols[NAME] + offset - 0xAFEF4
        caller = elf_slot_offset(elf, address, 8)
        assert elf[caller:caller+8] == rom[offset:offset+8]
        assert struct.unpack_from(">I", elf, caller)[0] == 0x0D420A91
    print("Verified 538 actor spawn words, 74 guards, 68 bindings and 8 calls")


if __name__ == "__main__":
    if not __debug__:
        raise RuntimeError("Assertions required")
    with tempfile.TemporaryDirectory(dir="/tmp") as folder:
        verify(Path(folder))
