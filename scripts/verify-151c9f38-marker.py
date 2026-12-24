#!/usr/bin/env python3
"""Compare marker pair submissions at all five retail call sites."""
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

ENTRY, SP, OWNER = 0x151C9F38, 0x801F0000, 0x80110000
SITES = (0x151C9DAC, 0x151C9C4C, 0x151C9C7C, 0x151C9D6C, 0x151C9E24)
SUBMIT, COPY = 0x1515548C, 0x10022EC0
OUTPUT = 0x80140000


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
            address = COPY if name == "memcpy" else int(name.split("_")[1], 16)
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
    assert count == 24
    return bytes(code)


def exercise(image, code):
    cpu = Uc(UC_ARCH_MIPS, UC_MODE_BIG_ENDIAN | UC_MODE_MIPS32)
    cpu.mem_map(0, 0x200000)
    cpu.mem_map(0x15000000, 0x200000)
    cpu.mem_write(0x15000000, image[0x2D4B0:0x2275E0])
    cpu.mem_write(0x82B20, image[0x2275E0:0x255880])
    cpu.mem_map(0x10000000, 0x30000)
    cpu.mem_write(COPY, image[0x22EC0:0x22EEC])
    cpu.mem_write(ENTRY, code)

    def write(ptr, data):
        cpu.mem_write(ptr & 0x1FFFFFFF, data)

    def read(ptr, size):
        return bytes(cpu.mem_read(ptr & 0x1FFFFFFF, size))

    def submit(cpu, pc, size, user):
        layer = len(calls)
        stack = cpu.reg_read(reg.UC_MIPS_REG_SP)
        assert stack == SP - 0xF8 and layer < 2
        args = [cpu.reg_read(reg.UC_MIPS_REG_A0+i) for i in range(4)]
        assert args == [stack+0xA0, 0 if layer else 8, 0, 0]
        assert read(stack+16, 12) == pack("III", 88, selector, 1-layer)
        desc = read(args[0], 88)
        assert desc[:16] == pack("ffff", -90 if mode < 3 else 37, 0,
                                 width+2*layer, height+2*layer)
        flags = (0x50 if alternate else 0x10) | (1 << (player+11))
        assert desc[0x12:0x1B] == pack("HHHHB", 300, flags, 1, 255, 7)
        palette = 0x800AACE0 if layer else 0x800AAC90
        channels = struct.unpack(">ffff", read(palette+mode*16, 16))
        assert desc[0x1B:0x1F] == bytes(map(int, channels))
        assert desc[0x44] == player
        calls.append(desc)
        result = 0 if fail & (1 << layer) else OUTPUT+layer*256
        cpu.reg_write(reg.UC_MIPS_REG_V0, result)
        cpu.reg_write(reg.UC_MIPS_REG_PC, cpu.reg_read(reg.UC_MIPS_REG_RA))

    cpu.hook_add(UC_HOOK_CODE, submit, begin=SUBMIT, end=SUBMIT)
    results = []
    # Enter just before each JAL. Supply the live registers and caller stack
    # fields used by the argument setup, including the fifth argument.
    for mode, player, layout, fail, fill in itertools.product(
            range(5), range(4), (0, 1, 2), range(4), (0x55, 0xAA)):
        site = SITES[mode]
        width, height = (2, 60) if mode < 3 else (1, 30)
        alternate = (0, 1, 2, 255)[player] if mode == 4 else 1
        kind = (-128, -1, 0, 127)[player] if mode == 4 else -1
        selector = (0, 17, 128, 255)[player] if mode == 4 else 255
        write(OWNER+0x23D, bytes([player]))
        write(0x80082FA0, pack("I", layout))
        write(OUTPUT, bytes([0xCC])*512)
        write(SP-0x100, bytes([fill])*0x150)
        write(SP+59, pack("b", kind))
        for register, value in ((reg.UC_MIPS_REG_SP, SP), (reg.UC_MIPS_REG_S0, OWNER),
                                (reg.UC_MIPS_REG_S1, selector), (reg.UC_MIPS_REG_S2, alternate),
                                (reg.UC_MIPS_REG_T9, 255), (reg.UC_MIPS_REG_T0, 255),
                                (reg.UC_MIPS_REG_T8, 255)):
            cpu.reg_write(register, value)
        calls = []
        cpu.emu_start(site-16, site+8, count=4000)
        assert cpu.reg_read(reg.UC_MIPS_REG_PC) == site+8
        assert cpu.reg_read(reg.UC_MIPS_REG_SP) == SP and len(calls) == 2
        for layer in range(2):
            buf = read(OUTPUT+layer*256, 256)
            if fail & (1 << layer):
                assert buf == bytes([0xCC])*256
                continue
            assert buf[:112] == bytes([0xCC])*112 and buf[200:] == bytes([0xCC])*56
            state = buf[112:200]
            assert state[:14] == pack("IffBB", OWNER, 0, 130, 0 if kind == -1 else 4,
                                      0 if layer else 3)
            index = 8*mode + 4*(layout == 1)
            assert state[24:36] == read(0x800AAD6C+index, 4)+bytes(4)+read(0x800AAD94+index, 4)
            assert state[40:44] == pack("f", 99999)
            assert state[44:60] == read(0x800AAC80, 16)
            assert state[60:76] == read(0x800AAC90+mode*16, 16)
            assert state[76:80] == pack("f", height-1)
            assert state[84] == (kind & 255)
        results.append((calls, read(OUTPUT, 512)))
    return results


def main():
    if not __debug__:
        raise SystemExit("Enable Python assertions")
    raw = compile_raw(GAME / "src/game/generated_1F4650.c", "func_151C9F38", 474*4)
    retail = (GAME / "conker.us.bin").read_bytes()
    linked = (GAME / "build/conker.us.bin").read_bytes()
    offset = ENTRY - 0x15000000 + 0x2D4B0
    code = retail[offset:offset+474*4]
    assert code == linked[offset:offset+474*4]
    expected = exercise(retail, code)
    assert len(expected) == 480
    assert exercise(retail, raw) == expected
    assert exercise(linked, code) == expected
    assert raw == code
    # Alter the lifetime, style and animated layer count.
    for index, mask in ((34, 1), (68, 1), (150, 1)):
        changed = bytearray(raw)
        changed[4*index+3] ^= mask
        try:
            if exercise(retail, bytes(changed)) != expected:
                continue
        except AssertionError:
            continue
        raise AssertionError(f"Undetected mutation at word {index}")
    print(len(expected), "marker cases each for retail, raw IDO and linked")


if __name__ == "__main__":
    main()
