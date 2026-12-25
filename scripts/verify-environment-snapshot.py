#!/usr/bin/env python3
"""Check environment snapshot initialization against both Game images."""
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
    "build/src/game/generated_1A0790.c.o": [("func_151732E0", 248, 12)],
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
        cpu.emu_start(pc, stop, count=4000)
        assert cpu.reg_read(reg.UC_MIPS_REG_PC) == stop
        assert cpu.reg_read(reg.UC_MIPS_REG_SP) == stack
        return cpu.reg_read(reg.UC_MIPS_REG_V0)

    calls = []

    def select(uc, pc, size, _):
        args = tuple(uc.reg_read(reg.UC_MIPS_REG_A0+i) for i in range(4))
        sp = uc.reg_read(reg.UC_MIPS_REG_SP) & 0x1FFFFF
        calls.append(args + get(sp+16, "i"))
        assert get(0xDD2E0, "b") == (int(value != -1),)
        assert cpu.mem_read(0x8CC70, 144) == expected
        uc.reg_write(reg.UC_MIPS_REG_PC, uc.reg_read(reg.UC_MIPS_REG_RA))

    cpu.hook_add(UC_HOOK_CODE, select, begin=0x151733E4, end=0x151733E4)
    put(0xB0DF0, "I", a)
    ranges = [(0, 0), (0, 4), (4, 0), (4, 4), (-1, -1),
              (-32768, -32768), (-32768, 32767), (32767, 32767)]
    for second, fourth in ranges:
        for value in (-128, -1, 0, 1, 127):
            calls.clear()
            cpu.mem_write(a, bytes([90])*72)
            put(a, "2H", 0x8123, 0xF456)
            put(a+0x3A, "4h4Bb", -11, second, 23, fourth, 1, 128, 200, 255, value)
            source = cpu.mem_read(a, 72)
            final = 100 if second == fourth == 0 else fourth
            struct.pack_into(">h", source, 0x40, final)
            expected = bytearray([165])*144
            cpu.mem_write(0x8CC70, bytes(expected))
            struct.pack_into(">4B4h2H", expected, 0, 1, 128, 200, 255,
                             -11, second, 23, final, 0xF456, 0x8123)
            put(0xDD2E0, "b", -2)
            run(0x151732E0, 197)
            row = 0 if value == -1 else value & 0xFFFFFFFF
            assert calls == [(row, row, 197, 0, -1)]
            assert cpu.mem_read(a, 72) == source
            assert cpu.mem_read(0x8CC70, 144) == expected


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
    print("62 raw words, 12 relocations, 40 guest cases per image")
