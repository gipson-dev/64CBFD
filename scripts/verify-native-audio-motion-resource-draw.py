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
    "func_1000FD38": "src/init_EB00.c",
    "func_150356C8": "src/game/generated_61D10.c",
    "func_1503F964": "src/game/generated_6CCB0.c",
    "func_151D8718": "src/game/generated_204660.c",
    "func_1517D690": "src/game/generated_1A89B0.c",
    "func_15003668": "src/game_305D0.c",
    "func_151770C8": "src/game/generated_1A20A0.c"
}
h = """
#include "cbfd_function_names.h"
#include <ultra64.h>
#include "structs.h"
#define check(x) do { if (!(x)) return 1; } while (0)
static struct15 D_80041FE0[3];
static s32 D_80042760 = 3;
static s32 stopped;
void func_100111C8(u16 id) { stopped = id; }
static u8 D_800C3F00, D_800C67F0, D_800C67F1;
static struct127 D_800CC2D0[26];
static f32 D_800AB2EC = -4, D_800AB2F0 = -2;
static u8 D_8008CEB0[1], D_800DDD1C;
static u32 D_800DDD58;
static u16 pixels[1280];
Gfx *func_1517D074(Gfx *dl, s16 x, s16 y, s16 z, f32 angle, s32 hw, s32 hh, u8 w, u8 h, u16 *p) {
    D_800DDD58 = 0;
    return dl + (p == pixels + x*640);
}
static u8 D_800DBE62, D_800D2C68, D_800BE9C0, D_800D9C10[64];
static s32 D_800D2C2C, D_800B0E00[4], D_800D3300[2], D_800DBE38 = 10, D_800DBE3C;
static s32 D_800DBEF0 = 2, D_800D3668, D_800D366C;
static u32 D_8003809C = 100;
static struct131 D_800DBEF4[2];
void func_15001970(void) {}
void func_150026C4(int i) {}
void func_150026E8(int i) {}
void func_15002724(int i) {}
void func_15002754(void) {}
void func_15001460(int i) { D_800DBE38 += 5; }
void func_1510F800(int i) {}
int func_15002878(void) { return 17; }
static Gfx *D_800DDE80[54];
static f32 D_800D9B20, D_800D35E0, D_800D35E4;
int func_1510AEE0(void *p, f32 a, f32 b, f32 c, f32 d, f32 e, f32 f, f32 g, f32 *i, f32 *j) { return 0; }
void func_150A8050(f32 m[4][4], f32 a, f32 b, f32 c) {}
void guMtxF2L(f32 m[4][4], Mtx *out) {}
Gfx *func_15176DF0(Gfx *dl, void *p, s16 v) { return dl+5; }
"""
types = {
    "func_150356C8": ("ProjectionDrawRecord61D10", "ProjectionDrawRecord61D10 D_800C3F08[15];"),
    "func_1517D690": ("PositionQueueEntry", "static PositionQueueEntry D_800DDD28[3];"),
    "func_151770C8": ("Particle15175390", ""),
}
for key, path in sources.items():
    source = (ROOT / "conker" / path).read_text()
    if key in types:
        name, decl = types[key]
        end = source.index("} " + name + ";") + len(name) + 3
        h += source[source.rindex("typedef struct", 0, end):end] + "\n" + decl + "\n"
    h += re.search(r"^[\w *]+?\b" + key + r"\([^;{}]*\) \{.*?^\}", source, re.M | re.S)[0] + "\n"

h += """
int run(void) {
    static Gfx dl[8];
    static Particle15175390 particle;
    f32 pos[3] = {0, 12, 0}, velocity = 6;
    D_80041FE0[1].unk24 = 3;
    D_80041FE0[2].unk14 = 7;
    stopMatchingActorSounds(0, 0, 0);
    check(stopped == 3 && D_80041FE0[0].unk10 == 128 && D_80041FE0[2].unk10 == 0);
    D_800C3F00 = 14;
    check(reserveProjectionDrawRecord() == (u8 *)&D_800C3F08[14]);
    check(!reserveProjectionDrawRecord());
    D_800C67F0 = 1;
    D_800C67F1 = 24;
    D_800CC2D0[0].unkF8 = 0x800000;
    selectNextFlaggedActor();
    check(!D_800C67F1);
    integrateVerticalMotion(pos, &velocity, 0.5f);
    check(pos[1] == 14.5f && velocity == 4);
    D_800DDD28[1].unk6 = D_800DDD28[1].unk0 = 1;
    D_8008CEB0[0] = 2;
    D_800DDD58 = 77;
    check(drawQueuedPositions(dl, pixels) == dl+2 && D_800DDD58 == 77);
    D_800DBEF4[1].unk4F = 32;
    collectObjectResourceRanges(0);
    check(D_800DBEF4[0].unk56 == 5 && D_800DBEF4[0].unk58 == 20);
    check(!D_800DBEF4[1].unk56 && D_800D366C == 124);
    D_800DDE80[53] = dl+6;
    check(drawParticleForView(dl, &particle, 0) == dl+3);
    check(dl[2].words.w0 == 0xDE000000 && dl[2].words.w1 == (u32)(dl+6));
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
