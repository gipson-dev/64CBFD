#!/usr/bin/env python3
"""Compare the raw material impact handler and all callers with the US image."""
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

ENTRY = 0x151D3480
ROUTES = (ENTRY, 0x1506A79C, 0x1506A968, 0x15081E78)
ACTOR, TRACE, EFFECT = 0x80110000, 0x80112000, 0x80114000
TABLE, COPY = 0x800AB170, 0x10022EC0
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
        rodata = subprocess.check_output(["mips-linux-gnu-objcopy", "-O", "binary",
                                          "-j", ".rodata", obj, "/dev/stdout"], cwd=GAME)
    fn = functions[name]
    start = fn["value"]
    assert fn["size"] == size
    cases = tuple(x - start for x in struct.unpack_from(">6I", rodata, 4))
    assert cases == (108, 120, 84, 96, 72, 132), cases
    code = bytearray(text[start:start+size])
    count = 0
    for offset in range(0, size, 4):
        for kind, name in refs.get(start+offset, []):
            if name == ".rodata":
                address = TABLE
            elif name == "memcpy":
                address = COPY
            else:
                address = int(name.split("_")[1], 16)
            word = int.from_bytes(code[offset:offset+4], "big")
            if name == ".rodata" and kind == "R_MIPS_LO16":
                assert word & 65535 == 4
                word &= 0xFFFF0000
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
    assert count == 71
    return bytes(code)


def execute(image, code):
    cpu = Uc(UC_ARCH_MIPS, UC_MODE_BIG_ENDIAN | UC_MODE_MIPS32)
    cpu.mem_map(0, 0x200000)
    cpu.mem_map(0x15000000, 0x200000)
    cpu.mem_write(0x15000000, image[0x2D4B0:0x2275E0])
    cpu.mem_write(0x82B20, image[0x2275E0:0x255880])
    cpu.mem_map(0x10000000, 0x40000)
    cpu.mem_write(ENTRY, code)
    assert struct.unpack(">6I", cpu.mem_read(TABLE & 0x1FFFFFFF, 24)) == tuple(
        ENTRY + x for x in (108, 120, 84, 96, 72, 132))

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

    def fp(i):
        return cpu.reg_read(reg.UC_MIPS_REG_F0 + i) & 0xFFFFFFFF

    def call(uc, pc, size, user):
        nonlocal draws
        result = 0
        args = ()
        if pc == 0x150AC9C0:
            args = (fp(12), fp(14), *(arg(i) for i in (2, 3, 4, 5, 13, 14)))
            result = mode & 1
            if result:
                write(arg(6), "I", 0)
                write(arg(7), "9h", *range(21, 30))
                for i in range(8, 12):
                    write(arg(i), "f", i * 2.25)
                write(arg(12), "I", 41)
        elif pc == 0x15145C90:
            args = (arg(0),)
            result = mode >> 1 & 1
        elif pc == 0x150ADA20:
            result = (mode >> 2) + 832 * draws
            draws += 1
        elif pc == 0x150ADA68:
            result = f(((mode * 13 + draws * 17) % 97) / 97)
            cpu.reg_write(reg.UC_MIPS_REG_F0, result)
            draws += 1
        elif pc in (0x1000FA64, 0x10010E78):
            args = tuple(arg(i) for i in range(12 if pc == 0x1000FA64 else 11))
        elif pc == 0x15152B38:
            args = (read(arg(0), 116), arg(1), arg(2))
        elif pc == 0x15145974:
            args = (read(arg(0), 12),)
            write(arg(1), "f", 32)
            write(arg(2), "f", 63)
        elif pc == 0x15145128:
            args = (read(arg(0), 12),)
            result = mode >> 3 & 1
            write(arg(1), "fff", 0.25, -0.5, 0.75)
            write(arg(2), "f", 5)
            write(arg(3), "f", 0.2)
        elif pc == 0x15132A4C:
            args = (read(arg(0), 120), *(arg(i) for i in range(1, 6)))
            result = EFFECT if mode & 16 else 0
        elif pc == COPY:
            assert arg(0) == EFFECT + 0x170 and arg(2) == 16
            args = (arg(0), read(arg(1), 16))
            cpu.mem_write(arg(0) & 0x1FFFFFFF, args[1])
            result = arg(0)
        else:
            assert pc == 0x15102920
            args = (fp(12), arg(1), read(arg(2), 18), read(arg(3), 12),
                    *(arg(i) for i in range(4, 10)))
        events.append((pc, args, result))
        cpu.reg_write(reg.UC_MIPS_REG_V0, result)
        cpu.reg_write(reg.UC_MIPS_REG_PC, cpu.reg_read(reg.UC_MIPS_REG_RA))

    for pc in (0x150AC9C0, 0x15145C90, 0x150ADA20, 0x150ADA68, 0x1000FA64, 0x10010E78,
               0x15152B38, 0x15145974, 0x15145128, 0x15132A4C, COPY, 0x15102920):
        cpu.hook_add(UC_HOOK_CODE, call, begin=pc, end=pc)
    for n in range(2048):
        mode = n % 64
        material = n // 64 % 8
        route = n // 512
        events, draws = [], 0
        cpu.mem_write((SP - 4096) & 0x1FFFFFFF, b"\xAB" * 4096)
        cpu.mem_write(EFFECT & 0x1FFFFFFF, bytes(512))
        write(ACTOR+0x31C, "I", 0)
        write(ACTOR+20, "fff", 9.5, -8.25, 50.0)
        write(TRACE+8, "fff", -10.5, 17.75, 32)
        write(TRACE+56, "fff", 1, 2, 3)
        write(TRACE+68, "9h", *range(1, 10))
        write(TRACE+89, "B", 1)
        write(0x800D1560, "fff", 1, 2, 3)
        write(0x800D1570, "fff", 4, 6, 8)
        write(0x80082FA0, "I", mode % 3)
        write(0x800DCA20, "B", mode % 2)
        write(0x800DCA24, "f", 0.5)
        if route == 0:
            args = (TRACE+8, TRACE+56, TRACE+68 if mode & 32 else 0, material, 7, 23)
        elif route == 3:
            args = (ACTOR, TRACE, (6, 2, 12, 11, 18, 7, 4, 1)[material])
        else:
            args = (ACTOR, 0)
        for i, value in enumerate(args):
            if i < 4:
                cpu.reg_write(reg.UC_MIPS_REG_A0 + i, value)
            else:
                write(SP+4*i, "I", value)
        cpu.reg_write(reg.UC_MIPS_REG_SP, SP)
        cpu.reg_write(reg.UC_MIPS_REG_RA, EXIT)
        cpu.emu_start(ROUTES[route], EXIT, count=20000)
        assert cpu.reg_read(reg.UC_MIPS_REG_PC) == EXIT and cpu.reg_read(reg.UC_MIPS_REG_SP) == SP
        if route == 3:
            assert cpu.reg_read(reg.UC_MIPS_REG_V0) == 1
        if route == 0 and material >= 6:
            assert not events
        yield events, read(EFFECT, 512)


if __name__ == "__main__":
    image = (GAME / "conker.us.bin").read_bytes()
    raw = compile_raw(GAME / "src/game/generated_200930.c", "func_151D3480", 563*4)
    retail = execute(image, image[OFFSET:OFFSET+564*4])
    ids, calls, paths = set(), set(), set()
    for n, (expected, actual) in enumerate(zip(retail, execute(image, raw), strict=True)):
        assert expected == actual, (n, expected[0], actual[0])
        for pc, args, result in actual[0]:
            calls.add(pc)
            if pc in (0x150AC9C0, 0x15145128, 0x15132A4C):
                paths.add((pc, bool(result)))
            if pc == 0x150AC9C0 and n == 0:
                assert args[:6] == struct.unpack(">6I", pack("6f", -11.5, 15.75, 29, 1, 2, 3))
            if pc == 0x15132A4C:
                ids.add(struct.unpack_from(">H", args[0], 0x56)[0])
    assert len(paths) == 6, paths
    assert ids == {12, 52, 77, 87, 88} and len(calls) == 12, (ids, calls)
    print(f"{n+1} raw impact comparisons passed")
