#!/usr/bin/env python3
"""Check nine direct Game matches against both Game images."""
import math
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
    "build/src/game/generated_18A8F0.c.o": [("func_1515EB84", 244, 1)],
    "build/src/game/generated_20AE20.c.o": [("func_151E5FAC", 72, 8)],
    "build/src/game_981E0.c.o": [("func_1506DC10", 148, 8)],
    "build/src/game/generated_179F30.c.o": [("func_1514EBA4", 120, 1)],
    "build/src/game/generated_138520.c.o": [("func_1510C4AC", 1020, 21)],
    "build/src/game/generated_12B1C0.c.o": [("func_150FDD10", 132, 8)],
    "build/src/game_40490.c.o": [("func_15013D38", 176, 1)],
    "build/src/game/generated_1DF510.c.o": [("func_151B2348", 840, 22)],
    "build/src/game/generated_108320.c.o": [("func_150DB714", 712, 7)],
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
        result = 0
        if pc == 0x150A1DA0:
            query = args[0] & 0x1FFFFF
            assert get(query + 0x14, "3f") == get(query + 0x2C, "3f") == (12, 13, 14)
            assert get(query + 0x180, "f") == (13,)
        elif pc == 0x150ADA20:
            result = random_value
        elif pc in (0x15167A68, 0x10003C40):
            result = c
        elif pc == 0x151B30B0:
            result = c + 512 * len(calls)
        elif pc == 0x151D5D60:
            put(args[3] & 0x1FFFFF, "I", c)
            put(0x180000 - 0x58 + 0x37, "B", 0)
        calls.append((pc, args))
        uc.reg_write(reg.UC_MIPS_REG_V0, result)
        uc.reg_write(reg.UC_MIPS_REG_PC, uc.reg_read(reg.UC_MIPS_REG_RA))

    for address in (0x150A1DA0, 0x150ADA20, 0x15060A9C, 0x15167A68, 0x10003C40,
                    0x1510BF60, 0x15103828, 0x150ED638, 0x151BE850, 0x151B30B0, 0x151D5D60):
        cpu.hook_add(UC_HOOK_CODE, callback, begin=address, end=address)
    put(a, "II", 0, b)
    put(0x180010, "I", a)
    assert run(0x1515EB84, 12, 13, 14, 0) == b
    put(0x180010, "I", 0)
    assert run(0x1515EB84, 12, 13, 14, 0) == 0

    put(0x8FD90, "b", 42)
    for value in range(-128, 128):
        put(0x8FD8C, "b", value)
        for enabled in (0, 1):
            put(0xE0BEB, "B", enabled)
            expected = value if enabled and value < 5 else 42
            assert run(0x151E5FAC) == (expected & 0xFFFFFFFF)
        put(a + 24, "i", value)
        assert run(0x15013D38, a) == 1
        assert calls[-1][1][2] == ((value or 1) & 255)

    put(0xD154C, "I", a)
    put(0x99D50, "f", 100)
    put(a + 24, "f", 0)
    for random_value in range(4):
        for floor in (100, 110):
            put(a + 0x118, "f", floor)
            run(0x1506DC10)
            expected = random_value + (0x612 if random_value >= 2 else 0x8F)
            assert calls[-1][1][0] == (9 if floor == 110 else expected)

    assert run(0x1514EBA4, 17, 0xFFFD, 2) == c
    assert get(c + 16, "IIIh") == (17, 0, 0, -3)
    put(0xD9E64, "B", 0)
    assert run(0x1510C4AC, 1, 3, 4, 5) == c
    assert get(c, "II") == (0, 0) and get(c + 12, "B") == (3,)
    assert get(c + 14, "3H") == (0, 4, 5)
    assert run(0x1510C4AC, 1, 3, 4, 5) == 0

    calls.clear()
    put(0xC35EA, "B", 1)
    put(0xCC2D4, "B", 40)
    run(0x150FDD10, 0)
    assert calls[1][0] == 0x150ED638 and calls[1][1][:3] == (0x800CC2D0, 20, 20)
    calls.clear()
    put(a + 40, "III", b, 0, b + 256)
    run(0x151B2348, a)
    assert len(calls) == 3
    for i in range(3):
        assert get(c + 512*i + 0x150 + 40, "IB") == (a, 2 - i)

    # Model the axis provider as a constant unit vector.
    put(0x151423D8, "3I", 0x3C023F80, 0x03E00008, 0x44820000)
    put(a + 0x110, "5I", b, b + 12, b + 16, b + 20, b + 24)
    put(b, "7f", 3, 4, 5, 0, 2, 3, 1)
    assert run(0x150DB714, a, 0) == c
    assert get(c, "3h") == (5, 7, 3) and get(c + 32, "3h") == (1, 1, 7)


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
    print("866 raw words, 77 relocations, 784 guest cases per image")
