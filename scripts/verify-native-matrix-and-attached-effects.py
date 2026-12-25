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
    "func_1515F008": "src/game/generated_18A8F0.c",
    "func_15155CFC": "src/game/generated_182C30.c",
    "func_1517A9A8": "src/game/generated_1A7260.c"
}
h = """
#include "cbfd_function_names.h"
#include <ultra64.h>
#include "structs.h"
#define check(x) do { if (!(x)) return 1; } while (0)
static struct127 D_800CC2D0[26];
static struct126 state;
static struct108 D_800DBFF0[2];
static u8 D_800BE9C0, D_80090614[4];
static s32 D_800DD1B0, variant, old;
static Gfx dl[6], target, *list=&target, **D_800E03E0=&list;
static Mtx *expected;
static int calls, bad, extra;
static u8 *func_15096934(u8 *cursor) {
    if(cursor!=(u8 *)dl) bad=1;
    calls=calls*10+1;
    return cursor+8;
}
static f32 func_15048A40(u8 phase) {
    if(phase!=189) bad=1;
    calls=calls*10+2;
    return 0.5f;
}
static void func_15043D90(Mtx *matrix, f32 x, f32 heading, f32 z,
                          f32 sx, f32 sy, f32 sz, f32 px, f32 py, f32 pz) {
    calls=calls*10+3;
    if(matrix!=expected || x || heading!=4 || z || sx!=2.25f || sy!=sx || sz!=sx ||
       px!=3 || py!=182.5f+extra || pz!=-6) bad=1;
}
static s32 func_15094F70(s32 cursor, u8 *table, s32 index, u8 *output,
                         s32 a, s32 b, s32 c, s32 d, s32 e) {
    calls++;
    if(cursor!=42 || table!=D_80090614 || index!=variant*256 || D_800DD1B0!=old ||
       a || b || c || d!=2 || e!=3) bad=1;
    output[19]=1;
    return 58;
}
"""
for key, path in sources.items():
    source = (ROOT / "conker" / path).read_text()
    if key == "func_15155CFC":
        for name in ("AttachedChild1515589C", "AttachedEffect15155CFC"):
            end = source.index("} " + name + ";") + len(name) + 3
            h += source[source.rindex("typedef struct", 0, end):end] + "\n"
    h += re.search(r"^[\w *]+?\b" + key + r"\([^;{}]*\) \{.*?^\}", source, re.M | re.S)[0] + "\n"

h += """
int run(void) {
    static AttachedEffect15155CFC owner;
    s16 mat[32]={0};
    int ids[]={0,5,10,14,15}, high[]={-1,1,-32768,32767,0}, low[]={32768,1,0,65535,65535};
    for(int i=0;i<5;i++) {
        int n=ids[i];
        mat[n]=high[i];
        mat[n+16]=low[i];
        volatile f32 value=readFixedMatrixElement((u8 *)mat,n);
        volatile f32 reference=high[i]+low[i]/65536.0f;
        check(value==reference);
    }
    for(int i=0;i<3;i++) {
        calls=0;
        old=D_800DD1B0=i==0 ? -1 : i==1 ? 7 : 1;
        variant=i==0 ? 0 : i==1 ? 7 : 255;
        check(setupCachedEffectVariant(42,variant)==(i==1 ? 42 : 58));
        check(!bad && calls==(i!=1) && D_800DD1B0==variant);
    }
    D_800CC2D0[2].unk31C=&state;
    D_800CC2D0[2].x_position=3;
    D_800CC2D0[2].y_position=10;
    D_800CC2D0[2].z_position=-6;
    D_800DBFF0[1].unk380=4;
    owner.actorSlot=2;
    owner.phase=189;
    owner.height=5;
    for(int i=0;i<4;i++) {
        int active=i&1;
        calls=0;
        owner.state=i;
        extra=i==3 ? 85 : 0;
        state.unk75=extra ? 5 : 1;
        D_800BE9C0=i==3;
        expected=&owner.matrices[D_800BE9C0];
        for(int j=0;j<6;j++) dl[j].words.w0=dl[j].words.w1=0;
        check(drawAttachedActorEffect(dl,&owner,1)==dl+(active ? 5 : 0));
        check(!bad && calls==(active ? 123 : 0));
        for(int j=0;j<6;j++) if(!active || !j || j==5)
            check(!dl[j].words.w0 && !dl[j].words.w1);
        if(active) {
            check(dl[1].words.w0==0xDA380003 && dl[1].words.w1==(u32)expected);
            check(dl[2].words.w0==0xD9FFFFFE && !dl[2].words.w1);
            check(dl[3].words.w0==0xDE000000 && dl[3].words.w1==(u32)list);
            check(dl[4].words.w0==0xD9FFFFFF && dl[4].words.w1==1);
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
