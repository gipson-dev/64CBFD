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
    "func_150F9950": "src/game/generated_124920.c",
    "func_1516968C": "src/game_1944C0.c",
    "func_150F1684": "src/game/generated_11C2B0.c",
    "func_151E86E4": "src/game/generated_215960.c",
    "func_150C8350": "src/game/generated_F5800.c"
}
h = """
#include "cbfd_function_names.h"
#include <ultra64.h>
#include "structs.h"
#define check(x) do { if (!(x)) return 1; } while (0)
typedef struct { u8 group, pad1; s8 direction; u8 pad3; s16 position, current, target; } MotionEntry150C8350;
static s32 D_800BE4E0, D_800BE9E4=1;
static u8 D_800BE9A0=1;
static f32 D_8008FE1C=2, D_8008FE20=.5f;
static struct102 node;
static u8 records[256], descriptor[3]={0,0,3};
static int removed, ready, sequence;
void func_1516972C(struct102 *n) { if (n==&node) removed++; }
u8 *func_150FF288(u8 *a) { return ready ? descriptor : 0; }
s32 func_150FF6E0(struct17 *p,struct17 *o,struct17 *d,struct17 *v,struct17 *q,u8 *a,u8 *b) {
    return ready==2 && b==descriptor;
}
void func_151D3F14(struct17 *o,u8 s,s32 p) { if (s==7 && p==123) sequence=1; }
void func_151D4408(struct17 *d,struct17 *v,void *r,u8 *a,f32 scale,u8 s,s32 p) {
    if (sequence==1 && r==records+192 && scale==1 && s==7 && p==123) sequence=2;
}
void func_150FF474(struct17 *o,struct17 *p,u8 s,s32 v) {
    if (sequence==2 && s==7 && v==123) sequence=3;
}
"""
for key, path in sources.items():
    source = (ROOT / "conker" / path).read_text()
    h += re.search(r"^[\w *]+?\b" + key + r"\([^;{}]*\) \{.*?^\}", source, re.M | re.S)[0] + "\n"

h += """
int run(void) {
    static Gfx dl[3];
    static MotionEntry150C8350 entries[10];
    static u32 payload[2];
    u8 *bytes=(u8 *)payload;
    u8 *actor=(u8 *)&node;
    *(u8 **)(actor+0x1D4)=records;
    for (ready=0;ready<3;ready++) {
        submitActorDescriptorEffects(actor,7,123);
        check(sequence==(ready==2 ? 3 : 0));
    }
    node.unkC=7;
    bytes[0]=7;
    removeNodeForMatchingKey(&node,bytes,14);
    check(!removed);
    removeNodeForMatchingKey(&node,bytes,15);
    check(removed==1);
    *(s32 *)(actor+24)=345;
    actor[28]=9;
    payload[0]=345;
    removeNodeForMatchingIdOrKey(actor,bytes,67);
    check(removed==2);
    payload[0]=0;
    removeNodeForMatchingIdOrKey(actor,bytes,67);
    check(removed==2);
    bytes[4]=9;
    removeNodeForMatchingIdOrKey(actor,bytes,67);
    check(removed==3);
    check(drawScaledScissoredTextureRect(dl,4,8,20,40,3,8,16,256,128)==dl+3);
    check(dl[0].words.w0==0xE4028014 && dl[0].words.w1==0x03008004);
    check(dl[1].words.w1==0x80010 && dl[2].words.w1==0x800100);
    D_800BE4E0=(s32)entries;
    entries[0]=(MotionEntry150C8350){0,0,1,0,1270,0,20};
    entries[1]=(MotionEntry150C8350){0,0,-1,0,3,0,10};
    entries[8]=(MotionEntry150C8350){0,0,1,0,3,60,20};
    entries[9]=(MotionEntry150C8350){0,0,1,0,3,35,20};
    advanceReflectedMotionEntries();
    check(entries[0].position==1274 && entries[0].direction==-1);
    check(entries[1].position==7 && entries[1].direction==1);
    check(entries[8].position==47 && entries[8].current==44);
    check(entries[9].position==23 && entries[9].current==20);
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
