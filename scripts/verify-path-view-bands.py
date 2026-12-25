#!/usr/bin/env python3
"""Check three Game matches against both Game images."""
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
    "build/src/game_A28B0.c.o": [("func_15075938", 280, 13)],
    "build/src/game/generated_138520.c.o": [("func_1510B958", 120, 6)],
    "build/src/game_EF410.c.o": [("func_150C2424", 248, 8)],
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
    branch, random, emit = 0x15075400, 0x150ADA68, 0x1514C470

    def bits(x):
        return struct.unpack(">I", struct.pack(">f", x))[0]

    def callback(uc, pc, size, _):
        calls.append(pc)
        if pc == branch:
            assert uc.reg_read(reg.UC_MIPS_REG_A0) == 27
        elif pc == random:
            uc.reg_write(reg.UC_MIPS_REG_F0, bits(.25 if len(calls) == 1 else .5))
        else:
            one = len(calls) == 2
            for r, value in zip((reg.UC_MIPS_REG_F12, reg.UC_MIPS_REG_F14,
                                 reg.UC_MIPS_REG_A2, reg.UC_MIPS_REG_A3),
                                (50, -490, -328, 50) if one else (60, -560, -580, 8117)):
                assert uc.reg_read(r) & 0xFFFFFFFF == bits(value)
            args = get((uc.reg_read(reg.UC_MIPS_REG_SP) & 0x1FFFFF)+16, "3f2ifiI")
            assert args == ((-490, 328, 10, 1, 0, 0, 0, 7) if one else
                            (-560, -580, 5.5, 3, 0, 0, 0, 7)), args
        uc.reg_write(reg.UC_MIPS_REG_PC, uc.reg_read(reg.UC_MIPS_REG_RA))

    for pc in (branch, random, emit):
        cpu.hook_add(UC_HOOK_CODE, callback, begin=pc, end=pc)

    put(0xD154C, "I", a)
    put(0xD2108, "I", b)
    put(a+0x13F, "B", 2)
    put(b+2, "B", 8)
    for index, delta, target, mode, taken in [
        (1, 2, 255, 0, True), (6, -1, 0, 0, True), (2, 0, 2, 1, False),
        (2, 0, 1, 1, True), (3, 0, 2, 2, True), (3, 0, 3, 2, False),
        (4, 0, 5, 3, True), (4, 0, 2, 3, False),
    ]:
        calls.clear()
        put(a+0x21E, "B", index)
        put(a+0x221, "b", delta)
        put(0xD1890, "BBB", 27, target, mode)
        run(0x15075938)
        assert calls == ([branch] if taken else [])

    put(0xBE628, "I", c)
    for index in (0, 2):
        put(c+index*0x180+0x64, "6f", 10+index, 12, 4, 8, 6, 2)
        run(0x1510B958, index)
        assert get(0xD35E0, "2f") == (9.5+index, 12.75)

    calls.clear()
    put(0xA0268, "2f", 50, 60)
    run(0x150C2424, 7)
    assert calls == [random, emit, random, emit]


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
    print("162 raw words, 27 relocations, 11 guest cases per image")
