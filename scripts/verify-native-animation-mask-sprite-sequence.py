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
    "func_1507C324": "src/game/generated_A9260.c",
    "func_1503EF4C": "src/game/generated_6B320.c",
    "func_15193390": "src/game/generated_1C0840.c",
    "func_15023BB0": "src/game/generated_50D80.c"
}
h = """
#include "cbfd_function_names.h"
#include <ultra64.h>
#include "structs.h"
#define check(x) do { if (!(x)) return 1; } while (0)

static s32 masks[2], *D_8008446C[] = {masks};
static _Alignas(4) u8 D_800C6664[16], D_800C6668[16];
static f32 D_800A81B0 = -1;
static int submitted;
void func_1516865C(void *p, u8 a, u8 b, u8 c, u8 d) {}
void bzero(void *ptr, int n) {
    u8 *p = ptr;
    while (n--) *p++ = 0;
}
s32 func_150ADA20(void) { return 255; }
"""
for key, path in sources.items():
    source = (ROOT / "conker" / path).read_text()
    if key == "func_15193390":
        h += source[source.index("typedef struct"):source.index("extern f32 D_800A81B0")]
        h += """
void *func_15168800(void *p, u8 a, s32 b) {
    SeedSpriteDescriptor *s = p;
    submitted = s->height == -150 && !s->variant && s->flags == 0x4880;
    return NULL;
}
"""
    if key == "func_15023BB0":
        start = source.rindex("typedef struct", 0, source.index("} SequenceSearchRecord50D80;"))
        h += source[start:source.index("extern SequenceSearchRecord50D80")]
        h += """
static SequenceSearchRecord50D80 *D_800C3688[1][30];
static u16 size = 6, *D_800C35D8[] = {&size};
static s32 D_800C3640[] = {99};
"""
    h += re.search(r"^[\w *]+?\b" + key + r"\([^;{}]*\) \{.*?^\}", source, re.M | re.S)[0] + "\n"

h += """
int run(void) {
    static struct127 dst, src;
    static struct197 d, s;
    static SequenceSearchRecord50D80 events[7];
    static _Alignas(8) u8 actor[128];
    SequenceEvent49D30 *event;
    SeedSpriteInput *input = (void *)(actor+40);
    dst.unk2D0 = &d;
    src.unk2D0 = &s;
    d.unk18 = 10;
    s.unk8 = 12;
    copyClampedAnimationFrame(&dst, &src);
    check(d.unk8 == 9);
    masks[0] = 4;
    check(!testPairedMaskRequirements(0, 0, 0));
    *(s32 *)D_800C6664 = 4;
    check(testPairedMaskRequirements(0, 0, 0));
    input->height = -1;
    input->y = 50;
    input->variant = 7;
    initializeSeedSprite(actor);
    check(submitted && *(s16 *)(actor+14) == 227);
    D_800C3688[0][0] = events;
    events[0].value = 13;
    events[4].tag = 1;
    events[4].delta = 3;
    events[5].tag = 2;
    events[5].delta = 1;
    check(findNextFilteredSequenceEvent(NULL, 2, 0, &event, 0, 0, 0, 0, 0, 0, 0) == 16);
    check((void *)event == (void *)&events[5]);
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
