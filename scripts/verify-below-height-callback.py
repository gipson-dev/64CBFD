#!/usr/bin/env python3
"""Check the below-height callback on retail and linked images."""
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
    "build/src/game/generated_1B6DB0.c.o": [("func_15189EBC", 276, 7)],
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

    put(c, "3I", 0x44820000, 0x03E00008, 0)  # mtc1 v0,f0 / jr ra / nop
    rng, select, emit = 0x150ADA68, 0x151D8E20, 0x151DBCBC

    def observe(cpu, pc, size, user):
        calls.append(pc)
        if pc == rng:
            cpu.reg_write(reg.UC_MIPS_REG_V0, roll)
            cpu.reg_write(reg.UC_MIPS_REG_PC, c)
            return
        if pc == select:
            cpu.reg_write(reg.UC_MIPS_REG_V0, 123)
            put(a+0x98, "I", c+32)
        else:
            assert [cpu.reg_read(reg.UC_MIPS_REG_A0+i) for i in range(4)] == [
                123, 0x41400000, 201, 0]
            point, priority, owner = get(0x180000-80+16, "3I")
            assert (priority, owner) == (9, 211)
            assert get(point & 0x1FFFFFFF, "3f") == (-3, 7, 23)
        cpu.reg_write(reg.UC_MIPS_REG_PC, cpu.reg_read(reg.UC_MIPS_REG_RA))

    for pc in (rng, select, emit):
        cpu.hook_add(UC_HOOK_CODE, observe, begin=pc, end=pc)
    for index in range(-128, 128):
        for y in (6, 7, 8):
            for roll in (0x3F4CCCCC, 0x3F4CCCCD):
                calls = []
                put(a+0x94, "2I", b, c+64)
                put(a+0x2D, "b", index)
                put(a+1, "B", 211)
                put(a+12, "B", 9)
                put(b+20*index, "3f", -3, y, 23)
                put(c+64, "f", 2)
                put(c+64+27, "B", 201)
                put(c+64+32, "B", 0)
                put(c+64+72, "f", 7)
                assert run(0x15189EBC, a) == 1
                expected = [rng] if y < 7 else []
                if expected and roll == 0x3F4CCCCC:
                    expected += [select, emit]
                assert calls == expected
                assert get(c+96, "B") == (4 if expected else 0,)
                assert get(c+136, "f") == (-10000 if expected else 7,)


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
    print("69 raw words, 7 relocations, 1536 guest cases per image")
