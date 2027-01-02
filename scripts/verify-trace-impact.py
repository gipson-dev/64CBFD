"""Check the trace impact dispatcher on 32-bit Linux with controlled helpers.

Run from the repository root. Each weapon sees 256 combinations of hit
kind, health, immunity, angle, scene and priority. The two negative controls
must fail at both optimization levels.
"""
from pathlib import Path
import subprocess as sp
import sys
import tempfile

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
from tools.tests.test_game_projected_packet_draw import native_command

s = Path("conker/src/game/generated_AEB40.c").read_text()
body=s[s.index('extern u8 D_80099AC4'):s.index('extern s16 D_800D2132')]
test=s[:s.index("extern f32 D_8009CBE0")]+"""
s32 func_15081E0C(u8 *,u16,u8);
"""+body+"""
u8 D_800CC2D0[26*812] __attribute__((aligned(8))),D_800BE616;
s32 D_800BE9F0;
u8 D_80099AC4[]={0,0,16,16,0,19,16,18,35,36,37,16,16,16,16,60,26,16,16};
f32 D_8009CC28=182.04444885253906f;
static struct127 *owner,*target;
static struct {struct126 state;u8 extra[4];} state;
static RayTrace h;
static int err,weapon,code,fx,called,kind,ang,world,mark;
s32 func_150ADA20(void){return 5;}
s32 func_15081E0C(u8 *a,u16 b,u8 c){return 0;}
void func_150D728C(void *a,struct17 *b,struct17 *c,u8 d,s32 e){world=13;}
s32 func_150EB484(f32 *a,f32 *b,f32 *c){err|=a[0]!=11||b[0]!=-9;return 1;}
void func_15104608(f32 a,f32 b,f32 c,s32 d){world=20;}
void func_1506AC8C(struct127 *a,s32 b,void *c){err|=a!=owner||b!=(kind==1?2:3);}
void func_151D3480(f32 *a,f32 *b,void *c,u8 d,u8 e,s32 f){world=d;}
void func_15145974(struct17 *a,f32 *b,f32 *c){*b=ang;*c=-5;}
void func_150B5C38(struct17 *a,u8 b,s32 c){}
void func_150B6754(u8 a,s32 b){}
void func_1507DE4C(struct127 *a){mark++;}
void func_15060A9C(s32 a,struct127 *b){}
void func_15138C80(u8 *a,u8 b,s32 c){}
void func_15060A30(s32 a,struct127 *b){}
u8 *func_150335C8(u8 *a,u8 *b,s32 c,s32 d,s32 e,s32 f){
 struct127 *t=(struct127 *)a;err|=t->unk40!=ang+180||t->unkB8!=-5||d!=65534;fx=c;return 0;
}
void func_15137610(u8 *a,f32 *b,f32 *c,f32 *d,u8 e,s32 f){called++;}
void func_150D7120(struct17 *a,u8 b,s32 c){err|=weapon!=13;}
s32 func_1505D024(struct127 *a,s32 b,u16 c,s32 d){
 err|=d!=2||a!=target||c!=(ang==0?65535:16384);code=b;return 1;
}
__attribute__((force_align_arg_pointer)) void _start(void){
 owner=(struct127 *)D_800CC2D0+2;target=owner+1;
 h.target=target;h.entry.unk0=1;h.direction.unk0=2;h.joint=-2;target->unk31C=&state.state;
 int effects[19]={0,0,42,0,0,0,0,0,0,0,0,109,107,0,0,0,0,0,34};
 int walls[19]={5,5,1,5,5,20,0,5,5,20,20,3,2,13,5,5,5,5,4};
 for(weapon=0;weapon<19;weapon++)for(int i=0;i<256;i++){
  h.kind=kind=i&3;target->health=(i>>2)&3;target->immune=!!(i&16);
  ang=i&32?0:180;D_800BE9F0=i&64?14:43;h.priority=i&128?10:3;
  state.extra[1]=0;mark=code=fx=called=0;world=-1;
  int active=kind>=2&&!(target->health&&target->immune),alive=!!target->health;
  int special=active&&kind==3&&h.priority==10;
  int hp=special&&alive&&weapon!=11&&weapon!=12?1:target->health;
  int expected=active&&kind==3&&hp<2?effects[weapon]:0;
  int damage=special&&(!effects[weapon]||expected)?32:weapon==7&&D_800BE9F0==43?39:D_80099AC4[weapon];
  int ret=func_15081E78(owner,&h,weapon);
  err|=ret!=(kind>1?2:kind)||world!=(kind==1?walls[weapon]:-1)||target->health!=hp||fx!=expected;
  err|=mark!=(special&&!effects[weapon])||mark!=state.extra[1]||called!=active||code!=(active&&alive?(524288|damage):0);
 }
 __asm__ volatile("int $0x80"::"a"(1),"b"(err):"memory");
}
"""

variants = {
    "original": test,
    "health threshold": test.replace("target->health < 2", "target->health <= 2"),
    "damage": test.replace("damage = 39", "damage = 40"),
}
with tempfile.TemporaryDirectory() as tmp:
    source = Path(tmp) / "impact.c"
    binary = Path(tmp) / "impact"
    for opt in ("-O0", "-O2"):
        for name, code in variants.items():
            source.write_text(code)
            sp.run(native_command(opt) + [source, "-o", binary], check=True)
            result = sp.run([binary])
            if result.returncode != int(name != "original"):
                raise RuntimeError((opt, name, result.returncode))
        print(opt, "4864 trace cases passed and two mutations rejected")
