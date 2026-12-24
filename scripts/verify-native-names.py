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
    "func_1000EE70": "src/init_EB00.c",
    "func_15195D00": "src/game/generated_1C2C60.c",
    "func_15155780": "src/game/generated_182C30.c",
    "func_1507266C": "src/game_981E0.c",
    "func_1503F62C": "src/game/generated_6C960.c",
    "func_150C3574": "src/game_EF410.c",
    "func_15154C90": "src/game/generated_17CAF0.c",
    "func_15179FE0": "src/game/generated_1A7260.c"
}
h = """
#include "cbfd_function_names.h"
#include <ultra64.h>
#include "structs.h"
#define check(x) do { if (!(x)) return 1; } while (0)

static struct127 D_800CC2D0[2], *D_800D154C = D_800CC2D0;
static u8 D_800BE616, D_800C3E78, D_800E08E0, D_800E08E4;
static s32 D_800D1580, D_800BE9E4 = 3;
static f32 D_800A7220, D_800A0320, D_800A0324, D_800A0328, D_800A032C, D_800A0330, D_800BE9A8;
static _Alignas(8) u8 pool[1024];
static int removed, calls;
static f32 scale;
static int (*D_8008ACC8[16])(u8 *);
int func_1000F44C(int id) { return 0; }
void *func_151957B0(int n, u8 *a, u8 *b) { calls++; return pool; }
void *func_15167A68(int id, int a, int n, int b, int c, int d) { return pool; }
void func_1518C900(int id) {}
void func_151B5BA0(struct127 *a, struct127 *b) {}
void *allocate_memory(int n, int a, int b, int c) { return NULL; }
void bzero(void *p, int n) {}
int func_1502FE10(int k, u8 **r, u8 *n, u8 **s, u8 **t, u8 **a, u32 *out) { *out=0; return 0; }
void func_10004074(void *p) {}
void func_1503F5B8(u8 *p, int a, int b, float c, float d, int e) {}
void func_1505A250(float x, float y, float z, float *a, float *b) {}
void func_1505A3A8(float x, u8 *p, float y, float z, int i) {}
void func_15056B08(u8 *p) {}
void func_150562FC(struct127 *p) {}
void func_15059140(struct127 *p) {}
void func_1506E8D8(void) {}
int func_1505A630(float x, float y, int i) { return 0; }
void func_150599C8(struct127 *p, int a, int b) {}
void func_15052490(struct127 *p, int a, float b, float c) { scale=c; }
void func_100109D0(struct127 *p) {}
int func_100107F8(struct127 *p) { return 0; }
void func_1506E5FC(void) {}
void func_1001091C(struct127 *p, int v) {}
void func_1516972C(u8 *p) { removed++; }
int func_150ADA20(void) { return 6; }
#define sqrtf __builtin_sqrtf
"""
for key, path in sources.items():
    source = (ROOT / "conker" / path).read_text()
    if key == "func_15179FE0":
        end = source.index("} SettleFade1517A84C;") + len("} SettleFade1517A84C;")
        h += source[source.rindex("typedef struct", 0, end):end] + "\n"
    h += re.search(r"^[\w *]+?\b" + key + r"\([^;{}]*\) \{.*?^\}", source, re.M | re.S)[0] + "\n"

h += """
int run(void) {
    static _Alignas(8) u8 actor[1024];
    struct15 sound = {0};
    s32 enabled = 1, level = 0;
    u8 *attached;
    SettleFade1517A84C *piece = (void *)pool;
    sound.unk18 = (s32)D_800CC2D0;
    sound.unk1C = 0x1FE;
    D_800D154C->interaction_state = 1;
    D_800D154C->unique_id = 254;
    D_800D154C->unk184 = 0x180;
    check(!audioUpdateActorSoundPosition(&sound, 0, &enabled, 0, 0, &level) && level == 96);
    appendDisplayListTileRecord(actor, 88, 6, 9);
    appendDisplayListTileRecord(actor, 88, 6, 9);
    check(calls == 1 && pool[14] == 9);
    check(createKeyedTimerRecord(17, 4) == pool && pool[16] == 17);
    D_800BE616 = 1;
    D_800D1580 = 0x12345678;
    initializeCarriedActor();
    check(D_800D154C->unk232 == 0x78);
    check(allocateAttachedRecordBuffers(1, 2, NULL, NULL, NULL, NULL, &attached) && !attached);
    actor[4] = 0x10;
    updateState24ActorMotion(actor);
    check(scale == 0.5625f);
    *(s16 *)(actor+0x22) = 2;
    *(u16 *)(actor+0x24) = 1;
    updateTimedEffectOpacity(actor);
    check(removed == 1);
    spawnSpinningPiece(254, 10, 20, 30, 2, 80, 5, 8, 4, 3, 12);
    check(piece->variant == 254 && piece->x == 18 && piece->y == 12 && piece->z == 38);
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
