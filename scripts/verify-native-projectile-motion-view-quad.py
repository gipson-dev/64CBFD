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
    "func_151C4510": "src/game/generated_1EF500.c",
    "func_1513EAD8": "src/game_169510.c"
}
h = """
#include "cbfd_function_names.h"
#include <ultra64.h>
#include "structs.h"
#define check(x) do { if (!(x)) return 1; } while (0)
#define memcpy __builtin_memcpy
f32 D_800DD1D8[2]={0,0.5f}, D_800DD1E8[2]={0,-0.75f};
static Vtx vertices[8];
static u32 record[128];
static int calls, bad, mode;
static void func_151D5D60(void *table, s16 view, s32 size, Vtx **cursor, u8 *fresh) {
    calls++;
    if(table!=record+64 || view!=1 || size!=64) bad=1;
    *cursor=mode==0 ? NULL : mode==1 ? vertices : vertices+4;
    *fresh=mode!=1;
}
"""
for key, path in sources.items():
    source = (ROOT / "conker" / path).read_text()
    if key == "func_151C4510":
        for name in ("ProjectilePath", "ProjectileSetup"):
            end = source.index("} " + name + ";") + len(name) + 3
            h += source[source.rindex("typedef struct", 0, end):end] + "\n"
    h += re.search(r"^[\w *]+?\b" + key + r"\([^;{}]*\) \{.*?^\}", source, re.M | re.S)[0] + "\n"

h += """
int run(void) {
    u8 *actor=(u8 *)&record;
    f32 *position=(f32 *)(actor+0x34);
    ProjectileSetup *motion=(ProjectileSetup *)(actor+0x110);
    f32 steps[]={0,0.5f,3,-1};
    s16 points[4][3]={{-4,-8,8},{7,-8,16},{7,11,16},{-4,11,8}};
    for(int i=0;i<4;i++) {
        f32 t=steps[i];
        position[0]=-10; position[1]=3; position[2]=8;
        motion->velocity.x=2; motion->velocity.y=-4; motion->velocity.z=0.5f;
        advanceProjectilePosition(actor,motion,t);
        check(position[0]==-10+2*t && position[1]==3-4*t && position[2]==8+0.5f*t);
        check(!record[12] && !record[16]);
    }
    *(f32 *)(actor+0x2C)=8;
    *(f32 *)(actor+0x30)=20;
    *(f32 *)(actor+0x50)=0.25f;
    position[0]=1.75f; position[1]=-3.5f; position[2]=12.25f;
    *(Vtx **)(actor+0x104)=vertices;
    for(int i=0;i<64;i++) actor[192+i]=i;
    for(int r=0;r<2;r++) for(mode=0;mode<3;mode++) {
        Vtx *expected=mode==0 ? NULL : mode==1 ? vertices : vertices+4;
        calls=0;
        for(int j=0;j<128;j++) ((u8 *)&vertices)[j]=165;
        check(buildViewAlignedQuad(actor,r,1)==expected && calls==1 && !bad);
        for(int i=0;i<8;i++) {
            int active=(mode==1 && i<4) || (mode==2 && i>=4);
            if(active) {
                for(int k=0;k<3;k++) check(vertices[i].v.ob[k]==points[(i+r)%4][k]);
                check(!vertices[i].v.flag);
            }
            for(int j=active ? 8 : 0;j<16;j++)
                check(((u8 *)&vertices[i])[j]==(mode==2 ? (16*i+j)%64 : 165));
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
