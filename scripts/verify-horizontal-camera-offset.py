#!/usr/bin/env python3
"""Verify camera edge direction, offset and delayed restore on both images."""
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
    "build/src/game/generated_157840.c.o": [("func_1512B730", 992, 14)],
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

    rows = []
    for mask, direction, pair, ticks, mode in itertools.product(
            range(16), range(4), [(4, 9), (9, 4), (8, 8)], (1, 31), (0, 128)):
        group = (mask + ticks) % 4
        preset = (mask + direction) % 4
        edge = 0xDC0C0 + group * 76
        cpu.mem_write(a, bytes(0x9A0))
        cpu.mem_write(edge, bytes(76))
        put(a + 0x3D0, "II", b, c)
        put(a + 0x2C, "I", mode)
        put(a + 0x23C, "BB", direction & 1, group)
        put(a + 0x1B4, "h", preset)
        put(a + 0x5FE, "h", 12)
        put(a + 0x3EC, "f", 50)
        put(a + 0x3F0, "h", 1)
        put(a + 0x3F4, "ff", -1, -1)
        put(a + 0x374, "f", 400)
        put(a + 0x348, "f", 500)
        put(0xBE9E4, "I", ticks)
        put(0xDC200 + (4*group + preset)*8, "h", 20)
        for i in range(4):
            put(edge + 12*i, "B", 2 if mask & (1 << i) else 0)
        put(edge + 4, "i", pair[0])
        put(edge + 16, "i", pair[1])
        put(edge + 48, "B", direction)
        for frame in range(2):
            if frame:
                put(edge, "B", 0)
                put(edge + 12, "B", 0)
            result = run(0x1512B730, a, a + 0x3EC, 0)
            assert result == int(not frame and bool(mask & 3))
            state = (result, get(edge + 48, "B")[0], get(a + 0x3EC, "I")[0],
                     get(a + 0x3F0, "h")[0], get(a + 0x5FE, "h")[0],
                     *get(a + 0x3F4, "II"), get(a + 0x374, "I")[0], get(a + 0x348, "I")[0],
                     get(a + 0x26C, "I")[0], get(edge, "B")[0], get(edge + 12, "B")[0])
            if not frame and not (mask & 3):
                assert get(a + 0x3EC, "f") == (45.0,)
            if frame and (mask & 3) != 3:
                assert get(a + 0x374, "f") == (400.0,) and get(a + 0x348, "f") == (500.0,)
            rows.append((mask, direction, *pair, ticks, mode, frame, *state))
    return rows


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
    print("248 words, 14 relocations, 1536 frames per image")
