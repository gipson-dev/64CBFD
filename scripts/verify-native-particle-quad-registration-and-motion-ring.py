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
units = [["game/generated_193E50","15166B50"],["game_169510","15140410"],["game/generated_205C90","151D8868"],["game/generated_105FC0","150D8E4C"]]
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
""" + typedef(sources[0], "TripleTransformParticlePacket") + "".join(
    typedef(sources[3], name) for name in ("MotionVector150D8D84", "MotionSample150D8E4C", "MotionTimer150D8E4C")) + """
static u8 *D_8008CA4C[1], D_800E0B94, D_800BEAC0, D_800BEAC1, D_800BEAC2, D_800BEAC3;
static s32 D_80082FA0=3, D_800BE9E4=1;
static f32 D_800BE9A4=1.5f;
static union { Mtx align; u8 data[0x500]; } actor, owner, backing;
static u8 record[64];
static Vtx vertices[8];
static MotionSample150D8E4C samples[4];
static MotionTimer150D8E4C timer;
static s32 count, failed, released, slot, seen, reject, fresh, available;
static void *memcpy(void *d, const void *s, u32 n) {
    u32 i;
    for(i=0;i<n;i++) ((u8*)d)[i]=((const u8*)s)[i];
    return d;
}
void guMtxL2F(f32 t[4][4], Mtx *m) {
    if((u8*)m!=actor.data+16+64*count) failed=1;
    t[0][0]=count;
}
void func_150A7960(f32 t[4][4], f32 dx, f32 dy, f32 dz, f32 *x, f32 *y, f32 *z) {
    if(t[0][0]!=count || dx!=-400 || dy!=10 || dz!=0) failed=2;
    *x=8.75f; *y=-7.5f; *z=12.25f;
}
s32 func_150ADA20(void) { return 255+count; }
u8 *func_15167D84(void *arg,s32 a,s32 b,s8 c,u8 category,s32 identity) {
    TripleTransformParticlePacket *p=arg;
    if(a || b || c!=-1 || category!=17 || identity!=255 || p->texture!=owner.data ||
       p->x!=8 || p->y!=-7 || p->z!=12 || p->width!=1000 || p->height!=1000 ||
       p->speed!=85+((255+count)&127) || p->callbackIndex!=5 || p->remaining!=512 ||
       p->orientation!=4 || p->flags || p->alpha!=255) failed=3;
    count++;
    return 0;
}
void func_1516972C(struct102 *p) { if((u8*)p!=actor.data) failed=4; released++; }
void func_151D5D60(void *table,s16 view,s32 size,Vtx **cursor,u8 *flag) {
    if(view!=slot || size!=64 || table!=actor.data+256) failed=5;
    *cursor=available?vertices:0;
    *flag=fresh;
}
s32 func_151D87E0(u8 mask) { return mask!=0; }
s32 func_15181CC8(s32 i) { return i!=reject; }
s32 func_1517EF00(s32 i) { return i==reject-4; }
void *func_15167A68(s32 kind,s32 context,s32 size,s32 one,u8 id,u8 pool) {
    if(kind!=63 || context!=-1 || size!=48 || one!=1 || id!=255 || pool!=1) failed=6;
    return available?record:0;
}
void func_1501C010(u8 i,u8 v) { seen|=1<<i; if(v!=17) failed=7; }
void func_150D8D84(MotionVector150D8D84 *pos,MotionVector150D8D84 *velocity,f32 dt) {
    slot=(slot+3)%4;
    if(pos!=&samples[slot].position || velocity!=&samples[slot].velocity || dt!=1.5f) failed=8;
    pos->x=42; count++;
}
""" + "\n".join(bodies) + """
int run(void) {
    int i,j,mask,head,end,active,tick,skip,ok;
    u8 *a=actor.data;
    f32 u[3]={1,0,0}, v[3]={0,1,0};
    D_8008CA4C[0]=owner.data;
    for(i=0;i<256;i++) {
        a[208]=i; a[12]=17; a[1]=255;
        *(f32*)(a+216)=0.25f;
        count=released=0;
        emitTripleTransformParticles((struct102*)a);
        if(count!=(i==6?3:0) || released!=(i==1) || a[208]!=(u8)(i-1)) return 10;
    }
    for(slot=0;slot<4;slot++) for(available=0;available<2;available++) for(fresh=0;fresh<2;fresh++) {
        for(j=0;j<128;j++) ((u8*)vertices)[j]=9;
        for(j=0;j<64;j++) a[192+j]=j;
        *(Vtx**)(a+256+slot*4)=vertices;
        for(j=0;j<5;j++) *(f32*)(a+44+4*j)=j+1;
        if(buildViewBasisQuad(a,u,v,slot)!=(available?vertices:0)) return 11;
        for(j=0;j<4;j++) {
            if(available && (vertices[j].v.ob[0]!=(j==0||j==3?4:2) ||
               vertices[j].v.ob[1]!=(j<2?6:2) || vertices[j].v.ob[2]!=5 || vertices[j].v.flag)) return 12;
        }
        for(j=0;j<128;j++) if((!available || j>=64 || j%16>=8) &&
            ((u8*)vertices)[j]!=(available && fresh?j%64:9)) return 13;
    }
    a[4]=17;
    for(mask=0;mask<256;mask++) for(reject=0;reject<=8;reject++) for(available=0;available<2;available++) {
        seen=0; a[5]=mask;
        ok=available && mask && (reject==8 || !(mask & (1<<(reject%4))));
        if(registerPlayerEffect(a,24,255,-1)!=(ok?record:0) || seen!=(ok?mask&15:0)) return 14;
        if(ok) {
            for(i=0;i<8;i++) if(record[14+i]!=a[i]) return 15;
            if(record[22]!=17) return 16;
        }
    }
    *(MotionTimer150D8E4C**)(a+152)=&timer;
    *(MotionSample150D8E4C**)(a+148)=samples;
    timer.owner=owner.data;
    *(u8**)(owner.data+0x31c)=backing.data;
    a[37]=4;
    for(head=0;head<4;head++) for(end=0;end<4;end++) for(active=-1;active<=2;active++)
    for(i=0;i<2;i++) for(tick=59;tick<=60;tick++) {
        timer.ticks=tick;
        *(s16*)(backing.data+0x1aa)=2;
        a[44]=active; a[45]=head; a[46]=end; *(u16*)(a+30)=i*8;
        count=0; slot=end; skip=active<2 && i;
        if(advanceMotionSampleRing(a)!=!skip || count!=(skip?0:(end-head+4)%4)) return 17;
        if(timer.ticks!=(skip?tick:tick==60?0:60) ||
           *(s16*)(backing.data+0x1aa)!=2+(!skip && tick==60)) return 18;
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
