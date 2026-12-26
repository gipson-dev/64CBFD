"""Verify relative sibling repair against generated trees and the linked US image."""

import csv
import random
import shlex
import struct
import subprocess
import tempfile
from pathlib import Path

from unicorn import UC_ARCH_MIPS, UC_MODE_BIG_ENDIAN, UC_MODE_MIPS32, Uc
from unicorn import mips_const as reg
from verify_ido_slots import GAME

from tools.experiments.game_paired_ground_constructor_match import payload
from tools.tests.test_game_projected_packet_draw import native_command
from tools.tests.test_game_row_destination_fill import START

PC = 0x15002560
BASE = 0x40000
SIZE = 512


def cases():
    rng = random.Random(0x2560)
    for n in range(32):
        for mode in range(12):
            slots = rng.sample(range(0, SIZE, 16), 32)
            children = [[] for _ in range(n)]
            for i in range(1, n):
                parent = (0, i - 1, rng.randrange(i))[mode % 3]
                children[parent].append(i)
            fallback = slots[-1] if mode % 2 else None
            root = slots[0] if n else None
            before = [rng.randrange(-32768, 32768) for _ in range(SIZE // 2)]
            after = before.copy()

            def visit(i, following, inherited):
                off = slots[i]
                row = children[i]
                child = slots[row[0]] - off if row else 0
                before[off // 2 + 6] = after[off // 2 + 6] = child
                before[off // 2 + 2] = following - off if following is not None else 0
                target = following if following is not None else inherited
                after[off // 2 + 2] = target - off if target is not None else 0
                for j, k in enumerate(row):
                    # The last child inherits the fallback argument, even when the root already has a sibling.
                    sibling = slots[row[j + 1]] if j + 1 < len(row) else None
                    visit(k, sibling, sibling if sibling is not None else inherited)

            if n:
                visit(0, slots[-2] if mode >= 6 else None, fallback)
            yield root, fallback, before, after


def verify_image(tmp):
    key = "func_15002560"
    with (GAME / "retail_word_patches.us.csv").open() as fp:
        assert not any(row["function"] == key for row in csv.DictReader(fp))
    obj = "build/src/game_2DF70.c.o"
    plan = subprocess.check_output(["make", "-Bn", obj], cwd=GAME, text=True)
    args = shlex.split(next(l for l in plan.splitlines() if f" -o {obj}.compact " in l))
    raw = tmp / "raw.o"
    subprocess.run([*args[:-2], raw, args[-1]], cwd=GAME, check=True)
    code, refs = payload(raw, key)
    assert (code, refs) == payload(GAME / obj, key)
    assert len(code) == 156 and refs == {0x64: [("R_MIPS_26", key)]}
    bound = (
        code[:0x64]
        + struct.pack(">I", 0x0C000000 | ((PC >> 2) & 0x3FFFFFF))
        + code[0x68:]
    )
    offset = 0x2D4B0 + PC - 0x15000000
    for p in (GAME / "conker.us.bin", GAME / "build/conker.us.bin"):
        assert p.read_bytes()[offset : offset + 156] == bound
    return bound


def verify_guest(code):
    cpu = Uc(UC_ARCH_MIPS, UC_MODE_BIG_ENDIAN | UC_MODE_MIPS32)
    cpu.mem_map(PC & ~4095, 4096)
    cpu.mem_map(BASE, 0x20000)
    cpu.mem_write(PC, code)
    saved = {reg.UC_MIPS_REG_S0 + i: 0x771100 + i for i in range(3)}
    saved.update({reg.UC_MIPS_REG_SP: BASE + 0x1FF00, reg.UC_MIPS_REG_RA: PC + 156})
    for node, fallback, before, after in cases():
        cpu.mem_write(BASE, struct.pack(">256h", *before))
        for r, v in saved.items():
            cpu.reg_write(r, v)
        for r, v in [(reg.UC_MIPS_REG_A0, node), (reg.UC_MIPS_REG_A1, fallback)]:
            cpu.reg_write(r, BASE + v if v is not None else 0)
        cpu.emu_start(PC, PC + 156, count=10000)
        assert cpu.reg_read(reg.UC_MIPS_REG_PC) == PC + 156
        assert all(cpu.reg_read(r) == v for r, v in saved.items())
        assert cpu.mem_read(BASE, SIZE) == struct.pack(">256h", *after)


def verify_native(tmp):
    src = (GAME / "src/game_2DF70.c").read_text()
    start = src.index("void func_15002560(u8 *node, u8 *fallback) {")
    body = src[start : src.index("\n}", start) + 2]
    rows = []
    for node, fallback, before, after in cases():
        rows.append(
            "{%d,%d,{%s},{%s}}"
            % (
                node if node is not None else -1,
                fallback if fallback is not None else -1,
                ",".join(map(str, before)),
                ",".join(map(str, after)),
            )
        )
    program = (
        "#include <ultra64.h>\n"
        + body
        + """
static struct {int node, fallback; s16 data[256], expected[256];} tests[]={
"""
        + ",\n".join(rows)
        + """
};
static int run(void) {
    for (unsigned i=0;i<sizeof(tests)/sizeof(tests[0]);i++) {
        u8 *p=(u8 *)tests[i].data;
        func_15002560(tests[i].node<0?0:p+tests[i].node,
                      tests[i].fallback<0?0:p+tests[i].fallback);
        for (int j=0;j<256;j++) if(tests[i].data[j]!=tests[i].expected[j]) return 1;
    }
    return 0;
}
"""
        + START
    )
    for opt in ("-O0", "-O2", "-O3"):
        exe = tmp / "test"
        subprocess.run(
            native_command(opt) + ["-x", "c", "-", "-o", exe],
            input=program,
            text=True,
            cwd=GAME.parent,
            check=True,
        )
        subprocess.run([exe], check=True)


if __name__ == "__main__":
    with tempfile.TemporaryDirectory(dir="/tmp") as folder:
        tmp = Path(folder)
        verify_guest(verify_image(tmp))
        verify_native(tmp)
        print(len(list(cases())), "trees per guest and native profile")
