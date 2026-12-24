#!/usr/bin/env python3
"""Compare controller state and helper calls through both dispatch paths."""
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

ENTRY, SP, ACTOR = 0x150CE740, 0x801F0000, 0x80110000
STATE, PLAYER, RECORD = 0x80120000, 0x800CC2D0, 0x80160000
HELPERS = (0x1504C854, 0x1505A630, 0x1505A5CC, 0x150ADA20,
           0x15052590, 0x15052F9C, 0x1505327C, 0x15063168)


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
    assert count == 72
    return bytes(code)


def exercise(image, code):
    cpu = Uc(UC_ARCH_MIPS, UC_MODE_BIG_ENDIAN | UC_MODE_MIPS32)
    cpu.mem_map(0, 0x200000)
    cpu.mem_map(0x15000000, 0x200000)
    cpu.mem_write(0x82B20, image[0x2275E0:0x255880])
    cpu.mem_write(0x15000000, image[0x2D4B0:0x2D4B0+0x100000])
    cpu.mem_write(ENTRY, code)
    write = lambda p, b: cpu.mem_write(p & 0x1FFFFFFF, b)
    read = lambda p, n: bytes(cpu.mem_read(p & 0x1FFFFFFF, n))
    routes = ((0x1504AB00, 0x1504AB34), (0x1504AC50, 0x1504AC78))
    seen = set()
    results = []

    def hook(cpu, pc, size, context):
        seen.add(pc)
        sp = cpu.reg_read(reg.UC_MIPS_REG_SP)
        assert sp == SP - 72
        args = tuple(cpu.reg_read(reg.UC_MIPS_REG_A0+i) for i in range(4))
        if pc == 0x1505A630:
            args = (cpu.reg_read(reg.UC_MIPS_REG_F12), cpu.reg_read(reg.UC_MIPS_REG_F14), args[2])
            cpu.reg_write(reg.UC_MIPS_REG_V0, 0x1000)
        elif pc == 0x1505A5CC:
            cpu.reg_write(reg.UC_MIPS_REG_F0, 0x41000000)
            args = args[:1]
        elif pc == 0x150ADA20:
            cpu.reg_write(reg.UC_MIPS_REG_V0, 0xABCDE000 + len(trace))
            args = ()
        else:
            assert args[0] == ACTOR
            if pc == 0x15052590:
                write(ACTOR+0x7A, pack("H", 0xFFF0))
            if pc == 0x1504C854:
                write(0x800CC288, pack("I", buttons))
            if pc in (0x15052F9C, 0x1505327C):
                args += (read(sp+16, 24 if pc == 0x15052F9C else 4),)
            else:
                args = args[:1]
        trace.append((pc, args))
        cpu.reg_write(reg.UC_MIPS_REG_PC, cpu.reg_read(reg.UC_MIPS_REG_RA))

    for addr in HELPERS:
        cpu.hook_add(UC_HOOK_CODE, hook, begin=addr, end=addr)
    for _, stop in routes:
        cpu.hook_add(UC_HOOK_CODE, lambda uc, pc, size, arg: uc.emu_stop(), begin=stop, end=stop)
    for route, special, mode, buttons, case in itertools.product(
            routes, (0, 1), range(4), (0, 0x8000, 0x6000, 0xE000), range(8)):
        start, end = route
        trace = []
        write(ACTOR, bytes(812))
        write(STATE, bytes(1024))
        write(PLAYER, bytes(812*2))
        write(ACTOR, pack("IB", 31, 33 if special else 1))
        write(ACTOR+0x31C, pack("I", STATE))
        write(ACTOR+0x124, b"\x01")
        write(ACTOR+0x13C, bytes([int(mode == 1)]))
        write(ACTOR+0x76, pack("HHH", 0x7000, 0x1000, 0x20))
        write(ACTOR+0x3C, pack("f", (5., 34., 35., 36.)[case % 4]))
        write(ACTOR+0x84, pack("H", 10))
        write(ACTOR+0x89, bytes([255 if case == 6 else 0, int(case == 7)]))
        write(ACTOR+0x223, bytes([13 if case == 4 else 1]))
        write(ACTOR+0x232, bytes([12 if special else 16]))
        write(ACTOR+0x25C, pack("I", 0x400))
        write(STATE+0x84, bytes([int(mode == 3)]))
        write(STATE+0x120, bytes([case % 2]))
        write(STATE+0x1AC, b"\x01")
        write(STATE+512+0x27, bytes([int(case == 5)]))
        write(STATE+512+0x4C, pack("H", 0x1000))
        write(PLAYER+0x31C, pack("I", STATE+512))
        write(PLAYER+0x44, pack("f", 0. if case == 0 else 8.))
        write(0x800B0DF0, pack("I", RECORD))
        write(RECORD+0x4A, bytes([33]))
        write(0x800BE616, bytes([int(mode >= 2)]))
        write(0x800C3E78, b"\x01")
        write(0x8008FD8C, b"\x02")
        write(0x800BE64A, pack("H", buttons))
        write(0x800BE712, pack("H", buttons))
        write(0x800CC268, pack("I", 1))
        write(0x800CC280, pack("III", 0, RECORD, 0))
        write(0x800DBFF0, pack("I", 0x80170000))
        write(0x80170000+2464+0x37C, pack("f", 2.))
        cpu.reg_write(reg.UC_MIPS_REG_SP, SP)
        cpu.reg_write(reg.UC_MIPS_REG_S0, ACTOR)
        cpu.reg_write(reg.UC_MIPS_REG_T9, 0x800B0000)
        cpu.ctl_flush_tb()
        cpu.emu_start(start, ENTRY, count=20)
        assert cpu.reg_read(reg.UC_MIPS_REG_PC) == ENTRY, (route, hex(cpu.reg_read(reg.UC_MIPS_REG_PC)))
        assert cpu.reg_read(reg.UC_MIPS_REG_A0) == ACTOR
        assert cpu.reg_read(reg.UC_MIPS_REG_RA) == end
        cpu.ctl_flush_tb()
        cpu.emu_start(ENTRY, end, count=900)
        assert cpu.reg_read(reg.UC_MIPS_REG_PC) == end
        assert cpu.reg_read(reg.UC_MIPS_REG_SP) == SP
        assert cpu.reg_read(reg.UC_MIPS_REG_S0) == ACTOR
        results.append((trace, read(ACTOR, 812), read(STATE, 1024), read(PLAYER, 1624),
                        read(0x800CC280, 12)))
    assert seen == set(HELPERS), set(HELPERS)-seen
    return results


def main():
    if not __debug__:
        raise SystemExit("Enable Python assertions")
    raw = compile_raw(GAME / "src/game/generated_FB600.c", "func_150CE740", 497*4)
    retail = (GAME / "conker.us.bin").read_bytes()
    linked = (GAME / "build/conker.us.bin").read_bytes()
    offset = ENTRY - 0x15000000 + 0x2D4B0
    code = retail[offset:offset+497*4]
    assert code == linked[offset:offset+497*4]
    assert retail[offset+1988:offset+2000] == linked[offset+1988:offset+2000] == bytes(12)
    expected = exercise(retail, code)
    assert len(expected) == 512
    assert exercise(retail, raw) == expected
    assert exercise(linked, code) == expected
    assert raw == code
    # Alter the gait values and action timer.
    for index, mask in ((276, 1), (282, 1), (51, 1)):
        changed = bytearray(raw)
        changed[4*index+3] ^= mask
        try:
            if exercise(retail, bytes(changed)) != expected:
                continue
        except AssertionError:
            continue
        raise AssertionError(f"Undetected mutation at word {index}")
    print(len(expected), "controller cases each for retail, raw IDO and linked")


if __name__ == "__main__":
    main()
