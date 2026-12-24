#!/usr/bin/env python3
"""Compare raw IDO multiplayer panel code and the retail HUD dispatcher."""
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

ENTRY, DISPATCH = 0x151EC648, 0x151EC3E8
PANEL, LIST = 0x80110000, 0x80120000
SP, EXIT = 0x801F0000, 0x15001000
OFFSET = ENTRY - 0x15000000 + 0x2D4B0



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
            address = {"cosf": 0x15047C00, "sinf": 0x15047D60}.get(name)
            if address is None:
                address = int(name.split("_")[1], 16)
            word = int.from_bytes(code[offset:offset+4], "big")
            if word & 0xFFFF:
                assert name == "D_89C" and kind == "R_MIPS_LO16" and word & 65535 == 2
                word -= 2
                address += 2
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
    assert count == 98
    return bytes(code)


def execute(image, code):
    cpu = Uc(UC_ARCH_MIPS, UC_MODE_BIG_ENDIAN | UC_MODE_MIPS32)
    cpu.mem_map(0, 0x200000)
    cpu.mem_map(0x15000000, 0x200000)
    cpu.mem_write(0x15000000, image[0x2D4B0:0x2275E0])
    cpu.mem_write(0x82B20, image[0x2275E0:0x255880])
    cpu.mem_write(ENTRY, code)

    def write(addr, fmt, *values):
        cpu.mem_write(addr & 0x1FFFFFFF, pack(fmt, *values))

    def read(addr, size):
        return bytes(cpu.mem_read(addr & 0x1FFFFFFF, size))

    def arg(index):
        if index < 4:
            return cpu.reg_read(reg.UC_MIPS_REG_A0 + index)
        addr = cpu.reg_read(reg.UC_MIPS_REG_SP) + 4 * index
        return int.from_bytes(read(addr, 4), "big")

    def call(uc, pc, size, user):
        result = 0
        if pc == 0x151ED430:
            assert arg(1) == 0x80090060
            events.append((pc, read(arg(1), 12), *(arg(i) for i in range(8))))
            result = arg(0) + 8
        elif pc == 0x151EA15C:
            events.append((pc, *(arg(i) for i in range(4))))
            result = arg(0) + 16
        elif pc == 0x151E24F0:
            events.append((pc, count))
            for i in range(count):
                write(arg(0)+4*i, "I", 3-i)
            result = count
        elif pc in (0x151E7F60, 0x15060F28):
            events.append((pc, arg(0), arg(1)))
            if pc == 0x151E7F60:
                write(0x800E0BA0 + 4*arg(0), "I", 0x80160000 + arg(0)*1024)
        else:
            events.append((pc, *(arg(i) for i in range(5 if pc == 0x15042D94 else 4))))
        uc.reg_write(reg.UC_MIPS_REG_V0, result)
        uc.reg_write(reg.UC_MIPS_REG_PC, uc.reg_read(reg.UC_MIPS_REG_RA))

    for pc in (0x151ED430, 0x151EA15C, 0x151E24F0, 0x151E7F60, 0x15060F28, 0x15042D94, 0x1504332C):
        cpu.hook_add(UC_HOOK_CODE, call, begin=pc, end=pc)
    # Exercise all four modes both directly and through the HUD dispatcher.
    for n in range(1024):
        mode = (0, 4, 3, 2)[n % 4]
        style = (4, 7, 0, 2)[n // 4 % 4]
        progress = (0, 0.25, 0.5, 0.75, 0.85, 1, 0.499, 0.501)[n // 16 % 8]
        count = (n // 128) % 3
        events = []
        cpu.mem_write(LIST & 0x1FFFFFFF, bytes([0x55]) * 2048)
        write(0x8008FDD4, "I", PANEL)
        write(PANEL, "4f", (n % 9)/8, 0, progress, (0, -0.25, 0.25)[n % 3])
        write(PANEL + 0x2C, "B", style)
        write(PANEL + 0x3E, "4B", 1, 0, mode, n % 5)
        write(0x800C35EA, "H", 0)
        write(0x800900F8, "B", (n // 7) % 8)
        write(0x8008FDE8, "f", (0, 0.25, -0.5, 0)[n // 128 % 4])
        write(0x8008FE2C, "B", n // 256 % 2)
        write(0x800BE9AC, "I", n // 3)
        write(0x800BE9E4, "I", (1, 3, 40)[n % 3])
        write(0x800E0A94, "BB", 255, (255, 120, 0)[n % 3])
        write(0x8008FE40, "B", n % 5)
        write(0x8008FE44, "4b", 1, 0, 3, 2)
        write(0x800E0B90, "4b", 8, -1, 5, 4)
        write(0x800E0BA0, "4I", 0x80140000 if n % 3 else 0, 0, 0x80150000, 0)
        write(0x800E0C88, "4B", 0, 8, 255, 247)
        cpu.reg_write(reg.UC_MIPS_REG_A0, LIST)
        cpu.reg_write(reg.UC_MIPS_REG_SP, SP)
        cpu.reg_write(reg.UC_MIPS_REG_RA, EXIT)
        cpu.emu_start(DISPATCH if n >= 512 else ENTRY, EXIT, count=100000)
        assert cpu.reg_read(reg.UC_MIPS_REG_PC) == EXIT and cpu.reg_read(reg.UC_MIPS_REG_SP) == SP
        length = cpu.reg_read(reg.UC_MIPS_REG_V0) - LIST
        assert 8 <= length <= 2048 and length % 8 == 0
        yield events, read(LIST, 2048), length, read(0x80090060, 156), read(0x800E0BA0, 16), read(0x800E0C88, 4)


if __name__ == "__main__":
    image = (GAME / "conker.us.bin").read_bytes()
    raw = compile_raw(GAME / "src/game/generated_215960.c", "func_151EC648", 669 * 4)
    seen = set()
    draw_modes = set()
    assert image[OFFSET-0x1D0:OFFSET-0x1CC] == pack("I", 0x0C000000 | ((ENTRY >> 2) & 0x3FFFFFF))
    for n, (expected, actual) in enumerate(zip(execute(image, image[OFFSET:OFFSET+661*4]), execute(image, raw), strict=True)):
        assert expected == actual, n
        seen.update(e[0] for e in actual[0])
        draw_modes.update((e[4], e[-1]) for e in actual[0] if e[0] == 0x151ED430)
    assert {(83, 0xFFFFFFFF), (148, 0), (40, 1), (112, 1), (256, 0)} <= draw_modes
    assert {0x151ED430, 0x151EA15C, 0x151E24F0, 0x151E7F60, 0x15060F28, 0x15042D94, 0x1504332C} == seen
    print(f"{n+1} raw multiplayer menu comparisons passed")
