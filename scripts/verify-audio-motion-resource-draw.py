#!/usr/bin/env python3
"""Check seven direct Init and Game matches against both Game images."""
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
    "build/src/init_EB00.c.o": [("func_1000FD38", 188, 7)],
    "build/src/game/generated_61D10.c.o": [("func_150356C8", 76, 4)],
    "build/src/game/generated_6CCB0.c.o": [("func_1503F964", 136, 6)],
    "build/src/game/generated_204660.c.o": [("func_151D8718", 76, 4)],
    "build/src/game/generated_1A89B0.c.o": [("func_1517D690", 288, 11)],
    "build/src/game_305D0.c.o": [("func_15003668", 568, 49)],
    "build/src/game/generated_1A20A0.c.o": [("func_151770C8", 404, 18)],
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
    culled = 0

    def callback(uc, pc, size, _):
        x, y, z, w = (uc.reg_read(reg.UC_MIPS_REG_A0+i) for i in range(4))
        sp = uc.reg_read(reg.UC_MIPS_REG_SP) & 0x1FFFFF
        result = 0
        if pc == 0x1517D074:
            assert get(sp+36, "I") == (b + y*1280,)
            put(0xDDD58, "I", 0)
            result = x+8
        elif pc == 0x15001460:
            put(0xDBE38, "I", get(0xDBE38, "I")[0]+5)
        elif pc == 0x15002878:
            result = 17
        elif pc == 0x1510AEE0:
            result = culled
        elif pc == 0x15176DF0:
            result = x+40
        calls.append((pc, x, y))
        uc.reg_write(reg.UC_MIPS_REG_V0, result)
        uc.reg_write(reg.UC_MIPS_REG_PC, uc.reg_read(reg.UC_MIPS_REG_RA))

    for pc in (0x100111C8, 0x1517D074, 0x15001970, 0x150026C4, 0x15002724,
               0x15002754, 0x15001460, 0x150026E8, 0x1510F800, 0x15002878,
               0x1510AEE0, 0x150A8050, 0x150A7790, 0x15176DF0):
        cpu.hook_add(UC_HOOK_CODE, callback, begin=pc, end=pc)

    put(0x42760, "I", 3)
    for i in range(3):
        put(0x41FE0+48*i+16, "5IH", 1, 5, 7, 12 if i == 1 else 13, 0, i)
    run(0x1000FD38, 5, 7, 13)
    assert [x for _, x, _ in calls] == [2]
    assert [get(0x41FE0+48*i+16, "I")[0] for i in range(3)] == [129, 1, 129]

    for n in (0, 14, 15):
        put(0xC3F00, "B", n)
        assert run(0x150356C8) == (0 if n == 15 else 0x800C3F08+12*n)
        assert get(0xC3F00, "B") == (min(n+1, 15),)

    for enabled, flag, expected in ((0, 0x800000, 24), (1, 0, 24), (1, 0x800000, 0)):
        put(0xC67F0, "BB", enabled, 24)
        put(0xCC2D0+0xF8, "I", flag)
        run(0x1503F964)
        assert get(0xC67F1, "B") == (expected,)

    put(0xAB2EC, "ff", -4, -2)
    put(a+4, "f", 12)
    put(b, "f", 6)
    run(0x151D8718, a, b, 0x3F000000)
    assert get(a+4, "f") == (14.5,) and get(b, "f") == (4,)

    for pixels in (0, b):
        calls.clear()
        put(0x8CEB0, "B", 2)
        put(0xDDD1C, "B", 198)
        put(0xDDD58, "I", 77)
        for i in (0, 1):
            put(0xDDD28+16*i, "hhhB", i, 0, 0, i)
        assert run(0x1517D690, a, pixels) == a+(16 if pixels else 0)
        assert [y for _, _, y in calls] == ([1, 0] if pixels else [])
        assert get(0xDDD58, "I") == (77,) and get(0xDDD1C, "B") == (3,)
        assert get(0x8CEB0, "B") == (0,)

    put(0xDBEF0, "II", 2, a)
    put(0xDBE38, "I", 10)
    put(0x3809C, "I", b)
    put(a+79, "B", 0)
    put(a+160+79, "B", 32)
    put(a+160+86, "HH", 8, 9)
    run(0x15003668, 0)
    assert get(a+86, "HH") == (5, 20)
    assert get(a+160+86, "HH") == (0, 0)
    assert get(0xD3668, "II") == (b, b+24)

    put(0xBE9C0, "B", 0)
    put(0xDDE80+53*4, "I", c)
    for culled, state, advance in ((1, 0, 0), (0, 1, 40), (0, 0, 24)):
        put(a+0x91, "B", state)
        assert run(0x151770C8, b, a, 0) == b+advance
        if advance == 24:
            assert get(b+16, "II") == (0xDE000000, c)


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
    print("434 raw words, 99 relocations, 14 guest cases per image")
