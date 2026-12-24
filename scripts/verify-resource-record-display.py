#!/usr/bin/env python3
"""Check three direct Game matches against both Game images."""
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
    "build/src/game/generated_C9EC0.c.o": [("func_1509D08C", 244, 4)],
    "build/src/game/generated_15F680.c.o": [("func_15133A50", 68, 0)],
    "build/src/game/generated_215960.c.o": [("func_151E8620", 196, 20)],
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

    put(0xD2E4C, "I", c+64)
    put(b, "I", b+40)
    put(b+8, "I", b+32)
    put(b+32, "hhh", 1, 8, 18)
    put(b+40, "h", -42)
    for table, record, count, mask, ready in (
            (0, 0, 0, 0, False), (a, 0, 0, 0, False), (a, b, 0, 0, True),
            (a, b, 2, 0, True), (a, b, 3, 0, False), (a, b, 3, 4, True)):
        put(0xD2FB0, "I", table)
        put(a+16, "I", record)
        put(b+12, "I", count)
        put(c+64, "BBB", 2, 1, mask)
        assert run(0x1509D08C, 0, 1, c, c+4) == ready
        assert get(c, "ii") == ((1, -42) if record else (191, 0))
    assert run(0x1509D08C, 0, 1, 0, 0) == 1

    put(a+16, "f", 12.5)
    put(a+64, "7f", *([99]*7))
    put(0x180010, "f", -2.25)
    assert run(0x15133A50, a, 0, 0, 0) == 1
    assert get(a+60, "8f") == (10.25, 99, 0, 0, 0, 0, 0, 0)

    def callback(uc, pc, size, _):
        assert get(0x3C8E0, "I") == (0x09000000,)
        assert uc.reg_read(reg.UC_MIPS_REG_A0) == a+8
        put(0xE0B94, "B", after)
        uc.reg_write(reg.UC_MIPS_REG_V0, a+32)
        uc.reg_write(reg.UC_MIPS_REG_PC, uc.reg_read(reg.UC_MIPS_REG_RA))

    stub = 0x15001080
    cpu.hook_add(UC_HOOK_CODE, callback, begin=stub, end=stub)
    put(0xBE9C0, "B", 0)
    put(0xBE9C8, "I", a)
    for mode, target, after, limit in ((0, 0, 0, 8), (1, 0, 1, 8),
                                       (1, stub, 0, 4), (0, stub, 1, 3), (0, stub, 1, 4)):
        put(0xE0B94, "B", mode)
        put(0x8FFC0+mode*4, "I", target)
        put(0xBEBA4, "I", limit)
        put(0x90058, "I", b)
        put(0xE0C78, "H", 7)
        assert run(0x151E8620, a+8) == (a+32 if target and limit >= 4 else a+8)
        assert get(0x90058, "I") == (0 if after else b,)
        assert get(0xE0C78, "H") == (0 if after else 7,)
        assert get(0x3C8E0, "I") == (0,)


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
    print("127 raw words, 24 relocations, 13 guest cases per image")
