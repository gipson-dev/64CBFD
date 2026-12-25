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

sources = {"func_1501FE68": "src/game/generated_49D30.c"}
source = (ROOT / "conker" / sources["func_1501FE68"]).read_text()
h = """
#include "cbfd_function_names.h"
#include <ultra64.h>
#define check(x) do { if (!(x)) return 1; } while (0)
"""
for name in ("SequenceRuntime49D30", "SequenceFrameKey49D30"):
    end = source.index("} "+name+";")+len(name)+3
    h += source[source.rindex("typedef struct", 0, end):end] + "\n"
h += """
static u16 counts[4], *D_800C35C8[3];
static SequenceRuntime49D30 runtime[4], *D_800C3A50[3];
static SequenceFrameKey49D30 keys[4];
static u8 *D_800C3868[3][30];
static f32 D_800969D8=.01f, D_800969DC=57.2957763671875f, expected;
static int bad, calls, slot, group;
static s32 func_1501F72C(s32 i,f32 t,f32 (*p)[3],s32 g,s32 *frame) {
    bad |= i!=slot || t!=expected || g!=group;
    *frame=1;
    p[0][0]=9; p[0][2]=-2;
    p[1][0]=4; p[1][2]=5;
    calls=calls*10+1;
    return 0;
}
static s32 func_1501FFE8(f32 (*m)[3],u8 *data,s32 frame,s32 count) {
    bad |= data!=(u8 *)keys || frame!=1 || count!=counts[slot];
    m[1][0]=9; m[1][2]=-2;
    m[2][0]=4; m[2][2]=5;
    calls=calls*10+2;
    return 0;
}
static f32 func_150484A0(f32 x,f32 z) {
    bad |= x!=(keys[1].flag ? -5 : 5) || z!=(keys[1].flag ? 7 : -7);
    calls=calls*10+3;
    return -.5f;
}
"""
h += re.search(r"^void func_1501FE68\([^;{}]*\) \{.*?^\}", source, re.M | re.S)[0]
h += """
int run(void) {
    float percentages[]={-25,0,37.5f,100,125};
    float times[]={0,0,3,8,8};
    int sizes[]={0,1,2,4};
    int flags[]={0,1,0,3};
    for(group=0;group<=2;group+=2) {
        slot=group ? 3 : 0;
        D_800C35C8[group]=counts;
        D_800C3A50[group]=runtime;
        D_800C3868[group][slot]=(u8 *)keys;
        runtime[slot].duration=8;
        for(int i=0;i<4;i++) for(int j=0;j<5;j++) {
            float out[]={12,34,56};
            counts[slot]=sizes[i];
            keys[1].flag=flags[i];
            expected=times[j];
            calls=0;
            writeSequenceHeadingDegrees(slot,percentages[j],out+1,group);
            check(!bad && calls==(i<2 ? 0 : i==2 ? 13 : 123));
            check(out[0]==12 && out[2]==56);
            check(out[1]==(i<2 ? 34 : -28.64788818359375f));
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
