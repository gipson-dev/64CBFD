#!/usr/bin/env python3
"""Check the Game slot restore and phase update against both Game images."""
import itertools
import math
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
    "build/src/game_14FF90.c.o": [("func_151239CC", 136, 1)],
    "build/src/game_16DC80.c.o": [("func_15141564", 112, 4)],
}
BASE, STACK, STOP = 0x100000, 0x80180000, 0x15001000
REFRESH = 0x15124B18


def exercise(text, data):
    cpu = Uc(UC_ARCH_MIPS, UC_MODE_BIG_ENDIAN | UC_MODE_MIPS32)
    cpu.mem_map(0, 0x200000)
    cpu.mem_map(0x15000000, 0x200000)
    cpu.mem_write(0x15000000, text)
    cpu.mem_write(0x82B20, data)
    snapshots = []

    def callback(uc, pc, size, _):
        assert uc.reg_read(reg.UC_MIPS_REG_A0) == BASE + 0x80000000
        snapshots.append(uc.mem_read(BASE, 0x240))
        uc.reg_write(reg.UC_MIPS_REG_V1, 0)
        uc.reg_write(reg.UC_MIPS_REG_PC, uc.reg_read(reg.UC_MIPS_REG_RA))

    cpu.hook_add(UC_HOOK_CODE, callback, begin=REFRESH, end=REFRESH)

    def invoke(entry, index=0):
        cpu.reg_write(reg.UC_MIPS_REG_SP, STACK)
        cpu.reg_write(reg.UC_MIPS_REG_RA, STOP)
        cpu.reg_write(reg.UC_MIPS_REG_A0, BASE + 0x80000000)
        cpu.reg_write(reg.UC_MIPS_REG_A1, index)
        cpu.emu_start(entry, STOP, count=500)
        assert cpu.reg_read(reg.UC_MIPS_REG_PC) == STOP
        assert cpu.reg_read(reg.UC_MIPS_REG_SP) == STACK
        return cpu.reg_read(reg.UC_MIPS_REG_V0)

    fields = [(0, 2), (0x2C, 4), (0xDC, 4), (0x84, 4),
              (0x134, 4), (0x1B4, 2), (0x1E0, 2)]
    for index, flag in itertools.product(range(21), (0, 1, -1)):
        snapshots.clear()
        expected = bytearray((n * 37 + n // 256) % 256 for n in range(0x240))
        offset = 0x20C + 2 * index
        struct.pack_into(">h", expected, offset, flag)
        cpu.mem_write(BASE, bytes(expected))
        assert invoke(0x151239CC, index) == bool(flag)
        if flag:
            for dst, width in fields:
                src = dst + width * (index + 1)
                expected[dst:dst + width] = expected[src:src + width]
            assert snapshots == [expected]
            struct.pack_into(">h", expected, offset, 0)
        else:
            assert not snapshots
        assert cpu.mem_read(BASE, len(expected)) == expected

    # Execute the game's sine and wrap helpers, including the exact upper limit.
    period, = struct.unpack(">f", cpu.mem_read(0xA56A4, 4))
    assert abs(period - math.tau) < 1e-6
    for angle, step, scale in itertools.product((0, 0.5, -1, period), (-16, 0, 16), (0, 0.5, 1)):
        cpu.mem_write(BASE + 0x170, struct.pack(">4f", 3, -2, angle, step))
        cpu.mem_write(0xBE9A4, struct.pack(">f", scale))
        assert invoke(0x15141564) == 1
        output, = struct.unpack(">f", cpu.mem_read(BASE + 0x158, 4))
        phase, = struct.unpack(">f", cpu.mem_read(BASE + 0x178, 4))
        assert abs(output - (3 - 2 * math.sin(angle))) < 1e-5
        expected = angle + step * scale
        while expected > period:
            expected -= period
        while expected < 0:
            expected += period
        assert abs(phase - expected) < 1e-5


if __name__ == "__main__":
    if not __debug__:
        raise SystemExit("Enable Python assertions")
    check_compiler(TARGETS)
    read_elf = runpy.run_path(str(HERE / "verify-assembly-inventory.py"))["read_elf"]
    sections, _ = read_elf((GAME / "build/conker.us.elf").read_bytes())
    retail = (GAME / "conker.us.bin").read_bytes()
    reference = retail[0x2D4B0:0x2275E0], retail[0x2275E0:0x255880]
    linked = sections[".game"][1], sections[".game_data"][1]
    assert linked == reference
    for pair in (reference, linked):
        exercise(*pair)
    print("62 raw words, 5 relocations, 99 guest cases per image")
