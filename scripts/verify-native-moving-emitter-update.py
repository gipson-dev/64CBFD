"""Compare native moving emitter traces with the guest and reject two mutations."""

from pathlib import Path
import subprocess as sp
import runpy, tempfile, sys

root = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(root))
from tools.tests.test_game_projected_packet_draw import native_command

expected = runpy.run_path(str(root / "scripts/verify-moving-emitter-update.py"))[
    "expected"
]
s = (root / "conker/src/game_161520.c").read_text()
header = (root / "conker/include/game/emitter.h").read_text()
test = (
    """
#include "cbfd_function_names.h"
typedef unsigned char u8;
typedef signed char s8;
typedef short s16;
typedef int s32,struct102;
typedef unsigned int u32;
typedef float f32;
typedef struct {f32 x,y,z;} Position161520;
u8 D_800BE9C0,D_800C35EA;
s32 D_800BE9E4=2;
f32 D_800BE9A4=1;
static inline f32 sqrtf(f32 x){f32 r; __asm__("sqrtss %1,%0":"=x"(r):"x"(x));return r;}
static u32 expected[]={
#include "expected.inc"
};
static u32 idx,err,m,rng;
static void push(u32 v){if(idx>=sizeof(expected)/4){err=1;return;}err|=expected[idx++]!=v;}
static void fp(f32 v){union {float f;u32 u;} z;z.f=v;push(z.u);}
static u8 owner[512] __attribute__((aligned(8))),obj[256] __attribute__((aligned(8)));
void func_15143134(f32 *offset,f32 *p,u8 *matrix){push(2);push(matrix-obj);p[0]=1;p[1]=2;p[2]=3;}
void func_1516972C(struct102 *e){push(1);}
f32 func_150ADA68(void){push(3);return (++rng%5)*0.25f;}
"""
    + header[
        header.index("typedef struct") : header.index("} Emitter1513418C;")
        + len("} Emitter1513418C;")
    ]
    + s[s.index("extern void (*D_80089A70") : s.index("s32 func_151346D0(s32 arg0")]
    + """
static Emitter1513418C e;
static void emit(float a,float b,float c,float x,float y,float z,Emitter1513418C*p){
 err|=p!=&e;push(4);fp(a);fp(b);fp(c);fp(x);fp(y);fp(z);}
static int pred(Emitter1513418C*p){err|=p!=&e;push(5);return m&1;}
void (*D_80089A70[1])(f32,f32,f32,f32,f32,f32,Emitter1513418C*);
s32 (*D_80089AA0[1])(Emitter1513418C*)={pred};
__attribute__((force_align_arg_pointer)) void _start(void){
 for(int f=0;f<64;f++)for(m=0;m<16;m++){
  e.matrices[0]=obj;e.matrices[1]=obj+64;e.ownerId=7;e.owner=owner;e.matrixIndex=2;e.radius=2;e.rate=0.5f;
  e.lifetime=m&1?1:4;e.flags=f;e.kind=0;e.predicate=m&2?-1:0;
  e.position=(Position161520){4,6,3};e.inverseDiameter=0.25f;e.elapsed=m%4==0?0:m%4==1?0.5f:m%4==2?1:8;
  *(int*)owner=m==0?0:m==1?8:1;
  *(float*)(owner+20)=1;*(float*)(owner+24)=2;*(float*)(owner+28)=3;
  owner[59]=m==2?2:7;*(u8**)(owner+0x1d4)=m==3?0:obj;owner[116]=m==4?15:0;
  D_800BE9C0=m&1;D_800C35EA=m>>2&1;D_80089A70[0]=m==6?0:emit;rng=0;
  func_151342BC(&e);
  push(((u32)(unsigned short)e.lifetime<<16)|(e.flags<<8)|e.kind);
  fp(e.position.x);fp(e.position.y);fp(e.position.z);fp(e.elapsed);
 }
 err|=idx!=sizeof(expected)/4;
 __asm__ volatile("int $0x80"::"a"(1),"b"(err):"memory");
}
"""
)

with tempfile.TemporaryDirectory() as tmp:
    d = Path(tmp)
    (d / "expected.inc").write_text(
        ",".join(str(x) + "U" for row in expected for x in row)
    )
    for opt in ["-O0", "-O2", "-O3"]:
        for i, t in enumerate(
            [
                test,
                test.replace("elapsed > 7.0f", "elapsed > 9.0f"),
                test.replace("matrixIndex << 6", "matrixIndex << 5"),
            ]
        ):
            p = d / "native.c"
            p.write_text(t)
            r = sp.run(
                native_command(opt)
                + ["-msse2", "-fno-strict-aliasing", p, "-o", d / "native"],
                cwd=root,
                capture_output=True,
            )
            assert r.returncode == 0, r.stderr[-1100:]
            rc = sp.run([d / "native"]).returncode
            assert rc == int(i != 0), (i, rc)
        print(opt, "1024 cases passed, 2 mutations rejected")
