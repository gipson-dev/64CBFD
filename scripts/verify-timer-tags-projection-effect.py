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
    "build/src/game/generated_182C30.c.o": [("func_15155EF8", 68, 3)],
    "build/src/game_447B0.c.o": [("func_150174C0", 184, 8)],
    "build/src/game_3F820.c.o": [("func_15012370", 256, 9)],
    "build/src/game/generated_1F2730.c.o": [("func_151C5588", 284, 18)],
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

    calls = []

    def callback(uc, pc, size, _):
        x, y, z, w = (uc.reg_read(reg.UC_MIPS_REG_A0+i) for i in range(4))
        sp = uc.reg_read(reg.UC_MIPS_REG_SP) & 0x1FFFFF
        result = 0
        if pc == 0x151EF954:
            i = len(calls)
            assert x == 0x800DCC10 + 64*i
            assert struct.unpack(">3f", struct.pack(">3I", y, z, w)) == (-10-i, 10+i, -5-i)
            assert get(sp+16, "4f") == (5+i, 1, 90, 1)
        elif pc == 0x150ADA68:
            uc.reg_write(reg.UC_MIPS_REG_F0, 0x3F000000)
        elif pc == 0x150ADA20:
            result = 7
        elif pc == 0x15102B38:
            assert (x, y, z, w) == (a, 0, 0x800AAA90, 0x800AAA9C)
            scale = get(sp+16, "I")[0] & 0x1FFFFF
            assert get(scale, "2f") == (170.5, 605)
            assert get(sp+20, "IIfIIIiIi") == (9, 255, 145, b, 255, 0, -2, 200, -4)
            result = c
        calls.append((pc, x))
        uc.reg_write(reg.UC_MIPS_REG_V0, result)
        uc.reg_write(reg.UC_MIPS_REG_PC, uc.reg_read(reg.UC_MIPS_REG_RA))

    for pc in (0x1515F10C, 0x15169804, 0x1518CA04, 0x151EF954, 0x150ADA68, 0x150ADA20, 0x15102B38):
        cpu.hook_add(UC_HOOK_CODE, callback, begin=pc, end=pc)

    for child in (0, b):
        calls.clear()
        put(a+20, "I", child)
        run(0x15155EF8, a)
        assert calls == ([(0x1515F10C, b)] if child else []) + [(0x15169804, a), (0x1518CA04, 166)]

    put(0xD23C0, "I", a)
    for rows in (0, 2):
        put(0x87380, "I", rows)
        for i in range(2):
            put(a+24*i+2, "H", 3)
            put(a+24*i+8, "4H", 0x1001, 0x2000, 0x2FFF, 0x2001)
        run(0x150174C0, 0xFFFFFFFF)
        for i in range(2):
            delta = 1 if rows else 0
            assert get(a+24*i+8, "4H") == (0x1001, 0x2000-delta, 0x2FFF-delta, 0x2001)

    put(0xBE628, "I", b)
    put(0x96560, "f", 90)
    for i in range(2):
        put(b+384*i+4, "2f", 20+2*i, 10+2*i)
    for last in (-1, 0, 1):
        put(0x82FA0, "i", last)
        calls.clear()
        run(0x15012370)
        assert len(calls) == last+1

    calls.clear()
    put(0xAAABC, "4f", 2, 1, 1, 10)
    put(0x180010, "i", -4)
    assert run(0x151C5588, a, b, 0xFFFFFFFE, 200) == c
    assert [pc for pc, _ in calls] == [0x150ADA68, 0x150ADA68, 0x150ADA20, 0x150ADA20,
                                       0x150ADA68, 0x15102B38]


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
    print("198 raw words, 38 relocations, 8 guest cases per image")
