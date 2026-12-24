#!/usr/bin/env python3
"""Compare actor floor and wall responses at the four retail call sites."""
import itertools
from pathlib import Path
import struct
import subprocess
import sys
import tempfile

from unicorn import Uc, UC_ARCH_MIPS, UC_HOOK_CODE, UC_MODE_BIG_ENDIAN, UC_MODE_MIPS32
from unicorn import mips_const as reg

GAME = Path(__file__).resolve().parents[1] / "conker"
sys.path.insert(0, str(GAME.parent))
from tools.pad_generated_object import parse_object

ENTRY, SP, ACTOR = 0x15058898, 0x801F0000, 0x80110000
SITES = (0x150541A4, 0x150554F4, 0x150591E4, 0x150C32C8)
CHANNEL, CACHE, FLOOR, WATER = 0x1502178C, 0x150A3FC4, 0x1510E8BC, 0x1510F648
WALL, IMPACT, ANGLE, TARGET, EVENT, FALL = (0x15044380, 0x150B9ED0, 0x1505A630,
                                           0x1505DADC, 0x1506E5FC, 0x1507BB28)


def pack(fmt, *values):
    return struct.pack(">" + fmt, *values)


def compile_raw(source, name, size):
    with tempfile.TemporaryDirectory(dir=GAME / "build") as temp:
        obj = Path(temp).relative_to(GAME) / "unit.o"
        flags = """
            -c -32 -G 0 -Xfullwarn -Xcpluscomm -signed -nostdinc -non_shared
            -Wab,-r4300_mul -D_LANGUAGE_C -D_FINALROM -DF3DEX_GBI_2 -D_MIPS_SZLONG=32
            -woff 649,838 -I . -I include -I include/2.0L -I include/2.0L/PR
            -I include/libc -I src/libultra/os -I src/libultra/audio -I src/libultra/io
            -O2 -g3 -mips2 -o32
        """.split()
        subprocess.run(["../ido/ido5.3_recomp/cc", *flags, "-o", obj, source.relative_to(GAME)],
                       cwd=GAME, check=True)
        text, functions, refs = parse_object(GAME / obj)
    fn = functions[name]
    start = fn["value"]
    assert fn["size"] == size
    code = bytearray(text[start:start+size])
    count = 0
    for offset in range(0, size, 4):
        for kind, name in refs.get(start+offset, []):
            address = int(name.split("_")[1], 16)
            word = int.from_bytes(code[offset:offset+4], "big")
            assert not word & 0xFFFF
            if kind == "R_MIPS_26":
                assert word == 0x0C000000
                word |= (address >> 2) & 0x3FFFFFF
            elif kind == "R_MIPS_HI16":
                word |= (address + 32768) >> 16
            else:
                assert kind == "R_MIPS_LO16"
                word |= address & 65535
            code[offset:offset+4] = pack("I", word)
            count += 1
    assert count == 36
    return bytes(code)


def exercise(image, code):
    cpu = Uc(UC_ARCH_MIPS, UC_MODE_BIG_ENDIAN | UC_MODE_MIPS32)
    cpu.mem_map(0, 0x200000)
    cpu.mem_map(0x15000000, 0x200000)
    cpu.mem_write(0x15000000, image[0x2D4B0:0x2275E0])
    cpu.mem_write(0x82B20, image[0x2275E0:0x255880])
    cpu.mem_write(ENTRY, code)

    def write(ptr, data):
        cpu.mem_write(ptr & 0x1FFFFFFF, data)

    def read(ptr, size):
        return bytes(cpu.mem_read(ptr & 0x1FFFFFFF, size))

    def word(ptr):
        return int.from_bytes(read(ptr, 4), "big")

    def hook(cpu, pc, size, user):
        a0, a1, a2, a3 = [cpu.reg_read(r) for r in (reg.UC_MIPS_REG_A0, reg.UC_MIPS_REG_A1,
                                                    reg.UC_MIPS_REG_A2, reg.UC_MIPS_REG_A3)]
        stack = cpu.reg_read(reg.UC_MIPS_REG_SP)
        assert stack == SP - 0x80
        calls.append(pc)
        if pc == CHANNEL:
            assert (a0, a1, a2) == (ACTOR, 0, 0xFFFFFFFF)
        elif pc == CACHE:
            assert a3 == ACTOR+0x18C and word(stack+16) == SP-4
            hit = cache == 1 or (cache == 2 and calls.count(CACHE) == 1)
            if hit:
                write(SP-4, pack("f", height))
            cpu.reg_write(reg.UC_MIPS_REG_V0, int(hit))
        elif pc == FLOOR:
            assert (a0, a1, a2) == (ACTOR+0x188, ACTOR+0x18C, SP-4)
            assert read(stack+36, 4) == pack("f", 12)
            assert word(stack+44) == ACTOR
            assert word(stack+56) == flags & 0x4000000
            surfaces.append((a3, read(stack+16, 44)))
            write(a2, pack("f", height))
        elif pc == WATER:
            cpu.reg_write(reg.UC_MIPS_REG_F0, 0x42000000)
        elif pc == WALL:
            assert a3 == ACTOR and word(stack+16) == 1 and not word(stack+20)
            assert read(0x800CBDD3, 1) == bytes([int(kind in (27, 126))])
            if moved:
                write(ACTOR+20, pack("f", 19))
        elif pc == ANGLE:
            cpu.reg_write(reg.UC_MIPS_REG_V0, 0x3456)
        elif pc == TARGET:
            assert a0 == ACTOR and a2 == 0 and a3 == 255 and word(stack+16) == 20
            write(a1, pack("H", 0x1122))
            cpu.reg_write(reg.UC_MIPS_REG_V0, 3 if cache else 255)
        elif pc == FALL:
            assert (a0, a1) == (0, 9)
            cpu.reg_write(reg.UC_MIPS_REG_V0, 0x80130000)
        elif pc == EVENT:
            assert word(0x800D1580) == 0x01234567
        elif pc == IMPACT:
            assert a0 == ACTOR and a3 == 255 and not word(stack+16)
        cpu.reg_write(reg.UC_MIPS_REG_PC, cpu.reg_read(reg.UC_MIPS_REG_RA))

    for pc in (CHANNEL, CACHE, FLOOR, WATER, WALL, IMPACT, ANGLE, TARGET, EVENT, FALL):
        cpu.hook_add(UC_HOOK_CODE, hook, begin=pc, end=pc)
    results = []
    scenarios = ((0, 0, 0), (0x8000, 0, 7), (0x8000, 0, 2), (0x200000, 0, 0),
                 (4, 0, 12), (0x1004, 0, 27), (0x100E, 0, 126), (0x400100E, 0, 12),
                 (0x1008, 100, 1), (0x1006, 101, 154), (0x1006, 101, 1))
    for site, scenario, state, cache, mode in itertools.product(SITES, scenarios, (4, 33, 38, 8),
                                                               (0, 1, 2), range(10)):
        flags, owner, kind = scenario
        calls, surfaces = [], []
        moved = mode != 1
        height = 12 if mode in (0, 6, 8, 9) else (-30 if mode in (3, 4) else 13)
        write(ACTOR, bytes(812))
        write(ACTOR, pack("IBB", state, kind, kind))
        write(ACTOR+20, pack("9f", 1, 2, 3, 4, 5, int(mode == 8),
                             2 if mode == 6 else 1, 12, 7 if mode == 9 else 3))
        write(ACTOR+60, pack("f", 10))
        write(ACTOR+0x76, pack("H", 100))
        write(ACTOR+0xF8, pack("I", flags))
        write(ACTOR+0x103, bytes([int(mode != 5), int(mode == 4)]))
        write(ACTOR+0x127, bytes([255 if mode == 0 or mode >= 6 else 0]))
        write(ACTOR+0x13C, bytes([owner, int(mode == 2)]))
        write(ACTOR+0x180, pack("f", 20))
        write(ACTOR+0x224, pack("h", -23))
        write(ACTOR+0x24E, bytes([17]))
        write(ACTOR+0x255, bytes([9, 2 if mode != 7 else 1]))
        write(ACTOR+0x2CC, pack("I", 0x01234567))
        write(0x800CC3C8, pack("I", 6))
        write(0x800CC3C8+812, pack("I", 0))
        write(0x800CBDD3, bytes(1))
        write(0x800D1580, bytes(4))
        cpu.reg_write(reg.UC_MIPS_REG_SP, SP)
        cpu.reg_write(reg.UC_MIPS_REG_S0, ACTOR)
        cpu.reg_write(reg.UC_MIPS_REG_A0, ACTOR)
        cpu.emu_start(site, site+8, count=1000)
        assert cpu.reg_read(reg.UC_MIPS_REG_PC) == site+8
        assert cpu.reg_read(reg.UC_MIPS_REG_SP) == SP and cpu.reg_read(reg.UC_MIPS_REG_S0) == ACTOR
        assert calls[0] == CHANNEL and not read(0x800CBDD3, 1)[0]
        if flags & 0x8000:
            assert read(ACTOR+40, 4) == pack("f", kind != 7)
        elif flags & 0x200000:
            assert read(ACTOR+0x180, 4) == pack("f", -23)
        else:
            wall = (owner == 100 or (flags & 4 and (not owner or kind == 154))) and mode not in (0, 2)
            assert (WALL in calls) == bool(wall)
            assert (FALL in calls) == (mode == 3)
            assert bool(word(ACTOR+0xF4) & 0x10000) == bool(wall and moved)
            assert (ANGLE in calls) == bool(wall and moved and flags & 0x1000)
            assert read(ACTOR+0x180, 4) == pack("f", 20 if mode == 3 else height)
        results.append((calls, surfaces, read(ACTOR, 812), word(0x800D1580)))
    return results


def main():
    if not __debug__:
        raise SystemExit("Enable Python assertions")
    raw = compile_raw(GAME / "src/game_83300.c", "func_15058898", 388*4)
    retail = (GAME / "conker.us.bin").read_bytes()
    linked = (GAME / "build/conker.us.bin").read_bytes()
    offset = ENTRY - 0x15000000 + 0x2D4B0
    code = retail[offset:offset+387*4]
    assert code == linked[offset:offset+387*4]
    expected = exercise(retail, code)
    assert len(expected) == 5280
    assert exercise(retail, raw) == expected
    assert exercise(linked, code) == expected
    # Flip the wall flag mask, the cached-floor bit and the fall distance shift.
    for index, mask in ((129, 4), (314, 2), (363, 0x40)):
        changed = bytearray(raw)
        changed[4*index+3] ^= mask
        try:
            if exercise(retail, bytes(changed)) != expected:
                continue
        except AssertionError:
            continue
        raise AssertionError(f"Undetected mutation at word {index}")
    print(len(expected), "floor and wall cases each for retail, raw IDO and linked")


if __name__ == "__main__":
    main()
