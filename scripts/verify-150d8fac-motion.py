#!/usr/bin/env python3
"""Exercise motion samples through the second effect dispatch table."""
import argparse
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

ENTRY, SIZE = 0x150D8FAC, 1152
SP, ACTOR, OWNER, STATE, DATA, RING = (0x801F0000, 0x80110000, 0x80120000,
                                     0x80130000, 0x80140000, 0x80150000)


def pack(fmt, *values):
    return struct.pack(">" + fmt, *values)


def execute(image, code):
    cpu = Uc(UC_ARCH_MIPS, UC_MODE_BIG_ENDIAN | UC_MODE_MIPS32)
    cpu.mem_map(0, 0x200000)
    cpu.mem_map(0x15000000, 0x200000)
    cpu.mem_write(0x15000000, image[0x2D4B0:0x2275E0])
    cpu.mem_write(0x82B20, image[0x2275E0:0x255880])
    cpu.mem_write(ENTRY, code)

    def write(ptr, data):
        cpu.mem_write(ptr & 0x1FFFFFFF, data)

    def read(ptr, size):
        return bytes(cpu.mem_read(ptr & 0x1FFFFFFF, size))

    def hook(cpu, pc, size, data):
        calls.append(pc)
        if pc == 0x15145740:
            write(cpu.reg_read(reg.UC_MIPS_REG_A3), pack("3f", -3, 7, 1))
        if pc in (0x15145740, 0x1516972C):
            cpu.reg_write(reg.UC_MIPS_REG_PC, cpu.reg_read(reg.UC_MIPS_REG_RA))
        if pc == 0x150D8D84:
            emitted.append(cpu.reg_read(reg.UC_MIPS_REG_A0))

    for pc in (ENTRY, 0x15145740, 0x1516972C, 0x150D8D84, 0x150D8E1C):
        cpu.hook_add(UC_HOOK_CODE, hook, begin=pc, end=pc)
    results = []
    cases = itertools.product(("ok", "dead", "state", "inactive", "reused"),
                              ((0, 0), (1, 0), (1, 0x2000)), (0.01, 0.03, 0.05),
                              ((0, 1), (1, 0), (1.25, 0), (6.5, 1)), (0, 3))
    for mode, (flags, buttons), scale, (pending, dt), count in cases:
        calls, emitted = [], []
        write(ACTOR, bytes(160))
        write(ACTOR + 0x1E, pack("H", 2))
        write(ACTOR + 0x25, bytes([4]))
        write(ACTOR + 0x2C, bytes([count, 0, count, 0, 1]))
        write(ACTOR + 0x94, pack("II", RING, DATA))
        write(OWNER, pack("I", int(mode != "inactive")))
        write(OWNER + 0x14, pack("3f", 7, -6, 5))
        write(OWNER + 0x3B, bytes([4]))
        write(OWNER + 0x1CA, pack("B", int(mode != "dead")))
        write(OWNER + 0x31C, pack("I", STATE))
        write(STATE + 0x78, bytes([2 if mode == "state" else 3]))
        write(STATE + 0x8A, pack("H", buttons))
        write(DATA, pack("IB", OWNER, 5 if mode == "reused" else 4))
        write(DATA + 0x14, pack("7f", 1, 2, -3, 2, -4, 8, 0.5))
        write(DATA + 0x34, pack("3f", pending, 0, scale))
        write(DATA + 0x4C, bytes([flags]))
        write(RING, bytes([0xAA]) * 160)
        write(0x800BE9A4, pack("f", dt))
        cpu.reg_write(reg.UC_MIPS_REG_SP, SP)
        cpu.reg_write(reg.UC_MIPS_REG_A0, ACTOR)
        cpu.reg_write(reg.UC_MIPS_REG_RA, 0x15000000)
        cpu.emu_start(0x15147740, 0x15000000, count=10000)
        assert cpu.reg_read(reg.UC_MIPS_REG_PC) == 0x15000000
        assert cpu.reg_read(reg.UC_MIPS_REG_SP) == SP
        assert calls.count(ENTRY) == 1
        removed = mode in ("inactive", "reused")
        assert calls.count(0x1516972C) == int(removed), (mode, calls)
        assert calls.count(0x150D8E1C) == int(mode in ("dead", "state")), mode
        n = 0 if removed or pending <= 1 else int(pending)
        assert emitted == [RING + 36 * ((count+i) % 4) for i in range(n)]
        end = count + n
        assert read(ACTOR + 0x2C, 3) == bytes([min(end, 3), max(end-3, 0) % 4, end % 4])
        for sample in emitted:
            assert read(sample + 24, 5) == bytes([0, 0, 0, 0, 255])
        results.append((calls, read(ACTOR, 160), read(DATA, 80), read(RING, 160)))
    return results


def compile_raw(source):
    assert "func_150D8FAC.s" not in source.read_text()
    with tempfile.TemporaryDirectory(dir=GAME / "build") as temp:
        obj = Path(temp).relative_to(GAME) / "motion.o"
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
    fn = functions["func_150D8FAC"]
    start = fn["value"]
    assert fn["size"] == SIZE
    code = bytearray(text[start:start+SIZE])
    count = 0
    for offset in range(0, SIZE, 4):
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
    assert count == 20
    return bytes(code)


def main():
    if not __debug__:
        raise SystemExit("Enable Python assertions")
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--source", type=Path, default=GAME / "src/game/generated_105FC0.c")
    raw = compile_raw(parser.parse_args().source.resolve())
    retail = (GAME / "conker.us.bin").read_bytes()
    linked = (GAME / "build/conker.us.bin").read_bytes()
    offset = ENTRY - 0x15000000 + 0x2D4B0
    code = retail[offset:offset+SIZE]
    assert len(code) == SIZE and code == linked[offset:offset+SIZE]
    expected = execute(retail, code)
    assert len(expected) == 360
    assert execute(retail, raw) == expected
    differences = [i for i in range(0, SIZE, 4) if raw[i:i+4] != code[i:i+4]]
    assert differences == [0x1B0, 0x1B4, 0x1E8, 0x314, 0x318, 0x320, 0x32C, 0x330, 0x334], differences
    assert execute(linked, linked[offset:offset+SIZE]) == expected
    print(len(expected), "motion cases each for retail, raw IDO and linked")


if __name__ == "__main__":
    main()
