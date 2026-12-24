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
    "build/src/init_EB00.c.o": [("func_1000FF90", 140, 4)],
    "build/src/game/generated_1AC2F0.c.o": [("func_1517F448", 64, 6)],
    "build/src/game/generated_1B5CC0.c.o": [("func_15188810", 316, 11)],
    "build/src/game_30E90.c.o": [("func_150049A4", 168, 0)],
    "build/src/game/generated_179F30.c.o": [("func_1514D310", 160, 5)],
    "build/src/game/generated_1028F0.c.o": [("func_150D6F0C", 348, 3)],
    "build/src/game/generated_FB060.c.o": [("func_150CDBB0", 324, 8)],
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
        args = tuple(uc.reg_read(reg.UC_MIPS_REG_A0 + i) for i in range(4))
        calls.append((pc, args))
        result = 0
        if pc == 0x15046C80:
            put(args[3] & 0x1FFFFF, "f", 12.5)
            result = found
        if pc == 0x150ADA20:
            result = 7
        uc.reg_write(reg.UC_MIPS_REG_V0, result)
        uc.reg_write(reg.UC_MIPS_REG_PC, uc.reg_read(reg.UC_MIPS_REG_RA))

    for addr in (0x1516972C, 0x150D6C98, 0x1504715C, 0x15046C80, 0x150ADA20, 0x15001080):
        cpu.hook_add(UC_HOOK_CODE, callback, begin=addr, end=addr)

    put(0x42760, "I", 3)
    for i in range(3):
        put(0x41FE0 + 48*i + 16, "4I", 128 if i == 0 else 0, 5, i, 40 + i)
    for owner in (0, 1, 2, -1):
        for key in (40, 41, 42, -1):
            want = next((i for i in (1, 2) if owner in (i, -1) and key in (40+i, -1)), -1)
            assert run(0x1000FF90, 5, owner & 0xFFFFFFFF, key & 0xFFFFFFFF) == (want & 0xFFFFFFFF)

    put(0xBE9E4, "I", 2)
    for channel in range(30):
        put(0xDDDB0 + channel*4, "I", channel)
        put(0xDDE28 + channel*4, "I", 15)
        run(0x1517F448, channel)
        assert get(0xDDDB0 + channel*4, "I") == (channel if channel == 15 else channel + 2,)

    put(0xDF7C8, "I", b)
    put(b + 16, "I", a)
    for timer in (2, 5, 10):
        put(b + 6, "h", 5)
        run(0x15188810, a, timer, 3)
        assert get(b + 4, "BBh") == (3, 0, max(timer, 5))

    for opcode, delta in ((1, 3), (0xDC, 7), (0xDE, 0), (0xDF, 0)):
        put(a, "III", (opcode << 24) | 14, 32, 0xDF000000)
        run(0x150049A4, a, 3, 7)
        assert get(a + 4, "I") == (32 + delta,)

    put(0x8ABE8, "I", c)
    put(0x8AB58, "I", 0x15001080)
    put(a + 0x2F4, "I", b)
    put(b + 16, "IIIh", 71, 0, 0, 0)
    for kind in (-1, 0):
        calls.clear()
        put(c + 2, "h", kind)
        assert run(0x1514D310, a) == 1
        assert len(calls) == (1 if kind == -1 else 2)
        assert calls[-1][0] == 0x1516972C
        if kind == 0:
            assert calls[0][1][0] == 71

    put(0xBE9A4, "f", 1)
    put(b, "I", 1)
    put(b + 59, "B", 7)
    for tag in (6, 7):
        put(a + 168, "IB3x5f", b, tag, 4, 6, 3, 200, 2)
        assert run(0x150D6F0C, a, 0) == (tag == 7)
        if tag == 7:
            assert get(a + 56, "ff") == (6, 6) and get(a + 43, "B") == (168,)

    # Capture the ground-height argument from f14 on each submission.
    put(0x1514C678, "5I", 0x3C081012, 0x35080000, 0xE50E0000, 0x03E00008, 0)
    cpu.mem_map(0x10120000, 4096)
    for found in (0, 1):
        calls.clear()
        run(0x150CDBB0, a, 3, 0)
        assert sum(pc == 0x150ADA20 for pc, _ in calls) == found * 2
        if found:
            assert get(0x10120000, "f") == (12.5,)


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
    print("380 raw words, 37 relocations, 59 guest cases per image")
