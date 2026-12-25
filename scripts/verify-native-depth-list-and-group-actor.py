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
    "func_1517E134": "src/game/generated_1AB530.c",
    "func_15022398": "src/game/generated_49D30.c"
}
h = """
#include "cbfd_function_names.h"
#include <ultra64.h>
#include "structs.h"
#define check(x) do { if (!(x)) return 1; } while (0)
"""
for key, path in sources.items():
    source = (ROOT / "conker" / path).read_text()
    if key == "func_1517E134":
        h += re.search(r"typedef struct ListRecord1AB530 .*?} ListRecord1AB530;", source, re.S)[0]
        h += """
static ListRecord1AB530 *D_800DDD64, nodes[4];
static void *released;
static int frees;
static void func_10004074(void *p) { released=p; frees++; }
"""
    else:
        h += """
static u16 enabled[2], *D_800C35C8[3]={enabled,0,enabled};
static u16 records[8];
static u8 *D_800C35F0[3]={(u8 *)records,0,(u8 *)records};
static struct127 D_800CC2D0[2];
static u8 D_800D20FC[3][48], D_800D2100;
static int calls, bad, group, testCase;
static s32 func_15083E0C(u8 id) {
    calls=1; bad |= id!=(testCase==8 ? 7 : 1);
    return testCase==2 ? -1 : 2;
}
static struct127 *func_1505EEF4(s32 key) {
    calls=calls*10+2; bad |= key!=2;
    return testCase>=6 || (testCase==5 && calls==1232) ? D_800CC2D0+1 : NULL;
}
static s32 func_15082A44(u8 *p,s32 k,s32 z,s32 g,s32 flag) {
    calls=calls*10+3;
    bad |= p!=D_800D20FC[2] || k!=2 || z || g!=group || flag;
    return 0;
}
static void func_1505E650(struct127 *p,u16 z,f32 a,f32 b,f32 c,f32 d,s32 flag) {
    calls=calls*10+4;
    bad |= p!=D_800CC2D0+1 || z || a || b || c || d || flag!=1;
}
static void func_1502225C(s32 i,s32 g) { calls=calls*10+5; bad |= i!=1 || g!=group; }
"""
    h += re.search(r"^[\w *]+?\b" + key + r"\([^;{}]*\) \{.*?^\}", source, re.M | re.S)[0] + "\n"

h += """
int run(void) {
    struct127 *actor=D_800CC2D0+1;
    int expect[]={0,0,1,12,1232,123245,12,12,12};
    for(int i=0;i<5;i++) {
        frees=0;
        D_800DDD64=i==4 ? NULL : nodes;
        nodes[0].next=nodes+1;
        nodes[1].next=nodes+2;
        unlinkAndFreeDepthSampleRecord(nodes+(i==4 ? 1 : i),actor);
        check(frees==(i<3) && (!frees || released==nodes+i));
        check(D_800DDD64==(i==4 ? NULL : nodes+(i==0)));
        check(nodes[0].next==nodes+1+(i==1));
        check(nodes[1].next==(i==2 ? NULL : nodes+2));
    }
    for(group=0;group<=2;group+=2) for(testCase=0;testCase<9;testCase++) {
        calls=0;
        enabled[1]=testCase!=0;
        records[4]=testCase==1 ? 3 : 2;
        ((u8 *)records)[10]=testCase==8 ? 7 : 1;
        actor->unk5=testCase==7 ? 6 : 3;
        actor->unkF4=255;
        D_800D2100=testCase==3 ? 2 : 3;
        restoreGroupRecordActor(1,group);
        check(!bad && calls==expect[testCase]);
        check(actor->unk5==(testCase==7 ? 6 : testCase<6 ? 3 : group ? 4 : 0));
        check(actor->unkF4==(testCase==6 || testCase==7 ? 213 : 255));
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
