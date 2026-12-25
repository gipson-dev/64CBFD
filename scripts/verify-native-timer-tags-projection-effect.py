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
    "func_15155EF8": "src/game/generated_182C30.c",
    "func_150174C0": "src/game_447B0.c",
    "func_15012370": "src/game_3F820.c",
    "func_151C5588": "src/game/generated_1F2730.c"
}
h = """
#include "cbfd_function_names.h"
#include <ultra64.h>
#define check(x) do { if (!(x)) return 1; } while (0)

static u8 *D_800D23C0;
static u32 D_80087380;
static s32 D_800BE628, D_80082FA0;
static f32 D_80096560 = 90, D_800DCC10[2][4][4];
static f32 D_800AAA90[3], D_800AAA9C[3], D_800AAABC = 2, D_800AAAC0 = 1;
static f32 D_800AAAC4 = 1, D_800AAAC8 = 10;
static u8 *released, *child;
static int event, views;
void func_1515F10C(u8 *p) { child = p; }
void func_15169804(u8 *p) { released = p; }
void func_1518CA04(int id) { event = id; }
void func_151EF954(f32 matrix[4][4], f32 l, f32 r, f32 b, f32 t, f32 near, f32 far, f32 scale) {
    if (matrix == D_800DCC10[views] && l == -10 && r == 10 && b == -5 && t == 5 &&
        near == 1 && far == 90 && scale == 1) views++;
}
f32 func_150ADA68(void) { return 0.5f; }
s32 func_150ADA20(void) { return 7; }
u8 *func_15102B38(u8 *owner, u8 mode, f32 *a, f32 *b, f32 *scale, s16 kind, u8 alpha,
                  f32 angle, f32 *position, u8 v, s32 z, s16 duration, u8 priority, s32 parameter) {
    if (kind != 9 || angle != 145 || duration != -2 || priority != 200 ||
        scale[0] != 170.5f || scale[1] != 605 || parameter != -4 || position[0] != 12) return NULL;
    return owner;
}
"""
for key, path in sources.items():
    source = (ROOT / "conker" / path).read_text()
    if key in ("func_150174C0", "func_15012370"):
        name = "DescriptorTagRow" if key == "func_150174C0" else "ViewProjectionSetup15012370"
        end = source.index("} " + name + ";") + len(name) + 3
        h += source[source.rindex("typedef struct", 0, end):end] + "\n"
    h += re.search(r"^[\w *]+?\b" + key + r"\([^;{}]*\) \{.*?^\}", source, re.M | re.S)[0] + "\n"

h += """
int run(void) {
    static _Alignas(8) u8 record[64];
    static DescriptorTagRow rows[2];
    static ViewProjectionSetup15012370 view[2];
    f32 position[] = {12, 0, 0};
    *(u8 **)(record+20) = record+40;
    releaseKeyedTimerRecord(record);
    check(released == record && child == record+40 && event == 166);
    D_800D23C0 = (u8 *)rows;
    D_80087380 = 2;
    rows[1].count = 2;
    rows[1].entries[0] = 0x2001;
    rows[1].entries[1] = 0x1001;
    adjustTagTwoDescriptorEntries(-2);
    check(rows[1].entries[0] == 0x1FFF && rows[1].entries[1] == 0x1001);
    D_800BE628 = (s32)view;
    D_80082FA0 = 1;
    view[0].horizontalExtent = view[1].horizontalExtent = 20;
    view[0].verticalExtent = view[1].verticalExtent = 10;
    rebuildViewProjectionMatrices();
    check(views == 2);
    check(spawnRandomizedEffect(record, position, -2, 200, -4) == record);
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
