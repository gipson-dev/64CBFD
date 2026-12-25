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
    "func_1514BC08": "src/game/generated_176A00.c",
    "func_151A7610": "src/game/generated_1D43B0.c"
}
h = """
#include "cbfd_function_names.h"
#include <ultra64.h>
#include "structs.h"
#define check(x) do { if (!(x)) return 1; } while (0)
typedef vertex BurstVector1D43B0;
static f32 D_800BE9A4=1, D_800BE9A8=2, D_800A5888=.5f, D_800A588C=.5f, D_800A5890=.5f;
static f32 D_800A8DC8=1, D_800A8DCC=400, D_800A8DD0=1;
static int count, coin, emitted;
static f32 samples[] = {.5f,.25f,.75f};
f32 func_150ADA68(void) { return coin < 0 ? samples[count++] : .5f; }
s32 func_150ADA20(void) { return coin < 0 ? (count++ == 3 ? 22 : 103) : coin; }
s32 func_151A26EC(vertex *p, vertex *zero, vertex *v, f32 scale, f32 a, f32 b,
                  s16 c, u8 d, s16 e, s16 f, s16 g, s8 i, u8 j, u8 k, u8 l, u8 m, s32 n) {
    emitted = p->x==1 && p->y==2 && p->z==3 && !zero->x && !zero->y && !zero->z &&
        v->x==-486 && v->y==972 && v->z==-1458 && scale==1 && a==-500 && b==1550 &&
        c==16 && d==102 && e==15 && f==20 && !g && i==-1 && j==86 && k==39 && !l && m==11 && n==12;
    return 1;
}
"""
for key, path in sources.items():
    source = (ROOT / "conker" / path).read_text()
    h += re.search(r"^[\w *]+?\b" + key + r"\([^;{}]*\) \{.*?^\}", source, re.M | re.S)[0] + "\n"

h += """
int run(void) {
    static f32 fields[96];
    u8 *actor = (u8 *)fields;
    int timer;
    for (timer=0; timer<=1; timer++) {
        for (coin=0; coin<=1; coin++) {
            f32 state[] = {2,4,8,12,10,12,16,timer,timer,6,10,16,timer,0};
            fields[11]=fields[12]=0;
            check(smoothRandomActorTargets(actor, (u8 *)state)==1);
            check(fields[11]==(timer ? 5 : 3) && fields[12]==(timer || !coin ? 6 : 5));
            check(*(s32 *)(actor+36)==(timer ? 8 : 5) && state[13]==(timer ? 8 : 5.5f));
        }
    }
    fields[16]=2;
    actor[12]=11;
    actor[1]=12;
    coin=-1;
    emitReverseVelocityBurst(1,2,3,1,-2,3,actor);
    check(emitted && count==5);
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
