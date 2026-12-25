#!/usr/bin/env python3
"""Verify release order and slot clearing on both game images."""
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
    "build/src/game/generated_1DD500.c.o": [("func_151B1918", 140, 1)],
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

    seen = []

    def release(machine, address, size, unused):
        child = machine.reg_read(reg.UC_MIPS_REG_A0)
        i = (child - b) // 4
        assert 0 <= i < 11 and get(a + 0x34 + 12*i, "III") == (child, 100+i, 200+i)
        assert get(a + 0x30, "I") == (0,) and get(a + 0xB8, "I") == (0,)
        assert bytes(cpu.mem_read(a + 0x30, 4 + 12*i)) == bytes(4 + 12*i)
        seen.append(i)
        if mutate and i == 0:
            put(a + 0x34, "IIII", b+40, 777, 888, b+4)
        machine.reg_write(reg.UC_MIPS_REG_PC, machine.reg_read(reg.UC_MIPS_REG_RA))

    cpu.hook_add(UC_HOOK_CODE, release, begin=0x1516972C, end=0x1516972C)
    for mask in range(2049):
        mutate = mask == 2048
        active = 1 if mutate else mask
        seen.clear()
        cpu.mem_write(a, bytes([165]) * 192)
        for i in range(11):
            put(a + 0x34 + i*12, "III", b+4*i if active & (1 << i) else 0, 100+i, 200+i)
        run(0x151B1918, a)
        assert seen == ([0, 1] if mutate else [i for i in range(11) if active & (1 << i)])
        assert bytes(cpu.mem_read(a, 192)) == bytes([165])*48 + bytes(140) + bytes([165])*4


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
    print("35 words, 1 relocation, 2049 cases per image")
