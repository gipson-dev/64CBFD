#!/usr/bin/env python3
"""Check five direct Game matches against both Game images."""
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
    "build/src/game/generated_1CC440.c.o": [("func_151A1E34", 180, 0)],
    "build/src/game_1944C0.c.o": [("func_15169850", 164, 1)],
    "build/src/game/generated_1C2C60.c.o": [("func_1519C09C", 356, 5)],
    "build/src/game/generated_58F80.c.o": [("func_1502EA0C", 68, 0)],
    "build/src/game/generated_1AB530.c.o": [("func_1517EC1C", 540, 9)],
}


def exercise(text, data):
    cpu = Uc(UC_ARCH_MIPS, UC_MODE_BIG_ENDIAN | UC_MODE_MIPS32)
    cpu.mem_map(0, 0x200000)
    cpu.mem_map(0x10000000, 0x30000)
    cpu.mem_write(0x10000000, (GAME / "conker.us.bin").read_bytes()[:0x2D4B0])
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
        if pc == 0x1509563C:
            sp = uc.reg_read(reg.UC_MIPS_REG_SP) & 0x1FFFFF
            depth, divisor = get(sp + 20, "2I")
            put(depth & 0x1FFFFF, "f", 2)
            put(divisor & 0x1FFFFF, "f", 1)
            result = 1
        else:
            result = allocation
        uc.reg_write(reg.UC_MIPS_REG_V0, result)
        uc.reg_write(reg.UC_MIPS_REG_PC, uc.reg_read(reg.UC_MIPS_REG_RA))

    for address in (0x1516972C, 0x151602C0, 0x1509563C):
        cpu.hook_add(UC_HOOK_CODE, callback, begin=address, end=address)
    put(a + 80, "10h", 2, 5, 1, 4, 8, 3, 4, 3, 5, 7)
    for time in (-32768, -1, 0, 1, 2, 3, 4, 5, 6, 32767):
        put(a + 56, "h", time)
        run(0x151A1E34, a)
        alpha = 3*time if time < 4 else 2*(5-time)
        size = 7*time if time < 5 else 4*(8-time)
        assert get(a + 63, "B") == (alpha & 255,)
        assert get(a + 52, "HH") == (size & 65535,) * 2

    for high in range(256):
        put(0x180010, "II", high, 9)
        run(0x1502EA0C, a, 1, 2, 3)
        assert get(a + 160, "II") == ((high << 24) | 0x10203, 0x040009FF)

    allocation = 0
    put(a, "IIBB", 1, 2, 10, 11)
    put(b, "IB", 1, 99)
    put(0x180010, "I", c)
    run(0x15169850, a, 0, b, b + 4)
    assert calls[-1][1][0] == c
    for expected in ((2, 11), (1, 10)):
        run(0x15169850, a, 45, b, b + 4)
        assert get(b, "IB") == expected

    put(b, "3f", -12, 1, 2)
    for allocation in (0, c):
        put(0x180010, "4I", 3, 4, 5, 6)
        assert run(0x1519C09C, a, b, 1, 2) == allocation
        if allocation:
            assert get(c + 56, "I") == (a,)
            assert get(c + 24, "6f") == (35, 5, 110, 1, 0, 7)

    put(0xDBFF0, "I", c)
    put(0xBE628, "I", c)
    put(0xBE9C0, "B", 0)
    put(c + 0x44, "h", 3)
    put(c + 0x4C, "h", 1)
    put(a, "3f", 3, 4, 0)
    put(a + 20, "3f", 1, 0, 0)
    put(a + 46, "B", 4)
    for threshold in (0.7, 0.5):
        put(a + 32, "f", threshold)
        for index in range(8):
            put(a + 42, "H", (index << 13) | 8)
            put(b, "I", 0xFFFFFFFF)
            put(a + 44, "H", 0)
            assert run(0x1517EC1C, a, b) == 1
            shift, base = get(0x89630 + 8*index, "II")
            if threshold > 0.6:
                assert get(b, "I") == (0xFFFFFFFF,) and get(a + 44, "H") == (0,)
            else:
                assert get(b, "I") == ((base + (2 << shift)) >> 3,)
                assert get(a + 44, "H") == (224,)


if __name__ == "__main__":
    if not __debug__:
        raise SystemExit("Enable Python assertions")
    check_compiler(TARGETS)
    read_elf = runpy.run_path(str(HERE / "verify-assembly-inventory.py"))["read_elf"]
    sections, _ = read_elf((GAME / "build/conker.us.elf").read_bytes())
    retail = (GAME / "conker.us.bin").read_bytes()
    reference = retail[0x2D4B0:0x2275E0], retail[0x2275E0:0x255880]
    linked = sections[".game"][1], sections[".game_data"][1]
    assert linked == reference
    for pair in (reference, linked):
        exercise(*pair)
    print("327 raw words, 15 relocations, 287 guest cases per image")
