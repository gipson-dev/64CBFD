#!/usr/bin/env python3
"""Check triangle lookup, actor slot timers and oriented quads on both game images."""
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
    "build/src/game/generated_71820.c.o": [("func_15044ED0", 508, 12)],
    "build/src/game/generated_58F80.c.o": [("func_1502FD70", 156, 8)],
    "build/src/game/generated_193430.c.o": [("func_15165F80", 408, 6)],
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

    from tools.tests import game_oriented_quad_constructor_15165f80_guest as quad

    words = struct.unpack_from(">102I", text, quad.ENTRY - 0x15000000)
    for quads, case in enumerate(quad.cases(), 1):
        quad.check(words, case)

    put(a+4, "B", 7)
    for timers, (old, duration, override, blocked) in enumerate(itertools.product(
            (0, 3, 29, 30, 31, 254, 255), [None, *range(256)], (0, 1), (0, 1)), 1):
        put(0x38080, "B", blocked)
        put(0xBE9F0, "I", 29 if override else 28)
        put(0xD2046, "3B", 0x55, old, 0xAA)
        put(a+0x144, "I", b if duration is not None else 0)
        put(b+0x2E, "B", duration or 0)
        run(0x1502FD70, a)
        expected = old
        if override and not blocked:
            expected = 2
        elif old != 255 and duration != 255:
            expected = max(old, duration*30) & 255 if duration else 3
        assert get(0xD2046, "3B") == (0x55, expected, 0xAA)

    def helper(machine, address, size, unused):
        assert calls.pop(0) == address
        if address == 0x150A3A70:
            assert machine.reg_read(reg.UC_MIPS_REG_A0) == 3
            assert machine.reg_read(reg.UC_MIPS_REG_A1) == 0xFFFFFFFE
            machine.reg_write(reg.UC_MIPS_REG_V0, count)

    for pc in (0x1510F800, 0x150A3A70):
        put(pc, "II", 0x03E00008, 0)
        cpu.hook_add(UC_HOOK_CODE, helper, begin=pc, end=pc)
    put(0xDBE3C, "I", c)
    put(0xDBE5C, "I", c+128)
    put(0x98D40, "f", 10000)
    heights = (7, -2, 3.5, 3.5)
    for i, value in enumerate(heights):
        put(0xD3300+16*i, "iII", int(value*256), c+12*i, 1)
        put(c+128+4*i, "I", 0x9000+i)
        for j in range(3):
            pointer = c+256+128*i+32*j
            put(c+12*i+4*j, "I", pointer)
            put(pointer+16, "3h", -i, j, 50+i+j)
    for queries, (count, y, limit, flags) in enumerate(itertools.product(
            range(5), (-4, -2, 0, 3.5, 5, 8), (-3, 0, 3.5, 6, 8), (0, 2, 255)), 1):
        put(a, "3f", 3.75, y, -2.25)
        before = bytearray([0xA5]*36)
        before[28] = flags
        cpu.mem_write(b, bytes(before))
        calls = [0x1510F800, 0x150A3A70] if limit >= y else []
        answer = run(0x15044ED0, a, struct.unpack(">I", struct.pack(">f", limit))[0], b)
        assert not calls
        found = min(((h, i) for i, h in enumerate(heights[:count]) if limit >= y and h >= y), default=None)
        if found:
            h, i = found
            struct.pack_into(">f", before, 0, h)
            for j in range(3):
                struct.pack_into(">3h", before, 4+6*j, -i, j, 50+i+j)
            struct.pack_into(">IBB", before, 24, 0x9000+i, flags | (7 if h <= limit else 5), 1)
            struct.pack_into(">I", before, 32, 0)
        else:
            if limit >= y:
                struct.pack_into(">f", before, 0, 10000)
            before[28] &= ~2
        assert answer == int(bool(found and found[0] <= limit))
        assert cpu.mem_read(b, 36) == before, (count, y, limit, flags)
    print(queries, "queries,", timers, "timer cases,", quads, "quad cases")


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
    print("268 instructions, 26 relocations")
