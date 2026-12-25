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
    "func_15030158": "src/game/generated_5D2C0.c",
    "func_15080BE8": "src/game/generated_AD9B0.c",
    "func_15041508": "src/game/generated_6E770.c",
    "func_15178EFC": "src/game/generated_1A6360.c",
    "func_15158D2C": "src/game/generated_185560.c",
    "func_1510AA44": "src/game/generated_137ED0.c"
}
source = (ROOT / "conker" / sources["func_15158D2C"]).read_text()
end = source.index("} OwnerEffectRecord15158BD0;") + len("} OwnerEffectRecord15158BD0;")
h = """
#include "cbfd_function_names.h"
#include <ultra64.h>
#include "structs.h"
#define check(x) do { if (!(x)) return 1; } while (0)
""" + source[source.rindex("typedef struct",0,end):end] + """
static u8 *D_800C3EE0, D_800D1941, **D_800DD440, D_800DD434;
static s16 D_800DD436, D_800DD444;
static s8 D_800DD446;
static u16 D_800DD430;
static s32 D_800D1950, D_800D1944, D_800D1948, D_800D194C, D_800D1998;
static s32 D_800BE9E4=1, D_800BE3E4;
static int count, delayed, removed, chimes, dispatched;
static void *released[12];
void func_10004074(void *p) { released[count++]=p; }
void func_100043B4(void *p,s32 delay) { if (delay==4) delayed++; }
void func_15031C14(u8 *n) {}
void func_1503F7B8(void *p) {}
void func_1518CA04(s32 id) {}
void func_1516D2E0(s32 h) {}
void func_151F2D6C(s32 a,s32 b) {}
void func_1516972C(u8 *p) { removed++; }
void func_100111C8(u16 h) {}
void func_15114D24(void *p,s32 id,s32 v,s16 x,s16 y,s32 z) { if(id==0x4cc) chimes++; }
s32 func_15159084(u8 *p,u8 k) { return 0; }
s32 func_15159120(u8 *p,u8 k) { return 0; }
s32 func_15159184(u8 *p,u8 k) { return 0; }
s32 func_15159230(u8 *p,f32 *v,u8 k) { return 0; }
s32 func_151592B8(u8 *p,u8 k) { return 0; }
static void dispatch(OwnerEffectRecord15158BD0 *r) { dispatched++; }
static void (*D_8008AFD0[])(OwnerEffectRecord15158BD0 *)={dispatch};
static s8 rules[28], *D_8008B02C[]={rules};
static u32 D_800A6200[28][2];
"""
for key, path in sources.items():
    source = (ROOT / "conker" / path).read_text()
    h += re.search(r"^[\w *]+?\b" + key + r"\([^;{}]*\) \{.*?^\}", source, re.M | re.S)[0] + "\n"

h += """
int run(void) {
    static Gfx dl[3];
    static u32 buf[80], other[32];
    static u8 *slots[300];
    static OwnerEffectRecord15158BD0 record;
    u8 *node=(u8 *)buf, *next=(u8 *)other;
    int i;
    D_800C3EE0=node;
    *(u8 **)(node+84)=next;
    *(u8 **)(node+52)=node+4;
    *(u8 **)(node+68)=node+8;
    unlinkAndReleaseResourceNode(node,0);
    check(delayed==1 && count==2 && released[0]==node+8 && released[1]==node && D_800C3EE0==next);
    count=0;
    D_800D1944=(s32)node;
    D_800D1948=(s32)next;
    D_800D194C=(s32)(node+4);
    D_800D1998=(s32)(node+8);
    releaseCommandTextBuffers();
    check(count==4 && released[1]==next && released[3]==node+8 && !D_800D1948);
    check(drawCommandGlyph(dl,2,3,19)==dl+3);
    check(dl[0].words.w0==0xE402803C && dl[1].words.w1==0x03000300);
    D_800DD440=slots;
    slots[0]=node;
    slots[299]=next;
    setSlotDisplayState(2);
    check(removed==2 && released[4]==slots && !slots[299] && !D_800DD440);
    setSlotDisplayState(3);
    check(D_800DD444==600 && D_800DD434==3);
    for(i=0;i<27;i++) rules[i]=-1;
    D_800A6200[27][0]=0x2249;
    D_800A6200[27][1]=0x2289;
    record.enabled=1;
    record.owner=next;
    dispatchOwnerClassTransitions(&record);
    check(dispatched==1 && record.class2==1);
    dispatchOwnerClassTransitions(&record);
    check(dispatched==1);
    for(i=0;i<80;i++) buf[i]=0;
    buf[15]=2591999;
    advanceClockHandsAndChimes(node);
    check(chimes==1 && buf[31]==11 && buf[15]==0);
    advanceClockHandsAndChimes(node);
    check(chimes==1 && buf[31]==11);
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
