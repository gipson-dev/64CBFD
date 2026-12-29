#!/usr/bin/env python3
"""Check the plane-side predicate against the retail slot, guest model and native harness."""
import csv
import random
from pathlib import Path
import struct
import subprocess
import sys
import tempfile

from unicorn import Uc, UC_ARCH_MIPS, UC_MODE_BIG_ENDIAN, UC_MODE_MIPS32
from unicorn.mips_const import (UC_MIPS_REG_A0, UC_MIPS_REG_A1, UC_MIPS_REG_A2, UC_MIPS_REG_A3,
                               UC_MIPS_REG_SP, UC_MIPS_REG_RA, UC_MIPS_REG_V0, UC_MIPS_REG_PC)

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT))
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset
from tools.experiments.game_paired_ground_constructor_match import payload

GAME = ROOT / "conker"
ENTRY = 0x150A2E4C
NAME = "func_150A2E4C"
SOURCE = "src/game/generated_CDE80.c"


def guest(code, cases):
    cpu = Uc(UC_ARCH_MIPS, UC_MODE_MIPS32 | UC_MODE_BIG_ENDIAN)
    cpu.mem_map(0x10000, 0x4000)
    cpu.mem_write(0x10000, code)
    for i, (origin, factors, args, expected) in enumerate(cases):
        record = struct.pack(">3h30x4f", *origin, *factors)
        cpu.mem_write(0x11000, record)
        cpu.mem_write(0x12000, b"Z" * 32)
        cpu.reg_write(UC_MIPS_REG_SP, 0x12000)
        cpu.reg_write(UC_MIPS_REG_RA, 0x13000)
        cpu.reg_write(UC_MIPS_REG_A0, 0x11000)
        for reg, val in zip((UC_MIPS_REG_A1, UC_MIPS_REG_A2, UC_MIPS_REG_A3), args):
            cpu.reg_write(reg, struct.unpack(">I", struct.pack(">f", val))[0])
        cpu.emu_start(0x10000, 0x13000, count=50)
        assert cpu.reg_read(UC_MIPS_REG_PC) == 0x13000
        assert cpu.reg_read(UC_MIPS_REG_V0) == expected, i
        assert cpu.mem_read(0x11000, 52) == record
        assert cpu.reg_read(UC_MIPS_REG_SP) == 0x12000
        adjusted = f32(f32(args[1] - origin[1]) - origin[2])
        assert cpu.mem_read(0x12000, 32) == b"Z"*12 + struct.pack(">f", adjusted) + b"Z"*16


def f32(x):
    return struct.unpack(">f", struct.pack(">f", x))[0]


def samples():
    rng = random.Random(0x150A2E4C)
    for i in range(1024):
        origin = tuple(rng.randint(-32768, 32767) for _ in range(3))
        c, scale, a, b, x, y = [f32(rng.uniform(-300, 300)) for _ in range(6)]
        if i < 3:
            origin = (-32768, 32767, 0)
            c, scale, a, b, x, y = 0, 1, 1, 0, -32769 + i, 0
        elif i < 6:
            # Isolate coefficient0 at either side of the inclusive boundary.
            origin = (32767, -32768, 1)
            c, scale, a, b, x, y = i - 4, 1, 0, 0, 0, -32767
        dx = f32(x - origin[0])
        dy = f32(y - origin[1])
        dz = f32(dy - origin[2])
        total = f32(f32(dz*b) + f32(dx*a))
        expected = int(f32(f32(total*scale) - f32(dy*c)) <= 0)
        for z in (-65536.0, 65536.0):
            yield origin, (c, scale, a, b), (x, y, z), expected


def native(source, cases):
    record = source[source.index("typedef struct {"):source.index("} GeneratedCDE80Record;")]
    start = source.index("s32 " + NAME + "(")
    body = source[start:source.index("\n}", start) + 2]
    head = """
typedef int s32;
typedef short s16;
typedef unsigned int u32;
typedef unsigned char u8;
typedef float f32;
""" + record + "} GeneratedCDE80Plane;\n"
    tail = """
_Static_assert(sizeof(GeneratedCDE80Plane) == 52, "record layout");
static const struct { s16 origin[3]; float fields[7]; int expected; } rows[] = {
"""
    for origin, factors, args, expected in cases:
        values = ", ".join(float(x).hex() + "f" for x in factors + args)
        tail += "{{%d,%d,%d}, {%s}, %d},\n" % (*origin, values, expected)
    tail += """
};
void _start(void) {
    unsigned i;
    int status = 0;
    for (i = 0; i < sizeof(rows)/sizeof(rows[0]); i++) {
        GeneratedCDE80Plane p = {0};
        const float *f = rows[i].fields;
        p.origin0 = rows[i].origin[0];
        p.origin1 = rows[i].origin[1];
        p.origin2 = rows[i].origin[2];
        p.coefficient0 = f[0];
        p.scale = f[1];
        p.coefficient1 = f[2];
        p.coefficient2 = f[3];
        if (func_150A2E4C(&p, f[4], f[5], f[6]) != rows[i].expected) {
            status = 2;
            break;
        }
    }
    __asm__ volatile("int $0x80" :: "a"(1), "b"(status));
    __builtin_unreachable();
}
"""
    with tempfile.TemporaryDirectory() as tmp:
        exe = Path(tmp)/"plane"
        for opt in ("-O0", "-O2", "-O3"):
            for code, result in ((body, 0), (body.replace("value1 - origin->origin2",
                                                          "value2 - origin->origin2"), 2),
                                 (body.replace("<= 0.0f", "< 0.0f"), 2)):
                subprocess.run(["cc", "-m32", "-msse2", "-mfpmath=sse", "-ffp-contract=off",
                                "-mstackrealign", "-ffreestanding", "-nostdlib", "-static",
                                "-fno-pie", "-no-pie", "-fno-stack-protector", opt, "-x", "c",
                                "-", "-o", exe], input=head + code + tail, text=True, check=True)
                assert subprocess.run([exe]).returncode == result, (opt, result)


def check_schedule(code, retail):
    # Both schedules use the same products in f4 and f6. The independent
    # coefficient load, zero setup and add use a different order and registers.
    coefficient, zero, total, scaled, correction, result = (
        (0, 8, 18, 10, 4, 6) if retail else (18, 4, 16, 8, 10, 16)
    )

    def single(op, dst, left, right):
        return 0x46000000 | right << 16 | left << 11 | dst << 6 | op

    load = 0xC4800024 | coefficient << 16  # lwc1 from plane + 0x24
    clear = 0x44800000 | zero << 11       # mtc1 from zero
    add = single(0, total, 4, 6)
    order = (clear, load, add) if retail else (load, add, clear)
    words = struct.unpack(">38I", code)
    assert (words[20], words[24], words[25]) == order
    assert words[26] == single(2, scaled, total, 2)
    assert words[28] == single(2, correction, 14, coefficient)
    assert words[29] == single(1, result, scaled, correction)
    assert words[30] == single(0x3E, 0, result, zero)


def verify():
    rom = (GAME / "conker.us.bin").read_bytes()
    elf = (GAME / "build/conker.us.elf").read_bytes()

    def linked(address, size):
        offset = elf_slot_offset(elf, address, size)
        start = 0x2D4B0 + address - 0x15000000
        code = rom[start:start + size]
        assert len(code) == size and elf[offset:offset + size] == code
        return code

    slot = linked(ENTRY, 152)
    for offset in (0xD0434, 0xD04E4):
        call = linked(0x15000000 + offset - 0x2D4B0, 8)
        assert struct.unpack_from(">I", call)[0] == (0x0C000000 | ((ENTRY >> 2) & 0x03FFFFFF))
    with (GAME / "retail_word_patches.us.csv").open(newline="") as f:
        guards = [row for row in csv.DictReader(f) if row["function"] == NAME]
    flags = """
        -c -32 -G 0 -Xfullwarn -Xcpluscomm -signed -nostdinc -non_shared
        -Wab,-r4300_mul -D_LANGUAGE_C -D_FINALROM -DF3DEX_GBI_2 -D_MIPS_SZLONG=32
        -woff 649,838 -I . -I include -I include/2.0L -I include/2.0L/PR
        -I include/libc -I src/libultra/os -I src/libultra/audio -I src/libultra/io
        -O2 -g3 -mips2 -o32
    """.split()
    with tempfile.TemporaryDirectory(dir=GAME / "build") as temp:
        obj = Path(temp).relative_to(GAME) / "scan.o"
        subprocess.run(["../ido/ido5.3_recomp/cc", *flags, "-o", obj, SOURCE], cwd=GAME, check=True)
        raw, refs = payload(GAME / obj, NAME)

    fitted, bindings = payload(GAME / "build" / (SOURCE + ".o"), NAME)
    assert not refs and not bindings and fitted == slot and len(raw) == len(slot)
    changes = [i for i in range(0, 152, 4) if raw[i:i+4] != fitted[i:i+4]]
    check_schedule(raw, False)
    check_schedule(slot, True)
    assert changes == [4 * i for i in (20, 24, 25, 26, 28, 29, 30)]
    assert changes == [int(row["offset"], 0) for row in guards]
    for row, offset in zip(guards, changes):
        assert row["expected_relocations"] == row["replacement_relocations"] == "-"
        assert row["omit"] == "false" and not row["insert_after"] and not row["insert_after_relocations"]
        assert int(row["expected"], 0) == struct.unpack_from(">I", raw, offset)[0]
        assert int(row["replacement"], 0) == struct.unpack_from(">I", slot, offset)[0]
    cases = list(samples())
    guest(slot, cases)
    guest(raw, cases)
    native((GAME / SOURCE).read_text(), cases)
    print(f"{len(cases)} cases each for retail, raw IDO and three native profiles. Both controls rejected.")


if __name__ == "__main__":
    verify()
