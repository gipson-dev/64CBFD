#!/usr/bin/env python3
"""Check resource motion through the retail callback table."""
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

from tools.tests import game_resource_motion_15157aa8_oracle as motion

TARGETS = {"build/src/game/generated_183640.c.o": [("func_15157AA8", 736, 10)]}


def exercise(text, data, init):
    cpu = Uc(UC_ARCH_MIPS, UC_MODE_BIG_ENDIAN | UC_MODE_MIPS32)
    cpu.mem_map(0, 0x200000)
    cpu.mem_map(0x10000000, 0x30000)
    cpu.mem_write(0x10001000, init)
    cpu.mem_map(0x15000000, 0x200000)
    cpu.mem_write(0x15000000, text)
    cpu.mem_write(0x82B20, data)
    a, link = motion.OBJ, 0x31000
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

    assert get(0x8AD90, "I") == (motion.ENTRY,)
    assert get(motion.ENTRY, "I") == (0x27BDFFD0,)
    calls = []
    visited = set()

    def hook(machine, pc, size, arg):
        if pc == motion.ENTRY:
            assert machine.reg_read(reg.UC_MIPS_REG_A0) == a
            calls.append(pc)
        elif pc == 0x1503F4B0:
            assert machine.reg_read(reg.UC_MIPS_REG_A0) == link
            calls.append(pc)
            machine.reg_write(reg.UC_MIPS_REG_PC, machine.reg_read(reg.UC_MIPS_REG_RA))

    for target in (motion.ENTRY, 0x1503F4B0):
        cpu.hook_add(UC_HOOK_CODE, hook, begin=target, end=target)

    def cover(machine, pc, size, arg):
        visited.add(pc)

    coverage = cpu.hook_add(UC_HOOK_CODE, cover, begin=motion.ENTRY, end=motion.ENTRY+732)
    count = 0
    for args in itertools.product(range(16), range(13), (0., .5, 1.), (0., 1., 2.), range(2), (0, 8)):
        flags, ticks, step, inverse, pattern, phase = args
        case = motion.Case(flags, ticks, motion.bits(step), motion.bits(inverse), pattern, phase)
        before, expected = motion.fixture(case), motion.reference(case)
        for bank in (before, expected):
            bank[a+0x10], bank[a+0x11], bank[a+0x12] = 0, 0, 255
            motion.put(bank, a+0x68, link)
        cpu.mem_write(a-16, bytes(before[i] for i in range(a-16, a+0x170)))
        put(0xBE9A4, "II", case.time, case.inverse)
        put(0xBE9E4, "I", case.ticks)
        stack = 0x80180000 + phase
        calls.clear()
        run(0x151572D0, a)
        assert calls == [motion.ENTRY, 0x1503F4B0], case
        assert cpu.mem_read(a-16, 0x180) == bytes(expected[i] for i in range(a-16, a+0x170)), case
        assert get(0xBE9A4, "II") == (case.time, case.inverse)
        assert get(0xBE9E4, "I") == (case.ticks,)
        count += 1
        if coverage is not None and len(visited) == 184:
            cpu.hook_del(coverage)
            coverage = None
    assert count == 7488 and len(visited) == 184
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
    assert exercise(*reference) == exercise(*linked)
    print("184 instructions, 10 relocations, 7488 resource dispatch cases per image")
