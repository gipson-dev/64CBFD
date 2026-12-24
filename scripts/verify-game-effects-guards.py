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
    "build/src/game/generated_1DCA70.c.o": [("func_151AFC88", 540, 18)],
    "build/src/game/generated_C9EC0.c.o": [("func_1509CCF4", 232, 7)],
    "build/src/game/generated_174BF0.c.o": [("func_15147740", 400, 12)],
    "build/src/game/generated_197120.c.o": [("func_1516A538", 272, 3)],
    "build/src/game/generated_100810.c.o": [("func_150D5124", 788, 11)],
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
        result = 7 if pc == 0x150ADA20 else 0
        if pc == 0x150ADA68:
            uc.reg_write(reg.UC_MIPS_REG_F0, 0x3F000000)
        if pc == 0x15130374:
            assert get(args[0] & 0x1FFFFF, "I") == (0x200005,)
            assert get((args[0] & 0x1FFFFF) + 0x28, "5f") == (202, 202, 1, 2, 3)
        if pc == 0x15171D4C:
            assert get(0x17FFC4, "I") == (33,)
            assert get(0x17FFC8, "f") == (7,)
        uc.reg_write(reg.UC_MIPS_REG_V0, result)
        uc.reg_write(reg.UC_MIPS_REG_PC, uc.reg_read(reg.UC_MIPS_REG_RA))

    for addr in (0x1516972C, 0x1509CCB4, 0x150ADA20, 0x150ADA68, 0x15143794,
                 0x15130374, 0x15171D4C):
        cpu.hook_add(UC_HOOK_CODE, callback, begin=addr, end=addr)

    put(0x87440, "I", a)
    put(0xD2E4C, "I", b)
    put(a, "4H", 1, 9, 1, 65535)
    put(0xD2E71, "B", 0)
    put(0xD2E79, "B", 0)
    assert run(0x1509CCF4, 0) == 2
    assert run(0x1509CCF4, 0) == 0
    assert get(b, "2B") == (2, 2)
    assert [args[0] for _, args in calls] == [1, 9]

    put(0xBE9E4, "I", 2)
    for first, second, flags, expired in ((0, 0, 0, False), (15, 0, 0, True),
                                          (0, 18, 0, True), (0, 0, 1, True)):
        calls.clear()
        put(a+0x2F, "BB", first, second)
        put(a+0x1C, "hH", 1, flags)
        run(0x15147740, a)
        assert [(pc, args[0]) for pc, args in calls] == [(0x1516972C, a)] * expired

    for level in (0x2FF, 0x300):
        calls.clear()
        put(a+0x14, "h", level)
        run(0x1516A538, a)
        assert [pc for pc, _ in calls] == [0x150ADA20, 0x150ADA20, 0x15171D4C] * (level >= 768)

    calls.clear()
    put(0x180010, "f", 3)
    assert run(0x151AFC88, 0, 0, 0x3F800000, 0x40000000) == 1
    assert [pc for pc, _ in calls] == [0x150ADA20, 0x150ADA20, 0x150ADA68, 0x150ADA20,
                                       0x150ADA68, 0x15143794, 0x150ADA20, 0x150ADA20, 0x15130374]

    put(0xC35EA, "H", 0)
    put(a+0x18, "II", b, 0x5B4)
    put(b, "I", c)
    put(c+0x14, "3f", 12, 6, 9)
    put(0x180010, "III", c+64, 0, c+68)
    for active, gain in ((0, 16000), (1, 512)):
        put(b+5, "B", active)
        put(a+12, "I", 0)
        put(c+60, "3I", 100, 0, 0)
        assert run(0x150D5124, a, 0, c+60, 0) == 0
        assert get(a+12, "I") == (gain,)
        assert get(c+68, "H") == (0x5B4,)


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
    print("558 raw words, 51 relocations, 11 guest cases per image")
