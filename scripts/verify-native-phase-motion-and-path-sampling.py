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

game = ROOT / "conker/src/game"
phase = (game / "generated_185560.c").read_text()
path = (game / "generated_1C2C60.c").read_text()
h = """
#include <ultra64.h>
#include "cbfd_function_names.h"
static s32 D_800BE9E4, error, calls, step, slot, count, samples;
static f32 D_800BE9A4 = 0.5f;
static u32 D_800CC2D0[8*0x32C/4];
static f32 func_151423D8(u8 angle) {
    s32 value = calls++ ? 255 + 10*D_800BE9E4 : -6*D_800BE9E4;
    if (angle != (u8)(value-64)) error = 1;
    return calls == 1 ? 0.25f : -0.5f;
}
static f32 func_15144B68(f32 x) {
    if (calls++ != 2 || x != D_800BE9E4+1) error = 1;
    return -0.75f;
}
static f32 modeledSine(f32 x) {
    if (calls++ != 3 || x != -0.75f) error = 1;
    return 0.5f;
}
#define sinf modeledSine
static s32 func_1505D1C4(f32 x, f32 y, f32 z, s32 effect, s32 index, u16 id, s32 a, s32 b) {
    if (x != step*samples || y != -2*x || z != x/2 || effect != 28 ||
        index != slot || id != 0xF100+count || a || b) error = 1;
    samples++;
    return 0;
}
"""
end = phase.index("} MotionPayload1515A11C;")
h += phase[phase.rindex("typedef struct {", 0, end):end] + "} MotionPayload1515A11C;\n"
for src, name in [(phase, "func_1515A11C"), (path, "func_1519CDB0")]:
    h += re.search(r"^(?:void|s32) "+name+r"\([^;{}]*\) \{.*?^\}", src, re.S | re.M)[0] + "\n"
h += """
static u32 actor[64], records[80], context[96];
int run(void) {
    u8 *a = (u8 *)actor;
    s32 i;
    MotionPayload1515A11C *p = (MotionPayload1515A11C *)(a+0xA8);
    for (i=0; i<256; i++) {
        calls = 0;
        D_800BE9E4 = i;
        *p = (MotionPayload1515A11C){8, i, 255-i, -7, 11, 2, 3, {4,5,6}, i, 2};
        if (func_1515A11C(a, (u8 *)context) != 1 || error || calls != 4 ||
            p->firstPhase != (u8)(-6*i) || p->secondPhase != (u8)(255+10*i) ||
            p->phase != -0.75f || *(f32 *)(a+0x38) != 8.5f || *(f32 *)(a+0x3C) != 6.5f ||
            *(f32 *)(a+0x4C) != 2 || *(f32 *)(a+0x50) != 2.5f || *(f32 *)(a+0x54) != 3) return 1;
    }
    *(u8 **)(a+0x94) = (u8 *)records;
    *(u8 **)(a+0x98) = (u8 *)context;
    *(f32 *)((u8 *)context+0x14C) = 4;
    a[0x25] = 8;
    for (slot=0; slot<8; slot++) for (count=0; count<8; count++) {
        u8 *owner = (u8 *)D_800CC2D0 + slot*0x32C;
        *(u8 **)context = owner;
        *(u16 *)(owner+0x76) = 0xF100+count;
        a[0x2C] = count;
        a[0x2D] = (slot-count)&7;
        a[0x2E] = slot;
        for (i=1; i<=count; i++) {
            f32 *r = (f32 *)records + ((slot-i)&7)*10;
            r[0] = 4*i;
            r[1] = -8*i;
            r[2] = 2*i;
            r[7] = 4;
        }
        for (step=1; step<=4; step*=2) {
            samples = 0;
            func_1519CDB0(a, step*0.25f, 28);
            if (error || samples != (count < 2 ? 0 : count)) return 2;
        }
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
