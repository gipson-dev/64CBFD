#!/usr/bin/env python3
"""Compare the raw interaction 30 callback and both dispatch paths with the US image."""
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

ENTRY = 0x150ED748
ROUTES = ((0x1504AB00, 0x1504AB34), (0x1504AC50, 0x1504AC78))
ACTOR, PLAYERS, STATES = 0x80110000, 0x800CC2D0, 0x80120000
VIEWS, BUTTONS, RECORD = 0x80130000, 0x80140000, 0x80150000
SP = 0x801F0000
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
            if name in ("sinf", "cosf"):
                address = 0x15047D60 if name == "sinf" else 0x15047C00
            else:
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
    assert count == 151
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

    def fp(i):
        return cpu.reg_read(reg.UC_MIPS_REG_F0 + i) & 0xFFFFFFFF

    def call(uc, pc, size, user):
        result = 0
        if pc == ENTRY:
            assert arg(0) == ACTOR
            events.append((pc,))
            return
        if pc == 0x150AC9C0:
            args = (fp(12), fp(14), *(arg(i) for i in range(2, 8)), read(arg(11), 4),
                    arg(12), arg(13), arg(14))
            result = n >> 3 & 1
            if result:
                write(arg(11), "f", 950)
                for i in range(8, 11):
                    write(arg(i), "f", i)
        elif pc == 0x151452C4:
            args = (read(arg(0), 12), read(arg(1), 12), arg(2), arg(3))
            write(arg(4), "3f", 1, 2, 3)
            write(arg(5), "3f", 4, 5, 6)
            write(arg(6), "f", 500 + n % 4 * 200)
            write(arg(7), "f", 1250)
            result = n >> 4 & 1
        elif pc == 0x150ED298:
            args = tuple(arg(i) for i in range(6))
            cpu.reg_write(reg.UC_MIPS_REG_F0, f((n % 5 - 2) * 2760))
        elif pc in (0x150ED234, 0x1505A6F8):
            args = (arg(0), arg(1), read(arg(1)+20, 12))
            cpu.reg_write(reg.UC_MIPS_REG_F0, f(10 if n % 3 else 110))
        elif pc in (0x150ED1D0, 0x150484A0):
            args = (fp(12), fp(14))
            cpu.reg_write(reg.UC_MIPS_REG_F0, f((n % 5 - 2) * 21 if pc == 0x150ED1D0 else 0.6))
        else:
            arity = {0x1508DAEC: 2, 0x1507BB28: 2, 0x1504C854: 1, 0x15052590: 1,
                     0x15052F9C: 10, 0x1505327C: 5, 0x150ED638: 3, 0x1514D3B0: 4}
            args = tuple(arg(i) for i in range(arity[pc]))
            if pc == 0x1507BB28:
                result = RECORD
            if pc == 0x15052590:
                args += (read(ACTOR+0x78, 4), read(ACTOR+0x44, 4))
                write(ACTOR+0x7A, "H", n * 1331 & 65535)
                if n % 47 == 0:
                    write(ACTOR, "I", 0)
        events.append((pc, args))
        cpu.reg_write(reg.UC_MIPS_REG_V0, result)
        cpu.reg_write(reg.UC_MIPS_REG_PC, cpu.reg_read(reg.UC_MIPS_REG_RA))

    helpers = (ENTRY, 0x150AC9C0, 0x151452C4, 0x150ED298, 0x150ED234, 0x1505A6F8,
               0x150ED1D0, 0x150484A0, 0x1508DAEC, 0x1507BB28, 0x1504C854, 0x15052590,
               0x15052F9C, 0x1505327C, 0x150ED638, 0x1514D3B0)
    for pc in helpers:
        cpu.hook_add(UC_HOOK_CODE, call, begin=pc, end=pc)
    for n in range(2048):
        events = []
        mode = n % 8
        multi = n >> 3 & 1
        slot = n >> 4 & 1 if multi else 0
        driver = PLAYERS + slot * 812
        state = STATES + slot * 512
        turret = STATES + 0x4000
        cpu.mem_write(ACTOR & 0x1FFFFFFF, bytes(812))
        cpu.mem_write(PLAYERS & 0x1FFFFFFF, bytes(25*812))
        cpu.mem_write(STATES & 0x1FFFFFFF, bytes(0x4200))
        cpu.mem_write((SP-1024) & 0x1FFFFFFF, bytes([n % 256])*1024)
        write(ACTOR, "IB", 30, (40, 119, 21)[n % 3])
        write(ACTOR+20, "3f", 32.25, 40.5, -128.75)
        write(ACTOR+60, "3f", n % 41 - 20.25, 45, n % 25 - 12)
        write(ACTOR+0x7A, "H", 63530)
        write(ACTOR+0x89, "B", int(n % 13 == 1))
        write(ACTOR+0xB8, "f", 0.5)
        write(ACTOR+0xC4, "f", 22)
        write(ACTOR+0x127, "B", slot)
        write(ACTOR+0x13C, "B", int(mode != 0))
        write(ACTOR+0x1CA, "B", int(n % 11 != 0))
        write(ACTOR+0x22B, "b", n % 161 - 80)
        write(ACTOR+0x232, "B", 13 if n % 9 == 0 else 0)
        write(ACTOR+0x25C, "I", 0x400)
        write(ACTOR+0x31C, "I", turret)
        write(turret+0x129, "bb", -1 if mode == 1 else 2, n % 7 - 3)
        write(turret+0x1B8, "ff", n % 140 - 40, n % 500 - 50)
        write(turret+0x120, "B", int(n % 13 == 7))
        write(0x800BE728, "I", BUTTONS+64)
        for i in range(4):
            p = PLAYERS + i*812
            write(p+0x31C, "I", STATES+i*512)
            write(p+20, "3f", 110+i*55, 10, 15+i*17)
            write(p+60, "3f", 7.25, 33, 20 if n % 2 else 0)
            write(p+0x20, "f", 20)
            write(p+0x28, "f", 80)
            write(p+0xF8, "I", 64)
            write(p+0x128, "B", i)
            write(p+0x1AA, "h", -32)
            write(p+0x1CA, "B", int(n % 17 != 0))
            write(BUTTONS+64+i*4, "I", BUTTONS+i*2)
            write(BUTTONS+i*2, "H", (0, 0x8000, 0x10, 0x2000)[n // 7 % 4])
            write(0x800BE710+i*2, "H", 0x2000 if n % 5 else 0)
            write(0x800BE748+i*6, "HbbH", n // 3 % 4, n % 161 - 80, 45, 0)
            view = VIEWS+i*0x9A0
            write(view+0x2BC, "3f", 1, 2, 3)
            write(view+0x2F8, "3f", -11, -14, 47)
            write(view+0x3D4, "I", driver)
        write(0x800DBFF0, "I", VIEWS)
        write(0x800BE616, "B", multi)
        write(0x8008FD8C, "b", 4)
        write(0x800C3E78, "B", n % 6)
        write(0x800CC268, "I", 1)
        write(0x800CC288, "I", 0)
        write(0x800BE9A4, "f", (0.5, 1.0, 1.5)[n % 3])
        write(0x800BE9E4, "I", 2)
        write(0x800E0BCE, "bb", 1 if mode == 7 else 0, 0)
        write(state+0x84, "B", int(mode in (1, 2)))
        write(state+0x128, "B", (0x80, 0x10, 1, 2)[n // 5 % 4])
        write(state+0x12C, "H", n // 3 % 5)
        write(state+0x197, "B", int(mode >= 5))
        write(driver+0x197, "B", int(mode == 5))
        write(driver+0x16C, "ff", 810 if n % 3 else -810, -721 if n % 5 else 721)
        write(0x800B0DF0, "I", RECORD)
        write(RECORD+0x4A, "B", 32)
        cpu.reg_write(reg.UC_MIPS_REG_SP, SP)
        cpu.reg_write(reg.UC_MIPS_REG_S0, ACTOR)
        cpu.reg_write(reg.UC_MIPS_REG_T9, 0x800B0000)
        start, stop = ROUTES[n // 1024]
        try:
            cpu.emu_start(start, stop, count=20000)
        except Exception:
            print(n, hex(cpu.reg_read(reg.UC_MIPS_REG_PC)), [hex(x[0]) for x in events][-8:])
            raise
        assert cpu.reg_read(reg.UC_MIPS_REG_PC) == stop and cpu.reg_read(reg.UC_MIPS_REG_SP) == SP, (n,hex(cpu.reg_read(reg.UC_MIPS_REG_PC)),hex(cpu.reg_read(reg.UC_MIPS_REG_SP)), events[:6])
        assert cpu.reg_read(reg.UC_MIPS_REG_S0) == ACTOR and events[0] == (ENTRY,)
        yield (events, read(ACTOR, 812), read(STATES, 0x800), read(turret, 512),
               read(PLAYERS, 812*4), read(0x800BE748, 24), read(0x800CC288, 4))


if __name__ == "__main__":
    image = (GAME / "conker.us.bin").read_bytes()
    raw = compile_raw(GAME / "src/game/generated_11A680.c", "func_150ED748", 5436)
    retail = execute(image, image[OFFSET:OFFSET+5436])
    calls = set()
    coverage = set()
    for n, (expected, actual) in enumerate(zip(retail, execute(image, raw), strict=True)):
        if expected != actual:
            print(n, [(a,b) for a,b in zip(expected[0],actual[0]) if a!=b][:2])
            print([(i,j,x,y) for i in range(1,7) for j,(x,y) in enumerate(zip(expected[i],actual[i])) if x!=y][:12])
            raise AssertionError((n, len(expected[0]), len(actual[0])))
        calls.update(x[0] for x in actual[0])
        events, actor, _, turret, players, _, _ = actual
        if int.from_bytes(actor[:4], "big"):
            pitch, yaw = struct.unpack_from(">ff", turret, 0x1B8)
            assert -20 <= pitch <= 80 and 0 <= yaw <= 360
            if pitch in (-20, 80):
                coverage.add(pitch)
        if any(event[0] == 0x150AC9C0 for event in events):
            slot = (n >> 4 & 1) if n & 8 else 0
            coverage.add("actor" if players[slot*812 + 0x128] & 64 else "other")
    assert coverage == {-20, 80, "actor", "other"}, coverage
    assert len(calls) == 16, calls
    print(f"{n+1} raw turret comparisons passed across both dispatch paths")
