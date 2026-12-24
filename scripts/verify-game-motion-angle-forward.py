#!/usr/bin/env python3
"""Check three direct Game matches against both Game images."""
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
    "build/src/game/generated_1BA1D0.c.o": [("func_1518F058", 176, 2)],
    "build/src/game_16EE20.c.o": [("func_151423D8", 108, 4)],
    "build/src/game/generated_185560.c.o": [("func_151581D8", 76, 1)],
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

    for angle in range(256):
        run(0x151423D8, angle)
        phase = angle % 128
        idx = min(phase, 128 - phase)
        bits = get(0x9A220 + 4 * idx, "I")[0]
        if 64 <= angle < 192:
            bits ^= 0x80000000
        assert cpu.reg_read(reg.UC_MIPS_REG_F0) == bits

    for step in (0, 0.5, 2):
        put(0xBE9A4, "f", step)
        put(a + 0x34, "6f", 1, 2, 3, 4, 5, 6)
        put(a + 0x140, "5f", 4, 3, -8, -2, 0.5)
        assert run(0x1518F058, a) == 1
        velocity = (2, 3 - step * 2, -4)
        assert get(a + 0x140, "3f") == velocity
        assert get(a + 0x34, "6f") == tuple(i + 1 + velocity[i % 3] * step for i in range(6))

    calls = []

    def callback(uc, pc, size, _):
        args = tuple(uc.reg_read(reg.UC_MIPS_REG_A0 + i) for i in range(4))
        sp = uc.reg_read(reg.UC_MIPS_REG_SP) & 0x1FFFFF
        calls.append(args + get(sp + 16, "3I"))
        uc.reg_write(reg.UC_MIPS_REG_PC, uc.reg_read(reg.UC_MIPS_REG_RA))

    cpu.hook_add(UC_HOOK_CODE, callback, begin=0x151580B0, end=0x151580B0)
    for alternate in (0, 1, 0xFF, 0x12345678):
        calls.clear()
        put(0x180010, "I", 77)
        run(0x151581D8, a, alternate, 64, 0x123456FE)
        assert calls == [(a, 0, 0, alternate & 255, 64, 254, 77)]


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
    print("90 raw words, 7 relocations, 263 guest cases per image")
