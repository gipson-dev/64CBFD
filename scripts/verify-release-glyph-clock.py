#!/usr/bin/env python3
"""Check six Game matches against both Game images."""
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
    "build/src/game/generated_5D2C0.c.o": [("func_15030158", 408, 17)],
    "build/src/game/generated_AD9B0.c.o": [("func_15080BE8", 124, 20)],
    "build/src/game/generated_6E770.c.o": [("func_15041508", 216, 0)],
    "build/src/game/generated_1A6360.c.o": [("func_15178EFC", 268, 23)],
    "build/src/game/generated_185560.c.o": [("func_15158D2C", 632, 11)],
    "build/src/game/generated_137ED0.c.o": [("func_1510AA44", 916, 5)],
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
    free, defer, handler = 0x10004074, 0x100043B4, 0x15001800
    classifiers = [0x15159084, 0x15159120, 0x15159184, 0x15159230, 0x151592B8]

    def callback(uc, pc, size, _):
        args = [uc.reg_read(reg.UC_MIPS_REG_A0+i) for i in range(4)]
        calls.append((pc, args[0]))
        if pc == defer:
            assert args[1] == 4
        if pc == 0x15114D24:
            assert args == [a, 0x4CC, 32767, 200]
        if pc in classifiers:
            assert args[0] == b
            uc.reg_write(reg.UC_MIPS_REG_V0, first if pc == classifiers[0] else 0)
        uc.reg_write(reg.UC_MIPS_REG_PC, uc.reg_read(reg.UC_MIPS_REG_RA))

    for pc in classifiers+[free, defer, handler, 0x15031C14, 0x1503F7B8, 0x1518CA04,
                           0x1516D2E0, 0x151F2D6C, 0x1516972C, 0x100111C8, 0x15114D24]:
        cpu.hook_add(UC_HOOK_CODE, callback, begin=pc, end=pc)

    for immediate in (0, 1):
        calls.clear()
        put(a+1, "B", 7)
        put(a+8, "BB", 1, 1)
        put(a+40, "2I", 1, 2)
        put(a+52, "I", 3)
        put(a+68, "6I", 4, 5, 6, 7, b, c)
        put(0xC3EE0, "I", a)
        run(0x15030158, a, immediate)
        release = free if immediate else defer
        assert calls == ([] if immediate else [(0x15031C14, a)]) + [
            (release, 1), (release, 2), (0x1503F7B8, 5), (0x1518CA04, 7),
            (release, 3), (free, 4), (release, 6), (release, 7), (free, a)]
        assert get(0xC3EE0, "I") == get(c+84, "I") == (b,)
        assert get(b+88, "I") == (c,)

    for intro in (0, 2):
        calls.clear()
        put(0xD1941, "B", 1)
        put(0xD1944, "4I", 1, intro, 3, 4)
        put(0xD1998, "I", 5)
        run(0x15080BE8)
        assert calls == [(0x1516D2E0, 4), (free, 1)] + (
            [(free, 2), (free, 3), (free, 5)] if intro else []) + [(0x151F2D6C, 0)]
        assert get(0xD1941, "B") == get(0xD1948, "I") == (0,)

    for glyph in (0, 7, 8, 19):
        assert run(0x15041508, a, 2, 3, glyph) == a+24
        assert get(a, "6I") == (0xE402803C, 0x800C, 0xE1000000,
                                 (glyph%8*256)<<16 | (glyph//8*384), 0xF1000000, 0x04000400)

    calls.clear()
    cpu.mem_write(c, bytes(1200))
    put(c, "I", a)
    put(c+1196, "I", b)
    put(0xDD440, "I", c)
    put(0xDD430, "H", 42)
    run(0x15178EFC, 2)
    assert calls == [(0x1516972C, a), (0x1516972C, b), (free, c), (0x100111C8, 42)]
    assert get(0xDD440, "I") == get(c, "I") == get(c+1196, "I") == (0,)
    run(0x15178EFC, 3)
    assert get(0xDD444, "h") == (600,)
    put(0xDD446, "B", 3)
    run(0x15178EFC, 3)
    assert get(0xDD446, "B") == (1,)

    put(0x8B02C, "I", c)
    put(0x8AFD0, "I", handler)
    cpu.mem_write(c, bytes([255])*27 + bytes([0]))
    put(b+20, "3f", 2, 3, 4)
    for first, enabled, allow in [(0, 1, 1), (1, 1, 0), (0, 0, 1)]:
        calls.clear()
        cpu.mem_write(a, bytes(0x58))
        put(a+24, "I", b)
        put(a+49, "B", enabled)
        put(0xA6200+27*8, "II", 0x2249, 0x2289 if allow else 0)
        run(0x15158D2C, a)
        assert get(a+32, "3f") == (2, 3, 4)
        assert get(a+44, "3B") == ((1, 2, 0) if first else (0, 0, 1))
        assert calls.count((handler, a)) == (enabled and allow)

    put(0xBE3E4, "i", 0)
    put(0xBE9E4, "i", 1)
    for ticks, pending, minute in [(0, 0, 0), (53999, 0, 15), (2591999, 11, 0)]:
        calls.clear()
        cpu.mem_write(a, bytes(0x110))
        put(a+60, "i", ticks)
        run(0x1510AA44, a)
        assert get(a+124, "i") == (pending,)
        assert get(a+8, "f") == (-6*minute,)
        assert calls == ([(0x15114D24, a)] if ticks else [])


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
    print("641 raw words, 76 relocations, 17 guest cases per image")
