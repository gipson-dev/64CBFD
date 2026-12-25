#!/usr/bin/env python3
"""Check the position and scale callback through the record list."""
from pathlib import Path
import runpy
import itertools
import struct
import sys

from unicorn import Uc, UC_ARCH_MIPS, UC_MODE_BIG_ENDIAN, UC_MODE_MIPS32, UC_HOOK_CODE
from unicorn import mips_const as reg

HERE = Path(__file__).resolve().parent
GAME = HERE.parent / "conker"
sys.path.insert(0, str(HERE))
from verify_ido_slots import check_compiler

TARGETS = {"build/src/game/generated_71820.c.o": [("func_15044CE4", 92, 1)]}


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

    assert get(0x85E80, "III") == (0x15044B78, 0x15044CE4, 0x15044D40)
    assert get(0x15044CE4, "I") == (0x27BDFFE8,)
    secondary = 0x15002000
    put(0x85E8C, "I", secondary)
    put(0xCBE00, "I", a)
    calls = []

    def hook(machine, pc, size, arg):
        calls.append(pc)
        if pc != secondary:
            assert machine.reg_read(reg.UC_MIPS_REG_A0) == a
        if pc == 0x15044CE4:
            return
        if pc == 0x15044B78:
            assert get(a+6, "hhh") == coords
            assert get(a+16, "hhh") == (quotient,)*3
            machine.reg_write(reg.UC_MIPS_REG_V0, result & 0xFFFFFFFF)
        machine.reg_write(reg.UC_MIPS_REG_PC, machine.reg_read(reg.UC_MIPS_REG_RA))

    for target in (0x15044CE4, 0x15044B78, secondary):
        cpu.hook_add(UC_HOOK_CODE, hook, begin=target, end=target)

    count = 0
    for scale, result, alias, direct in itertools.product(
            (-32768, -65, -64, -33, -32, -31, -1, 0, 1, 31, 32, 33, 32767),
            (-7, 0, 1, 3), range(4), (False, True)):
        calls.clear()
        put(a, "IhhhhBBBBhhhBBII", 0, -1, -67, 9, 18, 1, 0, 0, 0, 4, 5, 6, 0, 0,
            a+4 if alias == 3 else b, (c, a+6, a+8, a+10)[alias])
        put(b, "hhh", 97, -163, 259)
        put(c, "h", scale)
        coords = (-1, -1, -1) if alias == 3 else (97, -163, 259)
        quotient = int((scale if not alias else coords[alias-1]) / 32)
        expected = [0x15044CE4, 0x15044B78]
        if direct:
            assert run(0x15044CE4, a) == result & 0xFFFFFFFF
        else:
            run(0x15044A28)
            if result:
                expected.append(secondary)
        assert calls == expected
        count += 1
    return count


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
    assert exercise(*reference) == exercise(*linked) == 416
    print("23 instructions, one relocation, 416 direct and list cases per image")
