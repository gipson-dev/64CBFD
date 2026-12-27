"""Check the actor exchange spills, register allocation and caller."""
import csv
import shlex
import struct
import subprocess
import tempfile
from pathlib import Path

from verify_ido_slots import GAME, payload
from tools.experiments.game_path_heading_turn_roles import bound_blob
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset, symbol_rows


def verify(tmp):
    obj = "build/src/game_83300.c.o"
    name = "func_15062800"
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

    assert len(code) == len(padded) == 708 and refs == bindings and len(refs) == 15
    assert code[:4] == bytes.fromhex("27bdfc88")  # 888-byte frame
    with (GAME / "retail_word_patches.us.csv").open() as stream:
        rows = [r for r in csv.DictReader(stream) if r["function"] == name]

    before = struct.unpack(">177I", code)
    after = struct.unpack(">177I", padded)
    # Camera byte offset and slot data use V0 and V1 in opposite roles.
    fields = {28: (11,), 30: (21, 11), 33: (16, 11), 38: (21, 11),
              40: (16, 11), 41: (21, 11), 42: (16, 11), 43: (21,),
              52: (16,), 63: (16,), 75: (16,)}
    ids = {81, 82, 89, 91, 94, 96, 99, 100, 107, 109, 112, 113, 118, 120, 125, 126}
    expected = ids | fields.keys() | {128, 129, 134, 151}
    assert [int(row["offset"], 0)//4 for row in rows] == sorted(expected)
    for row in rows:
        pos = int(row["offset"], 0)
        i = pos // 4
        word = before[i]
        assert pos not in refs and word == int(row["expected"], 0)
        if i in fields:
            for shift in fields[i]:
                assert (word >> shift) & 31 in (2, 3)
                word ^= 1 << shift
        elif i in ids:
            assert word >> 26 in (35, 43) and (word >> 21) & 31 == 29
            assert ((word >> 16) & 31, word & 65535) in ((10, 36), (9, 40))
            word -= 4
        else:
            # T0 and A1 hold the stride and limit. Reverse the two initial loads.
            if i in (128, 129):
                word = before[257-i]
            assert (word >> 16) & 31 in (5, 8)
            word ^= (5 ^ 8) << 16
        assert word == after[i] == int(row["replacement"], 0)
    assert {i for i in range(177) if before[i] != after[i]} == expected
    # The zero-based slot numbers now use retail offsets across every helper.
    for reg, offset in ((6, 48), (7, 44)):
        accesses = [w for w in before if w >> 26 in (35, 43) and (w >> 21) & 31 == 29
                    and (w >> 16) & 31 == reg]
        assert len(accesses) == 8 and all(w & 65535 == offset for w in accesses)

    rom = (GAME / "conker.us.bin").read_bytes()
    elf = (GAME / "build/conker.us.elf").read_bytes()
    symbols = {n: row[1] for _, n, row, _ in symbol_rows(elf) if n}
    linked = struct.pack(">177I", *bound_blob(padded, bindings, symbols))
    pos = elf_slot_offset(elf, 0x15062800, len(code))
    assert linked == rom[0x8FCB0:0x8FF74] == elf[pos:pos+len(code)]
    caller = 0x1508EA84
    off = caller - 0x15000000 + 0x2D4B0
    pos = elf_slot_offset(elf, caller, 8)
    assert elf[pos:pos+8] == rom[off:off+8]
    assert struct.unpack_from(">I", elf, pos)[0] == 0x0C000000 | ((0x15062800 >> 2) & 0x03FFFFFF)
    print("177 words, 15 relocations, 16 direct slot accesses and the caller window verified.")


if __name__ == "__main__":
    with tempfile.TemporaryDirectory(dir="/tmp") as scratch:
        verify(Path(scratch))
