#!/usr/bin/env python3
"""Compare the two conditional loads through the retail shape callback table."""
import itertools
from pathlib import Path
import struct
import subprocess
import sys
import tempfile

from unicorn import Uc, UC_ARCH_MIPS, UC_HOOK_CODE, UC_HOOK_MEM_READ, UC_HOOK_MEM_WRITE, UC_MODE_BIG_ENDIAN, UC_MODE_MIPS32
from unicorn import mips_const as reg

GAME = Path(__file__).resolve().parents[1] / "conker"
sys.path.insert(0, str(GAME.parent))
from tools.pad_generated_object import parse_object

ENTRY, DISPATCH, RETURN = 0x1515FB70, 0x1515F270, 0x151F0000
ACTOR, SETTINGS, STACK = 0x80100000, 0x80110000, 0x801F0000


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
            -Wo,-loopunroll,0 -O2 -g3 -mips2 -o32
        """.split()
        subprocess.run(["../ido/ido5.3_recomp/cc", *flags, "-o", obj, source.relative_to(GAME)],
                       cwd=GAME, check=True)
        text, functions, refs = parse_object(GAME / obj)
    fn = functions[name]
    start = fn["value"]
    assert fn["size"] == size
    code = bytearray(text[start:start+size])
    assert not any(start <= offset < start+size for offset in refs)
    return bytes(code)


def exercise(image, code):
    cpu = Uc(UC_ARCH_MIPS, UC_MODE_BIG_ENDIAN | UC_MODE_MIPS32)
    cpu.mem_map(0, 0x200000)
    cpu.mem_map(0x15000000, 0x200000)
    cpu.mem_write(0x15000000, image[0x2D4B0:0x2D4B0+0x200000])
    cpu.mem_write(0x82B20, image[0x2275E0:0x255880])
    cpu.mem_write(ENTRY, code)
    assert image[0x22FB58:0x22FB5C] == pack("I", ENTRY)
    reads, writes, path = [], [], []

    def trace(cpu, pc, size, context):
        if pc == ENTRY:
            assert cpu.reg_read(reg.UC_MIPS_REG_A0) == ACTOR
            assert cpu.reg_read(reg.UC_MIPS_REG_A1) == settings
        path.append(pc)

    def access(cpu, kind, address, size, value, log):
        if ENTRY <= cpu.reg_read(reg.UC_MIPS_REG_PC) < ENTRY + 36:
            log.append((address & 0x1FFFFFFF, size))

    cpu.hook_add(UC_HOOK_CODE, trace, begin=ENTRY, end=ENTRY+35)
    cpu.hook_add(UC_HOOK_MEM_READ, access, reads)
    cpu.hook_add(UC_HOOK_MEM_WRITE, access, writes)
    results = []
    for start, flag, value in itertools.product(
            (DISPATCH, ENTRY), range(256), (-2147483648, -1, 0, 1, 2147483647)):
        # Direct calls can use an unmapped second pointer when the flag is clear.
        settings = SETTINGS if start == DISPATCH or flag == 1 else 0x80400000
        cpu.mem_write((ACTOR & 0x1FFFFFFF)+0x3B, bytes([flag]))
        cpu.mem_write((SETTINGS & 0x1FFFFFFF)+0x18, pack("Ii", 2, value))
        for register, initial in ((reg.UC_MIPS_REG_SP, STACK), (reg.UC_MIPS_REG_RA, RETURN),
                                  (reg.UC_MIPS_REG_A0, ACTOR), (reg.UC_MIPS_REG_A1, settings),
                                  (reg.UC_MIPS_REG_V0, 0xDEADBEEF)):
            cpu.reg_write(register, initial)
        reads.clear()
        writes.clear()
        path.clear()
        cpu.emu_start(start, RETURN, count=50)
        assert cpu.reg_read(reg.UC_MIPS_REG_PC) == RETURN
        assert cpu.reg_read(reg.UC_MIPS_REG_SP) == STACK
        expected = [(0x10003B, 1)]
        if flag == 1:
            expected.append((0x11001C, 4))
        assert reads == expected and not writes
        assert path == [ENTRY+4*i for i in (range(9) if flag == 1 else (0, 1, 2, 3, 7, 8))]
        result = cpu.reg_read(reg.UC_MIPS_REG_V0)
        if start == ENTRY:
            assert result == (value & 0xFFFFFFFF if flag == 1 else 0xDEADBEEF)
        results.append(result)
    return results


def main():
    if not __debug__:
        raise SystemExit("Enable Python assertions")
    raw = compile_raw(GAME / "src/game/generated_18A8F0.c", "func_1515FB70", 36)
    retail = (GAME / "conker.us.bin").read_bytes()
    linked = (GAME / "build/conker.us.bin").read_bytes()
    code = retail[0x18D020:0x18D044]
    assert code == raw == linked[0x18D020:0x18D044]
    expected = exercise(retail, code)
    assert exercise(retail, raw) == exercise(linked, code) == expected
    # Move each load, then change the comparison constant.
    for offset in (3, 19, 7):
        changed = bytearray(raw)
        changed[offset] ^= 4
        try:
            exercise(retail, bytes(changed))
        except AssertionError:
            continue
        raise AssertionError("Missed mutation at byte %d" % offset)
    print(len(expected), "probe cases each for retail, raw IDO and linked")


if __name__ == "__main__":
    main()
