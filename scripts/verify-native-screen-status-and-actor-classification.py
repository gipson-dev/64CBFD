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
    "func_151E84B0": "src/game/generated_215960.c",
    "func_151592B8": "src/game/generated_185560.c"
}
h = """
#include "cbfd_function_names.h"
#include <ultra64.h>
#define check(x) do { if (!(x)) return 1; } while (0)
static u16 D_8008B040=0x12FE;
static s32 D_8003C8E0, D_80000300;
static u8 D_800BE616, D_800BE740, D_800E0B94;
static s8 D_8008FD90, D_800E0BD3;
static u8 labels[52], *D_800E0BD8[52];
static Gfx commands[4];
static int calls, bad, expected;
static void record(int n) {
    calls=calls*10+n;
    bad |= D_8003C8E0!=0x09000001;
}
static Gfx *func_151ED1E0(Gfx *p) {
    record(1);
    bad |= p!=commands;
    return p+1;
}
static Gfx *screen(Gfx *p) {
    record(2);
    bad |= p!=commands+1;
    return p+1;
}
static Gfx *(*D_8008FFF4[])(Gfx *)={NULL,screen};
static void func_1504332C(u8 r,u8 g,u8 b,u8 a) {
    record(3);
    bad |= r!=255 || g!=255 || b!=255 || a!=255;
}
static void func_15042D94(s32 x,s32 y,u8 style,u8 *label,...) {
    record(4);
    bad |= x!=148 || y!=200 || style!=129 || label!=labels+expected;
}
"""
for key, path in sources.items():
    source = (ROOT / "conker" / path).read_text()
    h += re.search(r"^[\w *]+?\b" + key + r"\([^;{}]*\) \{.*?^\}", source, re.M | re.S)[0] + "\n"
h += """
int run(void) {
    u8 actor[256] __attribute__((aligned(8)))={0};
    u8 modes[]={0,1,255}, frames[]={0,1,2,15,16};
    s8 levels[]={2,-1,1,2};
    u16 codes[]={0x12,0xFE,0x112,0};
    f32 motion[]={0,-0.0f,-2.5f};
    for(int m=0;m<3;m++) for(int t=0;t<4;t++)
    for(int flag=0;flag<2;flag++) for(int j=0;j<3;j++) {
        *(u16 *)(actor+0x84)=codes[t];
        actor[0xAD]=128*flag;
        *(f32 *)(actor+0x28)=motion[j];
        int result=m==0 && t<2 ? 3 : flag ? 2 : j==2 ? 1 : 4;
        check(classifyActorEffectState(actor,modes[m])==result);
    }
    for(int i=0;i<52;i++) D_800E0BD8[i]=labels+i;
    for(int enabled=0;enabled<2;enabled++) for(int active=0;active<2;active++)
    for(int gate=0;gate<4;gate++) for(int f=0;f<5;f++) for(int status=-1;status<=2;status++) {
        D_80000300=enabled;
        D_800E0B94=active;
        D_800BE616=gate!=0;
        D_8008FD90=levels[gate];
        D_800BE740=frames[f];
        D_800E0BD3=status;
        int slow=gate==3;
        int show=enabled && status>0 && frames[f]%(slow ? 16 : 2)==0;
        expected=(status==1 ? 50 : 21)+slow;
        calls=0;
        check(drawActiveScreenAndStatusText(commands)==commands+1+active);
        check(!bad && !D_8003C8E0 && calls==(active ? (show ? 1234 : 12) : (show ? 134 : 1)));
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
