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
    "func_15019BB8": "src/game_45B80.c",
    "func_15122980": "src/game/generated_14F8F0.c"
}
h = """
#include "cbfd_function_names.h"
#include <ultra64.h>
#include "structs.h"
#define check(x) do { if (!(x)) return 1; } while (0)
static s32 D_800BE628;
static u8 D_800BE9C0;
static u16 D_800D18A0, D_800D18A2;
static Gfx buf[12];
static int view, bad, cursor, calls;
static Gfx *pass(Gfx *p, int v, int id) {
    bad |= p!=buf+cursor || v!=view;
    cursor++;
    calls=calls*10+id;
    return p+1;
}
static s32 func_1501A490(s32 p,s16 v,s32 a,s32 b,s32 c,s32 d) {
    bad |= a || b || c || d;
    return (s32)pass((Gfx *)p,v,1);
}
static s32 func_1517F4D8(s32 p,s32 v) { return (s32)pass((Gfx *)p,v,2); }
static s32 func_1517F3A0(s32 p,s32 v) { return (s32)pass((Gfx *)p,v,3); }
static Gfx *func_15180580(Gfx *p,s32 v) { return pass(p,v,4); }
static Gfx *func_1507DB6C(Gfx *p,s32 v) { return pass(p,v,5); }
static Gfx *func_151674F8(Gfx *p,s32 sel,s16 v,s32 row) {
    bad |= sel!=4;
    return pass(p,v,6+row);
}
static f32 D_800A34A0=0.25f, weight;
static struct108 camera;
static struct17 *vectors[2];
#define at(t,n) (*(t *)((u8 *)&camera+(n)))
static void func_15048F90(struct17 *a,struct17 *b,struct17 *out) {
    bad |= a!=&at(struct17,0x2F8) || b!=&at(struct17,calls ? 0x2BC : 0x2C8);
    vectors[calls!=0]=out;
    calls=calls*10+1;
}
static f32 func_15048FC8(struct17 *p) {
    bad |= p!=vectors[calls!=11];
    calls=calls*10+2;
    return calls==112 ? 4 : 12;
}
static void func_150495B0(f32 *p,f32 t,f32 *v,f32 a,f32 b,f32 c) {
    bad |= p!=&at(f32,0x8DC) || t!=weight || v!=&at(f32,0x8D8) || a!=1 || b!=2 || c!=3;
    *p=t;
    calls=calls*10+3;
}
static f32 func_15048A70(f32 x,f32 y) {
    bad |= x!=4 || y!=12;
    calls=calls*10+4;
    return y-x;
}
static void func_15123A54(void *p) { bad |= p!=&camera; calls=calls*10+5; }
static void func_1512E140(void *p) { bad |= p!=&camera; calls=calls*10+6; }
static void func_1512A390(void *p) { bad |= p!=&camera; calls=calls*10+7; }
"""
for key, path in sources.items():
    source = (ROOT / "conker" / path).read_text()
    h += re.search(r"^[\w *]+?\b" + key + r"\([^;{}]*\) \{.*?^\}", source, re.M | re.S)[0] + "\n"

h += """
int run(void) {
    int angles[]={190,200,100,180,225,270};
    float weights[]={-1,0,.75f,.5f,.75f,.5f};
    D_800BE628=0x110000;
    for(view=0;view<4;view++) for(int mask=0;mask<4;mask++) {
        cursor=1;
        calls=0;
        D_800BE9C0=view&1;
        D_800D18A0=(mask&1)<<view;
        D_800D18A2=(mask>>1)<<view;
        s32 end=appendViewOverlayPasses(buf,view);
        check(!bad && calls==(mask ? 1234567 : 123467) && end==(s32)(buf+cursor));
        check(buf[0].words.w0==0xDC080008);
        check(buf[0].words.w1==0x110040u+384*view+16*(view&1));
    }
    check(sizeof(camera)>=0x8E0);
    for(int i=0;i<6;i++) {
        calls=0;
        weight=weights[i];
        at(s32,0xDC)=i ? 0 : 4;
        at(s16,0x298)=i!=1;
        at(u32,0x84)=i==1 || i==2 ? 0x100000 : 0;
        at(f32,0x390)=angles[i];
        at(f32,0x7B4)=3;
        at(f32,0x37C)=10;
        at(f32,0x39C)=9;
        at(f32,0x8D4)=-1;
        updateCameraHeadingBlend(&camera);
        check(!bad && calls==(i ? 112234567 : 567));
        check(at(f32,0x8D4)==weight && at(f32,0x37C)==(i ? 10+8*weight : 10));
        check(at(f32,0x39C)==(i ? at(f32,0x37C)*.25f : 9));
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
