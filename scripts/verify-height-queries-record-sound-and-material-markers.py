#!/usr/bin/env python3
"""Check context 3 heights, material markers, linked positions and record audio."""
from pathlib import Path
import runpy
import itertools
import subprocess
import struct
import sys

from unicorn import Uc, UC_ARCH_MIPS, UC_MODE_BIG_ENDIAN, UC_MODE_MIPS32, UC_HOOK_CODE
from unicorn import mips_const as reg

HERE = Path(__file__).resolve().parent
GAME = HERE.parent / "conker"
sys.path.insert(0, str(HERE))
from verify_ido_slots import check_compiler

TARGETS = {
    "build/src/game/generated_142560.c.o": [("func_1511A410", 132, 0)],
    "build/src/game/generated_71820.c.o": [("func_15045384", 456, 8), ("func_1504554C", 456, 8)],
    "build/src/game/generated_113D60.c.o": [("func_150E6FAC", 288, 5)],
    "build/src/game/generated_CDE80.c.o": [("func_150A23E4", 220, 1)],
}


def exercise(text, data, init):
    cpu = Uc(UC_ARCH_MIPS, UC_MODE_BIG_ENDIAN | UC_MODE_MIPS32)
    cpu.mem_map(0, 0x200000)
    cpu.mem_map(0x10000000, 0x30000)
    cpu.mem_write(0x10001000, init)
    cpu.mem_map(0x15000000, 0x200000)
    cpu.mem_write(0x15000000, text)
    cpu.mem_write(0x82B20, data)
    a, b, c = 0x100000, 0x110000, 0x120000
    stack, stop = 0x80180000, 0x15001000

    def put(addr, fmt, *args):
        cpu.mem_write(addr, struct.pack(">" + fmt, *args))

    def get(addr, fmt):
        return struct.unpack(">" + fmt, cpu.mem_read(addr, struct.calcsize(">" + fmt)))

    def run(pc, *args):
        cpu.reg_write(reg.UC_MIPS_REG_SP, stack)
        cpu.reg_write(reg.UC_MIPS_REG_RA, stop)
        for i, value in enumerate(args):
            cpu.reg_write(reg.UC_MIPS_REG_A0 + i, value)
        cpu.emu_start(pc, stop, count=10000)
        assert cpu.reg_read(reg.UC_MIPS_REG_PC) == stop
        assert cpu.reg_read(reg.UC_MIPS_REG_SP) == stack
        return cpu.reg_read(reg.UC_MIPS_REG_V0)

    for mask in range(256):
        positions = [i for i in range(8) if mask >> i & 1]
        for i in range(8):
            put(a+i*8, "b", -3 if i in positions else 0)
        put(a+64, "b", -33)
        put(b, "i", -1)
        assert run(0x1511A410, a, b) == (positions+[0])[0]
        assert get(b, "i") == ((positions+[0, 0])[1],)

    context, search = 0x1510F800, 0x150A4FA0
    lookup, random_float, random_int, sine = 0x1514ECE0, 0x150ADA68, 0x150ADA20, 0x151423D8

    def bits(x):
        return struct.unpack(">I", struct.pack(">f", x))[0]

    def hook(cpu, pc, size, unused):
        x, y, z = (cpu.reg_read(reg.UC_MIPS_REG_A0+i) for i in range(3))
        calls.append(pc)
        if pc == context:
            assert x == 3
        elif pc == search:
            assert (x, y) == (7, 0xFFFFFFFD)
            cpu.reg_write(reg.UC_MIPS_REG_V0, count)
        elif pc == lookup:
            assert (x, y) == (c, 22)
            put(z & 0x1FFFFF, "I", c)
            cpu.reg_write(reg.UC_MIPS_REG_V0, found)
        elif pc == random_int:
            cpu.reg_write(reg.UC_MIPS_REG_V0, angle)
        elif pc == random_float:
            cpu.reg_write(reg.UC_MIPS_REG_V0, bits(0.5))
        else:
            angles.append(x)
            cpu.reg_write(reg.UC_MIPS_REG_V0, bits(0.25 if len(angles)==1 else -0.5))

    for pc in (context, search, lookup, random_float, random_int, sine):
        put(pc, "II", 0x03E00008, 0x44820000 if pc in (sine, random_float) else 0)
        cpu.hook_add(UC_HOOK_CODE, hook, None, pc, pc)

    for i, height in enumerate((-2, 5, 1, 1)):
        triangle = c+256*i
        put(0xD3300+16*i, "iIi", height*256, triangle, 8)
        for j in range(3):
            base = triangle+32*(j+1)
            put(triangle+4*j, "I", base)
            put(base+8, "3h", *(i*10+j*3+k for k in range(3)))

    for low, count, y, threshold in itertools.product((0, 1), range(5), (-4, 1, 2, 8), (-3, 1, 4, 9)):
        calls = []
        put(a, "3f", 7.75, y, -3.5)
        cpu.mem_write(b, bytes([0xAB])*36)
        early = threshold < y if low else y < threshold
        best = None
        if not early:
            for i, h in enumerate((-2, 5, 1, 1)[:count]):
                if (y <= h if low else h <= y) and (best is None or (h < best[0] if low else h > best[0])):
                    best = h, i
        want = best is not None and (best[0] <= threshold if low else threshold <= best[0])
        assert run(0x15045384 if low else 0x1504554C, a, bits(threshold), b) == want
        assert calls == ([] if early else [context, search])
        assert get(b+28, "B") == (0xAF if best else 0xA9,)
        if best:
            assert get(b, "f9h") == (best[0], *range(10*best[1], 10*best[1]+9))
            assert get(b+24, "IBB2xI") == (0, 0xAF, 4, 0)

    put(b+0x2F4, "I", c)
    put(b+20, "3f", 10, 20, 30)
    put(c+16, "I", c+256)
    put(c+256+56, "3f", 1, 2, 3)
    for angle, found in itertools.product(range(256), range(2)):
        calls, angles = [], []
        run(0x150E6FAC, a, b)
        assert calls == [lookup]+[random_float, random_int, sine, sine]*found
        assert angles == [(angle-64)&255, angle]*found
        assert get(a, "3f") == ((-37.5, -40, -275) if found else (10, 20, 30))

    from tools.tests import game_record_sound_start_oracle as sound
    words = struct.unpack_from(">55I", text, 0xA23E4)
    for case in sound.cases():
        initial = sound.fixture(case)
        expected = sound.reference(initial, case)
        vm = sound.Oracle(words, initial, case).run()
        assert (sound.public(vm.memory, case), vm.calls, vm.observations) == expected


if __name__ == "__main__":
    if not __debug__:
        raise SystemExit("Enable Python assertions")
    check_compiler(TARGETS)
    read_elf = runpy.run_path(str(HERE / "verify-assembly-inventory.py"))["read_elf"]
    sections, _ = read_elf((GAME / "build/conker.us.elf").read_bytes())
    retail = (GAME / "conker.us.bin").read_bytes()
    reference = retail[0x2D4B0:0x2275E0], retail[0x2275E0:0x255880], retail[0x1000:0x1000+164048]
    linked = sections[".game"][1], sections[".game_data"][1], sections[".init"][1]
    assert linked == reference
    for pair in (reference, linked):
        exercise(*pair)
    print("388 words, 22 relocations, 3508 cases per image")
