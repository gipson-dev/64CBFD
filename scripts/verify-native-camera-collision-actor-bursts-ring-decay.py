"""Test installed SDK32 camera, burst and ring definitions with their native names."""
from pathlib import Path
import os
import sys
import tempfile
import subprocess as sp

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT))
os.environ["CBFD_ACTOR_BURSTS_INSTALLED"] = "1"
from tools.tests import game_actor_effect_bursts_150be494_match_native as bursts
from tools.tests import game_ring_parameter_decay_1515c534_native as ring
from tools.tests.test_game_projected_packet_draw import native_command
from tools.tests.test_game_row_destination_fill import START

if not __debug__:
    raise SystemExit("Enable Python assertions")
src = ROOT / "conker/src"
game = src / "game"
def verify_name(exe, name):
    symbols = sp.check_output(["nm", "--defined-only", exe], text=True)
    assert name in symbols.split(), name


camera = (game / "generated_157840.c").read_text()
start = camera.rindex("typedef struct {", 0, camera.index("} CameraProbe157840;"))
body = camera[start:camera.index("#undef CAMERA_FIELD", start)]
harness = """
#include <ultra64.h>
#include "structs.h"
#include "cbfd_function_names.h"
static struct108 view;
static struct127 tracked, owner;
static s32 hit, calls, failures;
static f32 ground;
s32 D_800BE9F0;
u8 D_80089120[3], D_800CBDD2, D_800CBDD3, D_800CBDD4;
f32 D_800A3688 = .005f, D_800A368C = .1f, D_800A3690 = -10000;
void func_150495B0(f32 *value, f32 target, f32 *speed, f32 a, f32 b, f32 c) {
    *value = target;
    calls++;
}
void func_1510E8BC(s32 a, s32 b, s32 out, s32 d, s32 e, s32 f, f32 x, f32 y, f32 z,
                   f32 h, u16 i, s32 j, f32 minY, f32 oldY, s32 final) {
    if (minY != -10000 || x != 11 || z != 33 || oldY != y || final != 1) failures++;
    *(f32 *)out = ground;
    calls += 100;
}
void func_151236D0(struct108 *camera) {
    if (camera != &view || D_800CBDD2 || D_800CBDD3 != 8 || D_800CBDD4 != 9 ||
        D_80089120[1] != 6 || D_80089120[2] != 7) failures++;
    calls += 1000;
}
""" + body + """
s32 func_15044380(f32 x, f32 y, f32 z, struct ContextActor71820 *raw, s32 a, s32 b) {
    CameraProbe157840 *probe = (CameraProbe157840 *)raw;
    if (probe->camera != &view || probe->type != 45 || D_800CBDD2 != 1 ||
        D_800CBDD3 || D_80089120[1] || D_80089120[2] || a || b) failures++;
    probe->x = 11; probe->y = 22; probe->z = 33;
    calls += 10;
    return hit;
}
int run(void) {
    for (int i=0; i<256; i++) {
        view.unk3D0 = &tracked;
        view.unk3D4 = &owner;
        view.unk2C = (i & 1) ? 256 : 0;
        view.unk84 = 0x80010000;
        view.unk23C = (i >> 1) & 1;
        view.unk5F0 = (i & 4) ? 0x800 : (i & 8) ? 0x10 : 0;
        view.unk18C = 3;
        view.unk2FC = 0;
        D_800BE9F0 = (i & 16) ? 27 : 0;
        D_800CBDD3 = 8; D_800CBDD4 = 9;
        D_80089120[1] = 6; D_80089120[2] = 7;
        ground = (i & 32) ? 30 : -80;
        hit = (i >> 6) & 1;
        view.unk374 = (i & 128) ? 600.0f : 0.0f;
        calls = 0;
        resolveCameraCollision(&view);
        int query = hit && !(i & 17);
        f32 expected = (i & 1) ? 0 : (query && ground == 30) ? 70 : (i & 4) ? 19 : 22;
        if (failures || view.unk2FC != expected || view.unk3E8 != !hit ||
            calls != 1010 + 100*query + (view.unk23C ? 0 : 2)) return 1;
    }
    return 0;
}
""" + START

with tempfile.TemporaryDirectory() as tmp:
    exe = Path(tmp) / "camera"
    for opt in ("-O0", "-O2", "-O3"):
        sp.run(native_command(opt) + ["-mstackrealign", "-fno-strict-aliasing", "-xc", "-", "-o", exe],
               cwd=ROOT, input=harness.encode(), check=True)
        verify_name(exe, "resolveCameraCollision")
        sp.run([exe], check=True)
        print(opt, "256 camera cases", flush=True)

with tempfile.TemporaryDirectory() as tmp:
    source = (game / "generated_EB340.c").read_text()
    start = source.rindex('#include "structs.h"', 0, source.index("} ExtendedPointConfiguration161520;"))
    body = source[start:source.index("#undef TRAIL_SURFACE_150BE494", start)]
    report = bursts.exercise(body, Path(tmp) / "results.json", Path(tmp))
    verify_name(Path(tmp) / "positive-O0.exe", "emitActorEffectBursts")
    print(report["vectors"], "burst cases", report["effective_C_controls"], "controls", flush=True)

with tempfile.TemporaryDirectory() as tmp:
    report = ring.exercise(Path(tmp), src / "game_1897A0.c", named=True)
    verify_name(Path(tmp) / "native/O0.exe", "updateRingParameterDecay")
    print(report["cases_per_profile"], "ring cases per profile")
