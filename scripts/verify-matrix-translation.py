#!/usr/bin/env python3
"""Verify signed split components, wrapped matrix indices and overlapping outputs."""
from pathlib import Path
import runpy
import struct
import sys

from unicorn import Uc, UC_ARCH_MIPS, UC_MODE_BIG_ENDIAN, UC_MODE_MIPS32
from unicorn import mips_const as reg

HERE = Path(__file__).resolve().parent
GAME = HERE.parent / "conker"
sys.path.insert(0, str(HERE))
from verify_ido_slots import check_compiler

TARGETS = {
    "build/src/game_16EE20.c.o": [("func_15142314", 196, 2)],
}


def exercise(text, data, init):
    cpu = Uc(UC_ARCH_MIPS, UC_MODE_BIG_ENDIAN | UC_MODE_MIPS32)
    cpu.mem_map(0, 0x200000)
    cpu.mem_map(0x10000000, 0x30000)
    cpu.mem_write(0x10001000, init)
    cpu.mem_map(0x15000000, 0x200000)
    cpu.mem_write(0x15000000, text)
    cpu.mem_write(0x82B20, data)
    a = 0x100000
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

    from tools.tests.test_game_matrix_translation_recovery import ALIASES, HALVES, FLOATS, INDICES

    for n in range(256):
        for flag in (0, n % 255 + 1):
            for offset in ALIASES:
                block = bytearray([0xA5]*112)
                for axis in range(3):
                    i = (n+axis*5) % 16
                    if flag:
                        high, low = HALVES[i % len(HALVES)]
                        struct.pack_into(">h", block, 16+24+axis*2, high)
                        struct.pack_into(">h", block, 16+56+axis*2, low)
                    else:
                        struct.pack_into(">I", block, 16+48+axis*4, FLOATS[i])
                cpu.mem_write(a, bytes(block))
                dest = 16+offset if offset is not None else 96
                for axis in range(3):
                    at = dest+4*axis
                    if flag:
                        high, = struct.unpack_from(">h", block, 16+24+axis*2)
                        low, = struct.unpack_from(">h", block, 16+56+axis*2)
                        struct.pack_into(">f", block, at, high + low/65536)
                    else:
                        src = 16+48+axis*4
                        block[at:at+4] = block[src:src+4]
                index = INDICES[n % len(INDICES)]
                put(0xC3E90, "B", flag)
                run(0x15142314, (a+16-64*index)&0xFFFFFFFF, index&0xFFFFFFFF, a+dest)
                assert cpu.mem_read(a, len(block)) == block, (n, flag, offset)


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
    print("49 words, 2 relocations, 4096 calls per image")
