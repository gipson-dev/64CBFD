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
    "func_150E971C": "src/game/generated_113D60.c",
    "func_1519F108": "src/game/generated_1CC440.c",
    "func_1519F168": "src/game/generated_1CC440.c",
    "func_1519F48C": "src/game/generated_1CC440.c"
}
h = """
#include "cbfd_function_names.h"
#include <ultra64.h>
#define check(x) do { if (!(x)) return 1; } while (0)
"""
for key, path in sources.items():
    source = (ROOT / "conker" / path).read_text()
    if key == "func_150E971C":
        h += re.search(r"typedef struct HeightEmissionDescriptor113D60 .*?} HeightEmissionDescriptor113D60;", source, re.S)[0]
    if key == "func_1519F108":
        end = source.index("} FourWord1CC440;") + len("} FourWord1CC440;")
        h += source[source.rindex("typedef struct", 0, end):end]
h += """
struct Motion15F680;
static u8 actor[512] __attribute__((aligned(8)));
static int calls, bad;
static float height, fraction;
static s32 func_151337C0(struct Motion15F680 *p) {
    bad |= (u8 *)p!=actor;
    *(f32 *)(actor+0x3C)=height;
    calls=1;
    return 0;
}
static f32 func_150ADA68(void) { calls=calls*10+2; return fraction; }
static s32 func_150ADA20(void) {
    calls=calls*10+3;
    *(f32 *)(actor+0x38)=-7;
    return 0xABCDEF89;
}
static void *func_1513C73C(s32 addr,u8 u,u8 v,s32 link,f32 x,f32 y,f32 z,
                           f32 r,f32 s,u8 seed,u8 a,s32 b,u8 c,s32 d) {
    HeightEmissionDescriptor113D60 *p=(void *)addr;
    calls=calls*10+4;
    bad |= u || v || link!=(s32)(actor+0x178) || x!=-7 || y!=15 || z!=6;
    bad |= r!=fraction*20+20 || s!=r || seed!=137 || a || b || c!=240 || d!=200;
    bad |= p->flags!=0x9701 || p->kind!=11 || p->lifetime!=100;
    bad |= p->field07 || p->field08 || p->field0c || p->field16 || p->field17!=7;
    bad |= p->resource!=0x3B0003 || p->field22!=20 || p->field24!=12;
    for(int i=16;i<22;i++) bad |= ((u8 *)p)[i]!=255;
    return 0;
}
static void func_151478F4(u8 *p) { bad |= p!=actor; calls=calls*10+1; }
static void func_15147928(u8 *p) { bad |= p!=actor; calls=calls*10+2; }
"""
for key, path in sources.items():
    source = (ROOT / "conker" / path).read_text()
    h += re.search(r"^[\w *]+?\b" + key + r"\([^;{}]*\) \{.*?^\}", source, re.M | re.S)[0] + "\n"
h += """
int run(void) {
    int flags[]={9,10,42,11};
    u8 record[128] __attribute__((aligned(8)));
    struct { u8 *record; u8 flags; } link;
    FourWord1CC440 *f=(void *)(record+0x58);
    void (*cleanup[])(u8 *)={detachLinkedEffect,clearEffectSlotAndRequeue,clearEffectSlotAndFree};
    check(sizeof(HeightEmissionDescriptor113D60)==40);
    for(int i=9;i<=11;i++) for(int j=0;j<4;j++) for(int k=0;k<2;k++) {
        height=i;
        fraction=k ? .75f : 0;
        calls=0;
        *(f32 *)(actor+0x38)=1;
        *(f32 *)(actor+0x3C)=2;
        *(f32 *)(actor+0x40)=6;
        *(f32 *)(actor+0x170)=10;
        *(u32 *)(actor+0x174)=flags[j];
        actor[12]=240;
        actor[1]=200;
        check(advanceAndEmitBelowHeight(actor)==(i>=10));
        check(!bad && calls==(i<10 && (flags[j]&31)==10 ? 1234 : 1));
    }
    for(int i=0;i<3;i++) for(int state=5;state<=8;state++) for(int active=0;active<=1;active++) {
        link.record=active ? record : NULL;
        link.flags=0x42;
        *(u8 ***)(actor+0x98)=&link.record;
        *(s32 *)(actor+0x20)=state;
        actor[0x30]=17;
        *(u16 *)(actor+0x1E)=0xA57F;
        *f=(FourWord1CC440){actor,actor+1,actor+2,actor+3};
        calls=0;
        cleanup[i](actor);
        check(!bad && calls==i);
        check(f->first==(active && state==6 ? NULL : actor));
        check(f->third==(active && state==7 ? NULL : actor+2));
        check(f->second==actor+1 && f->fourth==actor+3);
        check(link.record==(i && active ? record : NULL) && link.flags==(i ? 0x42 : 0x43));
        check(actor[0x30]==(i ? 17 : 0) && *(u16 *)(actor+0x1E)==(i ? 0xA57F : 0xA57D));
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
