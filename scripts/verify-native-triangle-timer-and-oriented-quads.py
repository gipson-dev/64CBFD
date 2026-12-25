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

from unittest.mock import patch
from tools.tests import game_oriented_quad_constructor_15165f80_native as quad

game = ROOT / "conker/src/game"
source = (game / "generated_71820.c").read_text()
h = """
#include <ultra64.h>
#include "cbfd_function_names.h"
""" + source[source.index("typedef struct QueryVertex71820"):source.index("typedef struct HeightCoordinates71820")]
h += """
static u8 D_80038080, D_800D2040[256];
static s32 D_800BE9F0;
static f32 D_80098D40=10000;
static HeightCandidate71820 D_800D3300[4];
static QueryTriangle71820 D_800DBE3C[4];
static QueryVertex71820 vertices[4][3][2];
static u32 D_800DBE5C[4];
static s32 count, stage, error;
static void func_1510F800(s32 x) { if (stage++ || x) error=1; }
static s32 func_150A3A70(s32 x, s32 z) {
    if (stage++ != 1 || x != 3 || z != -2) error=1;
    return count;
}
"""
for unit, name in [("71820", "func_15044ED0"), ("58F80", "func_1502FD70")]:
    text = (game / ("generated_" + unit + ".c")).read_text()
    h += re.search(r"^(?:s32|void) "+name+r"\([^;{}]*\) \{.*?^\}", text, re.S | re.M)[0] + "\n"

h += """
static u32 actor[84];
static u8 object[64];
int run(void) {
    static const f32 heights[]={7,-2,3.5f,3.5f}, limits[]={-3,0,3.5f,6,8};
    static const f32 ys[]={-4,-2,0,3.5f,5,8};
    static const u8 flags[]={0,2,255};
    s32 i,j,k,l,n,old,duration,override,blocked,expected,selected,ok;
    f32 point[]={3.75f,0,-2.25f};
    u8 *a=(u8 *)actor;
    a[4]=7;
    for (old=0; old<=255; old++) for (duration=-1; duration<=255; duration++)
    for (override=0; override<2; override++) for (blocked=0; blocked<2; blocked++) {
        D_80038080=blocked;
        D_800BE9F0=28+override;
        D_800D2040[7]=old;
        object[46]=duration;
        *(u8 **)(a+0x144)=duration<0 ? NULL : object;
        expected=old;
        if (override && !blocked) expected=2;
        else if (old!=255 && duration!=255) {
            if (duration<=0) expected=3;
            else if (old<duration*30) expected=(u8)(duration*30);
        }
        func_1502FD70(a);
        if (D_800D2040[7]!=expected) return 1;
    }
    for (i=0;i<4;i++) {
        D_800D3300[i].fixedHeight=(s32)(heights[i]*256);
        D_800D3300[i].triangle=D_800DBE3C+i;
        D_800D3300[i].vertexIndex=1;
        D_800DBE5C[i]=0x9000+i;
        for (j=0;j<3;j++) {
            QueryVertex71820 *v=vertices[i][j]+1;
            D_800DBE3C[i].vertices[j]=vertices[i][j];
            v->x=-i; v->y=j; v->z=50+i+j;
        }
    }
    for (count=0;count<=4;count++) for (k=0;k<6;k++) for (l=0;l<5;l++) for (n=0;n<3;n++) {
        HeightResult71820 result;
        result.height=-99;
        result.flags=flags[n];
        point[1]=ys[k];
        stage=0;
        selected=-1;
        if (limits[l]>=ys[k]) for (i=0;i<count;i++)
            if (heights[i]>=ys[k] && (selected<0 || heights[i]<heights[selected])) selected=i;
        ok=selected>=0 && heights[selected]<=limits[l];
        if (func_15044ED0(point,limits[l],&result)!=ok || error || stage!=2*(limits[l]>=ys[k])) return 2;
        if (selected<0) {
            if (result.flags!=(flags[n]&~2) || result.height!=(stage ? 10000 : -99)) return 3;
        } else {
            if (result.flags!=(flags[n]|(ok ? 7 : 5)) || result.height!=heights[selected] ||
                result.metadata!=D_800DBE5C[selected] || result.value || result.state!=1) return 4;
            for (j=0;j<3;j++) if (result.vertices[j*3]!=-selected || result.vertices[j*3+1]!=j ||
                result.vertices[j*3+2]!=50+selected+j) return 5;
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


with tempfile.TemporaryDirectory() as tmp, patch.object(quad, "o", Path(tmp)):
    quad.exercise((game / "generated_193430.c").read_text(), True)
