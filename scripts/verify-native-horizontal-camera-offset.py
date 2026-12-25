"""Compare the SDK32 camera edge response with two-frame retail traces."""
from pathlib import Path
import runpy
import sys
import tempfile
import subprocess as sp

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT))
from tools.tests.test_game_projected_packet_draw import native_command
from tools.tests.test_game_row_destination_fill import START

if not __debug__:
    raise SystemExit("Enable Python assertions")
guest = runpy.run_path(str(ROOT / "scripts/verify-horizontal-camera-offset.py"))
rom = (ROOT / "conker/conker.us.bin").read_bytes()
rows = guest["exercise"](rom[0x2D4B0:0x2275E0], rom[0x2275E0:0x255880], rom[0x1000:0x1000+164048])
assert len(rows) == 1536 and all(len(row) == 19 for row in rows)
source = (ROOT / "conker/src/game/generated_157840.c").read_text()


def declaration(name):
    end = source.index("} " + name + ";") + len(name) + 3
    return source[source.rindex("typedef struct {", 0, end):end] + "\n"


body = source[source.index("extern s32 D_800BE9E4;", source.index("} CameraEdges157840;")):
              source.index("#undef CAMERA_EDGES")]
program = """
#include <ultra64.h>
#include "structs.h"
#include "cbfd_function_names.h"
""" + declaration("CoordinatePreset1512ABF8") + declaration("ActorThresholdTransition") + declaration("CameraEdges157840") + """
static struct108 view;
static struct127 tracked, owner;
static CoordinatePreset1512ABF8 D_800DC200[4][4];
static CameraEdges157840 D_800DC0C0[4];
s32 D_800BE9E4;
f32 D_800A367C = .005f, D_800A3680 = .1f, D_800A3684 = 275;
static const u32 rows[][19] = {
""" + "".join("{" + ",".join(str(x)+"U" for x in row) + "},\n" for row in rows) + """
};
static u32 bits(f32 value) {
    union { f32 f; u32 u; } word = { value };
    return word.u;
}
""" + body + """
int run(void) {
    f32 *offset = (f32 *)((u8 *)&view + 0x3EC);
    for (u32 i = 0; i < sizeof(rows)/sizeof(rows[0]); i++) {
        const u32 *row = rows[i];
        u32 group = (row[0]+row[4])%4, preset = (row[0]+row[1])%4;
        CameraEdges157840 *edges = &D_800DC0C0[group];
        if (!row[6]) {
            view.unk3D0 = &tracked;
            view.unk3D4 = &owner;
            view.unk2C = row[5];
            view.unk23C = row[1] & 1;
            view.unk23D = group;
            view.unk1B4 = preset;
            view.unk5FE = 12;
            view.unk26C = 0;
            *offset = 50;
            *(s16 *)((u8 *)&view + 0x3F0) = 1;
            view.unk3F4 = view.unk3F8 = -1;
            view.unk374 = 400;
            view.unk348 = 500;
            D_800BE9E4 = row[4];
            D_800DC200[group][preset].x = 20;
            for (int j=0; j<4; j++) edges->edge[j].state = (row[0] & (1 << j)) ? 2 : 0;
            edges->edge[0].value = row[2];
            edges->edge[1].value = row[3];
            edges->direction = row[1];
        } else {
            edges->edge[0].state = edges->edge[1].state = 0;
        }
        s32 result = updateHorizontalCameraOffset(&view, offset, NULL);
        u32 actual[] = {result, edges->direction, bits(*offset), *(s16 *)((u8 *)&view + 0x3F0),
            view.unk5FE, bits(view.unk3F4), bits(view.unk3F8), bits(view.unk374),
            bits(view.unk348), bits(view.unk26C), edges->edge[0].state, edges->edge[1].state};
        for (int j=0; j<12; j++) if (actual[j] != row[7+j]) return j+1;
    }
    return 0;
}
""" + START

with tempfile.TemporaryDirectory() as tmp:
    exe = Path(tmp) / "camera"
    for opt in ("-O0", "-O2", "-O3"):
        sp.run(native_command(opt) + ["-mstackrealign", "-fno-strict-aliasing", "-xc", "-", "-o", exe],
               cwd=ROOT, input=program.encode(), check=True)
        sp.run([exe], check=True)
        print(opt, len(rows), "camera frames")
