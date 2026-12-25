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
    "func_10011EB8": "src/init_EB00.c",
    "func_1511AF30": "src/game/generated_142560.c",
    "func_1514E920": "src/game/generated_179F30.c",
    "func_150413FC": "src/game/generated_6E770.c"
}
h = """
#include "cbfd_function_names.h"
#include <ultra64.h>
#define fabsf __builtin_fabsf
#define check(x) do { if (!(x)) return 1; } while (0)
static int calls, bad, sample, variants, mode, glyphs;
static u16 D_8002C240[3][5][2];
static s32 D_80082FA0;
static f32 D_800A3188=.01f, D_800A318C=.002f, D_800A3190=.01f, D_800A3194=.4f;
static u8 actor[512] __attribute__((aligned(8))), child[64];
static Gfx buffer[10];
static u8 *message;
static s32 func_1510F8CC(s32 surface) {
    bad |= surface!=8 || calls!=0;
    calls=1;
    return 2;
}
static s32 func_1000F568(s32 value,u32 count) {
    bad |= calls!=1 || value!=400 || count!=(u32)variants;
    calls=2;
    return 0x10191;
}
static s32 func_150ADA20(void) { calls++; return sample; }
static s32 func_1514E89C(u8 *owner,s32 op,s32 context) {
    bad |= owner!=actor || op!=mode || context!=77;
    calls++;
    return 123;
}
static s32 func_15041480(u8 code) {
    bad |= code!=message[glyphs] || calls!=glyphs*2;
    calls++;
    return glyphs+1;
}
static Gfx *func_15041508(Gfx *out,s32 x,s32 y,s32 glyph) {
    bad |= out!=buffer+glyphs*2 || x!=8*glyphs-3 || y!=47 || glyph!=glyphs+1;
    glyphs++;
    calls++;
    return out+2;
}
"""
for key, path in sources.items():
    source = (ROOT / "conker" / path).read_text()
    h += re.search(r"^[\w *]+?\b" + key + r"\([^;{}]*\) \{.*?^\}", source, re.M | re.S)[0] + "\n"
h += """
#define at(t,n) (*(t *)(actor+(n)))
int run(void) {
    int counts[]={0,1,2,5}, draws[]={0,250,499,500,999,1250};
    float levels[]={1,2,2.5f,3,3.5f,4,5};
    u8 strings[4][5]={{0,99},{65,0,99},{255,32,65,0,99},{72,105,0,99}};
    int lengths[]={0,1,3,2};
    for(int i=0;i<4;i++) for(int p=0;p<4;p++) for(int v=0;v<=1;v++) {
        s16 volume[2]={999,123};
        calls=0;
        D_80082FA0=p;
        variants=counts[i];
        D_8002C240[2][4][0]=400;
        D_8002C240[2][4][1]=variants;
        check(selectSurfaceSound(8,v ? volume : NULL,4)==(i>=2 ? 401 : 400));
        check(!bad && calls==(i>=2 ? 2 : 1));
        check(volume[0]==(v ? 32767/(p+1) : 999) && volume[1]==123);
    }
    for(int i=0;i<7;i++) for(int j=0;j<6;j++) {
        float current=levels[i], base=i==0 ? 2 : i==6 ? 4 : 3;
        float goal=i==3 && draws[j]%1000<500 ? (draws[j]%1000)*.0004f : 7;
        float offset=i==3 ? 2+(goal-2)*.4f : 0;
        calls=0;
        sample=draws[j];
        at(s32,0x3C)=4;
        at(f32,0x7C)=current;
        at(f32,0x80)=2;
        at(f32,0x84)=7;
        updateCommandWithRestingOffset(actor);
        check(calls==(i==3) && at(f32,0x7C)==base);
        check(fabsf(at(f32,0x80)-offset)<1e-5f && fabsf(at(f32,0x84)-goal)<1e-5f);
        check(fabsf(at(f32,0)-base-offset)<1e-5f);
    }
    for(mode=0;mode<4;mode++) for(int on=0;on<=1;on++) for(int link=0;link<=1;link++) {
        int states[]={1-on,1,0,on};
        calls=0;
        at(s32,0x10)=160+on;
        at(u8 *,0x154)=link ? child : NULL;
        child[48]=33;
        check(applyOwnerEnableMode(actor,mode,77)==(mode==3 ? 123 : 1));
        check(!bad && calls==(mode==3) && at(s32,0x10)==160+states[mode]);
        check(child[48]==(link && !states[mode] && mode!=3 ? 0 : 33));
    }
    for(int i=0;i<4;i++) {
        calls=glyphs=0;
        message=strings[i];
        check(appendFixedWidthGlyphs(buffer,-3,47,message)==buffer+2*lengths[i]);
        check(!bad && calls==2*lengths[i] && glyphs==lengths[i]);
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
