#!/usr/bin/env python3
"""Verify the registered stream DMA reader with modeled DMA, cache and copy services."""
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
    "build/src/libultra/audio/game_21FC90.c.o": [("func_151F3C4C", 300, 22)],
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

    create, transfer = 0x15001100, 0x15001110
    invalidate, copy = 0x10022D10, 0x10023A10
    put(0x2BA44, "I", a)
    put(a+0x24, "I", create)
    put(0xE0D80, "I", 0x500000)
    cpu.mem_write(c, bytes(range(64)))

    def helper(machine, address, size, unused):
        args = tuple(machine.reg_read(reg.UC_MIPS_REG_A0+i) for i in range(3))
        assert address == calls.pop(0)
        if address == create:
            assert args[0] == stack-4
            machine.reg_write(reg.UC_MIPS_REG_V0, transfer)
        elif address == transfer:
            assert args == (0x500000+start, length, 0)
            machine.reg_write(reg.UC_MIPS_REG_V0, c if success else 0)
        elif address == invalidate:
            assert args[:2] == (0x80000000+c, length)
        else:
            assert args == (0x80000000+c, b, length)
            if length:
                machine.mem_write(b, bytes(machine.mem_read(c, length)))
            if mutate:
                put(0xE0DE4, "I", start+1)

    for pc in (create, transfer, invalidate, copy):
        put(pc, "II", 0x03E00008, 0)
        cpu.hook_add(UC_HOOK_CODE, helper, begin=pc, end=pc)
    for cursor, offset, requested, success, mutate in itertools.product(
            range(17), (-1, 0, 9, 16), (0, 1, 7, 16, 27), range(2), range(2)):
        start = cursor if offset == -1 else offset
        length = min(16-start, requested)
        put(0xE0DE0, "II", 16, cursor)
        cpu.mem_write(b, bytes([255])*32)
        calls = [create, transfer] + ([invalidate, copy] if success else [])
        copied = length if success else 0
        assert run(0x151F3C4C, 91, b, requested, offset & 0xFFFFFFFF) == copied
        assert not calls
        assert get(0xE0DE4, "I") == (start+copied+success*mutate,)
        assert cpu.mem_read(b, 32) == bytes(range(copied)) + bytes([255])*(32-copied)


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
    print("75 words, 22 relocations and 1360 DMA cases per image")
