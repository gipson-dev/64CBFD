#!/usr/bin/env python3
"""Check surface sounds, motion, enable modes and text on both images."""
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
    "build/src/init_EB00.c.o": [("func_10011EB8", 228, 6)],
    "build/src/game/generated_142560.c.o": [("func_1511AF30", 332, 9)],
    "build/src/game/generated_179F30.c.o": [("func_1514E920", 188, 1)],
    "build/src/game/generated_6E770.c.o": [("func_150413FC", 132, 2)],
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

    bank, pick, random, fallback, glyph, draw = (
        0x1510F8CC, 0x1000F568, 0x150ADA20, 0x1514E89C, 0x15041480, 0x15041508)
    calls = []

    def callback(uc, pc, size, _):
        args = tuple(uc.reg_read(reg.UC_MIPS_REG_A0+i) for i in range(4))
        if pc == bank:
            assert args[0] == 8
            result = 2
        elif pc == pick:
            assert args[:2] == (400, variants)
            result = 0x10191
        elif pc == random:
            result = sample
        elif pc == fallback:
            assert args[:3] == (a, mode, 77)
            result = 123
        else:
            i = len(calls)//2
            if pc == glyph:
                assert args[0] == text[i]
                result = 1+i
            else:
                assert args == (b+16*i, (8*i-3) & 0xFFFFFFFF, 47, 1+i)
                result = args[0]+16
        calls.append(pc)
        uc.reg_write(reg.UC_MIPS_REG_V0, result)
        uc.reg_write(reg.UC_MIPS_REG_PC, uc.reg_read(reg.UC_MIPS_REG_RA))

    for pc in (bank, pick, random, fallback, glyph, draw):
        cpu.hook_add(UC_HOOK_CODE, callback, begin=pc, end=pc)
    for variants in (0, 1, 2, 5):
        put(0x2C240+2*20+4*4, "HH", 400, variants)
        for players in range(4):
            put(0x82FA0, "I", players)
            for volume in (0, a):
                calls.clear()
                put(a, "HH", 999, 123)
                assert run(0x10011EB8, 8, volume, 4) == (401 if variants >= 2 else 400)
                assert calls == ([bank, pick] if variants >= 2 else [bank])
                assert get(a, "HH") == (32767//(players+1) if volume else 999, 123)

    assert get(0x88F00, "I") == (0x1511AF30,)
    for current in (1, 2, 2.5, 3, 3.5, 4, 5):
        for sample in (0, 250, 499, 500, 999, 1250):
            calls.clear()
            put(a+0x3C, "i", 4)
            put(a+0x7C, "3f", current, 2, 7)
            run(0x1511AF30, a)
            base, offset, goal = get(a+0x7C, "3f")
            assert calls == ([random] if current == 3 else [])
            assert base == current+max(-1, min(1, 3-current))
            value = sample % 1000
            expected = value*.0004 if current == 3 and value < 500 else 7
            assert abs(goal-expected) < 1e-5
            assert abs(offset-(2+(expected-2)*.4 if current == 3 else 0)) < 1e-5
            assert abs(get(a, "f")[0]-base-offset) < 1e-5

    assert get(0x8AB68, "I") == (0x1514E920,)
    for mode in (0, 1, 2, 3):
        for enabled in (0, 1):
            for link in (0, b):
                calls.clear()
                put(a+0x10, "I", 0xA0+enabled)
                put(a+0x154, "I", link)
                put(b+0x30, "B", 33)
                assert run(0x1514E920, a, mode, 77) == (123 if mode == 3 else 1)
                assert calls == ([fallback] if mode == 3 else [])
                state = (1-enabled, 1, 0, enabled)[mode]
                assert get(a+0x10, "I") == (0xA0+state,)
                assert get(b+0x30, "B") == (0 if link and not state and mode != 3 else 33,)

    for text in (b"", b"A", bytes([255, 32, 65]), b"Hi"):
        calls.clear()
        cpu.mem_write(a, text+bytes([0, 99]))
        assert run(0x150413FC, b, 0xFFFFFFFD, 47, a) == b+16*len(text)
        assert calls == [glyph, draw]*len(text)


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
    print("220 raw words, 18 relocations, 94 guest cases per image")
