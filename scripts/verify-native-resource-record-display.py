"""Compile the named C routines with 32-bit pointers and modeled external helpers."""
from pathlib import Path
import re
import subprocess as sp
import sys
import tempfile

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT))
from tools.tests.test_game_projected_packet_draw import native_command
from tools.tests.test_game_row_destination_fill import START

sources = {
    "func_1509D08C": "src/game/generated_C9EC0.c",
    "func_15133A50": "src/game/generated_15F680.c",
    "func_151E8620": "src/game/generated_215960.c"
}
h = """
#include "cbfd_function_names.h"
#include <ultra64.h>
#define check(x) do { if (!(x)) return 1; } while (0)

static u8 *D_800D2FB0, bits[4], *D_800D2E4C = bits;
static u8 D_800E0B94, D_800BE9C0;
static s16 D_800E0C78;
static s32 D_8003C8E0, D_800BEBA4;
static Gfx buffer[16], *D_800BE9C8[] = {buffer};
static void *D_80090058;
static Gfx *advanceCursor(Gfx *cursor) {
    if (D_8003C8E0 != 0x09000000) return cursor;
    D_800E0B94 = 1;
    return cursor + 3;
}
static Gfx *(*D_8008FFC0[])(Gfx *) = {advanceCursor, NULL};
"""
for key, path in sources.items():
    source = (ROOT / "conker" / path).read_text()
    h += re.search(r"^[\w *]+?\b" + key + r"\([^;{}]*\) \{.*?^\}", source, re.M | re.S)[0] + "\n"

h += """
int run(void) {
    static _Alignas(8) u8 table[32], record[128];
    s16 ids[] = {1, 8, 18}, parameter = -42;
    s32 first, second;
    check(!checkResourceRowDependencies(0, 1, &first, &second));
    check(first == 191 && second == 0);
    D_800D2FB0 = table;
    *(u8 **)(table+16) = record;
    *(s16 **)record = &parameter;
    *(s16 **)(record+8) = ids;
    *(u32 *)(record+12) = 3;
    bits[0] = 2;
    bits[1] = 1;
    check(!checkResourceRowDependencies(0, 1, &first, &second));
    check(first == 1 && second == -42);
    bits[2] = 4;
    check(checkResourceRowDependencies(0, 1, NULL, NULL));
    *(f32 *)(record+16) = 12.5f;
    *(f32 *)(record+64) = 99;
    *(f32 *)(record+88) = 99;
    check(resetRecordWithOffset(record, 0, 0, 0, -2.25f));
    check(*(f32 *)(record+60) == 10.25f && *(f32 *)(record+64) == 99);
    check(*(f32 *)(record+88) == 0);
    D_800BEBA4 = 4;
    D_80090058 = table;
    D_800E0C78 = 7;
    check(dispatchBoundedDisplayList(buffer+1) == buffer+4);
    check(!D_80090058 && !D_800E0C78 && !D_8003C8E0);
    D_800E0B94 = 0;
    D_800BEBA4 = 3;
    check(dispatchBoundedDisplayList(buffer+1) == buffer+1);
    return 0;
}
""" + START

with tempfile.TemporaryDirectory() as tmp:
    exe = Path(tmp) / "named"
    for opt in ("-O0", "-O2", "-O3"):
        sp.run(native_command(opt) + ["-mstackrealign", "-fno-math-errno", "-fno-strict-aliasing",
               "-xc", "-", "-o", exe], cwd=ROOT, input=h.encode(), check=True)
        sp.run([exe], check=True)
        print(opt, "passed")
