#!/usr/bin/env python3
"""Compare unpatched projectile setup and its two action callers with the US image."""
from pathlib import Path
import struct
import hashlib
import subprocess
import sys
import tempfile

from unicorn import Uc, UC_ARCH_MIPS, UC_HOOK_CODE, UC_MODE_BIG_ENDIAN, UC_MODE_MIPS32
from unicorn import mips_const as reg

GAME = Path(__file__).resolve().parents[1] / "conker"
sys.path.insert(0, str(GAME.parent))
from tools.pad_generated_object import parse_object

ENTRY, WRAPPER = 0x151C0698, 0x151B8668
ACTOR, PARTNER = 0x800CC2D0, 0x800CC2D0 + 0x32C
CAMERA, MODEL, AIM, FILTER, SHOT = 0x80110000, 0x80111000, 0x80112000, 0x80113000, 0x80114000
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
    assert fn["size"] == size, (name, fn, size)
    code = bytearray(text[start:start+size])
    if name == "func_151C0698":
        # The trace direction local moves 54 stack accesses down one word.
        # Reverse only these displacements and check the pre-change IDO body.
        words = list(struct.unpack(">665I", code))
        for i in (
            178, 179, 184, 185, 187, 188, 203, 204, 209, 210, 211, 217,
            309, 311, 312, 313, 404, 407, 412, 413, 414, 415, 419, 420, 428,
            521, 533, 542, 556, 562, 563, 564, 565, 566, 567, 569, 570, 571,
            572, 574, 581, 583, 584, 586, 591, 605, 615, 616, 624, 626, 627,
            629, 652, 656,
        ):
            assert (words[i] >> 21) & 31 == 29
            words[i] += 4
        assert hashlib.sha256(pack("665I", *words)).hexdigest() == (
            "021e33e801f3cc1eea15310f2f30a4f5fffc2f7b40c5b5624a8b8c401c216c73")
    count = 0
    for offset in range(0, size, 4):
        for kind, name in refs.get(start+offset, []):
            address = {"cosf": 0x15047C00, "sinf": 0x15047D60, "memcpy": 0x10022EC0}.get(name)
            if address is None:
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
    assert count == (66 if size == 665 * 4 else 5)
    return bytes(code)


def execute(image, code, wrapper):
    cpu = Uc(UC_ARCH_MIPS, UC_MODE_BIG_ENDIAN | UC_MODE_MIPS32)
    cpu.mem_map(0, 0x200000)
    cpu.mem_map(0x15000000, 0x200000)
    cpu.mem_map(0x10001000, 0x2D000)
    cpu.mem_write(0x10001000, image[0x1000:0x2D4B0])
    cpu.mem_write(0x15000000, image[0x2D4B0:0x2275E0])
    cpu.mem_write(0x82B20, image[0x2275E0:0x255880])
    cpu.mem_write(ENTRY, code)
    cpu.mem_write(WRAPPER, wrapper)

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
        nonlocal seed
        result = 0
        if pc == ENTRY:
            events.append((pc, arg(0), arg(1), read(arg(2), 16), arg(3), arg(4), arg(5)))
            return
        if pc == 0x151C1798:
            write(arg(1), "3f", 12, 65, -128)
        elif pc == 0x15145740:
            write(arg(1), "3f", 600, 0, 800)
        elif pc == 0x151D5B6C:
            events.append((pc, read(arg(0), 12), read(arg(1), 12), arg(2), arg(3), read(arg(4), 16)))
            result = 0x74
        elif pc == 0x151C1D5C:
            events.append((pc, read(arg(1), 12), read(arg(2), 12), arg(13)))
            hit = (-25, 97.5, 93) if n % 19 == 0 else (71, 93, -127)
            write(arg(3)+4, "4f", 400, *hit)
            write(arg(3)+0x59, "B", int(n % 3 != 0))
            write(arg(10), "3f", 33, 44, 55)
            write(arg(11), "f", 0 if n % 2 else 65)
            write(arg(12), "9I", *range(9))
        elif pc == 0x15132A4C:
            assert (arg(1), arg(2), arg(3)) == (3, 255, 208)
            events.append((pc, read(arg(0), 124), arg(4), arg(5)))
            result = 0 if n % 5 == 0 else SHOT
        elif pc == 0x10022EC0:
            data = read(arg(1), arg(2))
            events.append((pc, arg(0), data))
            uc.mem_write(arg(0) & 0x1FFFFFFF, data)
            result = arg(0)
        elif pc == 0x151602C0:
            events.append((pc, read(arg(0), 5), read(arg(1), 12), *(arg(i) for i in range(2, 11))))
            result = 0x80115000
        elif pc == 0x15134908:
            events.append((pc, read(arg(0), 25), arg(1), arg(2), arg(3)))
            result = 0x80116000 if n % 7 else 0
        elif pc == 0x1000FA64:
            events.append((pc, *(arg(i) for i in range(12))))
            result = 0xBA17
        elif pc in (0x150ADA20, 0x150ADA68):
            seed = (seed * 1664525 + 1013904223) & 0xFFFFFFFF
            events.append((pc, seed))
            if pc == 0x150ADA68:
                uc.reg_write(reg.UC_MIPS_REG_T8, 0x3F000000 | (seed >> 9))
                return
            result = seed
        elif pc == 0x15145EA4:
            for i in range(arg(3)):
                src, dst = (int.from_bytes(read(arg(j)+4*i, 4), "big") for j in (0, 1))
                events.append((pc, read(src, 12), arg(2)))
                write(dst, "3f", 5+i, 10+i, 20+i)
        elif pc == 0x15102B38:
            events.append((pc, arg(0), arg(1), read(arg(2), 12), read(arg(3), 12), read(arg(4), 8),
                           arg(5), arg(6), arg(7), read(arg(8), 12), *(arg(i) for i in range(9, 14))))
        elif pc == 0x15103254:
            events.append((pc, arg(0), arg(1), arg(2), read(arg(3), 12), arg(4), arg(5), arg(6)))
        elif pc == 0x151C1860:
            events.append((pc, read(arg(0), 12), arg(1), arg(2)))
        else:
            events.append((pc, arg(0)))
            result = {0x151B8400: 0x80117000, 0x151B8908: 0x80118000}.get(pc, 0)
        uc.reg_write(reg.UC_MIPS_REG_V0, result)
        uc.reg_write(reg.UC_MIPS_REG_PC, uc.reg_read(reg.UC_MIPS_REG_RA))

    write(0x150ADA68, "2I", 0x03E00008, 0x44980000)
    for pc in (ENTRY, 0x151C1798, 0x15145740, 0x151D5B6C, 0x151C1D5C, 0x15132A4C,
               0x10022EC0, 0x151602C0, 0x15134908, 0x1000FA64, 0x150ADA20, 0x150ADA68,
               0x15145EA4, 0x15102B38, 0x15103254, 0x151C1860, 0x151B8400, 0x151B8908,
               0x151C1FB8, 0x1516972C):
        cpu.hook_add(UC_HOOK_CODE, call, begin=pc, end=pc)
    for n in range(768):
        route = n // 256
        events, seed = [], n
        cpu.mem_write((SP-4096) & 0x1FFFFFFF, bytes([n & 255]) * 4200)
        cpu.mem_write(SHOT & 0x1FFFFFFF, bytes(640))
        write(0x800D154C, "I", ACTOR)
        write(0x800E0BCE, "B", 1)
        write(0x800BE616, "B", n & 1)
        write(0x800BE9F0, "I", (36, 43, 12)[n % 3])
        write(0x80082FA0, "I", n % 4)
        write(0x8008FD8C, "b", n % 6)
        write(ACTOR+4, "B", 0x77 if route == 2 else (0x28 if n % 13 == 0 else 7))
        write(ACTOR+0x14, "3f", -25, 32.5, 93)
        write(ACTOR+0x65, "B", n >> 1 & 1)
        write(ACTOR+0x74, "B", 15 if n % 11 == 0 else 1)
        write(ACTOR+0x1D4, "I", MODEL if n & 4 else 0)
        write(ACTOR+0x318, "II", CAMERA if n & 8 else 0, AIM)
        write(CAMERA+0x23D, "B", 33)
        write(AIM+0x197, "B", n >> 4 & 1)
        write(AIM+0x128, "B", 16 if n & 32 else 0)
        write(AIM+0x130, "6f", 0, 0, 1, 70, 60, 50)
        write(PARTNER+0x31C, "I", AIM+512)
        write(AIM+512+0x130, "6f", 1, 0, 0, 42, 43, 44)
        write(FILTER, "4I", 1, ACTOR, 0, 0)
        for i, value in enumerate((ACTOR, PARTNER if n & 64 else 0, FILTER, 7)):
            cpu.reg_write(reg.UC_MIPS_REG_A0+i, value)
        write(SP+16, "II", 99, 5)
        cpu.reg_write(reg.UC_MIPS_REG_SP, SP)
        cpu.reg_write(reg.UC_MIPS_REG_RA, EXIT)
        cpu.emu_start((ENTRY, 0x15070144, 0x15070300)[route], EXIT, count=100000)
        assert cpu.reg_read(reg.UC_MIPS_REG_PC) == EXIT and cpu.reg_read(reg.UC_MIPS_REG_SP) == SP
        entry = next(e for e in events if e[0] == ENTRY)
        if route:
            assert entry[-2:] == (255, 1)
            assert entry[3] == (pack("4I", 1, ACTOR, 0, 0) if route == 1 else
                                pack("4I", 3, ACTOR, PARTNER, ACTOR))
        if any(e[0] == 0x15134908 for e in events):
            assert read(SHOT+0x1FC, 4) == pack("I", 0x80116000 if n % 7 else 0)
        yield events, read(SHOT, 640)


if __name__ == "__main__":
    image = (GAME / "conker.us.bin").read_bytes()
    root = GAME / "src/game"
    raw = compile_raw(root / "generated_1ED0F0.c", "func_151C0698", 665*4)
    link = compile_raw(root / "generated_1E58B0.c", "func_151B8668", 35*4)
    offset = OFFSET + WRAPPER - ENTRY
    retail = execute(image, image[OFFSET:OFFSET+669*4], image[offset:offset+140])
    seen = set()
    outcomes = set()
    for n, (expected, actual) in enumerate(zip(retail, execute(image, raw, link), strict=True)):
        assert expected == actual, n
        calls = {e[0] for e in actual[0]}
        seen.update(calls)
        outcomes.add((0x15132A4C in calls, 0x10022EC0 in calls))
    assert outcomes == {(False, False), (True, False), (True, True)}
    assert {0x15134908, 0x151C1860, 0x151602C0, 0x1000FA64, 0x151C1D5C} <= seen
    print(f"{n+1} raw projectile comparisons passed")
