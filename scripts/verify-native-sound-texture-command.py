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
    "func_1509D054": "src/game/generated_C9EC0.c",
    "func_15127520": "src/game_14FF90.c",
    "func_15095060": "src/game/generated_C1D70.c",
    "func_100100E0": "src/init_EB00.c",
    "func_1506D6B4": "src/game_981E0.c"
}
h = """
#include "cbfd_function_names.h"
#include <ultra64.h>
#include "structs.h"
#define check(x) do { if (!(x)) return 1; } while (0)

static u8 *D_800D2FB0;
static s32 released, stopped, played, updates;
void func_10004074(void *p) { if (p == D_800D2FB0) released++; }
void func_100111C8(u16 id) { stopped = id; }
void func_10010F30(u16 id, int gain, int pan, int a, int b) { played = id; }
void func_151CC290(struct108 *camera) {}
void func_1506D584(void) { updates++; }
static u16 D_800894E0[2][3] = {{10, 11, 12}, {20, 21, 22}};
static f32 D_800A3580 = 2, D_80099D4C = -1000;
static struct15 D_80041FE0[3];
static s32 D_80042760 = 3, D_800D1580;
static struct127 *D_800D154C;
"""
for key, path in sources.items():
    source = (ROOT / "conker" / path).read_text()
    if key == "func_15127520":
        types = ["CameraSoundRecord14FF90"]
    elif key == "func_15095060":
        types = ["structC1D70Source", "structC1D70Descriptor"]
    else:
        types = []
    for name in types:
        end = source.index("} " + name + ";") + len(name) + 3
        h += source[source.rindex("typedef struct", 0, end):end] + "\n"
    if key == "func_15095060":
        h += "static structC1D70Descriptor D_800D2C90;\n"
    h += re.search(r"^[\w *]+?\b" + key + r"\([^;{}]*\) \{.*?^\}", source, re.M | re.S)[0] + "\n"

h += """
int run(void) {
    static struct108 camera;
    static struct127 actor;
    static CameraSoundRecord14FF90 sound;
    static structC1D70Source source;
    static _Alignas(4) u8 owner[32];
    u16 pending = 20;
    D_800D2FB0 = owner;
    releaseResourceRowTable();
    releaseResourceRowTable();
    check(!D_800D2FB0 && released == 1);

    camera.unk3D0 = camera.unk3D4 = &actor;
    camera.unk1A4 = 3;
    actor.unk197 = 2;
    actor.x_position = 12;
    sound.camera = &camera;
    sound.handle = 77;
    sound.packedScale = 0x80000006;
    check(updateCameraSoundTransition(&sound, NULL, NULL, NULL, NULL, NULL, &pending) == 0);
    check(stopped == 77 && played == 21 && pending == 21 && sound.x == 12);

    source.unk0 = 500;
    source.unk6 = 32;
    selectTextureFrameDescriptor(&source, 0, owner);
    check(*(structC1D70Descriptor **)(owner+16) == &D_800D2C90);
    check(D_800D2C90.image == 500 && D_800D2C90.width == 32);
    D_80041FE0[1].unk18 = 2;
    retargetMatchingActorSounds(0, 0, 0, 4, 5, 6);
    check(D_80041FE0[0].unk14 == 4 && D_80041FE0[1].unk18 == 2 && D_80041FE0[2].unk1C == 6);

    D_800D154C = &actor;
    actor.unk118 = 6;
    actor.unk1A6 = 5;
    actor.health = 2;
    D_800D1580 = 0x12345678;
    dispatchFloorHealthCommand();
    check(updates == 1 && D_800D1580 == 0x2C005678);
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
