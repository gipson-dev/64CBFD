#!/usr/bin/env python3
"""Check the former Game overflow routines against the US image."""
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

TIMER, WATER = 0x1506EE60, 0x15125490
STOP, SP = 0x15000000, 0x801F0000
ACTOR, STATE, EVENTS, NODES = 0x80110000, 0x80120000, 0x80130000, 0x80140000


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
    assert count == (8 if size == 76 else 0)
    return bytes(code)


def exercise(image, timer, water):
    cpu = Uc(UC_ARCH_MIPS, UC_MODE_BIG_ENDIAN | UC_MODE_MIPS32)
    cpu.mem_map(0, 0x200000)
    cpu.mem_map(STOP, 0x200000)
    cpu.mem_write(STOP, image[0x2D4B0:0x2275E0])
    cpu.mem_write(0x82B20, image[0x2275E0:0x255880])
    cpu.mem_write(TIMER, timer)
    cpu.mem_write(WATER, water)

    def write(ptr, data):
        cpu.mem_write(ptr & 0x1FFFFFFF, data)

    def read(ptr, size):
        return bytes(cpu.mem_read(ptr & 0x1FFFFFFF, size))

    def call(pc, arg):
        cpu.reg_write(reg.UC_MIPS_REG_SP, SP)
        cpu.reg_write(reg.UC_MIPS_REG_RA, STOP)
        cpu.reg_write(reg.UC_MIPS_REG_A0, arg)
        cpu.reg_write(reg.UC_MIPS_REG_A1, 0)
        cpu.reg_write(reg.UC_MIPS_REG_A2, 0)
        cpu.emu_start(pc, STOP, count=2000)
        assert cpu.reg_read(reg.UC_MIPS_REG_PC) == STOP
        assert cpu.reg_read(reg.UC_MIPS_REG_SP) == SP
        return cpu.reg_read(reg.UC_MIPS_REG_V0)

    def record(cpu, pc, size, user):
        calls.append((pc, cpu.reg_read(reg.UC_MIPS_REG_A0),
                      cpu.reg_read(reg.UC_MIPS_REG_A1), cpu.reg_read(reg.UC_MIPS_REG_A2)))

    for pc in (TIMER, 0x15188810, 0x15188A9C):
        cpu.hook_add(UC_HOOK_CODE, record, begin=pc, end=pc)
    assert read(0x800863FC + 79*4, 4) == pack("I", TIMER)
    write(ACTOR + 0x1C4, pack("I", EVENTS))
    write(ACTOR + 0x2D0, pack("I", STATE))
    write(0x800D154C, pack("I", ACTOR))
    write(0x800DF7C8, pack("I", NODES))
    write(0x800C35EA, bytes(1))
    for high, low, initial in itertools.product((0, 1, 32767, 32768, 65535),
                                               (0, 1, 99, 32767, 32768, 65535), (-1, 0, 100)):
        calls = []
        write(ACTOR + 0x138, bytes(1))
        write(EVENTS, pack("f3xBHHf", 0, 79, high, low, 999))
        nodes = bytearray(72)
        for i in range(3):
            struct.pack_into(">Bxh4xII", nodes, i*24+4, 7, initial,
                             NODES + 24*(i+1) if i < 2 else 0, ACTOR + int(i == 0)*4)
        write(NODES, bytes(nodes))
        call(0x1506AD30, ACTOR)
        assert len(calls) == 2 and calls[0][0] == TIMER, calls
        if high or low:
            assert calls[1] == (0x15188810, ACTOR, low, high if high < 32768 else high + 0xFFFF0000)
            nodes[28] = high & 255
            struct.pack_into(">H", nodes, 30, max(initial, low))
        else:
            assert calls[1][:2] == (0x15188A9C, ACTOR)
            nodes[30:32] = nodes[54:56] = bytes(2)
        assert read(NODES, 72) == nodes
        assert read(ACTOR + 0x138, 1) == b"\x01"

    write(STATE + 0x3D0, pack("I", ACTOR))
    for wet, sign, delta in itertools.product((0, 1, 2, 255), (-1, 1),
                                             (0, 99.75, 100, 100.25, 299, 300, 300.75, 301, 500)):
        write(ACTOR + 0xAD, bytes([wet]))
        write(ACTOR + 0x18, pack("f", 50 + sign*delta))
        write(ACTOR + 0x118, pack("f", 50))
        expected = 0 if wet != 1 or delta < 100 else (ACTOR if delta < 301 else 1)
        assert call(WATER, STATE) == expected, (wet, sign, delta)


def main():
    if not __debug__:
        raise SystemExit("Enable Python assertions")
    raw_timer = compile_raw(GAME / "src/game_981E0.c", "func_1506EE60", 76)
    raw_water = compile_raw(GAME / "src/game_14FF90.c", "func_15125490", 104)
    retail = (GAME / "conker.us.bin").read_bytes()
    linked = (GAME / "build/conker.us.bin").read_bytes()
    assert linked == retail
    sections = subprocess.check_output(["mips-linux-gnu-objdump", "-h", GAME / "build/conker.us.elf"])
    assert b".game_overflow" not in sections
    assert b"__retail_overflow_" not in (GAME / "retail_word_patches.us.csv").read_bytes()
    for image in (retail, linked):
        start = TIMER - STOP + 0x2D4B0
        timer = image[start:start+76]
        assert timer == raw_timer
        start = WATER - STOP + 0x2D4B0
        exercise(image, timer, image[start:start+100])
    exercise(retail, raw_timer, raw_water)
    # A changed timer mask or a changed threshold must fail.
    # The live 301 comparison is in the branch-likely delay slot at +0x38.
    for mutation in (0x18, 0x30, 0x38):
        bad_timer, bad_water = bytearray(raw_timer), bytearray(raw_water)
        target = bad_timer if mutation == 0x18 else bad_water
        target[mutation+3] ^= 1
        try:
            exercise(retail, bytes(bad_timer), bytes(bad_water))
        except AssertionError:
            continue
        raise AssertionError(f"Undetected mutation at {mutation:#x}")
    print("90 animation commands and 72 water cases each for retail, raw IDO and linked")


if __name__ == "__main__":
    main()
