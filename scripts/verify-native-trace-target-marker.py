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

source = (ROOT / "conker/src/game/generated_90840.c").read_text()
h = """
#include <ultra64.h>
#include "cbfd_function_names.h"
static u8 D_800CC2D0[26*0x32C] __attribute__((aligned(4)));
static u8 src[0x200] __attribute__((aligned(4)));
static u8 dst[0x200] __attribute__((aligned(4)));
static u8 other[0x32C] __attribute__((aligned(4)));
"""
h += re.search(r"^void func_150636A4\([^;{}]*\) \{.*?^\}", source, re.M | re.S)[0]
h += """
int run(void) {
    int slot, kind, i;
    for(slot=0;slot<26;slot++) for(kind=0;kind<4;kind++){
        u8 *actor=D_800CC2D0+slot*0x32C;
        *(u8 **)(actor+0x31C)=src;
        *(u8 **)(src+0xB0)=kind==0?0:kind==3?actor:other;
        *(u8 **)(other+0x31C)=kind==2?dst:0;
        for(i=0x100;i<0x200;i++) src[i]=dst[i]=0xAD;
        markTraceTarget(actor);
        for(i=0x100;i<0x200;i++){
            int value=i==0x195?30:i==0x196?slot:0xAD;
            if(src[i]!=(kind==3?value:0xAD)) return 1;
            if(dst[i]!=(kind==2?value:0xAD)) return 2;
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
