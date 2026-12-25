#!/usr/bin/env python3
"""Verify seven Game callbacks, constructors and display-list routines."""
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
    "build/src/game_A28B0.c.o": [("func_15076768", 140, 9)],
    "build/src/game_16EE20.c.o": [("func_15142FBC", 136, 6)],
    "build/src/game/generated_142560.c.o": [("func_1511C548", 240, 10)],
    "build/src/game/generated_179F30.c.o": [("func_1514DAA4", 116, 3)],
    "build/src/game_40490.c.o": [("func_15013000", 180, 12)],
    "build/src/game/generated_F2820.c.o": [("func_150C5370", 192, 3)],
    "build/src/game/generated_200930.c.o": [("func_151D3E6C", 168, 3)],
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

    def fp(value):
        return struct.unpack(">I", struct.pack(">f", value))[0]

    def hook(uc, pc, size, unused):
        x, y, z, w = [uc.reg_read(reg.UC_MIPS_REG_A0+i) for i in range(4)]
        sp = uc.reg_read(reg.UC_MIPS_REG_SP) & 0x1fffffff
        calls.append(pc)
        result = 0
        if pc == 0x15197A7C:
            assert x == a
        elif pc == 0x1504715C:
            assert y == a
            put(x & 0x1fffffff, "I", 19)
        elif pc == 0x1514B364:
            assert get(x & 0x1fffffff, "fff") == (11., -390., 13.)
            assert get(y & 0x1fffffff, "I") == (19,) and (z, w) == (255, 0)
        elif pc in (0x15047D60, 0x15144B68):
            value = uc.reg_read(reg.UC_MIPS_REG_F12)
            phases.append(value)
            uc.reg_write(reg.UC_MIPS_REG_F0, value)
        elif pc == 0x15158BD0:
            assert (x, y, z) == (a, 1, 8)
            result = target
        elif pc == 0x10022EC0:
            uc.mem_write(x, bytes(uc.mem_read(y & 0x1fffffff, z)))
            result = x
        elif pc == 0x1514EC1C:
            assert (x, y, z) == (c, a, 19)
        elif pc == 0x15167A68:
            assert (x, y, z, w) == (70, 0, (extra+200)&0xffffffff, 1)
            assert get(sp+16, "II") == (255, 1)
            result = target
        elif pc == 0x15143E64:
            assert get(x & 0x1fffffff, "fff") == (3., -4., 0.)
            uc.reg_write(reg.UC_MIPS_REG_F0, fp(5))
        elif pc == 0x1505D1C4:
            assert (uc.reg_read(reg.UC_MIPS_REG_F12), uc.reg_read(reg.UC_MIPS_REG_F14), z, w) == (fp(5), fp(3), fp(8), 9)
            assert get(sp+16, "4I") == (index, (2-offset)&65535, 0, 0)
            result = 73
        elif pc == callback:
            visited.append(x)
            if shorten:
                put(0xD3094, "I", 1)
        uc.reg_write(reg.UC_MIPS_REG_V0, result)
        uc.reg_write(reg.UC_MIPS_REG_PC, uc.reg_read(reg.UC_MIPS_REG_RA))

    callback = 0x15001200
    for addr in (0x15197A7C, 0x1504715C, 0x1514B364, 0x15047D60, 0x15144B68,
                 0x15158BD0, 0x10022EC0, 0x1514EC1C, 0x15167A68, 0x15143E64,
                 0x1505D1C4, callback):
        cpu.hook_add(UC_HOOK_CODE, hook, begin=addr, end=addr)
    for mode in range(256):
        calls = []
        put(0xD154C, "I", a)
        put(0xD1890, "B", mode)
        put(a+20, "fff", 11, 12, 13)
        run(0x15076768)
        assert calls == {0: [0x15197A7C], 1: [0x1504715C, 0x1514B364]}.get(mode, [])
    for flag, high, low in itertools.product((0, 1, 2, 255), (0, 1, 0xFF123456), (0, 0xffffffff)):
        put(0xDD218, "II", 1, 0)
        put(b, "B", flag)
        end = run(0x15142FBC, a, high, low, b)
        changed = (high, low) != (1, 0)
        sync = changed and flag == 1
        assert end == a + 8*(changed+sync)
        assert get(b, "B") == (0 if sync else flag,)
        if sync:
            assert get(a, "II") == (0xE7000000, 0)
        if changed:
            assert get(end-8, "II") == (0xef00000f | (high & 0xffffff), low)
        assert get(0xDD218, "II") == (high, low)
    for u, v, tick in itertools.product((-1., 0., 0.5), (-0.5, 0., 1.), (0., 1., 2.)):
        phases = []
        put(a+128, "ff", u, v)
        put(0xA31EC, "ff", 1, -2)
        put(0xBE9A4, "f", tick)
        run(0x1511C548, a)
        assert phases == list(map(fp, (u, v, u+tick, v-2*tick)))
        assert (get(a, "f")[0], get(a+8, "f")[0]) == ((7.5, 8.) if v==tick==0 else (u*16, v*16))
    for target in (0, c):
        calls = []
        put(a+0x94, "I", 8)
        put(c+0x58, "II", 7, 9)
        run(0x1514DAA4, a)
        assert calls == [0x15158BD0] + ([0x10022EC0, 0x1514EC1C] if target else [])
        assert get(a+0x94, "I") == (10,)
        assert get(c+0x58, "II") == ((0, 0) if target else (7, 9))
        for extra in (0, 17, 0xffffffff):
            put(a, "6f3I", 5, 2, 7, 2, 6, 7, 1, 2, 3)
            assert run(0x150C5370, a, extra) == target
            if target:
                assert cpu.mem_read(c+24, 36) == cpu.mem_read(a, 36)
                assert get(c+16, "II") == (1, 0) and get(c+192, "f") == (5.,)
    for shorten, count in itertools.product((False, True), range(4)):
        visited = []
        put(0xD3094, "II", count, a)
        put(0x82E30, "II", callback, 0)
        put(0x82E30+63*4, "I", callback)
        for i, kind in enumerate((3, 4, 255)):
            put(a+52*i+21, "B", kind)
        put(0xDCDC4, "I", 18)
        put(0xDCD90, "f", 8)
        run(0x15013000)
        assert visited == ([a] if count else []) + ([a+104] if count==3 and not shorten else [])
        assert get(0xDCDC4, "I") == get(0xDCD90, "I") == (0,)
    for index, offset in itertools.product((0, 1, 24), (0, 3, -5, 32767)):
        actor = 0x800CC2D0+index*812
        put((actor & 0x1fffffff)+0x76, "H", 2)
        put((actor & 0x1fffffff)+0x31C, "I", c if offset else 0)
        put(c+0x12, "h", offset)
        put(a, "fff", 3, 2, 7)
        put(b, "fff", 7, 4, 9)
        assert run(0x151D3E6C, actor, a, b, 9) == 73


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
    print("293 words, 46 relocations, 335 calls per image")
