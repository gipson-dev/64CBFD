#!/usr/bin/env python3
"""Compare ground queries and all three dispatch paths against unmodified US code."""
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

ENTRY = 0x1510E950
ROUTES = (ENTRY, 0x1510E7A4, 0x1510E82C, 0x1510E8BC)
ACTOR, OUTPUT, TRI, VTX = 0x800CC2D0, 0x80110000, 0x80112000, 0x80113000
TABLE, GROUPS, CONTACT = 0x80115000, 0x80116000, 0x80117000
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
    assert count == 111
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

    def f(value):
        return int.from_bytes(pack("f", value), "big")

    def candidates(which):
        # Include absolute and relative packed vertex addresses, both windings
        # and more than four hits to exercise the secondary surface scan.
        count = (n // 16 + which * 3) % 7
        for i in range(count):
            index = which * 8 + i
            base = VTX if which in (1, 4) else 0
            start = VTX + index * 32
            height = (-10005, -1, 4, 11, 20, 46, 95, 110)[(n // 3 + index + which) % 8]
            write(start, "9h", i, height, 0, i, height, 8, i+8, height, 0)
            offsets = [start-base, start+6-base, start+12-base]
            if (n + index) % 3 == 1:
                offsets.reverse()
            write(TRI+index*12, "3I", *offsets)
            write(TABLE+index*4, "I", 8 if index % 2 else 5)
            write(0x800D3300+i*16, "iIII", height*256, TRI+index*12, base, 0)
        return count

    def call(uc, pc, size, user):
        nonlocal active
        result = 0
        if pc == 0x150A49F4:
            active = arg(0)
            events.append((pc, active))
        elif pc == 0x150A6568:
            events.append((pc, arg(0), arg(1), *(arg(i) for i in range(3, 8))))
            write(arg(2), "I", 4)
            result = 2
        elif pc == 0x150A44F0:
            events.append((pc, arg(0), arg(1), arg(2)))
        elif pc == 0x150A43E0:
            events.append((pc, *(arg(i) for i in range(4))))
            result = candidates(arg(2))
        else:
            events.append((pc, active, arg(0), arg(1)))
            assert pc == (0x150A4FA0 if active == 3 else 0x150A3A70)
            result = candidates(active)
        uc.reg_write(reg.UC_MIPS_REG_V0, result)
        uc.reg_write(reg.UC_MIPS_REG_PC, uc.reg_read(reg.UC_MIPS_REG_RA))

    for pc in (0x150A49F4, 0x150A6568, 0x150A44F0, 0x150A43E0, 0x150A3A70, 0x150A4FA0):
        cpu.hook_add(UC_HOOK_CODE, call, begin=pc, end=pc)
    for n in range(2048):
        events, active = [], None
        route = n // 512
        cpu.mem_write(OUTPUT & 0x1FFFFFFF, bytes([0xAB])*128)
        cpu.mem_write(ACTOR & 0x1FFFFFFF, bytes(0x32C))
        cpu.mem_write(0xDBE54, bytes(32))
        write(0x80089120, "4B", *(n >> i & 1 for i in range(4)))
        write(ACTOR+4, "B", 12)
        write(ACTOR+0xF8, "I", 512 if n % 5 == 1 else 0)
        write(0x800C6070+48, "I", TRI+12)
        write(0x800DBE3C, "I", TRI)
        write(0x800DBE5C, "I", TABLE if n % 3 else 0)
        write(0x800DBE64, "f", 12)
        write(0x800DBEF4, "I", GROUPS)
        write(0x800DBF94, "I", CONTACT)
        write(GROUPS+64, "II", 8, TABLE+64 if n % 5 else 0)
        write(GROUPS+79, "B", 2)
        write(GROUPS+88, "H", 16)
        write(CONTACT, "I", 4)
        args = [OUTPUT, OUTPUT+8 if n % 3 else 0, OUTPUT+32 if n % 5 else 0,
                OUTPUT+56, OUTPUT+60 if n % 4 else 0, OUTPUT+64 if n % 7 else 0,
                OUTPUT+68 if n % 6 else 0, f(-32779.5), f(10 + n % 4), f(32.5),
                f((0, 15, 100)[n % 3]), 11, ACTOR if n % 7 else 0, f(-67), f(178), n % 2]
        if route:
            del args[2]
            if route < 3:
                args.pop()
            if route == 2:
                args = args[:-2]
        for i, value in enumerate(args):
            if i < 4:
                cpu.reg_write(reg.UC_MIPS_REG_A0+i, value)
            else:
                write(SP+4*i, "I", value)
        cpu.reg_write(reg.UC_MIPS_REG_SP, SP)
        cpu.reg_write(reg.UC_MIPS_REG_RA, EXIT)
        cpu.emu_start(ROUTES[route], EXIT, count=100000)
        assert cpu.reg_read(reg.UC_MIPS_REG_PC) == EXIT and cpu.reg_read(reg.UC_MIPS_REG_SP) == SP
        yield (events, read(OUTPUT, 128), read(ACTOR, 0x32C), read(0x800DBE54, 32),
               read(GROUPS, 160), read(CONTACT, 4))


if __name__ == "__main__":
    image = (GAME / "conker.us.bin").read_bytes()
    raw = compile_raw(GAME / "src/game/generated_13BB20.c", "func_1510E950", 833*4)
    retail = execute(image, image[OFFSET:OFFSET+830*4])
    covered = set()
    for n, (expected, actual) in enumerate(zip(retail, execute(image, raw), strict=True)):
        assert expected == actual, (n, [(i, x[:70], y[:70]) for i,(x,y) in enumerate(zip(expected, actual)) if x != y])
        events, output, actor, state, group, contacts = actual
        if actor[0x274]:
            covered.add("platform")
        if group[79] & 0x84 == 0x84 and contacts == pack("I", 5):
            covered.add("group")
        if output[32:50] != b"\xab"*18 and output[8:26] != b"\xab"*18:
            covered.add("both triangles")
        if state[4:8] != pack("f", 20000):
            covered.add("ceiling")
        if not events and output[56:60] == pack("f", -10000):
            covered.add("empty")
    assert covered == {"platform", "group", "both triangles", "ceiling", "empty"}, covered
    print(f"{n+1} raw ground queries passed")
