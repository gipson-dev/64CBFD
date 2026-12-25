#!/usr/bin/env python3
"""Verify particle, view quad, player effect and motion ring callbacks."""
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
    "build/src/game/generated_193E50.c.o": [("func_15166B50", 536, 7)],
    "build/src/game_169510.c.o": [("func_15140410", 668, 3)],
    "build/src/game/generated_205C90.c.o": [("func_151D8868", 444, 18)],
    "build/src/game/generated_105FC0.c.o": [("func_150D8E4C", 352, 5)],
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

    def hook(uc, pc, size, unused):
        x, y, z, w = [uc.reg_read(reg.UC_MIPS_REG_A0+i) for i in range(4)]
        sp = uc.reg_read(reg.UC_MIPS_REG_SP) & 0x1fffffff
        calls.append(pc)
        if pc == integrate:
            assert y == x+12 and z == 0x3fc00000
            visited.append((x-b)//36)
            put(x, "f", 42)
        elif pc == matrix:
            assert y == a+16+64*len(emitted)
        elif pc == point:
            assert (y, z, w) == (0xc3c80000, 0x41200000, 0)
            for addr, value in zip(get(sp+16, "3I"), (8.75, -7.5, 12.25)):
                put(addr & 0x1fffffff, "f", value)
        elif pc == rng:
            uc.reg_write(reg.UC_MIPS_REG_V0, 255+len(emitted))
        elif pc == emit:
            assert (y, z, w) == (0, 0, 0xffffffff)
            assert get(sp+16, "II") == (17, 255)
            pkt = x & 0x1fffffff
            assert get(pkt, "IIIhh",) == (b, 0, 4, 0, 85+((255+len(emitted))&127))
            assert get(pkt+16, "6h") == (8, -7, 12, 0, 0, 0)
            assert get(pkt+31, "B5h",) == (5, 0, 0, int(scale*4000), int(scale*4000), 512)
            assert get(pkt+42, "6B") == (0, 0, 255, 255, 255, 255)
            assert get(pkt+52, "H") == (0,)
            for i in (28, 29, 30, 48, 49, 50, 51, 54, 55):
                assert get(pkt+i, "B") == (seed,)
            emitted.append(pkt)
        elif pc == release:
            assert x == a
        uc.reg_write(reg.UC_MIPS_REG_PC, uc.reg_read(reg.UC_MIPS_REG_RA))

    integrate, matrix, point = 0x150D8D84, 0x151EFEB8, 0x150A7960
    rng, emit, release = 0x150ADA20, 0x15167D84, 0x1516972C
    for addr in (integrate, matrix, point, rng, emit, release):
        cpu.hook_add(UC_HOOK_CODE, hook, begin=addr, end=addr)
    count = 0
    for timer, scale, seed in itertools.product(range(256), (0.25, -2.75), (0, 0xa5)):
        calls, emitted = [], []
        cpu.mem_write(0x17ff00, bytes([seed])*256)
        put(a+208, "B", timer)
        put(a+216, "f", scale)
        put(a+12, "B", 17)
        put(a+1, "B", 255)
        put(0x8ca4c, "I", b)
        run(0x15166B50, a)
        assert get(a+208, "B") == ((timer-1)&255,)
        assert calls == {1: [release], 6: [matrix, point, rng, emit]*3}.get(timer, [])
        count += 1
    for active, flag, head, end, time, link in itertools.product(
            (-1, 0, 1, 2), (0, 8), range(4), range(4), (59, 60, 127), range(3)):
        calls, visited = [], []
        put(a+0x94, "II", b, c)
        put(a+0x1e, "H", flag)
        put(a+0x25, "B", 4)
        put(a+0x2c, "bbb", active, head, end)
        put(a+0x54, "fff", 9, 9, 9)
        for i in range(4):
            put(b+36*i, "fff", i, 2, 3)
        put(c, "I", c+256 if link else 0)
        put(c+256+0x31c, "I", c+2048 if link==2 else 0)
        put(c+2048+0x1aa, "h", 2)
        put(c+77, "b", time)
        put(0xBE9A4, "f", 1.5)
        put(0xBE9E4, "I", 1)
        skip = active < 2 and flag != 0
        assert run(0x150D8E4C, a) == int(not skip)
        expected = [] if skip else [(end-i-1)%4 for i in range((end-head)%4)]
        assert visited == expected
        xyz = (head if not expected else 42, 2, 3) if active>0 else (0, 0, 0)
        assert get(a+0x54, "fff") == ((9, 9, 9) if skip else xyz)
        assert get(c+77, "b") == (time if skip else {59:60, 60:0, 127:-128}[time],)
        assert get(c+2048+0x1aa, "h") == (2+int(not skip and time==60 and link==2),)
        count += 1
    sys.path.insert(0, str(HERE.parent))
    from tools.tests import test_game_basis_quad_builder_match as quad
    from tools.tests import test_game_record_player_registration_match as player
    words = list(struct.unpack_from(">167I", text, 0x140410))
    for view, fresh, success, mutate, out, (u, v), phase in itertools.product(
            (0, 1, 3, 0x8000, 0xffff, 0x12340002), (0, 1, 255), (False, True),
            (False, True), quad.OUTPUTS, quad.LAYOUTS, (0, 8)):
        memory = quad.memory_case(view)
        first = out if success else 0
        expected, value = quad.reference(memory, view, u, v, first, fresh, mutate)
        m = quad.BasisOracle(words, memory, view, u, v, first, fresh, mutate, phase).run()
        assert quad.external(m.memory) == quad.external(expected)
        assert m.r[2] == value and m.copies == (2 if success and fresh else 0)
        count += 1
    words = list(struct.unpack_from(">111I", text, 0x1D8868))
    check = player.GameRecordPlayerRegistrationTests().compare
    for mask, limit, mode, phase in itertools.product(range(16), (-1, 0, 3), range(7), (0, 8)):
        check(player.fixture(mask, limit), config=player.settings(mode=mode), phase=phase, words=words)
        count += 1
    for mask, key in itertools.product(range(256), ("pred", "good", "bad", "allocation")):
        config = player.settings(**{key: 0xffffffff if key=="bad" else 0})
        check(player.fixture(mask), config=config, words=words)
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
    print("500 words, 33 relocations")
