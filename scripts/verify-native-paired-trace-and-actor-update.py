"""Compile the named C routines with 32-bit pointers and modeled external helpers."""
from pathlib import Path
import re
import ast
import subprocess as sp
import sys
import tempfile

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT))
from tools.tests.test_game_projected_packet_draw import native_command
from tools.tests.test_game_row_destination_fill import START

game = ROOT / "conker/src/game"
actor = (game / "generated_13D350.c").read_text()
trace = (game / "generated_1F4650.c").read_text()
# Reuse the original fixture without running its historical build on import.
tree = ast.parse((ROOT/"tools/tests/game_actor_associated_1511473c_native.py").read_text())
fixture = {node.targets[0].id: ast.literal_eval(node.value) for node in tree.body
           if isinstance(node, ast.Assign) and isinstance(node.targets[0], ast.Name)
           and node.targets[0].id in ("preamble", "harness")}
body = re.search(r"^void func_1511473C\([^;{}]*\) \{.*?^\}", actor, re.M | re.S)[0]
actor_test = '#include "cbfd_function_names.h"\n' + fixture["preamble"] + body + fixture["harness"] + START

end = trace.index("} TracePairSource;")+len("} TracePairSource;")
h = """
#include <ultra64.h>
#include "structs.h"
#include "cbfd_function_names.h"
"""
h += trace[trace.rindex("typedef struct {",0,end):end]
h += """
static TracePairSource input;
static int calls, hitMask, high, bad;
static f32 D_800AAC38=0.25f,D_800AAC3C=0.5f;
static void func_150A8050(f32 m[4][4],f32 x,f32 y,f32 z){
    bad |= calls++!=0 || x!=1 || y!=2 || z!=0;
}
static void func_150A7960(f32 m[4][4],f32 x,f32 y,f32 z,f32 *a,f32 *b,f32 *c){
    bad |= calls++!=1 || x!=0 || y!=10 || z!=0;
    *a=4; *b=-6; *c=8;
}
static s32 func_150AC9C0(f32 x,f32 y,f32 z,f32 dx,f32 dy,f32 dz,s32 zero,void *data,
                        f32 *a,f32 *b,f32 *c,f32 *d,s32 *idx,s32 last,f32 radius){
    int i=calls++-2, sign=i?1:-1;
    bad |= x!=5 || y!=-5 || z!=8 || dx!=4*sign || dy!=-6*sign || dz!=8*sign;
    bad |= zero || last || radius!=0;
    *a=i; *b=i+1; *c=i+2; *(u32 *)data=i+12;
    return (hitMask>>i)&1;
}
"""
start = trace.index("u8 *func_151C756C(struct17 *start")
h += trace[start:trace.index("{",start)]
h += """
{
    bad |= calls++!=4 || start->unk0!=0 || end->unk0!=1 || *(u32 *)first!=12 || *(u32 *)second!=13;
    bad |= owner!=&input || source!=&input || r!=239 || g!=205 || b!=171 || a!=18 || c!=52 || d!=86;
    bad |= flag24!=(high&1) || flag25!=((high>>1)&1) || flag26!=((high>>2)&1);
    bad |= flag27!=!(high&8) || flag28!=!!(high&16) || flag29!=!(high&32);
    bad |= flag30!=!!(high&64) || flag31!=!(high&128) || alpha!=255 || count!=1;
    bad |= scaleX!=31.75f || scaleY!=64.0f;
    return 0;
}
"""
h += re.search(r"^s32 func_151C71A0\([^;{}]*\) \{.*?^\}", trace, re.M | re.S)[0]
h += """
int run(void){
    input.x=3; input.y=-2; input.z=4; input.height=10; input.angleX=1; input.angleY=2;
    input.color=0xabcdef; input.scales=0x807f;
    for(high=0;high<256;high++) for(hitMask=0;hitMask<5;hitMask++){
        input.flags=((u32)high<<24)|0x563412;
        input.mode=hitMask==4;
        calls=0;
        if(tracePairedSurfaceHits(&input)!=1 || bad || calls!=(input.mode?0:hitMask==3?5:4)) return 1;
    }
    return 0;
}
""" + START

with tempfile.TemporaryDirectory() as tmp:
    exe = Path(tmp) / "named"
    for opt in ("-O0", "-O2", "-O3"):
        for test in (actor_test, h):
            sp.run(native_command(opt) + ["-mstackrealign", "-Wno-unused-variable", "-fno-strict-aliasing",
                   "-xc", "-", "-o", exe], cwd=ROOT, input=test.encode(), check=True)
            sp.run([exe], check=True)
        print(opt, "2592 actor and 1280 trace cases passed")
