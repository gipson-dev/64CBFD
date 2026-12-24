#!/usr/bin/env python3
"""Check type 0x5A tint strips through the mode-one list renderer and real helpers."""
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

START, END = 0x151677CC, 0x15167854
DISPATCH, DRAW = 0x151A5130, 0x151A5170
OFFSET = 0x1D25E0
DESCRIPTOR = 0x8008B4A8 + 52 * 0x5A
SP, NODE, BUFFER, VIEWS = 0x801F0000, 0x80110000, 0x80120000, 0x80140000
MODE = 0x0F0A4004


def pack(fmt, *values):
    return struct.pack(">" + fmt, *values)


def compile_pair(source):
    assert "GLOBAL_ASM" not in source.read_text()
    with tempfile.TemporaryDirectory(dir=GAME / "build") as temp:
        obj = Path(temp).relative_to(GAME) / "tint.o"
        flags = """
            -c -32 -G 0 -Xfullwarn -Xcpluscomm -signed -nostdinc -non_shared
            -Wab,-r4300_mul -D_LANGUAGE_C -D_FINALROM -DF3DEX_GBI_2 -D_MIPS_SZLONG=32
            -woff 649,838 -I . -I include -I include/2.0L -I include/2.0L/PR
            -I include/libc -I src/libultra/os -I src/libultra/audio -I src/libultra/io
            -O2 -g3 -mips2 -o32
        """.split()
        subprocess.run(["../ido/ido5.3_recomp/cc", *flags, "-o", obj, source.relative_to(GAME)],
                       cwd=GAME, check=True)
        text, funcs, refs = parse_object(GAME / obj)
    result = bytearray()
    for address, words, expected in ((DISPATCH, 16, 2), (DRAW, 281, 11)):
        symbol = funcs[f"func_{address:08X}"]
        start = symbol["value"]
        assert symbol["size"] == words * 4
        count = 0
        for i in range(start, start + words * 4, 4):
            word = int.from_bytes(text[i:i+4], "big")
            for kind, name in refs.get(i, []):
                value = int(name.split("_")[1], 16)
                assert not word & 65535
                if kind == "R_MIPS_26":
                    assert word == 0x0C000000
                    word |= (value >> 2) & 0x3FFFFFF
                elif kind == "R_MIPS_HI16":
                    word |= (value + 32768) >> 16
                else:
                    assert kind == "R_MIPS_LO16"
                    word |= value & 65535
                count += 1
            result.extend(pack("I", word))
        assert count == expected
    return bytes(result)


def stream(width, height, left, top, color, frame, cached):
    commands = [(0xE7000000, 0), (0xFC119623, 0xFF2FFFFF), (0xFA000100, color)]
    if not cached:
        commands.append((0xEF000C0F, MODE))
    for offset, step in ((0, 8), (256, 54)):
        if offset and width <= offset:
            break
        columns = min(256, width) if not offset else width - 256
        x = left + offset
        tile = 0xF5100000 | ((columns + 3) // 4 << 9)
        for y in range(top, top + height, step):
            rows = min(step, top + height - y)
            origin = (x << 14) | (y << 2)
            last = ((x + columns - 1) << 14) | ((y + rows - 1) << 2)
            end = ((x + columns) << 14) | ((y + rows) << 2)
            commands.extend([
                (0xE7000000, 0), (0xFD10013F, frame), (tile, 0x07080200),
                (0xF4000000 | origin, 0x07000000 | last), (tile, 0x00080200),
                (0xF2000000, columns << 14 | rows << 2),
                (0xE4000000 | end, origin), (0xE1000000, 0), (0xF1000000, 0x04000400),
            ])
    commands.extend([(0xE7000000, 0), (0xEF002C0F, MODE)])
    return b"".join(pack("II", *cmd) for cmd in commands)


def execute(image, pair):
    cpu = Uc(UC_ARCH_MIPS, UC_MODE_BIG_ENDIAN | UC_MODE_MIPS32)
    cpu.mem_map(0, 0x200000)
    cpu.mem_map(0x15000000, 0x200000)
    cpu.mem_write(0x15000000, image[0x2D4B0:0x2275E0])
    cpu.mem_write(0x82B20, image[0x2275E0:0x255880])
    cpu.mem_write(DISPATCH, pair)

    def write(p, data):
        cpu.mem_write(p & 0x1FFFFFFF, data)

    def read(p, n):
        return bytes(cpu.mem_read(p & 0x1FFFFFFF, n))

    def trace(uc, pc, size, context):
        calls.append(pc)
        if pc == DRAW:
            assert uc.reg_read(reg.UC_MIPS_REG_A0) == BUFFER
            assert uc.reg_read(reg.UC_MIPS_REG_A1) == NODE
            assert uc.reg_read(reg.UC_MIPS_REG_A2) == view
        if pc == 0x15167800:
            assert uc.reg_read(reg.UC_MIPS_REG_V0) == BUFFER + len(expected)
        if pc == END:
            uc.emu_stop()

    for pc in (DISPATCH, DRAW, 0x1501A490, 0x15142FBC, 0x15167800, END):
        cpu.hook_add(UC_HOOK_CODE, trace, begin=pc, end=pc)
    assert read(DESCRIPTOR+8, 4) == pack("I", DISPATCH)
    assert read(DESCRIPTOR+48, 1) == bytes([1])
    assert read(0x8008F900, 4) == pack("I", DRAW)
    write(0x800BE620, pack("III", 320, 240, VIEWS))
    write(0x8002AAE8, pack("II", 0x80300000, 0x80340000))
    write(0x800BE9C8, pack("II", BUFFER, BUFFER))
    write(0x800DD190, bytes([1]))
    write(NODE+8, pack("I", 0x80117000))
    count = 0
    for width, height, index, cached, overflow in itertools.product(
            (1, 255, 256, 257, 320), (0, 1, 8, 9, 54, 55, 240), (0, 1), (False, True), (False, True)):
        calls = []
        view = 0xFF if index else 0
        color = 0x0321FEFF if index else 0xABCDEFFF
        left, top = (7, 4) if index else (0, 0)
        expected = stream(width, height, left, top, color, 0x80300000+index*0x40000, cached)
        write(BUFFER-8, b"\xaa" * (len(expected)+16))
        write(0x800BEBA4, pack("I", len(expected)//8 - overflow))
        write(0x800BE9C0, bytes([index]))
        write(0x800DD218, pack("II", 0xC00 if cached else 0, MODE))
        write(NODE+0x14, bytes([0]) + pack("I", color)[:3] + bytes([0, 0, index]))
        viewport = VIEWS + index * 384
        write(viewport+4, pack("ff", width, height))
        write(viewport+0x24, pack("ffff", top, top+height, left, left+width))
        for name, value in (("SP", SP), ("S0", NODE), ("S3", BUFFER), ("S4", DESCRIPTOR),
                            ("S5", 0x800DD190), ("S6", view), ("S7", 0x800DD198), ("FP", 0)):
            cpu.reg_write(getattr(reg, "UC_MIPS_REG_"+name), value)
        cpu.emu_start(START, 0x15000000, count=15000)
        assert calls == [DISPATCH, DRAW, 0x1501A490, 0x15142FBC, 0x15142FBC, 0x15167800, END]
        assert cpu.reg_read(reg.UC_MIPS_REG_SP) == SP
        assert cpu.reg_read(reg.UC_MIPS_REG_S3) == (BUFFER if overflow else BUFFER+len(expected))
        assert cpu.reg_read(reg.UC_MIPS_REG_FP) == overflow
        assert read(0x800DD19C, 4) == pack("I", 0x80117000)
        assert read(0x800DD218, 8) == pack("II", 0x2C00, MODE)
        assert read(BUFFER-8, len(expected)+16) == b"\xaa"*8 + expected + b"\xaa"*8
        count += 1
    return count


def main():
    if not __debug__:
        raise SystemExit("Enable Python assertions")
    retail = (GAME / "conker.us.bin").read_bytes()
    linked = (GAME / "build/conker.us.bin").read_bytes()
    raw = compile_pair(GAME / "src/game/generated_1D0840.c")
    end = OFFSET + len(raw)
    assert raw == retail[OFFSET:end] == linked[OFFSET:end]
    assert execute(retail, retail[OFFSET:end]) == execute(retail, raw) == execute(linked, linked[OFFSET:end]) == 280
    print("297 unguarded words, 280 stream and cursor checks per build")


if __name__ == "__main__":
    main()
