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
units = [["game_A28B0","15076768"],["game_16EE20","15142FBC"],["game/generated_142560","1511C548"],["game/generated_179F30","1514DAA4"],["game_40490","15013000"],["game/generated_F2820","150C5370"],["game/generated_200930","151D3E6C"]]
bodies = []
for path, key in units:
    source = (src / (path + ".c")).read_text()
    bodies.append(re.search(r"^[\w *]+func_" + key + r"\([^;{]*\) \{.*?^\}", source, re.M | re.S).group())
distance = (src / "game/generated_F2820.c").read_text()
dispatch = (src / "game_40490.c").read_text()
h = """
#include <ultra64.h>
#include "structs.h"
#include "cbfd_function_names.h"
""" + distance[distance.index("typedef struct {"):distance.index("void *func_15167A68")] + dispatch[
    dispatch.rindex("typedef struct {", 0, dispatch.index("u8 kindFlags;")):
    dispatch.index("} DispatchRecord40490;")+len("} DispatchRecord40490;")] + """
typedef s32 (*RecordCallback40490)(DispatchRecord40490 *);
struct127 D_800CC2D0[26], *D_800D154C;
static struct126 control;
u8 D_800D1890;
u32 D_800DD218, D_800DD21C;
s32 D_800D3094, D_800DCDC4;
f32 D_800DCD90, D_800A31EC, D_800A31F0, D_800BE9A4;
static DispatchRecord40490 records[3];
DispatchRecord40490 *D_800D3098=records;
RecordCallback40490 D_80082E30[64];
static Type46DistanceRecord record;
static u32 output[32], object[64];
static s32 failed, calls, success, shorten, offset;
static u32 extra;
static Gfx display[4];
static void *memcpy(void *d,const void *s,u32 n) {
    u32 i;
    for(i=0;i<n;i++) ((u8*)d)[i]=((const u8*)s)[i];
    return d;
}
void func_15197A7C(struct127 *p) { calls=1; if(p!=D_800D154C) failed=1; }
void func_1504715C(void *d,struct127 *p) { *(u32*)d=99; calls=2; if(p!=D_800D154C) failed=2; }
void func_1514B364(struct17 *v,void *d,u8 a,s32 b) {
    if(calls!=2 || v->unk0!=11 || v->unk4!=-390 || v->unk8!=13 || *(u32*)d!=99 || a!=255 || b) failed=3;
    calls=3;
}
f32 sinf(f32 x) { return x; }
f32 func_15144B68(f32 x) { return x; }
void *func_15158BD0(u8 *p,u8 a,s32 b) {
    if(p!=(u8*)object || a!=1 || b!=8 || object[37]!=10) failed=4;
    calls=1;
    return success?output:0;
}
s32 func_1514EC1C(s32 p,s32 a,s16 b) {
    if(p!=(s32)output || a!=(s32)object || b!=19 || output[22] || output[23]) failed=5;
    calls=2;
    return 0;
}
void *func_15167A68(s32 a,s32 b,s32 n,s32 d,u8 e,u8 f) {
    if(a!=70 || b || (u32)n!=extra+200 || d!=1 || e!=255 || f!=1) failed=6;
    return success?&record:0;
}
f32 func_15143E64(f32 *v) {
    if(v[0]!=3 || v[1]!=-4 || v[2]) failed=7;
    return 5;
}
s32 func_1505D1C4(f32 x,f32 y,f32 z,s32 cmd,s32 i,u16 heading,s32 a,s32 b) {
    if(x!=5 || y!=3 || z!=8 || cmd!=9 || i!=24 || heading!=(u16)(2-offset) || a || b) failed=8;
    return 73;
}
static s32 visit(DispatchRecord40490 *p) {
    if(p!=records+calls*2) failed=9;
    calls++;
    if(shorten) D_800D3094=1;
    return 0;
}
""" + "\n".join(bodies) + """
int run(void) {
    s32 i,t,v,flag;
    f32 state[34];
    u8 sync;
    Gfx *end;
    vertex a={3,2,7}, b={7,4,9};
    Type46DistancePayload payload={{5,2,7},{2,6,7},{1,2,3}};
    D_800D154C=D_800CC2D0;
    D_800D154C->x_position=11;
    D_800D154C->z_position=13;
    for(i=0;i<256;i++) {
        D_800D1890=i;
        calls=0;
        dispatchActorPositionEffect();
        if(calls!=(i==0?1:i==1?3:0)) return 10;
    }
    for(flag=0;flag<256;flag++) for(i=0;i<4;i++) {
        D_800DD218=0;
        D_800DD21C=0;
        sync=flag;
        end=emitChangedOtherMode(display,i&1,i&2,&sync);
        if(end!=display+(i?1+(flag==1):0) || sync!=(i && flag==1?0:flag)) return 11;
        if(i && (end[-1].words.w0!=0xEF00000F || end[-1].words.w1!=(u32)(i&2))) return 12;
        if(end!=emitChangedOtherMode(end,i&1,i&2,&sync)) return 13;
    }
    D_800A31EC=1;
    D_800A31F0=-2;
    for(t=0;t<3;t++) for(v=-1;v<2;v++) {
        state[32]=1;
        state[33]=v;
        D_800BE9A4=t;
        advancePairedSineOffsets((u8*)state);
        if(state[32]!=1+t || state[33]!=v-2*t) return 14;
        if(state[0]!=(v||t?16:7.5f) || state[2]!=(v||t?16*v:8)) return 15;
    }
    for(success=0;success<2;success++) {
        calls=0;
        object[37]=8;
        output[22]=output[23]=17;
        createZeroPayloadEffect((u8*)object);
        if(calls!=1+success || output[22]!=(success?0:17)) return 16;
        for(i=0;i<3;i++) {
            extra=i?i==1?17:0xffffffff:0;
            if(createType46DistanceRecord(&payload,extra)!=(success?&record:0)) return 17;
            if(success && (record.distance!=5 || !record.active || record.state || record.payload.attributes[2]!=3)) return 18;
        }
    }
    D_80082E30[0]=D_80082E30[63]=visit;
    records[0].kindFlags=3;
    records[1].kindFlags=4;
    records[2].kindFlags=255;
    for(shorten=0;shorten<2;shorten++) for(i=0;i<=3;i++) {
        D_800D3094=i;
        D_800DCDC4=17;
        D_800DCD90=81;
        calls=0;
        dispatchRecordCallbacks();
        if(calls!=((i>0)+(i==3 && !shorten)) || D_800DCDC4 || D_800DCD90) return 19;
    }
    D_800CC2D0[24].unk76=2;
    for(offset=-128;offset<=128;offset++) {
        control.unk12=offset;
        D_800CC2D0[24].unk31C=offset?&control:0;
        if(submitActorMidpoint(D_800CC2D0+24,&a,&b,9)!=73) return 20;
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
