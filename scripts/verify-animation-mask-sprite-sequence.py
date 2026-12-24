#!/usr/bin/env python3
"""Check four direct Game matches against both Game images."""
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
    "build/src/game/generated_A9260.c.o": [("func_1507C324", 76, 0)],
    "build/src/game/generated_6B320.c.o": [("func_1503EF4C", 120, 6)],
    "build/src/game/generated_1C0840.c.o": [("func_15193390", 292, 6)],
    "build/src/game/generated_50D80.c.o": [("func_15023BB0", 560, 6)],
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
        cpu.emu_start(pc, stop, count=4000)
        assert cpu.reg_read(reg.UC_MIPS_REG_PC) == stop
        assert cpu.reg_read(reg.UC_MIPS_REG_SP) == stack
        return cpu.reg_read(reg.UC_MIPS_REG_V0)

    for dst, src, frame, expected in ((0, c, 4, -1), (b, 0, 2, -1), (b, c, 3, 3), (b, c, 12, 9)):
        put(a+0x2D0, "I", dst)
        put(a+0x6D0, "I", src)
        put(b+8, "f", -1)
        put(b+24, "f", 10)
        put(c+8, "f", frame)
        run(0x1507C324, a, a+1024)
        assert get(b+8, "f") == (expected,)

    put(0x8446C, "I", a)
    put(0xC6674, "II", 2, 4)
    for first in (0, 1, 2):
        for second in (0, 1, 4):
            put(a+8, "II", first, second)
            assert run(0x1503EF4C, 0, 1, 1) == (first != 1 and second != 1)

    calls = []

    def callback(uc, pc, size, _):
        x, y = (uc.reg_read(reg.UC_MIPS_REG_A0+i) for i in range(2))
        calls.append(pc)
        if pc == 0x100226F0:
            assert y == 168
            uc.mem_write(x & 0x1FFFFF, bytes(y))
        if pc == 0x15168800:
            p = x & 0x1FFFFF
            assert get(p+0x8C, "6hH") == (4, 50, -7, 0, 0, expected, 0x4880)
            assert get(p+0xA2, "3B") == (15, variant, 128)
        uc.reg_write(reg.UC_MIPS_REG_V0, 255)
        uc.reg_write(reg.UC_MIPS_REG_PC, uc.reg_read(reg.UC_MIPS_REG_RA))

    for pc in (0x100226F0, 0x1516865C, 0x15168800, 0x150ADA20):
        cpu.hook_add(UC_HOOK_CODE, callback, begin=pc, end=pc)

    put(0xA81B0, "f", -1)
    for height, expected, variant in ((-1, -150, 0), (42, 42, 7)):
        calls.clear()
        put(a+40, "4hB", 4, 50, -7, height, 7)
        run(0x15193390, a)
        assert calls == [0x100226F0, 0x1516865C, 0x15168800, 0x150ADA20]
        assert get(a+14, "h") == (227,)

    put(0xC3640, "I", 99)
    put(0xC35D8, "I", b)
    put(b, "H", 6)
    put(a+2, "h", 13)
    put(a+32, "bBhbbh", 1, 3, 8, 1, 2, 0)
    put(a+40, "bBhbbh", 2, 1, -4, -1, 3, 0)
    for base, previous, tag, filt, expected, event in (
            (0, 0, 1, 1, 99, 0), (a, 0, 2, 3, 16, a+40),
            (a, a+40, 2, 3, 99, 0), (a, 0, 2, 4, 99, 0)):
        put(0xC3688, "I", base)
        put(0x180010, "7I", 1, 0xFFFFFFFC, 1, 0xFFFFFFFF, 1, filt, 0)
        assert run(0x15023BB0, previous, tag, 0, c) == expected
        assert get(c, "I") == (event,)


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
    print("262 raw words, 18 relocations, 19 guest cases per image")
