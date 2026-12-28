#!/usr/bin/env python3
"""Compare both route cubic helpers to US retail, including aliased slopes."""
import csv
import random
from pathlib import Path
import struct
import subprocess
import sys
import tempfile

from unicorn import Uc, UC_ARCH_MIPS, UC_MODE_BIG_ENDIAN, UC_MODE_MIPS32
from unicorn.mips_const import UC_MIPS_REG_RA, UC_MIPS_REG_A0, UC_MIPS_REG_A1, UC_MIPS_REG_PC, UC_MIPS_REG_A2, UC_MIPS_REG_A3, UC_MIPS_REG_SP

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT))
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset
from tools.experiments.game_paired_ground_constructor_match import payload

from tools.experiments import game_route_cubic_spline, game_route_spline_derivative

GAME = ROOT / "conker"
SOURCE = "src/game/generated_76C90.c"


def exercise(code, entry, cases):
    guest = Uc(UC_ARCH_MIPS, UC_MODE_MIPS32 | UC_MODE_BIG_ENDIAN)
    guest.mem_map(0, 0x200000)
    guest.mem_map(0x15000000, 0x100000)
    # Save the returned f0 bits into the caller's output word.
    guest.mem_write(entry, code)
    guest.mem_write(0x15001000, bytes.fromhex("e48000200940080000000000"))
    addr = 0x110000
    for words, index, fraction, dest in cases:
        guest.mem_write(addr, struct.pack(">10I", *words, 0, 0xDEADBEEF))
        for reg, val in ((UC_MIPS_REG_RA, 0x15001000), (UC_MIPS_REG_SP, 0x180000),
                         (UC_MIPS_REG_A0, addr), (UC_MIPS_REG_A1, index),
                         (UC_MIPS_REG_A2, fraction), (UC_MIPS_REG_A3, addr + 4 * dest)):
            guest.reg_write(reg, val)
        guest.emu_start(entry, 0x15002000, count=80)
        assert guest.reg_read(UC_MIPS_REG_PC) == 0x15002000, hex(guest.reg_read(UC_MIPS_REG_PC))
        assert guest.reg_read(UC_MIPS_REG_SP) == 0x180000
        yield struct.unpack(">10I", guest.mem_read(addr, 40))


def verify():
    rng = random.Random(0x76C90)

    def bits(x):
        return struct.unpack(">I", struct.pack(">f", x))[0]

    cases = []
    for i in range(1024):
        points = [bits(rng.uniform(-10000, 10000)) for _ in range(8)]
        index = i % 5
        dest = 9 if i % 3 else index + (i % 4)
        t = [0., 1., .5, rng.uniform(-1, 2)][i % 4]
        cases.append((points, index, bits(t), dest))
    rom = (GAME / "conker.us.bin").read_bytes()
    elf = (GAME / "build/conker.us.elf").read_bytes()
    with (GAME / "retail_word_patches.us.csv").open(newline="") as f:
        rows = list(csv.DictReader(f))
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
        for module in (game_route_cubic_spline, game_route_spline_derivative):
            name, entry, size = module.FUNCTION, module.ENTRY, module.WORDS * 4
            raw, refs = payload(GAME / obj, name)
            assert not refs and len(raw) == size
            offset = elf_slot_offset(elf, entry, size)
            retail = rom[module.ROM:module.ROM + size]
            assert elf[offset:offset + size] == retail
            assert payload(GAME / "build" / (SOURCE + ".o"), name) == (retail, {})
            fmt = f">{module.WORDS}I"
            x, y = (list(struct.unpack(fmt, data)) for data in (raw, retail))
            module.normalization_proof(x, y)
            assert not any(row["function"] == name for row in rows)
            assert raw == retail
            outputs = list(exercise(retail, entry, cases))
            if module is game_route_cubic_spline:
                values = [out[8] for out in outputs]
                assert all(list(out[:8]) == case[0] and out[9] == 0xDEADBEEF
                           for out, case in zip(outputs, cases))
            else:
                assert values == [out[8] for out in outputs]
                for out, (points, _, _, dest) in zip(outputs, cases):
                    expected = points + [out[8], 0xDEADBEEF]
                    expected[dest] = out[dest]
                    assert list(out) == expected
            print(name, "direct match and 1024 retail cases passed")
        native(cases, outputs, Path(temp))


def native(cases, outputs, folder):
    rows = []
    for (points, index, fraction, dest), result in zip(cases, outputs):
        row = points + [index, fraction, dest, result[8], result[dest]]
        rows.append("{" + ",".join(hex(w) for w in row) + "}")
    source = (GAME / SOURCE).read_text().replace("#include <ultra64.h>", "typedef float f32; typedef int s32;")
    source += "\nstatic const unsigned data[][13] = {\n" + ",\n".join(rows) + "};\n"
    source += r"""
typedef union { float f; unsigned u; } Word;
static int run(void) {
    for (int i = 0; i < 1024; ++i) {
        const unsigned *row = data[i];
        float points[10];
        for (int j = 0; j < 8; ++j) points[j] = ((Word){.u=row[j]}).f;
        float t = ((Word){.u=row[9]}).f;
        Word v = {.f=func_150497E0(points, row[8], t)};
        if (v.u != row[11]) return 1;
        v.f = func_150498A4(points, row[8], t, points + row[10]);
        if (v.u != row[11] || ((Word){.f=points[row[10]]}).u != row[12]) return 2;
    }
    return 0;
}
void _start(void) {
    int status = run();
    asm volatile("int $0x80"::"a"(1),"b"(status));
    __builtin_unreachable();
}
"""
    exe = folder / "native"
    # Moving the center read past the slope write corrupts overlapping inputs.
    lines = source.splitlines(keepends=True)
    i, = [j for j, line in enumerate(lines) if line.startswith("    *slope =")]
    assert lines[i - 1].strip() == "center = points[index + 1];"
    lines[i - 1], lines[i] = lines[i], lines[i - 1]
    mutant = "".join(lines)
    for opt in ("-O0", "-O2", "-O3"):
        for code, expected in ((source, 0), (mutant, 2)):
            subprocess.run(["gcc", "-m32", "-msse2", "-mfpmath=sse", "-ffp-contract=off",
                            "-nostdlib", "-static", "-fno-pie", "-no-pie", "-fsanitize=undefined",
                            "-fsanitize-undefined-trap-on-error", opt, "-x", "c", "-", "-o", exe],
                           input=code.encode(), check=True)
            assert subprocess.run([exe], timeout=10).returncode == expected
        print(opt, "1024 native cases per helper passed and late center read rejected")


if __name__ == "__main__":
    verify()
