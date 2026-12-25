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

h = """
#include <ultra64.h>
#include "structs.h"
#include "cbfd_function_names.h"
static void (*D_8008CB64[3])(void);
#define D_8008CB70 (D_8008CB64+3)
static void *D_800D9894, *D_800D9898[10];
#define D_800D98C0 (D_800D9898+10)
static u8 D_800D9890;
static s32 D_800A5770[2]={103,2};
static u8 *D_800DCE50[2][104];
static int calls, change, used;
static void *history[11];
static void third(void){ calls=calls*10+3; }
static void second(void){ calls=calls*10+2; }
static void first(void){ calls=calls*10+1; if(change) D_8008CB64[1]=third; }
static void func_1516972C(void *p){ history[used++]=p; }
"""
src = ROOT / "conker/src"
for unit, name in (("game_1944C0", "1516706C"), ("game/generated_E4070", "150B6D78"),
                   ("game/generated_1D2B10", "151A6BD8"), ("game/generated_CDE80", "150A104C")):
    text = (src / (unit + ".c")).read_text()
    if name == "150A104C":
        h += text[text.index("typedef struct {"):text.index("} GeneratedCDE80Record;")+23] + "\n"
        h += "static f32 D_8009F5AC = -100;\nstatic s32 func_150A1DA0(struct127 *, s32, s32);\n"
    h += re.search(r"^(?:void |u8 \*)func_" + name + r"\([^;{}]*\) \{.*?^\}", text, re.M | re.S)[0] + "\n"
h += """
static struct108 view;
static GeneratedCDE80Record records[2], *list[2];
static int reject, bad, queries;
static s32 func_150A1DA0(struct127 *q, s32 record, s32 mode) {
    bad |= q->x_position!=1 || q->y_position!=2 || q->z_position!=3 || q->unk180!=2;
    bad |= q->old_x_position!=4 || q->old_y_position!=5 || q->old_z_position!=6;
    bad |= record!=(s32)&records[0] || mode;
    queries++;
    list[1]=&records[1];
    return reject;
}
static u8 nodes[8][64] __attribute__((aligned(4)));
int run(void) {
    int mask, i, n, want, flags, kind, found;
    u8 *match, *p;
    for(change=0;change<2;change++) for(mask=0;mask<8;mask++){
        D_8008CB64[0]=mask&1?first:0;
        D_8008CB64[1]=mask&2?second:0;
        D_8008CB64[2]=mask&4?third:0;
        calls=0; runRegisteredCallbacks();
        want=mask&1;
        if(change && want) want=13;
        else if(mask&2) want=want*10+2;
        if(mask&4) want=want*10+3;
        if(calls!=want) return 1;
    }
    for(mask=0;mask<2048;mask++){
        D_800D9894=mask&1?&view:0;
        for(i=0;i<10;i++) D_800D9898[i]=mask&(2<<i)?(void *)&history[i]:0;
        used=0; D_800D9890=0;
        releaseResourceSlots();
        n=0;
        if((mask&1) && history[n++]!=&view) return 2;
        for(i=0;i<10;i++){
            if(D_800D9898[i]) return 3;
            if((mask&(2<<i)) && history[n++]!=&history[i]) return 4;
        }
        if(used!=n || D_800D9894 || D_800D9890!=3) return 5;
    }
    for(mask=0;mask<256;mask++){
        match=0;
        for(i=0;i<8;i++){
            p=nodes[i]; found=mask>>i&1;
            if(!(i&1)) D_800DCE50[i/2%2][D_800A5770[i/4]]=p;
            *(u8 **)(p+8)=i&1?0:nodes[i+1];
            p[19]=found || (i&1)?44:43;
            *(void **)(p+40)=found || !(i&1)?&view:0;
            if(found && !match) match=p;
        }
        if(findEffectBySource(&view)!=match) return 6;
    }
    view.unk2F8=1; view.unk2FC=2; view.unk300=3;
    view.unk304=4; view.unk308=5; view.unk30C=6;
    for(flags=0;flags<16;flags++) for(kind=0;kind<8;kind++) for(reject=0;reject<2;reject++){
        records[1].flags=flags; records[1].field17=kind;
        records[1].heightOffset=-30; records[1].origin1=12;
        view.unk84=0x40004;
        list[0]=0; list[1]=records; queries=0;
        applyViewRecords(&view,list,2);
        found=!reject && (flags>>2)==1;
        if(bad || queries!=1 || view.unk364!=(found && kind==2?-18:-100)) return 7;
        if(view.unk84!=(found && kind==0?0x40004:4)) return 8;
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
