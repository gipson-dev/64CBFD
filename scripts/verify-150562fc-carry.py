#!/usr/bin/env python3
"""Compare carrier updates at the three retail call sites."""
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

ENTRY, SP, ACTOR = 0x150562FC, 0x801F0000, 0x80110000
SITES = (0x150526F8, 0x150B1A94, 0x150C367C)
COPY, TURN, PROJECT, PLAY = 0x150649A0, 0x150599C8, 0x1505A184, 0x1505E650
HEADER, TABLE, MODEL = 0x80140008, 0x80141000, 0x80142000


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
    assert count == 23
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
        assert stack == SP - 0x88
        if pc == COPY:
            assert (a0, a1) == (slot, 7)
            calls.append((pc, a0, a1))
        elif pc == TURN:
            assert (a0, a1, a2) == (ACTOR, 16, 0x1200)
            calls.append((pc, a2))
        elif pc == PROJECT:
            assert (a0, a2) == (0xF100, 0)
            calls.append((pc, a1))
            for ptr, value in zip((a3, word(stack+16), word(stack+20)), (8, -6, 2)):
                write(ptr, pack("f", value))
        else:
            assert a0 == ACTOR and read(stack+16, 12) == bytes(12)
            calls.append((pc, a1, a2, a3))
        cpu.reg_write(reg.UC_MIPS_REG_PC, cpu.reg_read(reg.UC_MIPS_REG_RA))

    for pc in (COPY, TURN, PROJECT, PLAY):
        cpu.hook_add(UC_HOOK_CODE, hook, begin=pc, end=pc)
    write(HEADER-8, pack("II", TABLE, 96))
    write(0x800C3E78, b"\x07")
    write(0x800BE9A0, b"\x01")
    clips = [(87, 0x114), (87, 0x116), (87, 0x117), (140, 0x1A6), (140, 0x1A7),
             (168, 0x1B0), (169, 0x1B1), (94, 0x286), (94, 0x27E), (14, 0), (19, 0), (3, 0)]
    results = []
    # Execute the actual row lookup. Index zero is a decoy.
    for site, (kind, clip), timer, mode, alt in itertools.product(
            SITES, clips, (5, 6, 8, 9, 12, 13, 18, 19, 20, 29, 30), range(5), range(2)):
        slot = 1 + alt
        owner = 0x800CC2D0 + 812*slot
        write(ACTOR, bytes(812))
        write(owner, bytes(812))
        write(0x800BE9B4, bytes([alt]))
        write(0x800D1588 + kind*4, pack("I", HEADER))
        for i, key in enumerate((0, 13, 36, 57)):
            write(TABLE+i*24, bytes([key]))
            for j in range(3):
                value = 0 if mode == 2 and j == 1 else 100*i+j
                write(TABLE+i*24+10+j*4, pack("HBB", value, 200+j, 0))
        write(owner, pack("I", (0, 1, 1, 21, 0)[mode]))
        write(owner+0xAD, bytes([int(mode in (1, 2))]))
        write(owner+0x14, pack("fff", 90, 80, 70))
        write(owner+0x7A, pack("H", 0xF100))
        write(owner+0x84, pack("H", clip))
        write(owner+0xC4, pack("f", 90))
        write(owner+0x180, pack("f", -45))
        write(owner+0x1D4, pack("I", MODEL if mode != 4 else 0))
        write(MODEL+0x25A, pack("h", -55))
        write(ACTOR+4, bytes([kind]))
        write(ACTOR+0x14, pack("fff", 1, 2, 3))
        write(ACTOR+0x28, pack("f", 100+alt))
        write(ACTOR+0x3C, pack("f", 7))
        write(ACTOR+0xC4, pack("f", 13))
        write(ACTOR+0x10C, pack("hBB", -399 if alt else 499, 0, 185))
        write(ACTOR+0x13D, bytes([slot+100, 33]))
        write(ACTOR+0x21C, pack("H", timer))
        calls = []
        cpu.reg_write(reg.UC_MIPS_REG_SP, SP)
        cpu.reg_write(reg.UC_MIPS_REG_S0, ACTOR)
        cpu.reg_write(reg.UC_MIPS_REG_A0, ACTOR)
        cpu.emu_start(site, site+8, count=1000)
        assert cpu.reg_read(reg.UC_MIPS_REG_PC) == site+8
        assert cpu.reg_read(reg.UC_MIPS_REG_SP) == SP
        assert read(ACTOR+0x125, 1) == bytes([30])
        assert read(ACTOR+0x21C, 2) == pack("H", min(timer+1, 30))
        if kind in (87, 140) and timer < 9:
            assert not calls
        else:
            assert [c[0] for c in calls] == ([COPY] if kind in (87, 140) else []) + [TURN, PROJECT, PLAY]
            row = 3 if mode == 3 else 2 if clip == 0x114 else 1
            variant = int(clip in (0x116, 0x1A6, 0x1B0, 0x27E))
            if clip in (0x117, 0x1A7, 0x1B1, 0x286):
                variant = 2
            if mode == 1 or (mode == 3 and alt and timer >= 20):
                variant = 1
            expected = 0 if mode == 2 and variant == 1 else row*100 + variant
            assert calls[-1][1] == expected, (kind, clip, timer, mode, alt, calls, expected)
        results.append((calls, read(ACTOR, 812), read(owner, 812)))
    return results


def main():
    if not __debug__:
        raise SystemExit("Enable Python assertions")
    raw = compile_raw(GAME / "src/game_83300.c", "func_150562FC", 399*4)
    retail = (GAME / "conker.us.bin").read_bytes()
    linked = (GAME / "build/conker.us.bin").read_bytes()
    offset = ENTRY - 0x15000000 + 0x2D4B0
    code = retail[offset:offset+400*4]
    assert code == linked[offset:offset+400*4]
    expected = exercise(retail, code)
    assert len(expected) == 3960
    assert exercise(retail, raw) == expected
    assert exercise(linked, code) == expected
    # Alter immunity, the timer ceiling and the default lookup key.
    for index, mask in ((10, 1), (32, 1), (34, 1)):
        changed = bytearray(raw)
        changed[4*index+3] ^= mask
        try:
            if exercise(retail, bytes(changed)) != expected:
                continue
        except AssertionError:
            continue
        raise AssertionError(f"Undetected mutation at word {index}")
    print(len(expected), "carrier cases each for retail, raw IDO and linked")


if __name__ == "__main__":
    main()
