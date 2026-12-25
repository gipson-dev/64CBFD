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

source = (ROOT / "conker/src/game/generated_19E040.c").read_text()
h = """
#include "cbfd_function_names.h"
#include <ultra64.h>
#define check(x) do { if (!(x)) return 1; } while (0)
"""
h += source[source.index("typedef struct RingColors"):source.index("extern RingColors")]
h += """
static RingColors19E040 D_8008CC20;
static int count, calls, bad;
static int next(int stage) {
    int i=calls/6;
    bad |= calls%6!=stage || i>=count;
    calls++;
    return i;
}
static f32 func_15048A40(u8 angle) {
    int i=next(0);
    bad |= count<=0 || angle!=((i*(65535/count))>>8);
    return i&1 ? -.5f : .5f;
}
static f32 func_150489B0(u8 angle) {
    int i=next(1);
    bad |= count<=0 || angle!=((i*(65535/count))>>8);
    return i&2 ? .25f : -.25f;
}
static s32 func_150ADA20(void) {
    int stage=calls%6;
    int i=next(stage);
    bad |= stage<2 || stage>4;
    return stage==2 ? 0xABCDF123U : stage==3 ? 0xABCD0008U+i : 0x8000000FU+i;
}
"""
h += re.search(r"void func_1516D4E8\([^;]*\)", source)[0] + " {\n"
h += "    s32 packet[]={" + ", ".join("arg"+str(i) for i in range(31)) + "};\n"
h += """
    int i=next(5);
    int x=i&1 ? -100 : 100;
    int z=i&2 ? 50 : -50;
    int extent=40+(8+i)/2;
    u8 *rgb=D_8008CC20.values;
    s32 expected[]={i&1 ? -2 : 6, -4, i&2 ? -1 : -5, 13, 0,
        rgb[0], rgb[1], rgb[2], 0, 0, 0, 0, 2, (x>>8)&255, x&255, (z>>8)&255,
        z&255, 0, 0, 5, 0, 0, 0, extent, extent, ((15+i)&15)+10, 100, 0, 0, 201, 0x12345678};
    for(int j=0;j<31;j++) bad |= packet[j]!=expected[j];
}
"""
h += re.search(r"^void func_151718F0\([^;{}]*\) \{.*?^\}", source, re.M | re.S)[0]
h += """
int run(void) {
    int sizes[]={-1,0,1,4,10,20};
    RingColors19E040 colors[]={{{69,83,104}},{{12,200,33}}};
    for(int p=0;p<2;p++) for(int j=0;j<6;j++) {
        calls=0;
        count=sizes[j];
        D_8008CC20=colors[p];
        emitRandomizedParticleRing(2,-4.75f,-3,8,40,.5f,0,count,201,0x12345678);
        check(!bad && calls==(count>0 ? count*6 : 0));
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
