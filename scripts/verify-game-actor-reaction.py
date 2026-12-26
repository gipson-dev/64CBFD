"""Verify the actor reaction switch, register substitutions and exact linked slot."""
import csv
import shlex
import struct
import subprocess
import tempfile
from pathlib import Path

from verify_ido_slots import GAME, payload
from tools.experiments.game_path_heading_turn_roles import bound_blob
from tools.pad_generated_object import parse_object
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset


def verify(tmp):
    obj = "build/src/game_83300.c.o"
    name = "func_1505E874"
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
    assert len(code) == len(padded) == 1216 and len(refs) == len(bindings) == 18
    assert code[:4] == padded[:4] == bytes.fromhex("27bdff90")
    with (GAME / "retail_word_patches.us.csv").open() as stream:
        rows = [r for r in csv.DictReader(stream) if r["function"] == name]
    assert [int(r["offset"], 0)//4 for r in rows] == [
        80, 81, 82, 85, 180, 182, 221, 228, 230, 232, 236, 237, 246, 249, 251, 268, 269
    ]
    patched = bytearray(code)
    for row in rows:
        pos = int(row["offset"], 0)
        old, new = int(row["expected"], 0), int(row["replacement"], 0)
        assert struct.unpack_from(">I", code, pos)[0] == old
        index = pos // 4
        if index in (180, 182):
            kind = "R_MIPS_HI16" if index == 180 else "R_MIPS_LO16"
            assert refs[pos] == [(kind, ".rodata")]
            assert bindings[pos] == [(kind, "jtbl_80099540_game")]
            assert old - new == (0 if index == 180 else 12)
        elif index == 80:
            assert (old, new) == (0x01694021, 0x012B4021)
        else:
            # One register field per word. Check the actual source and destination pair.
            if index in (81, 82, 85, 236, 237, 246):
                before, after = 4, 3
            elif index in (221, 228, 230, 232):
                before, after = 6, 4
            else:
                before, after = 3, 5
            shift = 11 if index in (81, 221, 236, 268) else 16 if index in (228, 230, 232, 249) else 21
            assert (old >> shift) & 31 == before
            assert old ^ new == (before ^ after) << shift
        struct.pack_into(">I", patched, pos, new)
    assert patched == padded
    assert all(refs.get(p) == b for p, b in bindings.items() if p not in (720, 728))

    # IDO's .rodata holds text-relative offsets. Retail holds absolute Game addresses.
    table = tmp / "switch.bin"
    subprocess.run(["mips-linux-gnu-objcopy", "-j", ".rodata", "-O", "binary", raw, table], check=True)
    start = parse_object(raw)[1][name]["value"]
    addresses = [0x1505E874 + value - start for value in struct.unpack_from(">59I", table.read_bytes(), 12)]
    assert all(0x1505E874 <= pc < 0x1505ED34 and pc % 4 == 0 for pc in addresses)
    rom = (GAME / "conker.us.bin").read_bytes()
    elf = (GAME / "build/conker.us.elf").read_bytes()
    for address, offset, data in [
        (0x80099540, 0x2275E0 + 0x99540 - 0x82B20, struct.pack(">59I", *addresses)),
        (0x1505E874, 0x8BD24, struct.pack(">304I", *bound_blob(padded, bindings))),
    ]:
        pos = elf_slot_offset(elf, address, len(data))
        assert data == rom[offset:offset+len(data)] == elf[pos:pos+len(data)]
    print("All 304 words, 18 relocation sites and 59 switch destinations verified.")


if __name__ == "__main__":
    with tempfile.TemporaryDirectory(dir="/tmp") as scratch:
        verify(Path(scratch))
