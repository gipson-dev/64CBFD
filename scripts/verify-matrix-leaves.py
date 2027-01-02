#!/usr/bin/env python3
"""Verify the direct fixed identity and guarded floating translation leaves."""
import csv
from pathlib import Path
import random
import shlex
import struct
import subprocess
import sys
import tempfile

from unicorn import Uc, UC_ARCH_MIPS, UC_MODE_BIG_ENDIAN, UC_MODE_MIPS64, UC_HOOK_CODE
from unicorn import mips_const as reg

GAME = Path(__file__).resolve().parents[1] / "conker"
sys.path.insert(0, str(GAME.parent))
from tools.pad_generated_object import parse_object


def raw_code(unit, symbol, temp):
    obj = Path(temp).relative_to(GAME) / (unit + ".o")
    source = "src/" + unit + ".c"
    target = "build/" + source + ".o"
    plan = subprocess.check_output(["make", "-Bn", target], cwd=GAME, text=True)
    args, = [shlex.split(line) for line in plan.splitlines()
             if line.startswith("../ido/") and line.endswith(" -o " + target + ".compact " + source)]
    subprocess.run(args[:-3] + ["-o", obj, source], cwd=GAME, check=True)
    text, functions, refs = parse_object(GAME / obj)
    assert not refs and functions[symbol]["value"] == 0
    assert functions[symbol]["size"] == (56 if unit == "game_D5030" else 76)
    return text


def run(code, cases):
    cpu = Uc(UC_ARCH_MIPS, UC_MODE_MIPS64 | UC_MODE_BIG_ENDIAN)
    cpu.mem_map(0x10000, 0x10000)
    cpu.mem_write(0x10000, code)
    writes = []

    def record(cpu, pc, size, user):
        instruction = int.from_bytes(code[pc-0x10000:pc-0x10000+4], "big")
        width = {0x3F: 8, 0x29: 2, 0x2B: 4, 0x39: 4}.get(instruction >> 26)
        if width:
            assert (instruction >> 21) & 31 == 4
            addr = cpu.reg_read(reg.UC_MIPS_REG_A0) + (instruction & 0xFFFF)
            writes.append((addr, width, bytes(cpu.mem_read(0x11000, 64))))

    cpu.hook_add(UC_HOOK_CODE, record)
    result = []
    for x, y, z in cases:
        writes.clear()
        cpu.mem_write(0x10FF0, b"\xa5" * 96)
        for arg, value in zip((reg.UC_MIPS_REG_A0, reg.UC_MIPS_REG_A1,
                               reg.UC_MIPS_REG_A2, reg.UC_MIPS_REG_A3), (0x11000, x, y, z)):
            cpu.reg_write(arg, value)
        cpu.reg_write(reg.UC_MIPS_REG_RA, 0x13000)
        cpu.emu_start(0x10000, 0x13000, count=24)
        assert cpu.reg_read(reg.UC_MIPS_REG_PC) == 0x13000
        if len(code) == 64:
            expected = struct.pack(">16h", *(int(i % 5 == 0) for i in range(16))) + bytes(32)
            assert [size for _, size, _ in writes] == [8]*8 + [2]*4
        else:
            words = [0x3F800000 if i % 5 == 0 else 0 for i in range(16)]
            words[12:15] = x, y, z
            expected = struct.pack(">16I", *words)
            assert [size for _, size, _ in writes] == [4]*16
        assert cpu.mem_read(0x10FF0, 96) == b"\xa5"*16 + expected + b"\xa5"*16
        result.append(tuple(writes))
    return result


def check_fixed_native():
    """Check the 32-bit SDK layout, including both surrounding canaries."""
    from tools.tests.test_game_projected_packet_draw import native_command
    fixture = (GAME / "src/game_D5030.c").read_text() + r"""
static struct {
    u64 before[2];
    FixedIdentityMatrix matrix;
    u64 after[2];
} test;

void _start(void) {
    unsigned int i, pattern, error = 0;
    u8 *bytes = (u8 *)&test;
    for (pattern = 0; pattern < 256; pattern++) {
        for (i = 0; i < sizeof(test); i++) bytes[i] = (u8)pattern;
        func_150A7B80(test.matrix.pairs);
        for (i = 0; i < 32; i++) {
            int diagonal = i < 16 && (i % 5 == 0);
            if (test.matrix.halves[i] != diagonal) error = 1;
        }
        for (i = 0; i < 16; i++) {
            if (bytes[i] != pattern || bytes[80+i] != pattern) error = 1;
        }
    }
    __asm__ volatile("int $0x80" : : "a"(1), "b"(error) : "memory");
}
"""
    with tempfile.TemporaryDirectory() as temp:
        src = Path(temp) / "identity.c"
        exe = src.with_suffix(".out")
        src.write_text(fixture)
        for opt in ("-O0", "-O2", "-O3"):
            subprocess.run(native_command(opt) + [src, "-o", exe], cwd=GAME.parent, check=True)
            subprocess.run([exe], check=True)
    print("Fixed identity passed 256 native patterns at O0, O2 and O3")


def main():
    if not __debug__:
        raise SystemExit("Enable Python assertions")
    check_fixed_native()
    rng = random.Random(0x150A7B80)
    cases = [(0, 0x80000000, 1), (0x7F800000, 0xFF800000, 0x7FC01234)]
    cases.extend(tuple(rng.getrandbits(32) for _ in range(3)) for _ in range(254))
    retail = (GAME / "conker.us.bin").read_bytes()
    linked = (GAME / "build/conker.us.bin").read_bytes()
    with (GAME / "retail_word_patches.us.csv").open() as stream:
        guards = list(csv.DictReader(stream))
    for unit, symbol, offset, size in (("game_D5030", "func_150A7B80", 0xD5030, 64),
                                       ("game_D5250", "func_150A7DA0", 0xD5250, 80)):
        with tempfile.TemporaryDirectory(dir=GAME / "build") as temp:
            raw = raw_code(unit, symbol, temp)
        code = retail[offset:offset+size]
        assert len(raw) == size and code == linked[offset:offset+size]
        rows = [row for row in guards if row["function"] == symbol]
        if unit == "game_D5030":
            # All 14 instructions and both alignment words come directly from IDO.
            assert not rows and raw == code
            masks = {}
        else:
            assert len(rows) == 5
            # Only the constant destination and four uses may change register.
            masks = {4: 4 << 11, 12: 4 << 16, 28: 4 << 16, 48: 4 << 16, 72: 4 << 16}
        assert {int(row["offset"], 0) for row in rows} == set(masks)
        for i in range(0, size, 4):
            assert int.from_bytes(raw[i:i+4], "big") ^ int.from_bytes(code[i:i+4], "big") == masks.get(i, 0)
        assert run(raw, cases) == run(code, cases)
        print(symbol, len(cases), "raw and retail store traces agree, linked slot exact")


if __name__ == "__main__":
    main()
