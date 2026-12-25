#!/usr/bin/env python3
"""Check height emission and linked effect cleanup against both Game images."""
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
    "build/src/game/generated_113D60.c.o": [("func_150E971C", 364, 4)],
    "build/src/game/generated_1CC440.c.o": [
        ("func_1519F108", 96, 1), ("func_1519F168", 96, 1), ("func_1519F48C", 100, 0)],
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

    motion, sample, random, create = 0x151337C0, 0x150ADA68, 0x150ADA20, 0x1513C73C
    recycle, release = 0x151478F4, 0x15147928
    calls = []
    # Return the modeled random fraction via f0.
    put(c, "3I", 0x44820000, 0x03E00008, 0)
    sp = 0x180000-128

    def callback(uc, pc, size, _):
        args = tuple(uc.reg_read(reg.UC_MIPS_REG_A0+i) for i in range(4))
        ret = uc.reg_read(reg.UC_MIPS_REG_RA)
        if pc == motion:
            assert args[0] == a
            put(a+0x3C, "f", height)
        elif pc == sample:
            uc.reg_write(reg.UC_MIPS_REG_V0, struct.unpack(">I", struct.pack(">f", fraction))[0])
            ret = c
        elif pc == random:
            uc.reg_write(reg.UC_MIPS_REG_V0, 0xABCDEF89)
            put(a+0x38, "f", -7)
        elif pc == create:
            assert args == (stack-128+0x54, 0, 0, a+0x178)
            radius = 20*fraction+20
            assert get(sp+16, "5f5I") == (-7, 15, 6, radius, radius, 137, 0, 0, 240, 200)
            expected = struct.pack(">IhBBII", 0x9701, 100, 11, 0, 0, 0)
            expected += bytes([255]*6+[0, 7]) + struct.pack(">I", 0x3B0003)
            expected += bytes([seed])*6 + struct.pack(">hh", 20, 12) + bytes([seed])*2
            assert uc.mem_read(sp+0x54, 40) == expected
        else:
            assert args[0] == a and get(c+0x58, "4I") == tuple(fields)
        calls.append(pc)
        uc.reg_write(reg.UC_MIPS_REG_PC, ret)

    for pc in (motion, sample, random, create, recycle, release):
        cpu.hook_add(UC_HOOK_CODE, callback, begin=pc, end=pc)
    assert get(0x898F4, "I") == (0x150E971C,)
    for height in (9, 10, 11):
        for flags in (9, 10, 42, 11):
            for seed, fraction in ((0x35, 0), (0xA6, .75)):
                calls.clear()
                cpu.mem_write(sp, bytes([seed])*128)
                put(a+0x38, "fff", 1, 2, 6)
                put(a+0x170, "fI", 10, flags)
                put(a+12, "B", 240)
                put(a+1, "B", 200)
                assert run(0x150E971C, a) == int(height >= 10)
                emit = height < 10 and flags & 31 == 10
                assert calls == ([motion, sample, random, create] if emit else [motion])

    for pc, helper, table in [(0x1519F108, recycle, 0x8A308),
                              (0x1519F168, release, 0x8A358), (0x1519F48C, None, None)]:
        if table:
            assert get(table, "II") == (pc, pc)
        for state in (5, 6, 7, 8):
            for record in (0, c):
                calls.clear()
                put(a+0x98, "I", b)
                put(a+0x1E, "HI", 0xA57F, state)
                put(a+0x30, "B", 17)
                put(b, "IB", record, 0x42)
                fields = [1, 2, 3, 4]
                put(c+0x58, "4I", *fields)
                if record and state in (6, 7):
                    fields[2*(state-6)] = 0
                run(pc, a)
                assert calls == ([helper] if helper else [])
                assert get(c+0x58, "4I") == tuple(fields)
                assert get(b, "IB") == ((record, 0x42) if helper else (0, 0x43))
                assert get(a+0x30, "B") == (17 if helper else 0,)
                assert get(a+0x1E, "HI") == (0xA57F if helper else 0xA57D, state)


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
    print("164 raw words, 6 relocations, 48 guest cases per image")
