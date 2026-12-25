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

from tools.tests import game_sine_particle_stream_151c4820_native as particles

if not __debug__:
    raise SystemExit("Enable Python assertions")
game = ROOT / "conker/src/game"
source = (game / "generated_1B1600.c").read_text()
renderer = source[source.index("extern u8 *D_800DF088;"):source.index("/* Interpolate the Y=Z crossing")]
h = '#include "cbfd_function_names.h"\n' + (game / "generated_EB020.c").read_text() + renderer + """
struct127 D_800CC2D0[26];
u8 D_800BE616, D_800BE9C0, *D_800DF088;
u16 D_800D18A0, D_800DF0D0[4];
u32 D_800CC268;
f32 D_8009FFF0;
s16 D_80082FA6;
Gfx D_8008D448[1], output[64];
Mtx D_800DF2F8[4][2], D_89470;
Vp D_8008D3E8;
static int order, blocked;
s32 func_1506196C(u8 *actor,s32 view) { order=1; return 77; }
Gfx *func_1502CCFC(Gfx *dl,s32 i,s32 v,u8 *a,s32 k,s32 *params,s32 n,s32 b) {
    if (order==1 && dl==output+7 && k==77 && i==0 && v==3 && n==3 && b==1
        && !(params[0]|params[1]|params[2])) order=2;
    return dl;
}
Gfx *func_1501A680(Gfx *p) { if(order==2) order=3; return p; }
s32 func_1501A490(Gfx *p,s16 a,s32 b,s32 c,s32 d,s32 e) { if(order==3) order=4; return (s32)p; }
Gfx *func_1510B7B4(Gfx *p,s32 v) { if(order==4 && v==3) order=5; return p; }
void func_15052590(struct127 *p) { order=1; }
void func_15052F9C(struct127 *p,f32 f,s32 j,s32 n,s32 a,s32 b,s32 c,s32 d,s32 e,s32 g) {
    if(order==1 && f==100 && j==(p->id?1:3) && n==4 && b==(p->id?12:3)) order=2;
}
struct127 *func_15072208(struct127 *p,s32 i) {
    D_800CC268=6;
    if(order==1) order=3;
    return blocked?p:0;
}
void func_1505327C(struct127 *p,f32 f,f32 h,s32 a,s32 j) {
    if(order==3 && f==44 && h==3.2f && a==(p->id?11:2) && j==(p->id?1:3)) order=4;
}
static union { struct126 state; RideControlState ride; } control, candidate;
static struct108 camera;
int run(void) {
    struct127 *p=D_800CC2D0, *actor=p+3;
    int base, flag, level, mode, kind, turn;
    for (flag=0; flag<2; flag++) for(base=0; base<4; base++) {
        Gfx *end;
        p->unk127=flag?255:0;
        p->pad1C8=base;
        p->unk123=0;
        level=base+flag;
        end=renderActorImage64(output,0,0,3);
        if (order!=5 || !p->unk123 || end!=output+(level==0?35:level==1?24:10)) return 1;
        if (level<2 && (end[-2].words.w0!=0xE7000000 || end[-2].words.w1)) return 2;
    }
    p[1].unk127=255;
    p[2].unk31C=&candidate.state;
    p->camera=&camera;
    camera.unk23D=3;
    p->unk31C=&control.state;
    control.ride.controlling=1;
    control.ride.heading=15;
    D_8009FFF0=2;
    D_800BE616=1;
    for(kind=0;kind<2;kind++) for(mode=0;mode<3;mode++) for(blocked=0;blocked<2;blocked++)
    for(turn=-60;turn<=360;turn++) {
        actor->id=kind?35:0;
        actor->unk232=(kind?10:1)+mode;
        actor->unk13C=mode==2?100:0;
        actor->unk2E4=-81;
        actor->unk124=255;
        D_800CC268=1;
        candidate.ride.timer=0;
        candidate.state.unk19E=17;
        control.ride.turn=turn;
        order=0;
        updateRideController(actor);
        if(order!=(mode==2?1:mode==1?2:blocked?3:4)) return 3;
        if(mode==2) {
            if(actor->unk2E4!=(turn>180?turn-360:turn)*10 || !actor->unk2E8 ||
               actor->unk7A!=30 || actor->unk76!=30 || actor->pad2FC[0]!=8 || !(actor->pad66&32)) return 4;
        } else if(actor->unk2E4!=-70 || actor->unk2E8 || actor->pad2FC[0] || (actor->pad66&32)) return 5;
        if(order==4) {
            if(actor->unk124!=2 || candidate.ride.timer!=600 || candidate.state.unk19E) return 6;
        } else if(actor->unk124!=255 || candidate.ride.timer || candidate.state.unk19E!=17) return 7;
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

source = (game / "generated_1EF500.c").read_text()
decls = source[source.rindex("extern f32 D_800BE9A4;", 0, source.index("/* Accumulate emissions and advance")):
               source.index("/* Accumulate emissions and advance")]
factory = re.search(r"^void \*func_151C229C\([^;{]+\)", source, re.M).group()
with tempfile.TemporaryDirectory(dir=ROOT / "conker/build") as tmp:
    particles.check_source(source, decls + factory + ";\n", Path(tmp), ROOT, True)
