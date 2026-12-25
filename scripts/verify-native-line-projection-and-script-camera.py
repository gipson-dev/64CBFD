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
    "func_1514563C": "src/game_16EE20.c",
    "func_150BE850": "src/game/generated_EBD00.c"
}
h = """
#include "cbfd_function_names.h"
#include <ultra64.h>
#include "structs.h"
#define check(x) do { if (!(x)) return 1; } while (0)
static struct108 camera;
static u8 D_800CC335=5;
static f32 D_800A00B0=575, D_800A00B4=778;
static int condition, value, success, active, bad, calls;
static s32 func_1509BE40(s32 n,...) {
    __builtin_va_list args;
    __builtin_va_start(args,n);
    int key=__builtin_va_arg(args,int);
    int code=__builtin_va_arg(args,int);
    __builtin_va_end(args);
    int i=calls==0 ? 0 : calls==1 ? 1 : 2;
    bad |= n || key!=(i==0 ? 0x2006 : i==1 ? 0x2005 : 0x2000);
    bad |= code!=(i==0 ? 0xB7 : i==1 ? 0xBC : 0xBB);
    calls=calls*10+1;
    return i==0 ? 5 : i==1 ? condition : value;
}
static s32 func_1509BFB0(s32 n,...) {
    __builtin_va_list args;
    __builtin_va_start(args,n);
    bad |= n || __builtin_va_arg(args,int)!=0x400E;
    bad |= __builtin_va_arg(args,int)!=active;
    __builtin_va_end(args);
    calls=calls*10+2;
    return 0;
}
static void func_1512868C(struct108 *p) { bad |= p!=&camera; calls=calls*10+3; }
static s32 func_15123934(struct108 *p,s32 mode,s32 z,s32 arg,s32 group) {
    bad |= p!=&camera || mode!=8 || z || arg!=123 || group!=3;
    calls=calls*10+4;
    return success;
}
static void func_151254F4(struct108 *p,s32 id) {
    bad |= p!=&camera || id!=(active ? 4 : 0);
    calls=calls*10+5;
}
static void func_15123070(struct108 *p) { bad |= p!=&camera; calls=calls*10+6; }
static s32 func_151239CC(struct108 *p,s32 group) {
    bad |= p!=&camera || group!=3;
    calls=calls*10+7;
    return success;
}
"""
for key, path in sources.items():
    source = (ROOT / "conker" / path).read_text()
    h += re.search(r"^[\w *]+?\b" + key + r"\([^;{}]*\) \{.*?^\}", source, re.M | re.S)[0] + "\n"
    if key == "func_1514563C":
        h += re.search(r"^void func_15145548\([^;{}]*\) \{.*?^\}", source, re.M | re.S)[0] + "\n"
h += """
#define at(t,n) (*(t *)((u8 *)&camera+(n)))
static struct17 add(struct17 o,struct17 v,float t) {
    return (struct17){o.unk0+t*v.unk0,o.unk4+t*v.unk4,o.unk8+t*v.unk8};
}
int run(void) {
    struct17 directions[]={{0,0,0},{2,0,0},{2,0,0},{0,0,-2},{2,2,0}};
    struct17 points[]={{3,4,5},{-1,9,6},{2,9,6},{8,9,-1},{2,4,8}};
    float factors[]={55,-1,.5f,2,.75f};
    for(int segment=0;segment<2;segment++) for(int i=0;i<5;i++)
    for(int dest=0;dest<4;dest++) for(int save=0;save<2;save++) {
        struct17 vec[]={{1,2,3},directions[i],points[i],{9,9,9}};
        struct17 *out=vec+dest;
        float factor=55, t=factors[i];
        struct17 expected=i ? add(vec[0],vec[1],t) : *out;
        if(segment) {
            struct17 start=dest==0 ? expected : vec[0];
            struct17 direction=dest==1 ? expected : vec[1];
            if(!i || t<0) expected=start;
            else if(t>1) expected=add(start,direction,1);
            func_15145548(vec,vec+1,vec+2,out,save ? &factor : NULL);
        } else {
            check(projectPointOntoLine(vec,vec+1,vec+2,out,save ? &factor : NULL)==(i!=0));
        }
        check(factor==(save ? t : 55));
        check(out->unk0==expected.unk0 && out->unk4==expected.unk4 && out->unk8==expected.unk8);
    }
    for(condition=0;condition<2;condition++) for(value=-1;value<=0;value++)
    for(int mode=2;mode<=8;mode+=6) for(success=0;success<2;success++) {
        active=condition && value!=-1;
        calls=0;
        at(s32,0x2C)=mode;
        at(s32,0x134)=123;
        at(u32,0x84)=12;
        at(s16,0x73C)=77;
        at(f32,0x190)=at(f32,0x348)=at(f32,0x34C)=at(f32,0x374)=at(f32,0x674)=9;
        updateScriptControlledCamera((s32)&camera);
        int expected=active ? (mode==8 ? 11124 : 111234) : 1117;
        if(success) expected=expected*10+5;
        if(active || success) expected=expected*10+(active ? 6 : 2);
        check(!bad && calls==expected);
        check(at(u32,0x84)==(active && success ? 0x1000208U : 12U));
        check(at(s16,0x73C)==(active && success ? 0 : 77));
        check(at(f32,0x674)==(success ? 0 : 9) && at(f32,0x190)==(active ? 0 : 9));
        check(at(f32,0x348)==(active ? 575 : 9) && at(f32,0x34C)==at(f32,0x348));
        check(at(f32,0x374)==(active ? 778 : 9));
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
