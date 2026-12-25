#!/usr/bin/env python3
"""Verify actor emission, composite burst, heading trail, column and camera."""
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
    "build/src/game/generated_DC6B0.c.o": [("func_150B0348", 708, 26)],
    "build/src/game/generated_124920.c.o": [("func_150F85A0", 684, 12)],
    "build/src/game/generated_1C1150.c.o": [("func_151945CC", 456, 18)],
    "build/src/game_40490.c.o": [("func_15013778", 500, 11)],
    "build/src/game/generated_FE9E0.c.o": [("func_150D1530", 732, 13)],
}


def emission_inputs(data, module):
    inputs = {}
    for i, name in enumerate(module.GLOBALS):
        offset = module.SYMBOLS[name]-0x80082B20
        inputs[name] = data[offset:offset+(20 if i<2 else 4)]
    return inputs


def column_inputs(data, module):
    return {f"D_{p:08X}": struct.unpack_from(">I", data, p-0x80082B20)[0] for p in module.COEFS}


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
    from unittest.mock import patch
    from tools.tests import game_actor_emission_pair_150b0348_match_guest as emission
    from tools.tests import game_record_column_effect_15013778_reference as column
    from tools.tests import game_source_heading_trail_151945cc_guest as trail
    from tools.tests import test_game_composite_burst_callback as burst
    count = 0
    words = list(struct.unpack_from(">177I", text, 0xB0348))
    with patch.object(emission, "globals_bytes", lambda: emission_inputs(data, emission)):
        for case in emission.cases():
            emission.Machine(words, case).run().verify()
            count += 1
    words = struct.unpack_from(">171I", text, 0xF85A0)
    for pos, first, second in itertools.product(
            ((0., -50., 0.), (1.25, -50.5, -7.75), (65535., 0., -65535.)),
            (0, 8, 9, 0xffffffff), (0, 30, 31, 0xffffffff)):
        coords, packet = burst.BurstGuest([0., 0., 0.]).submit(words, 0x1505BD94, pos, (first, second))
        xyz = (pos[0], pos[1]+50., pos[2])
        assert coords == [int(v)&0xffffffff for v in xyz]
        assert packet[:11] == [8, 12, *map(burst.bits, xyz), *burst.COEFFICIENTS, burst.bits(15.), burst.bits(30.)]
        count += 1
    words = list(struct.unpack_from(">114I", text, 0x1945CC))
    for i, low in itertools.product(range(256), (0, 1, 255)):
        trail.check(words, trail.Case(heading=(i<<8)|low, seed=i%7))
        count += 1
    for k, value, mode, phase in itertools.product((0, 1, 98, 99), (0, 1, 2, 255), (0, 1, 7, 15), (0, 8)):
        trail.check(words, trail.Case(kind=k, category=value, mode=mode, phase=phase, alias=mode&1))
        count += 1
    words = list(struct.unpack_from(">125I", text, 0x13778))
    with patch.object(column, "calibration", lambda: column_inputs(data, column)):
        for case in column.cases():
            model = column.Semantics(case)
            try:
                model.run()
                fault = None
            except column.MemoryBoundary as exc:
                fault = exc.args
            m = column.Oracle(words, case)
            assert column.finish(m) == fault
            assert (column.public(m.memory), m.calls, m.observed) == (column.public(model.m), model.calls, model.observed)
            if fault is None:
                assert m.r[2] == 1 and m.r[16:24] == m.initial_gpr[16:24]
            count += 1

    request, reset, buttons = 0x15123934, 0x151239CC, 0x1509BE40
    def helper(uc, pc, size, unused):
        x, y, z, w = [uc.reg_read(reg.UC_MIPS_REG_A0+i) for i in range(4)]
        sp = uc.reg_read(reg.UC_MIPS_REG_SP) & 0x1fffffff
        calls.append(pc)
        result = accepted
        if pc == request:
            assert (x, y, z, w) == (a, 8, 0, 17) and get(sp+16, "I") == (3,)
        elif pc == reset:
            assert (x, y) == (a, 3)
        elif x == 1:
            assert (y, z, w) == (0x4039, 6, 0x9000)
            result = extra
        else:
            assert (x, y, z) == (4 if special else 5, 0x2002, 0xac)
            assert (w, *get(sp+16, "I"*(x-1))) == ((0x4027, 0x4035, 0x4036, 0x4037) if special
                                                   else (0x400a, 0x400b, 0x400c, 0x400d, 0x400e))
            result = active
        uc.reg_write(reg.UC_MIPS_REG_V0, result)
        uc.reg_write(reg.UC_MIPS_REG_PC, uc.reg_read(reg.UC_MIPS_REG_RA))

    for addr in (request, reset, buttons):
        cpu.hook_add(UC_HOOK_CODE, helper, begin=addr, end=addr)
    for mode, speed, special, accepted, active, extra, flag in itertools.product(
            range(3), (-10., 0., 13., 170., 180.), *([range(2)]*5)):
        calls = []
        cpu.mem_write(a, bytes(0x600))
        put(a+44, "I", 64 if mode==2 else 0)
        put(a+0x5f0, "I", 128 if mode else 0)
        put(a+0x3d0, "I", b)
        put(a+0x134, "I", 17)
        put(a+0x23c, "BB", flag, 2)
        initial = 0x10001006 if flag else 6
        put(a+0x84, "I", initial)
        put(a+0x190, "f", 17)
        put(a+0x1a4, "ff", 13, 13)
        put(b+60, "f", speed)
        put(b+129, "B", flag)
        put(0xBE9F0, "I", 50 if special else 0)
        put(0xA08D0, "ff", 0.125, 4.)
        run(0x150D1530, a)
        expected = ([request, buttons] if mode else [reset]) + [buttons]*special
        assert calls == ([] if mode==2 else expected)
        flags, angle, distance = initial, 17, 13
        if mode==1:
            s = min(170., max(0., speed))*0.125
            distance = 4*s+10
            assert get(a+0x374, "f") == (280-194*s,)
            assert get(a+0x348, "ff") == (75+34*s,)*2
            if accepted:
                flags = (flags|0x1300080)&~6
                assert get(a+0x1b4, "H") == (1,) and get(a+0x1e0, "H") == (2,)
            if active:
                flags |= 0x10000000
            else:
                flags &= ~0x10000000
                angle = -30 if flag else 123
        elif mode==0 and accepted:
            angle = distance = 0
        if mode!=2 and special:
            flags = (flags|0x1000) if extra else (flags&~0x1000)
        assert get(a+0x84, "I") == (flags,) and get(a+0x190, "f") == (angle,)
        assert get(a+0x1a4, "ff") == (distance, distance)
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
    print("770 words, 80 relocations")
