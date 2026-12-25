#!/usr/bin/env python3
"""Check contact record updates against both Game images."""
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
    "build/src/game/generated_CDE80.c.o": [("func_150A2864", 220, 9)],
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

    def shift(cpu, address, size, user):
        args = [cpu.reg_read(reg.UC_MIPS_REG_A0 + i) for i in range(4)]
        assert args[:3] == [0, 1, 0]
        calls.append(args[3])
        mask = 1 << args[3]
        cpu.reg_write(reg.UC_MIPS_REG_V0, mask >> 32)
        cpu.reg_write(reg.UC_MIPS_REG_V1, mask & 0xFFFFFFFF)
        cpu.reg_write(reg.UC_MIPS_REG_PC, cpu.reg_read(reg.UC_MIPS_REG_RA))

    cpu.hook_add(UC_HOOK_CODE, shift, begin=0x100268A4, end=0x100268A4)
    for identity in (0, 63, 64, 127, 128, 191, 0x1005):
        index = identity & 4095
        for count in (index, 192):
            for status in (0, 1, 257, -1):
                calls.clear()
                records = bytearray([165] * (192 * 52))
                words = [2**64 - 1 - i for i in range(48)]
                cpu.mem_write(a, bytes(records))
                put(0xD3094, "iI", count, a)
                put(0xD30F0, "48Q", *words)
                run(0x150A2864, identity, status)
                if index < count:
                    records[index * 52 + 20] = status & 255
                if status == 1:
                    for i in range(index // 64, 48, 3):
                        words[i] &= ~(1 << (index % 64))
                assert calls == ([index % 64] * 16 if status == 1 else [])
                assert cpu.mem_read(a, len(records)) == records
                assert get(0xD30F0, "48Q") == tuple(words)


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
    print("55 raw words, 9 relocations, 56 guest cases per image")
