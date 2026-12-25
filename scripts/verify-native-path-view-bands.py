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
    "func_15075938": "src/game_A28B0.c",
    "func_1510B958": "src/game/generated_138520.c",
    "func_150C2424": "src/game_EF410.c"
}
h = """
#include "cbfd_function_names.h"
#include <ultra64.h>
#include "structs.h"
#define check(x) do { if (!(x)) return 1; } while (0)
static struct127 actor, *D_800D154C=&actor;
static u8 counts[3]={0,0,8}, *D_800D2108=counts;
static u8 D_800D1890=27, D_800D1891, D_800D1892;
static f32 views[3*0x180/4], D_800D35E0, D_800D35E4;
static u8 *D_800BE628=(u8 *)views;
static f32 D_800A0268=50, D_800A026C=60;
static int jumps, samples, bands;
void func_15075400(s32 command) { if (command==27) jumps++; }
f32 func_150ADA68(void) { return ++samples==1 ? .25f : .5f; }
void func_1514C470(f32 x,f32 y,f32 z,f32 x2,f32 y2,f32 z2,f32 scale,
                   s32 kind,s32 flags,f32 value,void *data,u8 channel) {
    if (flags || value || data || channel!=7 || y!=y2) return;
    if (samples==1 && x==50 && x2==50 && y==-490 && z==-328 && z2==328 && scale==10 && kind==1) bands++;
    if (samples==2 && x==60 && x2==8117 && y==-560 && z==-580 && z2==-580 && scale==5.5f && kind==3) bands++;
}
"""
for key, path in sources.items():
    source = (ROOT / "conker" / path).read_text()
    h += re.search(r"^[\w *]+?\b" + key + r"\([^;{}]*\) \{.*?^\}", source, re.M | re.S)[0] + "\n"

h += """
int run(void) {
    f32 *view=views+(2*0x180+0x64)/4;
    actor.unk13F=2;
    actor.unk21E=1;
    actor.unk221=2;
    D_800D1891=255;
    testWrappedPathCondition();
    check(jumps==1);
    actor.unk21E=6;
    actor.unk221=-1;
    D_800D1891=0;
    testWrappedPathCondition();
    check(jumps==2);
    D_800D1892=1;
    testWrappedPathCondition();
    check(jumps==2);
    D_800D1892=3;
    D_800D1891=1;
    testWrappedPathCondition();
    check(jumps==3);
    view[0]=12; view[1]=12; view[2]=4; view[3]=8; view[4]=6; view[5]=2;
    updateProjectionViewOffsets(2);
    check(D_800D35E0==11.5f && D_800D35E4==12.75f);
    emitEvent2EEffectBands(7);
    check(samples==2 && bands==2);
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
