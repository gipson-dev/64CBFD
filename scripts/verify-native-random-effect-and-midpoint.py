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

from tools.tests.test_game_midpoint_motion import cases

source = (ROOT / "conker/src/game/generated_176A00.c").read_text()
h = """
#include <ultra64.h>
#include "game/radial_spray.h"
#include "cbfd_function_names.h"
static u32 D_800BE9E4;
static f32 D_800BE9A4, D_800BE9A8;
static u32 seed, group, indexDraw, error, opacity;
static f32 func_150ADA68(void) {
    switch (indexDraw++) {
    case 0: return 0.5f;
    case 1: return 0.25f;
    case 3: return 0.75f;
    default: error = 1; return 0;
    }
}
static s32 func_150ADA20(void) {
    switch (indexDraw++) {
    case 2: return seed;
    case 4: return group;
    default: error = 1; return 0;
    }
}
static void *func_15149550(void *arg, s32 priority, s32 a, s32 b, s32 alpha, s32 owner) {
    RandomEffectParams1514AD9C *p = arg;
    if (indexDraw++ != 5 || priority != 10 || a || b || (u32)alpha != opacity || (u32)owner != group ||
        p->resource0 != 0x6231 || p->resource1 != 0x1A4D ||
        p->position.unk0 != opacity || p->position.unk4 != -(s32)opacity || p->position.unk8 != 1 ||
        p->lifetime != (s16)(seed % 17 + 16) || p->shade != group % 156 + 100 ||
        p->velocityX != 165 || p->velocityZ != 192.5f || p->rate != 907.5f ||
        p->accelerationX != 1210 || p->accelerationY != 1320 || p->accelerationZ != 1430) error = 1;
    return opacity & 1 ? &seed : 0;
}
"""
for i in range(15):
    h += f"static f32 D_{0x800A57CC+4*i:08X} = {i+1};\n"
h += re.search(r"^void \*func_1514AD9C\([^;{}]*\) \{.*?^\}", source, re.M | re.S)[0] + "\n"
h += source[source.index("typedef struct {", source.index("extern f32 D_800BE9A8;")):
            source.index("s32 func_1514C258(")]
h += """
static const struct { u32 ticks; f32 v[16]; } vectors[] = {
"""
for ticks, dt, inv, values, final in cases():
    h += "{" + str(ticks) + ",{" + ",".join(float(x).hex()+"f" for x in [dt, inv]+values+final) + "}},\n"
h += """
};
int run(void) {
    u32 i, j;
    f32 actor[96] = {0};
    for (opacity=0; opacity<256; opacity++) {
        struct17 pos = {(f32)opacity, -(f32)opacity, 1};
        seed = opacity * 0x01010101U;
        group = ~seed;
        indexDraw = 0;
        if (func_1514AD9C(&pos, opacity, group) != (opacity & 1 ? &seed : 0) ||
            indexDraw != 6 || error) return 1;
    }
    for (i=0; i<sizeof(vectors)/sizeof(vectors[0]); i++) {
        const f32 *v = vectors[i].v;
        D_800BE9E4 = vectors[i].ticks;
        D_800BE9A4 = v[0];
        D_800BE9A8 = v[1];
        for (j=0; j<3; j++) actor[13+j] = v[2+j];
        for (j=0; j<5; j++) actor[82+j] = v[5+j];
        func_1514BF9C((u8 *)actor);
        for (j=0; j<3; j++)
            if (actor[13+j] != v[10+j] || actor[82+j] != v[13+j]) return 2;
    }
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
