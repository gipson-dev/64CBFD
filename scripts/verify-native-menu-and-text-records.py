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
    "func_150B76BC": "src/game/generated_E4070.c",
    "func_150CFF10": "src/game/generated_FC5F0.c"
}
h = """
#include "cbfd_function_names.h"
#include <ultra64.h>
#define check(x) do { if (!(x)) return 1; } while (0)
#define memcpy __builtin_memcpy
static void *D_800D9898[4];
static u8 D_800918E8[1], text[16];
static u32 storage[48];
static int old, calls, bad, x, success, payload, width, kind;
static void func_1516972C(void *p) {
    calls=calls*10+1;
    if(p!=&old) bad=1;
}
static void *func_15169968(void *);
static s32 func_150CFD84(u8 *src, u8 **next) {
    calls=calls*10+3;
    if(src!=text) bad=1;
    *next=src+3;
    return 3;
}
static s32 func_150CFDB8(u8 *src) {
    calls=calls*10+4;
    if(src!=text) bad=1;
    return width;
}
static void *func_15149130(s16 time,s8 a,s8 b,s8 c,u8 d,u8 e,u32 size,u8 view,s32 owner) {
    calls=calls*10+5;
    if(time!=150 || a!=-1 || b!=-1 || c!=5 || d!=3 || e!=71 ||
       size!=(u32)(payload+2*width+42) || view!=204 || owner!=127) bad=1;
    return success ? storage : NULL;
}
static void func_150CFE3C(u8 *);
"""
for key, path in sources.items():
    source = (ROOT / "conker" / path).read_text()
    name = "MenuRecordDescriptorE4070" if key == "func_150B76BC" else "TextDescriptorFC5F0"
    end = source.index("} " + name + ";") + len(name) + 3
    h += source[source.rindex("typedef struct", 0, end):end] + "\n"
    h += re.search(r"^[\w *]+?\b" + key + r"\([^;{}]*\) \{.*?^\}", source, re.M | re.S)[0] + "\n"

h += """
static void *func_15169968(void *p) {
    MenuRecordDescriptorE4070 *m=p;
    calls=calls*10+2;
    if(m->asset!=D_800918E8 || m->field14 || m->field16 || m->field18 ||
       m->field1C!=x || m->field20!=170 || m->field24 || m->field26 ||
       m->field28!=81 || m->field2A!=81 || m->field2C!=88 || m->field2E!=64 ||
       m->field30!=6 || m->field31!=1 || m->field32!=255 || m->field33 ||
       m->field34 || m->field35!=255 || m->field36!=7 || m->field37!=21 ||
       m->field38!=1 || m->field39) bad=1;
    return success ? storage : NULL;
}
static void func_150CFE3C(u8 *p) {
    TextDescriptorFC5F0 *s=(void *)(p+40);
    calls=calls*10+6;
    if(p!=(u8 *)storage || s->tag!=99 || s->source!=text || s->active!=1 ||
       s->start!=text || s->next!=text+3 || s->length!=3 || s->index ||
       s->kind!=kind || s->flags!=231 || s->payload!=p+80 ||
       s->buffers[0]!=p+80+payload || s->buffers[1]!=p+81+payload+width) bad=1;
    for(int j=0;j<112;j++)
        if(p[80+j]!=(j==payload || j==payload+width+1 ? 0 : 165)) bad=1;
}
int run(void) {
    for(int i=0;i<3;i++) for(int slot=1;slot<=2;slot++) {
        x=slot==1 ? 60 : 230;
        success=i!=2;
        calls=0;
        D_800D9898[slot-1]=text;
        D_800D9898[slot]=i ? &old : NULL;
        D_800D9898[slot+1]=text;
        replaceMenuSlotRecord(x,slot);
        check(!bad && calls==(i ? 12 : 2));
        check(D_800D9898[slot]==(success ? storage : NULL));
        check(D_800D9898[slot-1]==text && D_800D9898[slot+1]==text);
    }
    for(int i=0;i<3;i++) for(success=0;success<=1;success++) {
        kind=i==0 ? 0 : i==1 ? 3 : -2;
        payload=i==0 ? 8 : i==1 ? 16 : 0;
        width=i==0 ? 3 : i==1 ? 10 : 4;
        calls=0;
        for(int j=0;j<192;j++) ((u8 *)storage)[j]=165;
        check(createBufferedTextRecord(99,text,150,payload,kind,231,204,127)==(success ? storage : NULL));
        check(!bad && calls==(success ? 3456 : 345));
        for(int j=0;j<(success ? 40 : 192);j++) check(((u8 *)storage)[j]==165);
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
