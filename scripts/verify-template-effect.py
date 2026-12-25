#!/usr/bin/env python3
"""Trace record flags through createTemplateEffect on the retail and linked images."""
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

TARGETS = {
    "build/src/game/generated_1D4E00.c.o": [("func_151A9390", 676, 5)],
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

    events = []
    create, allocate, copy, emit = 0x151A9390, 0x151A8B20, 0x10022EC0, 0x1516284C

    def service(machine, pc, size, unused):
        events.append(pc)
        args = [machine.reg_read(reg.UC_MIPS_REG_A0 + i) for i in range(4)]
        sp = machine.reg_read(reg.UC_MIPS_REG_SP) & 0x1FFFFFFF
        if pc == create:
            assert args == [flags, selector, a, 0]
            assert get(sp + 16, "IfIII") == (get(0x9667C, "I")[0], 100.0, 0xFFFFFFFF, 255, 1)
            return
        if pc == allocate:
            assert args[1:] == [0xFFFFFFFF, 44, 255] and get(sp + 16, "I") == (1,)
            machine.reg_write(reg.UC_MIPS_REG_V0, b if success else 0)
        elif pc == copy:
            assert args[:3] == [b + 0x80, payload, 44]
            cpu.mem_write(args[0], bytes(cpu.mem_read(args[1], 44)))
            machine.reg_write(reg.UC_MIPS_REG_V0, args[0])
        elif pc == emit:
            assert get(args[1] & 0x1FFFFFFF, "iii") == (-12, 34, -56)
            assert get((args[0] & 0x1FFFFFFF) + 2, "h") == (300,)
        machine.reg_write(reg.UC_MIPS_REG_PC, machine.reg_read(reg.UC_MIPS_REG_RA))

    for pc in (create, allocate, copy, emit):
        cpu.hook_add(UC_HOOK_CODE, service, begin=pc, end=pc)
    for bits, selector, success in itertools.product(range(32), (*range(10), 255), (0, 1)):
        flags = bits ^ 2
        put(a, "hhh", -12, 34, -56)
        put(a + 24, "I", bits)
        put(a + 31, "B", selector)
        payload = c + selector * 64
        if selector < 9:
            put(0x8F9AC + selector*20 + 16, "I", payload)
        events.clear()
        assert run(0x15014144, a) == 1
        expected = [create]
        if selector < 9:
            expected.append(allocate)
            if success:
                expected.append(copy)
                assert get(b + 0xA8, "B") == (flags >> 3,)
            if flags & 4:
                expected.append(emit)
        assert events == expected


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
    print("169 instructions, 5 relocations, 704 connected cases per image")
