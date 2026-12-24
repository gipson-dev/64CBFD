#!/usr/bin/env python3
"""Compare contact effect packets and random draws at the original call site."""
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

ENTRY, SP, OWNER = 0x150DA67C, 0x801F0000, 0x80110000
RATES, SURFACE, EFFECT = 0x80120000, 0x80130000, 0x80140000
CONTACT, VELOCITY = SP + 0xE8, SP + 0x150
RAND, SAMPLE, CREATE, COPY = 0x150ADA20, 0x150ADA68, 0x15130280, 0x10022EC0
HEIGHT, DIRECTION, TRIANGLE, GROUND = 0x150472C0, 0x15153CCC, 0x15153C84, 0x151D9B8C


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
            address = COPY if name == 'memcpy' else int(name.split("_")[1], 16)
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
    assert count == 66
    return bytes(code)


def exercise(image, code):
    cpu = Uc(UC_ARCH_MIPS, UC_MODE_BIG_ENDIAN | UC_MODE_MIPS32)
    cpu.mem_map(0, 0x200000)
    cpu.mem_map(0x15000000, 0x200000)
    cpu.mem_map(COPY & ~4095, 4096)
    cpu.mem_write(0x82B20, image[0x2275E0:0x255880])
    cpu.mem_write(0x15000000, image[0x2D4B0:0x2D4B0+0x200000])
    cpu.mem_write(ENTRY, code)
    write = lambda p, b: cpu.mem_write(p & 0x1FFFFFFF, b)
    read = lambda p, n: bytes(cpu.mem_read(p & 0x1FFFFFFF, n))
    seen, results = set(), []

    def hook(cpu, pc, size, context):
        if pc == ENTRY:
            assert [cpu.reg_read(reg.UC_MIPS_REG_A0+i) for i in range(3)] == [OWNER, CONTACT, VELOCITY]
            return
        seen.add(pc)
        sp = cpu.reg_read(reg.UC_MIPS_REG_SP)
        assert sp == SP - 456
        a, b, c, d = [cpu.reg_read(reg.UC_MIPS_REG_A0+i) for i in range(4)]
        if pc == SAMPLE:
            value = (len(trace) % 8) * 0.125
            cpu.reg_write(reg.UC_MIPS_REG_F0, int.from_bytes(pack("f", value), "big"))
            args = (value,)
        elif pc == RAND:
            value = (0xFFFFFFF1 + len(trace) * 103 + seed) & 0xFFFFFFFF
            cpu.reg_write(reg.UC_MIPS_REG_V0, value)
            args = (value,)
        elif pc == CREATE:
            assert (b, c, d) == (1, 0, 16)
            args = (read(a, 112), read(sp+16, 8))
            cpu.reg_write(reg.UC_MIPS_REG_V0, EFFECT if allocate else 0)
        elif pc == COPY:
            assert allocate and a == EFFECT + 0xA8 and c == 16
            args = (read(b, c),)
            write(a, args[0])
            cpu.reg_write(reg.UC_MIPS_REG_V0, a)
        elif pc == HEIGHT:
            assert b == CONTACT
            args = (read(b, 100),)
            write(a, bytes(range(36)))
        elif pc in (DIRECTION, TRIANGLE):
            if pc == DIRECTION:
                assert read(a+16, 24) == read(0x800A5480, 12) * 2
            args = (read(a, 44 if pc == DIRECTION else 36), read(b, 68),
                    read(c, 36), d, read(sp+16, 4))
        else:
            assert pc == GROUND and d == CONTACT+0x44
            args = (a, b, c, read(d, 18), read(sp+16, 28))
        trace.append((pc, args))
        cpu.reg_write(reg.UC_MIPS_REG_PC, cpu.reg_read(reg.UC_MIPS_REG_RA))

    helpers = (RAND, SAMPLE, CREATE, COPY, HEIGHT, DIRECTION, TRIANGLE, GROUND)
    for address in (*helpers, ENTRY):
        cpu.hook_add(UC_HOOK_CODE, hook, begin=address, end=address)
    for state, kind, rate, dt, allocate, seed in itertools.product(
            (0, 1, 2, 255), (0x33, 0x3A, 0x34), (0., 1., 1.01, 3.25),
            (0., 1.), (False, True), (0, 1)):
        trace = []
        write(SP-512, bytes([0xA5])*1024)
        if seed:
            write(0x800A5480, pack('fff', -2., 4., 9.))
        else:
            write(0x800A5480, image[0x249F40:0x249F4C])
        write(OWNER+0x98, pack("I", RATES))
        write(OWNER+1, bytes([7]))
        write(OWNER+12, bytes([19]))
        write(RATES+64, pack("fff", rate, rate, rate))
        write(SURFACE+4, bytes([kind]))
        write(CONTACT, pack("I", SURFACE if state >= 2 else 0))
        write(CONTACT+8, pack("fff", -1., 2., 3.))
        write(CONTACT+0x44, pack("9h", *range(-4, 5)))
        write(CONTACT+0x59, bytes([state]))
        write(VELOCITY, pack("fff", 5., -2., 0.25))
        write(EFFECT, bytes(184))
        write(0x800BE9A4, pack("f", dt))
        cpu.reg_write(reg.UC_MIPS_REG_SP, SP)
        cpu.reg_write(reg.UC_MIPS_REG_S0, OWNER)
        # The caller skips zero-state contacts. Exercise the leaf gate directly too.
        if state:
            start = 0x150D96DC
        else:
            start = ENTRY
            cpu.reg_write(reg.UC_MIPS_REG_RA, 0x150D96F8)
            for i, p in enumerate((OWNER, CONTACT, VELOCITY)):
                cpu.reg_write(reg.UC_MIPS_REG_A0+i, p)
        cpu.emu_start(start, 0x150D96F8, count=2400)
        assert cpu.reg_read(reg.UC_MIPS_REG_PC) == 0x150D96F8
        assert cpu.reg_read(reg.UC_MIPS_REG_SP) == SP
        assert cpu.reg_read(reg.UC_MIPS_REG_S0) == OWNER
        if state == 0:
            assert not trace
        results.append((trace, read(RATES+64, 12), read(EFFECT, 184), read(CONTACT, 100)))
    assert seen == set(helpers)
    return results


def main():
    if not __debug__:
        raise SystemExit("Enable Python assertions")
    raw = compile_raw(GAME / "src/game/generated_105FC0.c", "func_150DA67C", 507*4)
    retail = (GAME / "conker.us.bin").read_bytes()
    linked = (GAME / "build/conker.us.bin").read_bytes()
    code = retail[0x107B2C:0x108320]
    assert code == linked[0x107B2C:0x108320]
    # IDO omits a transfer interlock and the symbol's last alignment word.
    # Compare every other word after relocation, including the two vector copies.
    words = list(struct.unpack(">509I", code))
    assert words[508] == words[61] == 0
    del words[508], words[61]
    compiled = struct.unpack(">507I", raw)
    differences = [i for i, pair in enumerate(zip(compiled, words)) if pair[0] != pair[1]]
    assert differences == [16, 18, 24, 58, *range(234, 241), 309], differences
    assert (compiled[309], words[309]) == (0x27A20078, 0x27A2006C)
    expected = exercise(retail, code)
    assert exercise(retail, raw) == expected
    assert exercise(linked, code) == expected
    for index in (21, 41, 45):
        changed = bytearray(raw)
        changed[4*index+3] ^= 1
        try:
            if exercise(retail, bytes(changed)) != expected:
                continue
        except AssertionError:
            continue
        raise AssertionError(f"Undetected mutation at word {index}")
    print(len(expected), "contact cases each for retail, raw IDO and linked")


if __name__ == "__main__":
    main()
