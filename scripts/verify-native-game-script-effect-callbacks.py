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
    "func_1507A100": "src/game_A28B0.c",
    "func_150718E4": "src/game_981E0.c",
    "func_150F7E20": "src/game/generated_124920.c",
    "func_15104FF8": "src/game_131F30.c"
}
h = """
#include "cbfd_function_names.h"
#include <ultra64.h>
#include "structs.h"
#define check(x) do { if (!(x)) return 1; } while (0)
static struct127 actor, *D_800D154C=&actor;
static u8 D_800D1890, D_800D1891, D_800D1892, D_800D1893;
static s32 *D_800D2104, D_80099BB8;
static f32 D_800A5480[3], D_800A1BD8=10, D_800BE9A4=0.5f;
static int calls, choice, bad;
static u8 matrices[320];
static s32 func_150ADA20(void) { calls=calls*10+1; return 4+choice; }
static void func_15143134(f32 *origin, f32 *out, u8 *matrix) {
    calls=calls*10+2;
    if(origin!=D_800A5480 || matrix!=matrices+64*(choice+1)) bad=1;
    out[0]=5; out[1]=6; out[2]=-3;
}
static void func_151C329C(struct17 *p, int alpha, int mode) {
    calls=calls*10+3;
    if(p->unk0!=5 || p->unk4!=27 || p->unk8!=-3 || alpha!=255 || mode!=1) bad=1;
}
#define sinf testSine
static f32 testSine(f32 x) { if(x!=1) bad=1; calls=calls*10+4; return 0.5f; }
static f32 func_15144B68(f32 x) { if(x!=2) bad=1; calls=calls*10+5; return -1; }
static void func_1000EF40(void) {}
static void func_1000FD38(s32, s32, int);
static void func_1000FA64(int,int,int,int,int,int,int,s32,void *,int,int,int);
"""
for key, path in sources.items():
    source = (ROOT / "conker" / path).read_text()
    for name in {"func_1507A100": ["PathNode8"],
                 "func_150718E4": ["ActorEffectPoint15070D24"],
                 "func_150F7E20": ["SineEffectState124920"],
                 "func_15104FF8": ["MapParticleSoundSource131F30", "MapParticleSoundState131F30",
                                   "MapParticleSoundRecord131F30"]}[key]:
        end = source.index("} " + name + ";") + len(name) + 3
        h += source[source.rindex("typedef ", 0, end):end] + "\n"
    h += re.search(r"^[\w *]+?\b" + key + r"\([^;{}]*\) \{.*?^\}", source, re.M | re.S)[0] + "\n"

h += """
static MapParticleSoundSource131F30 oldSource, replacement;
static MapParticleSoundRecord131F30 particle;
static void func_1000FD38(s32 fn, s32 src, int mode) {
    calls=calls*10+6;
    if(fn!=(s32)func_1000EF40 || src!=(s32)&oldSource || mode || particle.state.timer!=300) bad=1;
    particle.state.source=&replacement;
}
static void func_1000FA64(int id,int x,int y,int z,int vol,int far,int near,s32 fn,
                          void *src,int a,int b,int c) {
    calls=calls*10+7;
    if(id!=0x236 || x!=-3 || y!=5 || z!=11 || vol!=0x4000 || far!=1500 || near!=1000 ||
       fn!=(s32)func_1000EF40 || src!=&replacement || a || b!=8 || c) bad=1;
}
int run(void) {
    static PathNode8 nodes[6], *paths[3];
    static f32 effect[96];
    SineEffectState124920 *state=(void *)(effect+68);
    paths[2]=nodes;
    D_800D2104=(s32 *)paths;
    actor.unk13F=2;
    D_800D1890=2; D_800D1891=1; D_800D1892=0x80; D_800D1893=0x35;
    writeScriptPathHalfword();
    check(nodes[3].pad2==(s16)0x8035 && !nodes[3].x && !nodes[3].z);
    emitRandomActorMatrixEffect(0);
    check(!calls);
    actor.unk1D4=(void *)matrices;
    actor.unk180=7;
    for(choice=0; choice<4; choice++) {
        ((u8 *)&D_80099BB8)[choice]=choice+1;
        calls=0;
        emitRandomActorMatrixEffect(0);
        check(calls==123 && !bad);
    }
    for(int i=1; i<=3; ++i) {
        calls=0;
        state->remaining=i*0.25f; state->phase=1; state->rate=2;
        state->amplitude=8; state->center=3;
        check(updateSineEffectScale((u8 *)effect)==(i>=2));
        check(calls==45 && !bad && state->remaining==i*0.25f-0.5f && state->phase==-1);
        check(effect[11]==7 && effect[12]==7 && ((u8 *)effect)[92]==(int)(2.5f*i));
    }
    calls=0;
    particle.state.source=&oldSource;
    replacement.x=-3; replacement.y=5; replacement.z=11;
    restartMapParticleSound(&particle.header,0,56);
    oldSource.state=1;
    restartMapParticleSound(&particle.header,0,55);
    check(!calls && !particle.state.timer);
    restartMapParticleSound(&particle.header,0,56);
    check(!bad && calls==67);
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
