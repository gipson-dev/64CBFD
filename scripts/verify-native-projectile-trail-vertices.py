"""Compile the named C routine with 32-bit pointers and modeled external helpers."""
from pathlib import Path
import re
import subprocess as sp
import sys
import tempfile

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT))
from tools.tests.test_game_projected_packet_draw import native_command
from tools.tests.test_game_row_destination_fill import START

source = (ROOT / "conker/src/game/generated_1EF500.c").read_text()
h = """
#include "cbfd_function_names.h"
#include <ultra64.h>
#include "structs.h"
#define memcpy __builtin_memcpy
#define sqrtf __builtin_sqrtf
void func_151D5D60(void *, s16, s32, Vtx **, u8 *);
f32 *func_15144B34(s32);
"""
for name in ("ProjectilePath", "ProjectileSetup"):
    end = source.index("} " + name + ";") + len(name) + 3
    h += source[source.rindex("typedef struct", 0, end):end] + "\n"
h += re.search(r"Vtx \*func_151C2AD0\([^;{}]*\) \{.*?^\}", source, re.M | re.S)[0]
h += """
static struct {
    u8 pad[192];
    Vtx src[4];
    Vtx *buffers[4];
    ProjectileSetup motion;
} actor;
static Vtx data[8];
static int view, fresh, half, bad, calls;
static f32 camera[3]={0,-10,0};
void func_151D5D60(void *a, s16 v, s32 size, Vtx **out, u8 *flag) {
    if(a!=actor.buffers || v!=view || size!=64) bad=1;
    *out=half<0 ? NULL : data+4*half;
    *flag=fresh;
    calls++;
}
f32 *func_15144B34(s32 v) {
    if(v!=view || half<0) bad=1;
    calls++;
    return camera;
}
int run(void) {
    for(int i=0;i<64;i++) ((u8 *)&actor.src)[i]=i;
    for(view=0;view<4;view++) for(fresh=0;fresh<2;fresh++) for(half=-1;half<2;half++)
    for(int moving=0;moving<2;moving++) for(int width=-3;width<=3;width++) {
        calls=0;
        actor.buffers[view]=data;
        actor.motion.current.x=moving*4;
        *(f32 *)(actor.pad+44)=width;
        actor.pad[92]=73;
        for(int i=0;i<128;i++) ((u8 *)&data)[i]=99;
        Vtx *out=buildProjectileTrailVertices((u8 *)&actor,view);
        if(out!=(half<0 ? NULL : data+4*half) || bad || calls!=(half<0 ? 1 : 2)) return 42;
        for(int i=0;i<8;i++) {
            int j=i%4;
            Vtx *p=data+i;
            if(i/4==half) {
                if(p->v.ob[0]!=((j==1||j==2) ? -4*moving : 0) || p->v.ob[1] ||
                   p->v.ob[2]!=(j<2 ? 1 : -1)*width*moving || p->v.flag ||
                   p->v.cn[3]!=((j==1||j==2) ? 0 : 73)) return 42;
            }
            for(int k=i/4==half ? 8 : 0;k<(i/4==half ? 15 : 16);k++)
                if(((u8 *)p)[k]!=(fresh && half>=0 ? j*16+k : 99)) return 42;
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
