#!/usr/bin/env python3
"""Verify curve sampling, joint point pairs, attachment rays and intro records."""
from pathlib import Path
import runpy
import itertools
import subprocess
import struct
import sys

from unicorn import Uc, UC_ARCH_MIPS, UC_MODE_BIG_ENDIAN, UC_MODE_MIPS32, UC_HOOK_CODE
from unicorn import mips_const as reg

HERE = Path(__file__).resolve().parent
GAME = HERE.parent / "conker"
sys.path.insert(0, str(HERE))
from verify_ido_slots import check_compiler

TARGETS = {
    "build/src/game/generated_1D92F0.c.o": [("func_151AE2BC", 236, 0)],
    "build/src/game/generated_200930.c.o": [("func_151D5714", 228, 2), ("func_151D5174", 448, 2)],
    "build/src/game_3DC30.c.o": [("func_15010880", 336, 12)],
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

    sys.path.insert(0, str(HERE.parent))
    from tools.tests import game_intro_init_15010880_guest as intro
    from tools.tests import game_actor_pair_transform_oracle as pair
    from tools.tests import game_curve_progress_151ae2bc_oracle as curve

    count = 0
    words = list(struct.unpack_from(">84I", text, 0x10880))
    for args in itertools.product((0, 0x7fffffff, 0xfffffff0, 0x81234567),
                                  (0, 64), (0, 1), (0, 1), range(4), (0, 8)):
        case = intro.Case(*args)
        initial = intro.fixture(case)
        wanted, calls = intro.reference(initial, case)
        m = intro.Machine(words, initial, case).run()
        assert intro.public(m.memory) == wanted and m.calls == calls
        count += 1
    words = list(struct.unpack_from(">57I", text, 0x1D5714))
    for case in pair.cases():
        pair.check(pair.Oracle(words, pair.fixture(case), case).run(), case)
        count += 1
    words = list(struct.unpack_from(">59I", text, 0x1AE2BC))
    for case in curve.cases():
        initial = curve.fixture(case)
        wanted = curve.reference(initial, case)
        m = curve.Oracle(words, initial, case)
        m.run()
        assert m.memory == wanted
        assert m.r[16:24] == m.before[16:24] and m.r[28:31] == m.before[28:31]
        assert m.f[20:] == m.before_f[20:]
        count += 1

    def cross(uc, pc, size, unused):
        x, y, z = [uc.reg_read(reg.UC_MIPS_REG_A0+i) & 0x1fffffff for i in range(3)]
        ax, ay, az = get(x, "fff")
        bx, by, bz = get(y, "fff")
        put(z, "fff", ay*bz-az*by, az*bx-ax*bz, ax*by-ay*bx)
        calls.append(pc)
        uc.reg_write(reg.UC_MIPS_REG_PC, uc.reg_read(reg.UC_MIPS_REG_RA))

    cpu.hook_add(UC_HOOK_CODE, cross, begin=0x151450B4, end=0x151450B4)
    for matrix, state, mode, alt, scale in itertools.product(
            (0, c), (0, b), range(4), (0, c+128), (-2., 0.5, 1.)):
        calls = []
        put(a+0x1D4, "I", matrix)
        put(a+0x31C, "I", state)
        put(b+0x198, "B", mode)
        put(b+0x84, "I", 0x01010101 if mode==3 else 0)
        put(b+0x130, "6f", scale, 2, 3, 4, 5, 6)
        for i, xyz in enumerate(((8, 9, 10), (1, 0, 0), (0, 1, 0), (0, -1, 0))):
            put(c+i*16, "fff", *xyz)
        put(c+128, "fff", 12, 13, 14)
        put(c+96, "II", 1, 1)
        put(0x180010, "6I", c+48, c+64, c+80, c+96, c+100, alt)
        run(0x151D5174, a, c, c+16, c+32)
        if matrix and state and mode in (2, 3):
            assert len(calls) == 2
            assert get(c+96, "II") == (c+64, c+80)
            t = (8 if alt else 4)/scale
            assert get(c+64, "fff") == (12 if alt else 8, 5+2*t, 6+3*t)
            assert get(c+80, "fff") == (scale, 2, 3)
        else:
            assert not calls and get(c+96, "II") == (0, 0)
        count += 1
    print(count, "cases")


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
    print("312 words, 16 relocations")
