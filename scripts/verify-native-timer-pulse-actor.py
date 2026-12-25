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
    "func_150916B4": "src/game_BC510.c",
    "func_1517F7B4": "src/game/generated_1AC2F0.c",
    "func_150C3994": "src/game_EF410.c"
}
h = """
#include "cbfd_function_names.h"
#include <ultra64.h>
#include "structs.h"
#define check(x) do { if (!(x)) return 1; } while (0)
static u8 D_8009DCC0[1], D_8009DCC4[1], D_8009DCCC[1];
static u8 D_8009DCD4[1], D_8009DCD8[1], D_8009DCE0[1];
static s32 D_800BE9E4 = 3;
static u8 D_800DDD88 = 5, D_800DDD89 = 250;
static u16 D_800DDE08;
static f32 D_800A0334 = .5f;
static int fields, bad, firstX, values[3], sound, effects, moves, exits;
void func_15042D94(s32 x, s32 y, u8 style, u8 *fmt, ...) {
    __builtin_va_list args;
    if (fields==0) firstX=x;
    if (fields>2 || y!=27 || style!=192) { bad=1; return; }
    if (fmt==D_8009DCC0 || fmt==D_8009DCC4 || fmt==D_8009DCCC) {
        __builtin_va_start(args,fmt);
        values[fields]=__builtin_va_arg(args,int);
        __builtin_va_end(args);
    } else values[fields]=-1;
    fields++;
}
void func_151B9BF0(s32 a,s32 b,s16 c,s16 d,s16 e,s16 f,s16 g,s16 h,
                   s16 i,s16 j,s16 k,s16 l,s16 m,u32 n,u8 o,s32 p) { effects++; }
void func_15188810(u8 *a,s32 b,s32 c) { effects+=10; }
void func_150C1660(f32 x,f32 y,f32 z,u8 a) {}
void func_1506AC8C(struct127 *a,s32 b,void *c) {}
void func_15059140(struct127 *a) { moves++; }
void func_10010630(u16 id,struct127 *a,s32 b,s16 c,u16 d) { sound=id; }
s32 func_10010344(u16 id,void *a,s32 b,s16 c,u16 d) { return 0; }
void func_150C3D5C(u8 *a) { exits++; }
void func_15060F28(struct127 *a,s32 b) { exits++; }
"""
for key, path in sources.items():
    source = (ROOT / "conker" / path).read_text()
    h += re.search(r"^[\w *]+?\b" + key + r"\([^;{}]*\) \{.*?^\}", source, re.M | re.S)[0] + "\n"

h += """
int run(void) {
    static u32 storage[192];
    u8 *actor=(u8 *)storage;
    drawElapsedTimeFields(100,27,35999,448);
    check(!bad && fields==3 && firstX==84 && values[0]==9 && values[1]==59 && values[2]==98);
    fields=0;
    drawElapsedTimeFields(100,27,400000,448);
    check(!bad && fields==3 && firstX==79 && values[0]==99 && !values[1] && !values[2]);
    fields=0;
    drawElapsedTimeFields(100,27,-1,448);
    check(!bad && fields==3 && values[0]==-1 && values[1]==-1 && values[2]==-1);
    D_800DDE08=4;
    advanceOverlayPulseTimer();
    check(D_800DDE08==1 && D_800DDD89==9);
    advanceOverlayPulseTimer();
    advanceOverlayPulseTimer();
    check(!D_800DDE08 && D_800DDD89==24);
    storage[0]=20;
    actor[0x1CA]=1;
    *(f32 *)(actor+32)=-2;
    *(f32 *)(actor+40)=21;
    updateActorState19And20Effects(actor);
    check(sound==0x92 && effects==2 && moves==1 && !exits && actor[0x136]==1);
    check(*(f32 *)(actor+0x148)==35 && *(f32 *)(actor+0xB8)==70);
    storage[0]=19;
    actor[0x83]=20;
    *(f32 *)(actor+40)=0;
    updateActorState19And20Effects(actor);
    check(sound==0x93 && moves==2 && exits==2 && !(storage[62]&0x8000));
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
