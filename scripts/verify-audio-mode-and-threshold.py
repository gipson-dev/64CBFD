#!/usr/bin/env python3
"""Verify audio mode and threshold callbacks on retail and linked images."""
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
    "build/src/init_B1B0.c.o": [("func_1000E2F4", 280, 10), ("func_1000B638", 504, 23)],
}


def exercise(text, data, init, table):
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

    cpu.mem_write(0x2B074, table)
    calls = []

    def capture(cpu, pc, size, argc):
        args = tuple(cpu.reg_read(reg.UC_MIPS_REG_A0+i) for i in range(argc))
        calls.append((pc & 65535, *args))
        if pc in (0x10008EE0, 0x100084D8):
            put(0x417B0+4*args[0], "I", c)

    for offset, argc in [(0x8EE0, 2), (0x8F58, 1), (0x84D8, 1), (0xCC54, 1),
                         (0x88F0, 3), (0x8790, 4), (0x85B8, 3), (0x11FA0, 1), (0xE704, 3)]:
        pc = 0x10000000+offset
        put(pc, "II", 0x03E00008, 0)
        cpu.hook_add(UC_HOOK_CODE, capture, argc, pc, pc)

    for mode in (0, 1, -1, 256):
        for flags in (0, 16):
            for skip in (None, -1, 0, 1):
                calls.clear()
                put(0x417B0, "III", b if skip is not None else 0, a, b)
                put(b+4, "i", skip or 0)
                put(b+21, "B", 1)
                put(a+4, "i", 1)
                put(c+4, "i", 2)
                put(a+48, "i", 90)
                put(c+48, "i", 70)
                put(0x2B088, "I", flags)
                put(0x2B098, "I", 16-flags)
                run(0x1000E2F4, mode)
                assert get(0x41F00, "B") == (mode & 255,)
                if mode:
                    assert calls == [(0x8EE0, 1, 0)] + ([(0x8F58, 1)] if flags else [])
                else:
                    assert calls == ([] if flags else [(0x84D8, 1)]) + [(0xCC54, 1)]
                assert get(a+48, "i") == (-1 if not mode and flags else 90,)
                assert get(c+48, "i") == (-1 if not mode and not flags else 70,)

    callback = get(0x2B08C, "I")[0]
    assert callback == 0x1000B638
    for scene in (1, 12, 7, 39, 0):
        for level in (None, -1, 499, 500, 501):
            for gate in (4, 5):
                for state in range(8):
                    calls.clear()
                    put(0xBE9F0, "i", scene)
                    put(0x41F04, "I", gate)
                    put(0x417B8, "I", a if level is not None else 0)
                    put(a+48, "i", level or 0)
                    active = gate & 1 if (level or 0) >= 500 else 0
                    expect = []
                    if active != state & 1:
                        expect.append((0x88F0, 2, 32768, active))
                        if scene != 7:
                            value = 0x7000 if scene in (1, 12) else 202
                            expect.append((0x8790, 2, value, 0 if active else 255, 0))
                        expect.append((0x85B8, 2, 15, active))
                    if scene == 39:
                        expect.append((0x1FA0, 4))
                    if bool(state & 2) != (scene == 39):
                        expect.append((0xE704, 1, int(scene == 39), 65535))
                    result = run(callback, state, 2, 33, 44)
                    assert calls == expect, (calls, expect)
                    assert result == active + 2*(scene == 39)
                    assert get(0x41F04, "I") == (4+active,)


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
    built = (GAME / "build/conker.us.bin").read_bytes()
    assert built[0x2B074:0x2B0A4] == retail[0x2B074:0x2B0A4]
    for pair, image in ((reference, retail), (linked, built)):
        exercise(*pair, image[0x2B074:0x2B0A4])
    print("196 words, 33 relocations, 432 calls per image")
