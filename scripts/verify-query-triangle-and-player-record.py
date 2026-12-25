#!/usr/bin/env python3
"""Verify the query triangle transform and command 17 player lookup."""
from pathlib import Path
import runpy
import struct
import sys

from unicorn import Uc, UC_ARCH_MIPS, UC_MODE_BIG_ENDIAN, UC_MODE_MIPS32, UC_HOOK_CODE
from unicorn import mips_const as reg

HERE = Path(__file__).resolve().parent
GAME = HERE.parent / "conker"
sys.path.insert(0, str(HERE))
from verify_ido_slots import check_compiler

TARGETS = {
    "build/src/game/generated_71820.c.o": [("func_1504452C", 300, 0)],
    "build/src/game/generated_B3020.c.o": [("func_1508B194", 64, 4)],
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

    points = [(-32768, 3, 32767), (0, -5, 7), (31, -23, 11)]
    for offset in (-16, 0, 16):
        for sine, cosine in [(0, 1), (1, 0), (-1, 0), (0.5, -0.25)]:
            expected = []
            for i, (x, y, z) in enumerate(points):
                vertex = b + 64 * i
                put(a + 4*i, "I", vertex - offset)
                put(vertex, "3h", x, y, z)
                x, y, z = x-3, y+4, z-5
                expected.extend([x*cosine + z*sine, y, z*cosine - x*sine])
            put(0x180010, "3fi", 3, -4, 5, offset)
            put(c-4, "11I", *([0xAABBCCDD]*11))
            coeffs = struct.unpack(">2I", struct.pack(">2f", sine, cosine))
            run(0x1504452C, a, c, *coeffs)
            assert get(c-4, "I9fI") == (0xAABBCCDD, *expected, 0xAABBCCDD)

    for limit in (-1, 0, 3, 127):
        put(0x8FD90, "b", limit)
        for index in (-2, -1, 0, 1, 2, 3, 126, 127):
            for value in (-32768, -1, 0, 32767):
                valid = index < limit
                put(0x8FDD4, "I", b if valid else 0x400000)
                put(b+0x70+index*12, "h", value)
                put(a+8, "i", index)
                expected = value & 0xFFFFFFFF if valid else 0
                assert run(0x1508B194, index & 0xFFFFFFFF) == expected
                assert run(0x1509E3DC, 0, 17, a) == expected
                assert get(b+0x70+index*12, "h") == (value,)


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
    print("91 raw words, 4 relocations, 12 transforms, 128 direct and 128 dispatched reads per image")
