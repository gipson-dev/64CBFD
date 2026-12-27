"""Check the path steering schedule and caller against the retail fixture."""
import csv
import hashlib
import shlex
import struct
import subprocess
import tempfile
from pathlib import Path

from verify_ido_slots import GAME, payload
from tools.experiments.game_path_heading_turn_roles import bound_blob
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset

from unicorn import Uc, UC_ARCH_MIPS, UC_MODE_MIPS32, UC_MODE_BIG_ENDIAN, UC_HOOK_CODE
from unicorn.mips_const import (UC_MIPS_REG_A0, UC_MIPS_REG_A2, UC_MIPS_REG_F0, UC_MIPS_REG_PC,
                                UC_MIPS_REG_RA, UC_MIPS_REG_SP, UC_MIPS_REG_T7, UC_MIPS_REG_V0)



def verify(tmp):
    obj = "build/src/game_83300.c.o"
    name = "func_150611E8"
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
    assert refs == bindings and len(refs) == 12
    assert len(code) == len(padded) == 1012
    with (GAME / "retail_word_patches.us.csv").open() as stream:
        rows = [r for r in csv.DictReader(stream) if r["function"] == name]
    assert len(rows) == 18
    patched = bytearray(code)
    fields = {200: (11,), 203: (11,), 206: (11, 6), 207: (11,), 209: (16, 11, 6),
              213: (16,), 214: (16, 11, 6), 215: (16,), 219: (6,), 222: (16,),
              227: (16,), 232: (16,), 233: (16,), 235: (11,), 236: (11,), 240: (11,), 242: (16, 11)}
    registers = {16: 2, 2: 6, 6: 4, 4: 18, 18: 16}
    for row in rows:
        pos = int(row["offset"], 0)
        i = pos // 4
        old = struct.unpack_from(">I", code, pos)[0]
        assert old == int(row["expected"], 0)
        if i == 154:
            # Only swap the two operands of the endpoint equality branch.
            assert old >> 26 == 4
            word = (old & 0xFC00FFFF) | ((old >> 21 & 31) << 16) | ((old >> 16 & 31) << 21)
        else:
            word = old
            for shift in fields[i]:
                reg = (old >> shift) & 31
                word ^= (reg ^ registers[reg]) << shift
        assert word == int(row["replacement"], 0)
        reloc = "R_MIPS_LO16:D_8009968C" if i == 213 else "-"
        assert row["expected_relocations"] == row["replacement_relocations"] == reloc
        struct.pack_into(">I", patched, pos, word)
    assert patched == padded
    rom = (GAME / "conker.us.bin").read_bytes()
    elf = (GAME / "build/conker.us.elf").read_bytes()
    pos = elf_slot_offset(elf, 0x150611E8, len(code))
    linked = struct.pack(">253I", *bound_blob(padded, bindings))
    retail = rom[0x8E698:0x8EA8C]
    assert linked == retail == elf[pos:pos+len(code)]
    caller = elf_slot_offset(elf, 0x15059584, 8)
    assert elf[caller:caller+8] == rom[0x86A34:0x86A3C]
    exercise(rom, [("retail", retail), ("raw", struct.pack(">253I", *bound_blob(code, refs))), ("linked", linked)])


def exercise(rom, images):
    entry = 0x150611E8
    call = 0x15059584
    actor, attachment, points = 0x80110000, 0x80111000, 0x80112000
    counts, table, stack = 0x80113000, 0x80114000, 0x801E0000
    offset = 0x2D4B0 + call - 0x15000000
    assert rom[offset:offset+8].hex() == "0d41847a01e02825"
    for label, code in images:
        u = Uc(UC_ARCH_MIPS, UC_MODE_MIPS32 | UC_MODE_BIG_ENDIAN)
        u.mem_map(0, 0x200000)
        u.mem_map(0x15000000, 0x200000)
        u.mem_write(entry, code)
        u.mem_write(call, rom[offset:offset+8])
        u.mem_write(0xD2104, struct.pack(">II", table, counts))
        u.mem_write(0x9968C, struct.pack(">f", 0.0025))
        seen = set()
        results = bytearray()

        def helper(machine, pc, size, user):
            if pc == 0x1505A630:
                assert not calls
                calls.extend([machine.reg_read(UC_MIPS_REG_F0+n) & 0xFFFFFFFF for n in (12, 14)])
                calls.append(machine.reg_read(UC_MIPS_REG_A2))
                machine.reg_write(UC_MIPS_REG_V0, 0x8000 + k)
            else:
                assert len(calls) == 3 and machine.reg_read(UC_MIPS_REG_A0) == actor
                calls.extend(machine.reg_read(UC_MIPS_REG_A0+n) for n in (1, 2, 3))
            machine.reg_write(UC_MIPS_REG_PC, machine.reg_read(UC_MIPS_REG_RA))

        for address in (0x1505A630, 0x150593C4):
            u.hook_add(UC_HOOK_CODE, helper, begin=address, end=address)
        u.hook_add(UC_HOOK_CODE, lambda m, pc, size, user: seen.add((pc-entry)//4),
                   begin=entry, end=entry+len(code)-4)

        # Match the i386 fixture in tools/tests/test_game_path_steering.py.
        for k in range(514):
            n = k % 16 if k < 496 else 255
            if k >= 512:
                n = 3
            path = k % 4
            u.mem_write((table & 0x1FFFFF) + 4*path, struct.pack(">I", points))
            u.mem_write((counts & 0x1FFFFF) + path, bytes([n]))
            row = bytearray(812)
            x = (k//16 % 5 - 2)*250 + (-125, 0, 125)[k % 3] + 0.75
            z = (0, 167, 168, 230)[k//32 % 4] + 0.25
            # Asymmetric neighbors distinguish the two sides of the 28000 cutoff.
            if k >= 512:
                x, z = ((21, 166), (49, 160))[k-512]  # 27997 and 28001
            struct.pack_into(">fff", row, 20, x, 0, z)
            struct.pack_into(">I", row, 796, attachment if k & 16 else 0)
            u.mem_write(actor & 0x1FFFFF, bytes(row))
            u.mem_write((attachment & 0x1FFFFF)+104, bytes.fromhex("beef"))
            data = b"".join(struct.pack(">hhhH", (i-n//2)*250, 0, (i%3-1)*(k%2)*30,
                                       (0, 1, 20, 21, 399, 400, 401, 65535)[(k+i)%8]) for i in range(n))
            if k >= 512:
                data = b"".join(struct.pack(">hhhH", px, 0, 0, speed)
                                for px, speed in [(-200, 1), (0, 12), (350, 24)])
            if data:
                u.mem_write(points & 0x1FFFFF, data)
            calls = []
            u.reg_write(UC_MIPS_REG_SP, stack)
            u.reg_write(UC_MIPS_REG_A0, actor)
            u.reg_write(UC_MIPS_REG_T7, path)
            u.emu_start(call, call+8, count=20000)
            assert u.reg_read(UC_MIPS_REG_PC) == call+8 and u.reg_read(UC_MIPS_REG_SP) == stack
            assert u.mem_read(actor & 0x1FFFFF, 812) == row
            assert len(calls) in (0, 6)
            if k >= 512:
                span, speed = ((350, 24), (200, 12))[k-512]
                assert struct.pack(">II", calls[0], calls[4]) == struct.pack(">ff", span, speed)
                continue
            results.extend(struct.pack("<6I", *(calls or [0]*6)))
            results.extend(struct.pack("<I", int.from_bytes(u.mem_read((attachment & 0x1FFFFF)+104, 2), "big")))
        assert hashlib.sha256(results).hexdigest() == "ca993fc36f7a5cf08237c9220e8569019e52d5485bbc14ceeedb5a3e566f0b28"
        assert set(range(253)) - seen == {207, 208, 209}
        print(label, "514 cases passed, unexecuted words", sorted(set(range(253))-seen))


if __name__ == "__main__":
    with tempfile.TemporaryDirectory(dir="/tmp") as scratch:
        verify(Path(scratch))
