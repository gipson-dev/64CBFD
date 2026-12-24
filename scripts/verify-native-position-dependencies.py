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
    "func_1517D578": "src/game/generated_1A89B0.c",
    "func_1509C120": "src/game_C8950.c",
    "func_1519C910": "src/game/generated_1C2C60.c"
}
h = """
#include "cbfd_function_names.h"
#include <ultra64.h>
#include "structs.h"
#define check(x) do { if (!(x)) return 1; } while (0)

static u8 D_8008CEB0[1], blocks[4][32], previous[32];
static struct102 *D_800D2E4C;
static s32 allocated, freed, roll;
static void *released[4];
s32 func_150ADA20(void) { return roll++; }
s32 allocate_memory(s32 n, s32 tag, s32 bank, s32 flags) {
    if (n != 27 || tag != 255 || bank != 2 || flags) return 0;
    return (s32)blocks[allocated++];
}
void func_10004074(void *ptr) { released[freed++] = ptr; }
void bcopy(const void *src, void *dst, int n) {
    const u8 *from = src;
    u8 *to = dst;
    while (n--) *to++ = *from++;
}
"""
for key, path in sources.items():
    source = (ROOT / "conker" / path).read_text()
    if key == "func_1517D578":
        end = source.index("} PositionQueueEntry;") + len("} PositionQueueEntry;")
        h += source[source.rindex("typedef struct", 0, end):end] + "\n"
        h += "static PositionQueueEntry D_800DDD28[3];\n"
    h += re.search(r"^[\w *]+?\b" + key + r"\([^;{}]*\) \{.*?^\}", source, re.M | re.S)[0] + "\n"

h += """
int run(void) {
    static _Alignas(8) u8 owner[256], descriptor[384], object[256];
    for (int i = 0; i < 4; i++) enqueuePositionRecord(-i, i, 8, 1.5f, 5, 6, 254);
    check(D_8008CEB0[0] == 3 && D_800DDD28[2].unk0 == -2);
    check(D_800DDD28[1].unk6 == 254 && D_800DDD28[1].unkC == 1.5f);

    *(u8 **)(owner + 0x98) = descriptor;
    *(u8 **)descriptor = object;
    *(u16 *)(object + 0x84) = 65535;
    check(!matchesEitherOwnerId(owner));
    *(u32 *)(descriptor + 0x15C) = 65535;
    check(matchesEitherOwnerId(owner));

    D_800D2E4C = (struct102 *)previous;
    previous[26] = 81;
    roll = 3;
    refreshScriptDependencyBits();
    check(allocated == 4 && freed == 4 && released[3] == previous);
    check((u8 *)D_800D2E4C == blocks[3] && blocks[3][26] == 81);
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
