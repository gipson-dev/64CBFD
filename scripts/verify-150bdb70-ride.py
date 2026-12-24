#!/usr/bin/env python3
"""Compare the ride controller callback with retail before applying word guards."""
import argparse
import itertools
from pathlib import Path
import struct
import sys
import subprocess
import tempfile

from unicorn import Uc, UC_ARCH_MIPS, UC_HOOK_CODE, UC_MODE_BIG_ENDIAN, UC_MODE_MIPS32
from unicorn import mips_const as reg

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT))
from tools.pad_generated_object import parse_object

GAME = ROOT / "conker"
BASE, OFFSET, SIZE = 0x150BDB70, 0xEB020, 800
ACTOR, STATES, CAMERA = 0x80130000, 0x80140000, 0x80150000
PLAYERS, MASK, EXCLUDED = 0x800CC2D0, 0x800CC268, 0x800D18A0
UPDATE, ADVANCE, QUERY, LAUNCH = 0x15052590, 0x15052F9C, 0x15072208, 0x1505327C
STACK, RECORD = 0x801F0000, 0x80160000
# Two indexed loads in func_1504A730 can address the same table word.
INTERACTION = (0x1504AB00, 0x1504AB38)
CALLBACK = (0x1504AC50, 0x1504AC78)
TARGETS = {30: 0x150ED748, 31: 0x150CE740, 36: BASE, 38: 0x150C3230}


def pack(fmt, *values):
    return struct.pack(">" + fmt, *values)


def bind(obj):
    text, functions, refs = parse_object(obj)
    fn = functions["func_150BDB70"]
    assert fn["value"] == 0
    code = bytearray(text[:fn["size"]])
    for offset, entries in refs.items():
        for kind, name in entries:
            address = int(name.split("_")[1], 16)
            word = int.from_bytes(code[offset:offset+4], "big")
            if kind == "R_MIPS_26":
                assert word == 0x0C000000
                word |= (address >> 2) & 0x3FFFFFF
            else:
                assert not word & 65535
                if kind == "R_MIPS_HI16":
                    word |= (address + 32768) >> 16
                else:
                    assert kind == "R_MIPS_LO16"
                    word |= address & 65535
            code[offset:offset+4] = pack("I", word)
    return bytes(code)


def execute(image, linked, code):
    cpu = Uc(UC_ARCH_MIPS, UC_MODE_BIG_ENDIAN | UC_MODE_MIPS32)
    cpu.mem_map(0, 0x200000)
    cpu.mem_map(0x15000000, 0x200000)
    cpu.mem_write(0x82B20, image[0x2275E0:0x255880])
    for start, end in (INTERACTION, CALLBACK):
        offset = start - 0x15000000 + 0x2D4B0
        block = image[offset:offset+end-start]
        assert block == linked[offset:offset+end-start]
        cpu.mem_write(start, block)
    cpu.mem_write(BASE, code)

    def read(p, length):
        return bytes(cpu.mem_read(p & 0x1FFFFFFF, length))

    def write(p, data):
        cpu.mem_write(p & 0x1FFFFFFF, data)

    def get(p, fmt="I"):
        return struct.unpack(">" + fmt, read(p, struct.calcsize(">"+fmt)))[0]

    def prepare(route, index, flags=0):
        write(ACTOR, pack("I", index))
        write(ACTOR + 0x25C, pack("I", flags))
        write(0x800B0DF0, pack("I", RECORD))
        write(RECORD + 0x4A, bytes([index + 2 if index else 0]))
        cpu.reg_write(reg.UC_MIPS_REG_SP, STACK)
        cpu.reg_write(reg.UC_MIPS_REG_S0, ACTOR)
        cpu.reg_write(reg.UC_MIPS_REG_RA, 0)
        cpu.reg_write(reg.UC_MIPS_REG_A0, 0)
        # The second block starts after the high half of D_800B0DF0 was loaded.
        cpu.reg_write(reg.UC_MIPS_REG_T9, 0x800B0000 if route == CALLBACK else 0)

    # Test address selection only. Game state reachability is a separate question.
    for route in (INTERACTION, CALLBACK):
        start, end = route
        for index, target in TARGETS.items():
            prepare(route, index)
            cpu.emu_start(start, target, count=20)
            assert cpu.reg_read(reg.UC_MIPS_REG_PC) == target
            assert cpu.reg_read(reg.UC_MIPS_REG_A0) == ACTOR
            assert cpu.reg_read(reg.UC_MIPS_REG_RA) == (end-4 if route == INTERACTION else end)
        for index, flags in ([(0, 0), (36, 0x200)] if route == INTERACTION else [(0, 0)]):
            prepare(route, index, flags)
            cpu.emu_start(start, end, count=20)
            assert cpu.reg_read(reg.UC_MIPS_REG_PC) == end
            assert cpu.reg_read(reg.UC_MIPS_REG_RA) == 0

    def hook(cpu, pc, size, context):
        assert cpu.reg_read(reg.UC_MIPS_REG_A0) == ACTOR
        calls.append(pc)
        args = tuple(cpu.reg_read(reg.UC_MIPS_REG_A1+i) for i in range(3))
        sp = cpu.reg_read(reg.UC_MIPS_REG_SP)
        assert sp == STACK - 96
        if pc == UPDATE:
            write(ACTOR + 0x232, bytes([phase]))
        elif pc == ADVANCE:
            assert args == (0x42C80000, joint, 4)
            assert read(sp+16, 24) == pack("6I", 0, idle+2, 0, 0, 0, 0)
        elif pc == QUERY:
            assert args[0] == 0
            cpu.reg_write(reg.UC_MIPS_REG_V0, ACTOR if path == "busy" else 0)
            if path == "replace":
                write(MASK, pack("I", 1 << 24 | 1))
                write(EXCLUDED, pack("H", 1))
        elif pc == LAUNCH:
            assert args == (0x42300000, 0x404CCCCD, idle+1)
            assert get(sp+16) == joint and get(ACTOR+0x124, "B") == target
            write(PLAYERS + target*812 + 0x31C, pack("I", STATES+25*512))
        cpu.reg_write(reg.UC_MIPS_REG_PC, cpu.reg_read(reg.UC_MIPS_REG_RA))

    for address in (UPDATE, ADVANCE, QUERY, LAUNCH):
        cpu.hook_add(UC_HOOK_CODE, hook, begin=address, end=address)
    # Stop at the first instruction after each dispatch block.
    cpu.ctl_flush_tb()
    for end in (INTERACTION[1], CALLBACK[1]):
        cpu.hook_add(UC_HOOK_CODE, lambda uc, pc, size, arg: uc.emu_stop(), begin=end, end=end)

    paths = ("other", "active", "empty", "excluded", "busy", "replace", "high", "skip", "first")
    results = []
    for route, special, clear, control, path in itertools.product(
            (INTERACTION, CALLBACK),
            (False, True), (0, 1), ("none", "null", "off", 180., 180.25, -21.75), paths):
        idle, joint = (10, 1) if special else (1, 3)
        phase = idle + {"other": 3, "active": 1}.get(path, 0)
        target = {"replace": 24, "skip": 24, "first": 0}.get(path)
        calls = []
        write(ACTOR, bytes(812))
        write(ACTOR+4, bytes([35 if special else 1]))
        write(ACTOR+0x66, bytes([0xA5]))
        write(ACTOR+0x124, bytes([255]))
        write(ACTOR+0x13C, bytes([0 if control == "none" else 106]))
        write(ACTOR+0x2E4, pack("iI", -17, 2))
        write(ACTOR+0x2FC, b"\xff")
        write(0x800BE616, bytes([clear]))
        write(MASK, pack("I", {"empty": 0, "high": 1 << 25, "skip": 0x100001F}.get(path, 1)))
        write(EXCLUDED, pack("H", int(path == "excluded")))
        write(PLAYERS, bytes(812*25))
        write(STATES, bytes(512*26))
        for i in range(25):
            write(PLAYERS+i*812+0x31C, pack("I", STATES+i*512))
        if path == "skip":
            for p in (PLAYERS+0x127, PLAYERS+812+0x65, STATES+2*512+0x19B,
                      STATES+3*512+0x197, PLAYERS+4*812+0x13C):
                write(p, b"\xff")
        write(STATES+25*512+0x19E, b"\xff\xff")
        enabled = isinstance(control, float)
        if control != "off":
            write(PLAYERS+6*812+0x318, pack("I", CAMERA))
            write(CAMERA+0x23D, bytes([3]))
        if control == "null":
            write(PLAYERS+6*812+0x31C, bytes(4))
        if enabled:
            write(STATES+6*512+0x197, bytes([1]))
            write(STATES+6*512+0x16C, pack("ff", 90., control))
        prepare(route, 36)
        cpu.emu_start(route[0], 0x15000000, count=2000)
        assert cpu.reg_read(reg.UC_MIPS_REG_PC) == route[1]
        assert cpu.reg_read(reg.UC_MIPS_REG_SP) == STACK
        assert cpu.reg_read(reg.UC_MIPS_REG_S0) == ACTOR
        if route == INTERACTION:
            assert cpu.reg_read(reg.UC_MIPS_REG_T7) == 36
        expected = [UPDATE]
        if path == "active":
            expected.append(ADVANCE)
        elif path in ("busy", "replace", "high", "skip", "first"):
            expected.append(QUERY)
        if target is not None:
            expected.append(LAUNCH)
            assert get(STATES+25*512+0x24, "H") == 600
            assert get(STATES+25*512+0x19E, "H") == 0
            assert get(STATES+target*512+0x24, "H") == 0
        assert calls == expected
        assert get(ACTOR+0x124, "B") == (255 if target is None else target)
        assert get(ACTOR+0x2FC, "B") == (0 if control in ("none", "off") else 8)
        assert get(ACTOR+0x66, "B") == (0x85 if clear and not enabled else 0xA5)
        assert get(ACTOR+0x2E8) == int(enabled)
        assert get(ACTOR+0x2E4, "i") == (int((control-360*(control > 180))*10) if enabled else -14)
        assert get(ACTOR+0x76, "H") == get(ACTOR+0x7A, "H") == (16384 if enabled else 0)
        results.append((calls, read(ACTOR, 812), read(PLAYERS, 25*812), read(STATES, 26*512)))
    return results


def main():
    if not __debug__:
        raise SystemExit("Checks require Python assertions enabled")
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--source", type=Path, default=GAME / "src/game/generated_EB020.c")
    args = parser.parse_args()
    image = (GAME / "conker.us.bin").read_bytes()
    assert image.count(pack("I", BASE)) == 1
    assert image[0x22AB64:0x22AB68] == pack("I", BASE)
    jal = pack("I", 0x0C000000 | ((BASE >> 2) & 0x3FFFFFF))
    assert all(image[i:i+4] != jal for i in range(0x2D4B0, 0x2275E0, 4))
    retail = image[OFFSET:OFFSET+SIZE]
    linked = (GAME / "build/conker.us.bin").read_bytes()
    assert linked[OFFSET:OFFSET+SIZE] == retail
    for index, target in TARGETS.items():
        offset = 0x2275E0 + 0x80086014 - 0x80082B20 + index * 4
        assert linked[offset:offset+4] == image[offset:offset+4] == pack("I", target)
    source = args.source.read_text()

    def compile_code(text):
        with tempfile.TemporaryDirectory(dir=GAME / "build") as temp:
            assert "GLOBAL_ASM" not in text and "void func_150BDB70(" in text
            work = Path(temp).relative_to(GAME)
            source_file, obj = work / "ride.c", work / "ride.o"
            (GAME / source_file).write_text(text)
            flags = """
                -c -32 -G 0 -Xfullwarn -Xcpluscomm -signed -nostdinc -non_shared
                -Wab,-r4300_mul -D_LANGUAGE_C -D_FINALROM -DF3DEX_GBI_2 -D_MIPS_SZLONG=32
                -woff 649,838 -I . -I include -I include/2.0L -I include/2.0L/PR
                -I include/libc -I src/libultra/os -I src/libultra/audio -I src/libultra/io
                -O2 -g3 -mips2 -o32
            """.split()
            subprocess.run(["../ido/ido5.3_recomp/cc", *flags, "-o", obj, source_file], cwd=GAME, check=True)
            return bind(GAME / obj)

    code = compile_code(source)
    assert len(code) == SIZE and code[:112] == retail[:112] and code[160:] == retail[156:-4]
    expected = execute(image, linked, retail)
    assert execute(image, linked, code) == expected
    print(len(expected), "cases per build, retail and raw IDO agree")


if __name__ == "__main__":
    main()
