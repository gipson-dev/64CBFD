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
    "func_150195A0": "src/game_45B80.c",
    "func_151218C4": "src/game/generated_14D110.c"
}
source = (ROOT / "conker" / sources["func_151218C4"]).read_text()
end = source.index("} ResetActor151218C4;") + len("} ResetActor151218C4;")
start = source.rindex("typedef struct", 0, source.index("} ResetView151218C4;"))
h = """
#include "cbfd_function_names.h"
#include <ultra64.h>
#include "structs.h"
#define check(x) do { if (!(x)) return 1; } while (0)
""" + source[start:end] + """
static struct108 D_800DBFF0[2];
static s32 D_800BE628=0x100000, D_80082FA0;
static u8 D_800BEAC0, D_800BE575, D_800BE9C0=1;
static u16 D_800D18A0;
static s16 D_80084480;
static Mtx D_80089470;
static int layers, commandsSent, cleaned;
static struct127 target;
s32 func_1517EFAC(s32 v) { return 0; }
s32 func_1510B7B4(s32 p,s32 v) { return p; }
Gfx *func_1515D6D0(Gfx *p,s32 v) { return p; }
void func_1510B958(s32 v) {}
s32 func_1501A490(s32 p,s16 v,s32 a,s32 b,s32 c,s32 d) { return p; }
Gfx *func_151135C4(Gfx *p,s32 mode,s16 v) { return p; }
Gfx *func_151D6778(Gfx *p) { return p; }
Gfx *func_151674F8(Gfx *p,s32 s,s16 v,s32 r) { return p; }
Gfx *func_15186794(Gfx *p,s32 v) { return p; }
Gfx *func_1502BAD0(Gfx *p,s32 m,s16 v) { return p; }
Gfx *func_15035FE8(Gfx *p,s32 v) { return p; }
s32 func_15018E88(void *p,s16 v) { layers=layers*10+1; return (s32)p; }
void *func_15018F08(void *p,s16 v) { layers=layers*10+2; return p; }
s32 func_15188D00(s32 p,s32 m,s16 v) { return p; }
void func_1506160C(struct127 *p,u8 a,u8 b,u8 c,u8 d) {
    if (p==&target && a==2 && b==255 && c==32 && d==17) commandsSent++;
}
void func_151C9ED4(void *a) { if (((ResetActor151218C4 *)a)->cleanupPending) cleaned++; }
"""
for key, path in sources.items():
    source = (ROOT / "conker" / path).read_text()
    h += re.search(r"^[\w *]+?\b" + key + r"\([^;{}]*\) \{.*?^\}", source, re.M | re.S)[0] + "\n"

h += """
int run(void) {
    static Gfx dl[4];
    static ResetActor151218C4 actor;
    u16 flags=16;
    D_800D18A0=2;
    check(appendViewSceneAndOverlayPasses(dl,1)==(s32)dl && !layers);
    D_800D18A0=0;
    check(appendViewSceneAndOverlayPasses(dl,1)==(s32)(dl+1) && layers==21);
    D_80082FA0=1;
    D_800DBFF0[1].unk5F0=1;
    check(appendViewSceneAndOverlayPasses(dl,1)==(s32)(dl+2) && layers==2112);
    check(dl[0].words.w0==0xDC080008 && dl[0].words.w1==0x1001D0);
    check(dl[1].words.w0==0xDA380003 && dl[1].words.w1==(u32)&D_80089470);
    actor.resourceFlags=&flags;
    actor.commandTarget=actor.target=&target;
    actor.commandByte=17;
    actor.kind=64;
    actor.mode=15;
    actor.cleanupPending=actor.view.active=target.unk198=1;
    actor.reset898=actor.reset89C=actor.reset190=actor.reset99C=actor.reset198=1;
    actor.view.angle=-12.75f;
    resetActorViewState(&actor);
    check(actor.view.active && !commandsSent && !cleaned);
    flags=0;
    resetActorViewState(&actor);
    check(!actor.state && actor.timer==60 && actor.angleInteger==-12 && !target.unk198);
    check(!actor.reset898 && !actor.reset89C && !actor.reset190 && !actor.reset99C && !actor.reset198);
    check(!actor.view.active && !actor.cleanupPending && cleaned==1 && commandsSent==1);
    actor.kind=0;
    actor.reset898=1;
    resetActorViewState(&actor);
    check(actor.state==3 && actor.reset898==1 && commandsSent==2 && cleaned==1);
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
