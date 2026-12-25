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
refs = (src/"game_18D770.c").read_text()
ring = (src/"game_1897A0.c").read_text()
h = """
#include <ultra64.h>
#include "cbfd_function_names.h"
"""
h += refs[refs.index("typedef struct {void *reference;u8 unique_id;u8 callback;}"):refs.index("extern void (*D_8008B358")]
end = ring.index("} Func1515CF9CPosition;") + len("} Func1515CF9CPosition;")
h += ring[ring.rindex("typedef struct {", 0, end):end] + "\n"
h += """
static void (*D_8008B358[4])(ReferenceRecord *,const ReferenceCommand *,u8);
static s32 D_800D3840, events, bad, command, mode, value;
static f32 D_800A04C0=2.2970001697540283f;
static ReferenceRecord rec;
static ReferenceCommand cmd;
static u8 a[1024] __attribute__((aligned(4)));
static u8 b[1024] __attribute__((aligned(4)));
static u8 c[2048] __attribute__((aligned(4)));
static u8 state[1024] __attribute__((aligned(4)));
#define AT(type,ptr,off) (*(type*)((ptr)+(off)))
static void callback(ReferenceRecord *r,const ReferenceCommand *p,u8 m){
    bad |= r!=&rec || p!=&cmd || m!=mode;
    events=events*10+2;
}
static void func_1516972C(void *r){bad |= r!=&rec; events=1;}
static void func_1001263C(int seq,int level,int mask){
    bad |= seq!=7 || level!=(D_800D3840>=3?45:32767) || mask!=64; events++;
}
static void func_151F2D6C(int x,int y){bad |= x!=45 || y!=(D_800D3840==4?78:0); events+=2;}
static void func_151F2BA8(void){events+=3;}
static s32 func_150ADA20(void){events=1; return value;}
static u16 func_10010FFC(s32 x,s32 id,u16 v,s16 y,u8 z,void *ptr){
    bad |= x || id!=0x444+(value&3) || v!=24000 || y || z || ptr!=c || events!=1;
    events=2; return 1;
}
static void func_100111C8(u16 id){bad |= id!=7; events=3;}
static s32 func_15033BDC(u8 *,s32 *,s32 *,s32 *,s32 *,s32 *,u16 *);
static u16 func_1000FA64(u16 id,s16 x,s16 y,s16 z,s32 v,u16 m,s16 n,s32 fn,void *node,s32 actor,s32 zero,s32 last){
    bad |= id!=0x3A1 || x!=12 || y!=-7 || z!=4 || v!=32000 || m!=1000 || n!=500;
    bad |= fn!=(s32)func_15033BDC || node!=b || actor!=(s32)c || zero || last;
    events=4; return 123;
}
"""
for unit, name in (("game/generated_5D2C0","15033BDC"), ("game_18D770","15161F4C"),
                   ("game_1897A0","1515CF9C"), ("game/generated_CBAF0","1509E640"),
                   ("game/generated_F4B20","150C7670")):
    text = (src / (unit + ".c")).read_text()
    h += re.search(r"^(?:void|s32) func_" + name + r"\([^;{}]*\) \{.*?^\}", text, re.M | re.S)[0] + "\n"
h += """
int run(void){
    int i, j, cap, used, cursor, full, want, ref, uid, active, ticks, old, kind, anim;
    s32 volume;
    s32 packet[]={0,0,45,78};
    u16 sound;
    void *targets[]={0,a,b,c};
    AT(u8*,a,0x170)=b; AT(u8*,b,20)=c;
    for(i=0;i<256;i++){
        c[47]=i;
        if(scaleLinkedOwnerByte(a)!=1 || a[112]!=(u8)(u32)(i*2.2970001697540283)) return 1;
    }
    for(D_800D3840=-1;D_800D3840<=5;D_800D3840++) for(command=-1;command<4;command++){
        events=0; want=command>=0 && command<=2;
        if(dispatchSequenceEvent(7,command,packet)!=want || events!=(want?command+1:0) || bad) return 2;
    }
    AT(u8*,a,0x94)=c;
    AT(s32,a,16)=-7; AT(s32,a,20)=8; AT(s32,a,24)=9; AT(f32,b,8)=-2.5f;
    for(cap=1;cap<=16;cap++) for(used=-1;used<=cap;used++) for(cursor=0;cursor<cap;cursor++){
        a[37]=cap; a[44]=used; a[46]=cursor; b[57]=0;
        for(i=0;i<cap*16;i++) c[i]=0;
        full=used>=cap-1;
        if(recordRingSample(a,(s8*)b)!=1 || (s8)a[44]!=used+!full || (s8)b[57]!=-full) return 3;
        if(a[46]!=(cursor+!full)%cap) return 4;
        for(i=0;i<cap;i++){
            u8 *p=c+i*16;
            if(!full && i==cursor){
                if(AT(s32,p,0)!=-7 || AT(s32,p,4)!=8 || AT(s32,p,8)!=9 || AT(f32,p,12)!=-2.5f) return 5;
            }else for(j=0;j<16;j++) if(p[j]) return 6;
        }
    }
    for(mode=0;mode<256;mode++) for(ref=1;ref<=3;ref++) for(uid=5;uid<=6;uid++) for(active=0;active<=1;active++){
        rec.payload.reference=targets[ref]; rec.payload.unique_id=uid; rec.payload.callback=3;
        cmd.swap.first=a; cmd.swap.second=b; cmd.swap.first_id=8; cmd.swap.second_id=9;
        if(!mode) cmd.single.unique_id=5;
        D_8008B358[3]=active?callback:0;
        events=0; applyReferenceCommand(&rec,&cmd,mode);
        want=!mode && (ref==1 || uid==5);
        if(events!=(active?want*10+2:want) || bad) return 7;
        want=mode==45 && ref<=2;
        if(rec.payload.reference!=targets[want?3-ref:ref] || rec.payload.unique_id!=(want?10-ref:uid)) return 8;
    }
    AT(u8*,a,24)=b; AT(u8*,a,28)=c; AT(s32,c,0)=1;
    AT(f32,c,20)=12.75f; AT(f32,c,24)=-7.25f; AT(f32,c,28)=4.0f;
    AT(u8*,c,0x31C)=state;
    for(value=0;value<4;value++) for(kind=0;kind<2;kind++) for(old=0;old<2;old++)
    for(ticks=119;ticks<=120;ticks++) for(anim=0;anim<2;anim++) for(volume=0;volume<2;volume++){
        int result, cached=old?0x513:0x15F, current=anim?0x15F:1;
        AT(u16,a,36)=7; b[1]=kind?55:0; AT(s32,b,56)=cached; AT(s32,b,60)=0;
        AT(u16,c,132)=current; AT(u16,state,0x19C)=ticks; sound=44; events=0;
        result=updateActorSoundPacket(a,0,&volume,0,0,0,&sound);
        want=kind?(!volume?3:old&&anim?2:0):(volume&&old&&ticks<120?4:0);
        if(bad || events!=want || result!=(!kind && (!volume || want==4))) return 9;
        if(AT(s32,b,56)!=(want==4?0x3A1:kind&&volume?current:cached) || AT(s32,b,60)!=(want==4?123:0)) return 10;
        if(sound!=(want==3?0:44) || AT(u16,a,36)!=(want==3?0:7)) return 11;
        if(AT(s16,a,2)!=12 || AT(s16,a,4)!=-7 || AT(s16,a,6)!=4) return 12;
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
