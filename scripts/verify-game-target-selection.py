"""Verify the target selection registers, visibility setup and exact linked slot."""
import csv
import shlex
import struct
import subprocess
import tempfile
from pathlib import Path

from verify_ido_slots import GAME, payload
from tools.experiments.game_path_heading_turn_roles import bound_blob
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset


def verify(tmp):
    obj = "build/src/game_83300.c.o"
    name = "func_1505DADC"
    plan = subprocess.check_output(["make", "-Bn", obj], cwd=GAME, text=True)
    command = next(line for line in plan.splitlines() if "/cc -c " in line and obj + ".compact " in line)
    args = shlex.split(command)
    recipe = next(line for line in plan.splitlines() if line.endswith(" > " + args[-1]))
    processed = tmp / "owner.c"
    with processed.open("wb") as stream:
        subprocess.run(shlex.split(recipe.split(" > ")[0]), cwd=GAME, stdout=stream, check=True)
    raw = tmp / "raw.o"
    subprocess.run([*args[:-2], raw, processed], cwd=GAME, check=True)
    code, refs = payload(raw, name)
    padded, bindings = payload(GAME / obj, name)
    assert len(code) == len(padded) == 716 and len(refs) == len(bindings) == 9
    assert code[:4] == padded[:4] == bytes.fromhex("27bdff10")
    with (GAME / "retail_word_patches.us.csv").open() as stream:
        rows = [r for r in csv.DictReader(stream) if r["function"] == name]
    assert [int(r["offset"], 0)//4 for r in rows] == [
        24, 25, 27, 36, 37, 39, 48, 51, 55, 66, 88, 117, 118,
        119, 120, 123, 124, 125, 126, 127, 131, 132, 134, 135, 136, 153, 154, 162,
    ]
    assert refs == bindings
    before = struct.unpack(">179I", code)
    after = struct.unpack(">179I", padded)
    # The ray setup permutes complete instructions, preserving every operand.
    assert sorted(before[117:137]) == sorted(after[117:137])
    registers = {20: 22, 22: 20, 23: 30, 30: 23}
    assert all(before[i] == after[i] for i in (31, 34, 45))
    patched = bytearray(code)
    for row in rows:
        pos = int(row["offset"], 0)
        i = pos // 4
        old, new = before[i], after[i]
        assert old == int(row["expected"], 0) and new == int(row["replacement"], 0)
        reloc = ",".join(kind + ":" + sym for kind, sym in refs.get(pos, [])) or "-"
        assert row["expected_relocations"] == row["replacement_relocations"] == reloc
        if i == 39:
            # The scaled index and the table base are the two inputs to addu.
            assert old & 0xFC00003F == 0x21
            assert new == (old & 0xFC00FFFF) | ((old & 0x03E00000) >> 5) | ((old & 0x001F0000) << 5)
        elif not 117 <= i < 137:
            # Only R-format instructions encode a destination in bits 11..15.
            mapped = old
            for shift in ((21, 16, 11) if old >> 26 == 0 else (21, 16)):
                reg = (old >> shift) & 31
                mapped ^= (reg ^ registers.get(reg, reg)) << shift
            assert new == mapped
        struct.pack_into(">I", patched, pos, new)
    assert patched == padded
    rom = (GAME / "conker.us.bin").read_bytes()
    elf = (GAME / "build/conker.us.elf").read_bytes()
    pos = elf_slot_offset(elf, 0x1505DADC, len(code))
    data = struct.pack(">179I", *bound_blob(padded, bindings))
    assert data == rom[0x8AF8C:0x8B258] == elf[pos:pos+len(data)]
    print("All 179 words, nine relocation sites and 28 target selection guards verified.")


if __name__ == "__main__":
    with tempfile.TemporaryDirectory(dir="/tmp") as scratch:
        verify(Path(scratch))
