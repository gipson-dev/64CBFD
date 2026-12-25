#!/usr/bin/env python3
"""Verify record lookup, player rotation and slot release on both images."""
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
    "build/src/game/generated_B3020.c.o": [
        ("func_150881CC", 76, 2),
        ("func_1508CA88", 80, 6),
        ("func_1508DAEC", 312, 4),
    ],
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

    dispatch = 0x1509E3DC
    for index in (0, 1, 5):
        put(a+8, "i", index)
        for value in (None, -12.75, 0.0, 0.001953125, 1.875):
            put(0x872A0, "I", b if value is not None else 0)
            put(b+index*132, "f", value or 0)
            expected = int((value or 0)*256) & 0xFFFFFFFF
            assert run(0x150881CC, index) == expected
            assert run(dispatch, 0, 9, a) == expected

    put(0xD23B0, "I", c)
    for limit in (-1, 0, 1, 4, 127):
        put(0x8FD90, "b", limit)
        for old in range(-128, 128):
            expected = old+1 if old < 127 else -128
            if expected >= limit:
                expected = 0
            for entry, args in [(0x1508CA88, ()), (dispatch, (0, 2, a))]:
                put(c+0x1702, "BbB", 11, old, 22)
                assert run(entry, *args) == expected & 0xFFFFFFFF
                assert get(c+0x1702, "BbB") == (11, expected, 22)

    put(0xD23B0, "I", 0)
    assert run(0x1508DAEC, 0, 1) == 0
    put(0xD23B0, "I", c)
    for slot in (0, 3):
        put(0xCC2D0+slot*0x32C+0x14, "3f", -7.75, -53.5, 8.25)
        for record in (-1, 0, 7):
            for mode in (-1, 0, 1, 2):
                for flags in (0, 2):
                    expected = bytearray([0x55])*0x1800

                    def field(offset, value):
                        struct.pack_into(">i", expected, offset, value)

                    field(0xEB0+4*slot, record)
                    field(0xEAC, 93)
                    n = 4*record
                    field(0x11F4+n, flags)
                    cpu.mem_write(c, bytes(expected))
                    result = run(0x1508DAEC, slot, mode & 0xFFFFFFFF)
                    assert result == int(mode < 0 and record >= 0)
                    if record >= 0 and mode >= 0:
                        field(0xEB0+4*slot, -1)
                        if not flags:
                            field(0xF70+n, -1)
                            field(0x10F0+n, -1)
                            field(0x1070+n, 4 if mode == 1 else 93)
                            if mode == 1:
                                for base, value in zip((0x12F4, 0x1374, 0x13F4, 0x1474),
                                                       (300, -7, -3, 8)):
                                    field(base+n, value)
                    assert cpu.mem_read(c, len(expected)) == expected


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
    print("117 words, 12 relocations, 2639 calls per image")
