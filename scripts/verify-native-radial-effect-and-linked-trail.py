"""Compare the installed SDK32 effects with guest reference results."""
from pathlib import Path
import runpy
import sys
import tempfile
import subprocess as sp
import struct

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT))
from tools.tests.test_game_projected_packet_draw import native_command
from tools.tests import game_record_radial_effect_15013de8_native as fixture

if not __debug__:
    raise SystemExit("Enable Python assertions")
source = ROOT / "conker/src/game_40490.c"
raw = source.read_text()
declarations = raw[raw.index("/* The packet layout"):raw.index("void *func_15149550(")]
declarations += raw[raw.index("void *func_15149550("):].split(";", 1)[0] + ";"
with tempfile.TemporaryDirectory() as tmp:
    results = fixture.exercise(source, declarations, True, Path(tmp), "submitScaledRadialEffect")
    print(results["cases_per_profile"], "radial cases per profile")

s = (ROOT / "conker/src/game/generated_100810.c").read_text()
r = (ROOT / "conker/conker.us.bin").read_bytes()
test="""
#include "cbfd_function_names.h"
typedef unsigned char u8;typedef signed char s8;typedef short s16;typedef unsigned short u16;typedef int s32;typedef unsigned int u32;typedef float f32;
typedef struct {f32 x,y,z;} vertex;
#define NULL ((void*)0)
typedef struct {s32 interaction_state;u8 pad[55],unique_id;float speed,unk40,unk44;u8 pad48[0x31c-0x48];u8 *unk31C;u8 pad320[12];} struct127;
typedef struct {float unk0,unk4,unk8;} struct17;
s32 func_150D4AE0(struct17*,struct17*,struct127*,u8*);
"""
for k in range(0xa0a04,0xa0a10,4):
 test+='f32 D_800%05X=%sf;\n'%(k,struct.unpack_from('>f',r,0x2275e0+k-0x82b20)[0])
test+=s[s.index('typedef struct {'):s.index('} LinkedPair150D3360;')+len('} LinkedPair150D3360;')]+s[s.index('extern s32 D_800BE9E4;'):s.index('#undef TRAIL')+12]+"""
s32 D_800BE9E4;struct127 D_800CC2D0[26];s8 **D_800BE728;f32 D_800A5480[4];
int n,i,err,mode;u32 trace[100000];float motionValue[3];
void emit(u32 x){trace[i++]=x;}
void words(void *p,int k){for(int j=0;j<k;j++)emit(((u32*)p)[j]);}
s32 func_150D4AE0(struct17*a,struct17*b,struct127*c,u8*d){emit(0x150d4ae0);*a=(struct17){2,6,-1};*b=(struct17){8,11,22};return mode;}
f32 func_15143E64(f32 *v){emit(0x15143e64);words(v,3);return 4.25f;}
s32 func_1515C0F8(void*a,f32**b){emit(0x1515c0f8);*b=motionValue;return n/7%2;}
void func_150D4D58(struct17*a,f32*b,f32 c,u8 d,s32 e){emit(0x150d4d58);emit(b==motionValue);words(&c,1);emit(d);emit(e);}
__attribute__((force_align_arg_pointer)) void _start(void){
 static s8 *pads[6],controller[4];D_800BE728=pads;
 for(n=0;n<1536;n++){
  int slot=n/13%6;struct127 *actor=D_800CC2D0+slot;mode=n%3;
  u8 state[144],first[384]={0},second[384]={0};
  LinkSample150D3A68 ring[5]={0};LinkTrail150D3A68 owner={0};
  actor->interaction_state=n%31!=0;actor->unique_id=n%37!=0;actor->unk40=-30.5f;
  actor->unk44=(int[]){2,3,4,6,7}[n/17%5];actor->unk31C=n%19?state:NULL;state[132]=n/23%2;
  pads[slot]=controller;controller[3]=(int[]){-21,-20,0,20,21}[n/11%5];D_800BE9E4=n%29!=0;
  LinkedPair150D3360 links={actor,1,n/5%3,{0},0x80128000,n&1?first:NULL,n&2?second:NULL,12,42};
  owner.context=5;owner.slot=201;owner.lower=(struct17){1,2,3};owner.flags=18|(n/4%2)*4;owner.capacity=5;
  owner.tail=n/7%5;owner.count=(int[]){0,2,4}[n/8%3];owner.head=(owner.tail+5-owner.count)%5;
  owner.links=&links;owner.samples=ring;*(u32*)(first+88)=*(u32*)(second+88)=0x97;
  emit(updateLinkedBillboardTrail((u8*)&owner));words(&owner.lower,3);emit(owner.flags);emit(owner.count);emit(owner.head);emit(owner.tail);
  emit(links.active);words(&links.width,2);
  words(first+52,6);words(first+88,1);words(second+52,6);words(second+88,1);words(second+372,1);words(ring,25);
 }
 int sent;
 __asm__ volatile("int $0x80":"=a"(sent):"0"(4),"b"(1),"c"(trace),"d"(i*4):"memory");
 __asm__ volatile("int $0x80"::"a"(1),"b"(err):"memory");
}
"""

guest = runpy.run_path(str(ROOT / "scripts/verify-radial-effect-and-linked-trail.py"))
expected = guest["trail_trace"](r[0x2D4B0:0x2275E0], r[0x2275E0:0x255880])
with tempfile.TemporaryDirectory() as tmp:
    d = Path(tmp)
    for opt in ['-O0','-O2','-O3']:
        for j,t in enumerate([test,test.replace('unk44 > 6.0f','unk44 >= 6.0f'),test.replace('tail == TRAIL->capacity','tail > TRAIL->capacity')]):
            p=d/'native.c';p.write_text(t)
            r=sp.run(native_command(opt)+['-I',str(ROOT / 'conker/include'),'-Wno-unused-variable','-fno-builtin','-fno-strict-aliasing',p,'-o',d/'native'],capture_output=True)
            assert r.returncode==0,r.stderr[-1100:]
            r=sp.run([d/'native'],capture_output=True)
            assert r.returncode==0 and (expected==r.stdout)==(j==0),(j,r.returncode,len(r.stdout),next((i for i,(x,y) in enumerate(zip(expected,r.stdout)) if x!=y),None))
        print(opt, "1536 trail cases, 2 negative controls")
