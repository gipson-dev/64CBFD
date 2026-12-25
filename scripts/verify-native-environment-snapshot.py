"""Compile the named C routine with 32-bit pointers and modeled external helpers."""
from pathlib import Path
import re
import subprocess as sp
import sys
import tempfile

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT))
from tools.tests.test_game_projected_packet_draw import native_command
from tools.tests.test_game_row_destination_fill import START

source = (ROOT / "conker/src/game/generated_1A0790.c").read_text()
types = source[source.index("typedef struct"):source.index("extern Generated1A0790State")]
body = re.search(r"void func_151732E0\([^;{}]*\) \{.*?\n\}", source, re.S)[0]
h = """
#include "cbfd_function_names.h"
#include <ultra64.h>
#define check(x) do { if (!(x)) return 1; } while (0)
""" + types + """
static Generated1A0790State live, *D_800B0DF0=&live;
static EnvironmentSnapshot151732E0 D_8008CC70[9];
static s8 D_800DD2E0;
static int calls, bad, row, finalRange;
static void func_151733E4(s32 first, s32 second, s32 context, s32 mode, s32 last) {
    calls++;
    if(first!=row || second!=row || context!=197 || mode || last!=-1 ||
       D_800DD2E0!=(live.value!=-1) || D_8008CC70[0].fourthRange!=(u16)finalRange) bad=1;
}
""" + body + """
int run(void) {
    int pairs[][2]={{0,0},{0,4},{4,0},{4,4},{-1,-1},{-32768,-32768},
                    {-32768,32767},{32767,32767}};
    EnvironmentSnapshot151732E0 *out=D_8008CC70;
    check(sizeof(live)==72 && sizeof(*out)==16);
    for(int i=0;i<8;i++) for(int value=-128;value<=127;value++) {
        for(unsigned j=0;j<sizeof(D_8008CC70);j++) ((u8 *)&D_8008CC70)[j]=165;
        calls=0;
        live.fallbackValue=0x8123;
        live.selectedValue=0xF456;
        live.red=1;
        live.green=128;
        live.blue=200;
        live.alpha=255;
        live.firstRange=-11;
        live.secondRange=pairs[i][0];
        live.thirdRange=23;
        live.fourthRange=pairs[i][1];
        live.value=value;
        row=value==-1 ? 0 : value;
        finalRange=i==0 ? 100 : pairs[i][1];
        D_800DD2E0=-2;
        initializeEnvironmentSnapshot(197);
        check(!bad && calls==1 && live.fourthRange==finalRange);
        check(out->red==1 && out->green==128 && out->blue==200 && out->alpha==255);
        check(out->firstRange==(u16)-11 && out->secondRange==(u16)pairs[i][0]);
        check(out->thirdRange==23 && out->fourthRange==(u16)finalRange);
        check((u16)out->selectedValue==0xF456 && (u16)out->fallbackValue==0x8123);
        for(unsigned j=16;j<sizeof(D_8008CC70);j++) check(((u8 *)&D_8008CC70)[j]==165);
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
