#!/usr/bin/env python3
"""Compare trail clipping and fading through update table slot five."""
import itertools
import math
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

ENTRY, SP, ACTOR = 0x150D942C, 0x801F0000, 0x80110000
DATA, RING, TARGET = 0x80120000, 0x80130000, 0x80140000
OWNER = 0x800CC2D0 + 2*812
LENGTH, TRACE, EMIT, PUSH = 0x15143E64, 0x15081690, 0x150DA67C, 0x1505A250
ANGLE, EVENT, SOUND, WRAP = 0x150484A0, 0x1505D024, 0x1000F91C, 0x15144528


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
    assert count == 42
    return bytes(code)


def exercise(image, code):
    cpu = Uc(UC_ARCH_MIPS, UC_MODE_BIG_ENDIAN | UC_MODE_MIPS32)
    cpu.mem_map(0, 0x200000)
    cpu.mem_map(0x15000000, 0x200000)
    cpu.mem_map(SOUND & ~4095, 4096)
    cpu.mem_write(0x82B20, image[0x2275E0:0x255880])
    cpu.mem_write(0x15000000, image[0x2D4B0:0x2D4B0+0x200000])
    cpu.mem_write(ENTRY, code)
    write = lambda p, b: cpu.mem_write(p & 0x1FFFFFFF, b)
    read = lambda p, n: bytes(cpu.mem_read(p & 0x1FFFFFFF, n))
    seen, results = set(), []

    def floating(value):
        cpu.reg_write(reg.UC_MIPS_REG_F0, int.from_bytes(pack("f", value), "big"))

    def hook(cpu, pc, size, _):
        nonlocal tests
        a, b, c, d = [cpu.reg_read(reg.UC_MIPS_REG_A0+i) for i in range(4)]
        sp = cpu.reg_read(reg.UC_MIPS_REG_SP)
        if pc == ENTRY:
            assert a == ACTOR and not trace
            trace.append((pc, a))
            return
        seen.add(pc)
        f12, f14 = (cpu.reg_read(i) for i in (reg.UC_MIPS_REG_F12, reg.UC_MIPS_REG_F14))
        if pc == LENGTH:
            args = read(a, 12)
            floating(math.sqrt(sum(x*x for x in struct.unpack(">3f", args))))
        elif pc == TRACE:
            assert a == OWNER
            hit, length = struct.unpack(">If", read(sp+28, 8))
            assert 0.0 < length <= 1195.01
            assert read(sp+36, 24) == pack("6i", 0, 0, 1, -1, 0, 0)
            args = (b, c, d, read(sp+16, 20))
            tests += 1
            state = (1 if kind == 1 else 2) if kind and tests == when else 0
            write(hit, bytes(100))
            write(hit, pack("If3f", TARGET if state == 2 else 0, length*0.5, -5.5, 9.25, 3.))
            write(hit+0x59, bytes([state]))
        elif pc == EMIT:
            assert a == ACTOR
            args = (read(b, 100), read(c, 12))
        elif pc == PUSH:
            args = (f12, f14, c, d, read(sp+16, 4))
            assert d == TARGET+0x164 and read(sp+16, 4) == pack("I", TARGET+0x168)
        elif pc == ANGLE:
            args = (f12, f14)
            floating(1.75)
        elif pc == EVENT:
            assert (a, b, d) == (TARGET, 0xE0036, 2)
            args = (a, b, c, d)
        elif pc == SOUND:
            args = (a, b, c, d, read(sp+16, 24))
        else:
            assert pc == WRAP
            args = (f12, f14, c)
            cpu.reg_write(reg.UC_MIPS_REG_F0, f12)
        trace.append((pc, args))
        cpu.reg_write(reg.UC_MIPS_REG_PC, cpu.reg_read(reg.UC_MIPS_REG_RA))

    helpers = (LENGTH, TRACE, EMIT, PUSH, ANGLE, EVENT, SOUND, WRAP)
    for address in (*helpers, ENTRY):
        cpu.hook_add(UC_HOOK_CODE, hook, begin=address, end=address)
    for count, head, anchor, step, kind, when in itertools.product(
            (0, 1, 2, 4), (0, 4), (0, 2), (0., 12., 650., 1300.),
            (0, 1, 0x33, 0x3A, 0x10, 0x90, 0x91), (1, 2)):
        trace, tests = [], 0
        write(ACTOR, bytes(160))
        write(ACTOR+0x1E, pack("H", 0x10 | anchor))
        write(ACTOR+0x24, bytes([5, 6]))
        write(ACTOR+0x2C, bytes([count, head, (head+count) % 6]))
        write(ACTOR+0x94, pack("II", RING, DATA))
        write(DATA, bytes(80))
        write(DATA, pack("I", OWNER))
        write(DATA+0x30, pack("H", 439 if head else 0))
        write(OWNER+0x14, pack("3f", -7., 1., -2.))
        write(TARGET, bytes(812))
        write(TARGET+4, bytes([kind]))
        write(TARGET+0x3C, pack("f", 17.))
        write(TARGET+0x251, bytes([int(when == 1)]))
        write(TARGET+0x232, bytes([14+when]))
        write(TARGET+0x125, bytes([int(head != 0)]))
        write(TARGET+0x218, pack("I", 0x80000004))
        write(0x800BE9A4, pack("f", 0.25))
        write(RING, bytes(216))
        for j in range(count):
            write(RING+36*((head+j) % 6), pack("3f", step*(count-j), 0., 0.))
        cpu.reg_write(reg.UC_MIPS_REG_SP, SP)
        cpu.reg_write(reg.UC_MIPS_REG_A0, ACTOR)
        cpu.reg_write(reg.UC_MIPS_REG_RA, 0x15000000)
        cpu.emu_start(0x15147740, 0x15000000, count=5000)
        assert cpu.reg_read(reg.UC_MIPS_REG_PC) == 0x15000000
        assert cpu.reg_read(reg.UC_MIPS_REG_SP) == SP
        assert trace and trace[0] == (ENTRY, ACTOR)
        if count < 2:
            assert len(trace) == 1
        results.append((trace, read(ACTOR, 160), read(RING, 216), read(DATA, 80), read(TARGET, 812)))
    assert seen == set(helpers), set(helpers)-seen
    return results


def main():
    if not __debug__:
        raise SystemExit("Enable Python assertions")
    raw = compile_raw(GAME / "src/game/generated_105FC0.c", "func_150D942C", 530*4)
    retail = (GAME / "conker.us.bin").read_bytes()
    linked = (GAME / "build/conker.us.bin").read_bytes()
    for image in (retail, linked):
        assert image[0x22ED58:0x22ED5C] == pack("I", ENTRY)
        constants = 0x2275E0 + 0x800A0B68 - 0x80082B20
        assert image[constants:constants+12] == pack("3f", 1195., -9999., -9999.)
    code = retail[0x1068DC:0x10712C]
    assert code == linked[0x1068DC:0x10712C]
    expected = exercise(retail, code)
    assert len(expected) == 896
    actual = exercise(retail, raw)
    assert actual == expected, next(i for i, pair in enumerate(zip(actual, expected)) if pair[0]!=pair[1])
    assert exercise(linked, code) == expected
    for index in (186, 189, 451):
        changed = bytearray(raw)
        changed[4*index+3] ^= 1
        try:
            if exercise(retail, bytes(changed)) != expected:
                continue
        except AssertionError:
            continue
        raise AssertionError(f"Undetected mutation at word {index}")
    print(len(expected), "trail cases each for retail, raw IDO and linked")


if __name__ == "__main__":
    main()
