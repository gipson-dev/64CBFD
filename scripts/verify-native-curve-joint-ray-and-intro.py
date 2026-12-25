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

src = ROOT / "conker/src"
units = [["game/generated_1D92F0","151AE2BC"],["game/generated_200930","151D5714"],["game/generated_200930","151D5174"],["game_3DC30","15010880"]]
bodies, sources = [], []
for path, key in units:
    source = (src / (path + ".c")).read_text()
    sources.append(source)
    bodies.append(re.search(r"^[\w *]+func_" + key + r"\([^;{]*\) \{.*?^\}", source, re.M | re.S).group())

def typedef(source, name):
    end = source.index("} " + name + ";")
    return source[source.rindex("typedef struct {", 0, end):end+len(name)+3] + "\n"

h = """
#include <ultra64.h>
#include "structs.h"
#include "cbfd_function_names.h"
""" + typedef(sources[0], "CurveKnot1D92F0") + typedef(sources[0], "CurveProgress1D92F0") + typedef(
    sources[1], "AttachmentRay200930") + """
static u8 *D_800D3098;
static s32 D_800E0934;
static struct102 info, *D_800D2E4C=&info;
static struct { struct260 header; u8 pad[4]; u32 payload[3]; } record;
static struct127 actor;
static union { struct126 state; AttachmentRay200930 ray; } backing;
static u8 matrices[64*256];
static int calls, failed, ok, joint;
/* Keep the external copy boundary. struct177 bytes 2 and 3 are unspecified. */
__attribute__((noinline,noclone)) static void *memcpy(void *d, const void *s, u32 n) {
    u32 i;
    for(i=0;i<n;i++) ((u8*)d)[i]=((const u8*)s)[i];
    return d;
}
void func_150DE32C(void) {}
void func_15177410(u8 flags,u8 id,s16 x,s16 y,s16 z,f32 angle,u16 range,f32 amp,
                   s8 speed,s8 freq,u8 r,u8 g,u8 b,u8 r1,u8 g1,u8 b1) {
    if(flags!=16 || id!=233 || x!=-437 || y!=1123 || z!=-3263 || angle!=90 || range!=15000 ||
       amp!=36 || speed!=77 || freq!=15 || r!=127 || g!=127 || b!=127 || r1!=127 || g1!=127 || b1!=127) failed=1;
    calls=1;
}
struct260 *func_15149130(s16 n,s8 i,s8 j,s8 k,u8 a,u8 b,s32 size,u8 slot,s32 pool) {
    if(k!=-1 || b || slot!=255 || pool!=1 || D_800E0934!=(s32)func_150DE32C) failed=2;
    if(calls==1 && (n!=300 || i!=-1 || j!=94 || a || size!=12)) failed=3;
    if(calls==2 && (n!=5 || i!=9 || j!=-1 || a!=1 || size)) failed=4;
    calls++;
    return ok?&record.header:0;
}
void func_151450B4(struct17 *a, struct17 *b, struct17 *c) {
    c->unk0=a->unk4*b->unk8-a->unk8*b->unk4;
    c->unk4=a->unk8*b->unk0-a->unk0*b->unk8;
    c->unk8=a->unk0*b->unk4-a->unk4*b->unk0;
    calls++;
}
void func_15145EA4(struct17 **in,struct17 **out,u8 *matrix,s32 n) {
    if(n!=2 || matrix!=matrices+64*(u8)joint) failed=5;
    *out[0]=*in[0];
    *out[1]=*in[1];
    calls++;
}
void func_151D4408(struct17 *o,struct17 *d,void *matrix,u8 *who,f32 scale,u8 kind,s32 mode) {
    if(calls!=1 || who!=(u8*)&actor || matrix!=matrices+64*(u8)joint || scale!=2 || kind!=255 || mode!=-1 ||
       o->unk0!=8 || o->unk4!=9 || o->unk8!=10 || d->unk0!=4 || d->unk4!=4 || d->unk8!=4) failed=6;
    calls++;
}
""" + "\n".join(bodies) + """
static CurveKnot1D92F0 knots[8];
static CurveProgress1D92F0 curve;
int run(void) {
    struct17 p={8,9,10}, q={12,13,14}, x={1,0,0}, y={0,1,0}, neg={0,-1,0}, hit, dir, *hp, *dp;
    int i,j,mode,alt,matrix,attached;
    f32 actual, expected;
    u8 *packet=(u8*)record.payload;
    D_800D3098=matrices;
    for(ok=0;ok<2;ok++) for(i=0;i<2;i++) {
        info.unk12=i*64;
        *(s16*)packet=33;
        calls=0;
        initializeIntroRecords();
        if(calls!=2+i || *(s16*)packet!=(ok?0:33)) return 7;
        if(ok && (*(u32*)(packet+4)!=(u32)matrices+0xea0 || *(u32*)(packet+8)!=(u32)matrices+0xed4)) return 8;
    }
    curve.knots=knots;
    for(i=0;i<8;i++) knots[i].value=i*10;
    for(i=0;i<=8;i++) for(j=-3;j<=78;j++) {
        int k=j<=0?0:(j+9)/10;
        curve.count=i;
        sampleCurveHeightProgress(&actual,&curve,0,j,1);
        if(k>=i-2) expected=1;
        else if(!k) expected=0;
        else expected=(f32)(k-1)/(i-3)+((j-(k-1)*10)/10.f)/(i-1);
        if(actual!=expected) return 9;
    }
    for(matrix=0;matrix<2;matrix++) {
        actor.unk1D4=matrix?(void*)matrices:0;
        for(joint=-1;joint<=256;joint++) for(i=0;i<16;i++) {
            calls=0;
            actor.unk74=i;
            submitJointPointPair(&actor,(f32*)&p,(f32*)&q,joint,2,255,-1);
            if(calls!=(matrix && i!=15?2:0)) return 10;
        }
        for(attached=0;attached<2;attached++) for(mode=0;mode<4;mode++) for(alt=0;alt<2;alt++) {
            calls=0;
            actor.unk31C=attached?&backing.state:0;
            backing.state.unk198=mode;
            backing.state.unk84=mode==3;
            backing.ray.axis=(struct17){2,3,4};
            backing.ray.start=(struct17){4,5,6};
            hp=dp=&x;
            intersectAttachmentRay(&actor,&p,&x,&y,&neg,&hit,&dir,&hp,&dp,alt?&q:0);
            if(matrix && attached && mode>=2) {
                if(calls!=2 || hp!=&hit || dp!=&dir || hit.unk0!=(alt?12:8) || hit.unk4!=(alt?17:11) ||
                   hit.unk8!=(alt?22:14) || dir.unk0!=2 || dir.unk4!=3 || dir.unk8!=4) return 11;
            } else if(calls || hp || dp) return 12;
        }
    }
    return failed;
}
""" + START

with tempfile.TemporaryDirectory() as tmp:
    exe = Path(tmp) / "named"
    for opt in ("-O0", "-O2", "-O3"):
        sp.run(native_command(opt) + ["-mstackrealign", "-fno-builtin", "-fno-strict-aliasing",
               "-xc", "-", "-o", exe], cwd=ROOT, input=h.encode(), check=True)
        sp.run([exe], check=True)
        print(opt, "passed")
