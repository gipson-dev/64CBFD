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

from tools.tests import game_record_sound_start_native as audio
from tools.tests import game_record_sound_start_oracle as oracle

game = ROOT / "conker/src/game"
sound = (game / "generated_CDE80.c").read_text()
record = sound[sound.index("typedef struct {"):sound.index("} GeneratedCDE80Record;")+len("} GeneratedCDE80Record;")]
body = re.search(r"^void func_150A23E4\([^;{}]*\) \{.*?^\}", sound, re.M | re.S)[0]
with tempfile.TemporaryDirectory() as tmp:
    report = audio.qualify(ROOT, Path(tmp), body, "#include <ultra64.h>\n"+record+"\n", oracle)
    print("Sound cases per profile", report["cases_per_profile"])

sp.run([sys.executable, "-B", "-m", "unittest", "tools.tests.test_game_lowest_height_query",
        "tools.tests.test_game_context3_highest_height_query", "tools.tests.test_game_linked_record_position"],
       cwd=ROOT, check=True)
source = (game/"generated_71820.c").read_text()
h = """
#include <ultra64.h>
#include "cbfd_function_names.h"
"""
h += source[source.index("typedef struct QueryVertex71820"):source.index("} HeightResult71820;")+len("} HeightResult71820;")]
h += """
static int bad, found, angle, calls;
static f32 D_80098D48=99999.0f, D_80098D4C=-99999.0f;
static HeightCandidate71820 D_800D3300[2];
static QueryTriangle71820 triangle;
static QueryVertex71820 vertices[3][2];
static void func_1510F800(s32 mode){ bad |= mode!=3; }
static s32 func_150A4FA0(s32 x, s32 z){ bad |= x!=7 || z!=-3; return 2; }
static u8 node[64] __attribute__((aligned(4))), linked[128] __attribute__((aligned(4)));
static s32 func_1514ECE0(void *p, s32 kind, void **out){
    bad |= p!=linked || kind!=22; *out=node; return found;
}
static f32 func_150ADA68(void){return 0.5f;}
static s32 func_150ADA20(void){return angle;}
static f32 func_151423D8(u8 v){
    bad |= v!=(u8)(calls?angle:angle-64);
    return calls++?-0.5f:0.25f;
}
"""
for unit, fn in (("142560","1511A410"), ("71820","15045384"), ("71820","1504554C"), ("113D60","150E6FAC")):
    source = (game/("generated_"+unit+".c")).read_text()
    h += re.search(r"^(?:s32|void) func_" + fn + r"\([^;{}]*\) \{.*?^\}", source, re.M | re.S)[0]+"\n"
h += """
int run(void){
    s8 records[9*8]={0};
    s32 i, mask, n, first, second, index;
    f32 point[3]={7.75f,1,-3.5f}, out[3];
    u8 actor[0x300] __attribute__((aligned(4)))={0};
    HeightResult71820 result={0};
    records[64]=-33;
    for(mask=0;mask<256;mask++){
        first=second=n=0;
        for(i=0;i<8;i++){
            records[i*8]=(mask>>i)&1?-3:0;
            if(records[i*8]){
                if(n==0) first=i;
                else if(n==1) second=i;
                n++;
            }
        }
        if(findMaterialMarkerPair(records,&index)!=first || index!=second) return 1;
    }
    for(i=0;i<3;i++){
        triangle.vertices[i]=vertices[i];
        vertices[i][1].y=100+i;
    }
    for(i=0;i<2;i++){
        D_800D3300[i].triangle=&triangle;
        D_800D3300[i].vertexIndex=16;
        D_800D3300[i].fixedHeight=i?768:-256;
    }
    if(!findLowestContext3Height(point,3,&result) || result.height!=3 || result.vertices[7]!=102) return 2;
    if(!findHighestContext3Height(point,-1,&result) || result.height!=-1 || result.vertices[4]!=101) return 3;
    *(u8 **)(actor+0x2F4)=linked; *(u8 **)(node+16)=linked;
    for(i=0;i<3;i++){
        *(f32 *)(linked+56+4*i)=i+1;
        *(f32 *)(actor+20+4*i)=10*(i+1);
    }
    for(found=0;found<2;found++) for(angle=0;angle<256;angle++){
        calls=0;
        sampleLinkedRecordPosition(out,actor);
        if(bad || calls!=found*2 || out[0]!=(found?-37.5f:10.0f) ||
           out[1]!=(found?-40.0f:20.0f) || out[2]!=(found?-275.0f:30.0f)) return 4;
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
