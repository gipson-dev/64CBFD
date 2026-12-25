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

source = (ROOT / "conker/src/init_B1B0.c").read_text()
h = """
#include <ultra64.h>
#include "cbfd_function_names.h"
typedef struct { s32 pad, unk4; u8 gap[13], unk15, tail[26]; s32 unk30; } struct151;
static struct151 a, b, *D_800417B0[3];
static struct { u32 pad, unk4, tail[2]; } D_8002B074[3];
static u8 D_80041F00;
static s32 D_80041F04, D_800BE9F0, logcode, bad;
static void func_10008EE0(int i,int v){ bad |= i!=2 || v; D_800417B0[i]=&b; logcode=1; }
static void func_10008F58(int i){ bad |= i!=2; logcode=10*logcode+2; }
static void func_100084D8(int i){ bad |= i!=2; D_800417B0[i]=&b; logcode=3; }
static void func_1000CC54(int i){ bad |= i!=2 || D_800417B0[i]->unk30!=-1; logcode=10*logcode+4; }
static void func_100088F0(int i,int v,int active){
    bad |= i!=2 || v!=32768 || active!=(D_80041F04&1); logcode=5;
}
static void func_10008790(int i,int v,int gain,int flags){
    bad |= i!=2 || v!=((D_800BE9F0==1 || D_800BE9F0==12)?28672:202)
           || gain!=((D_80041F04&1)?0:255) || flags;
    logcode=10*logcode+6;
}
static void func_100085B8(int i,int v,int active){
    bad |= i!=2 || v!=15 || active!=(D_80041F04&1); logcode=10*logcode+7;
}
static void func_10011FA0(s32 *p){ bad |= p!=(s32*)4; logcode=10*logcode+8; }
static void func_1000E704(int i,int v,int mask){
    bad |= i!=1 || v!=(D_800BE9F0==39) || mask!=65535; logcode=10*logcode+9;
}
"""
for name in ("func_1000E2F4", "func_1000B638"):
    h += re.search(r"^(?:s32|void) " + name + r"\([^;{}]*\) \{.*?^\}", source, re.M | re.S)[0] + "\n"

h += """
int run(void) {
    int mode, f, state, gate, level, scene, active, expected;
    a.unk4=1; b.unk4=2;
    for(mode=-1;mode<=1;mode++) for(f=0;f<=16;f+=16){
        D_800417B0[2]=&a;
        D_8002B074[1].unk4=f; D_8002B074[2].unk4=16-f;
        a.unk30=b.unk30=50;
        logcode=0;
        setAudioChannelMode(mode);
        if(bad || D_80041F00!=(u8)mode || logcode!=(mode?(f?12:1):(f?4:34))) return 1;
        if(a.unk30!=(!mode && f?-1:50) || b.unk30!=(!mode && !f?-1:50)) return 2;
    }
    for(state=0;state<8;state++) for(gate=0;gate<2;gate++)
    for(level=498;level<=501;level++) for(scene=0;scene<=40;scene++){
        D_800417B0[2]=level==498?0:&a;
        a.unk30=level;
        D_800BE9F0=scene;
        D_80041F04=gate+8;
        active=gate && level>=500;
        expected=active==(state&1)?0:(scene==7?57:567);
        if(scene==39) expected=10*expected+8;
        if((scene==39)!=!!(state&2)) expected=10*expected+9;
        logcode=0;
        if(updateAudioThresholdState(state,2,11,22)!=active+2*(scene==39)) return 3;
        if(bad || logcode!=expected || D_80041F04!=8+active) return 4;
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
