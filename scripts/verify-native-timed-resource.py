"""Check updateTimedResource against the SDK32 record layout and callback ABI."""
from pathlib import Path
import sys
import tempfile
import subprocess as sp

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT))
from tools.tests.test_game_projected_packet_draw import native_command
from tools.tests.test_game_row_destination_fill import START

src = (ROOT / "conker/src/game_168A90.c").read_text()
start = src.index("void func_1513B798(u8 *resource) {")
body = src[start:src.index("\n}", start)+2]
program = """
#include <ultra64.h>
#include "structs.h"
#include "cbfd_function_names.h"
static union { u32 aligned; u8 data[64]; } record;
static s32 D_800BE9E4, answer, calls, releases, failure, after, selected;
static s32 callback(u8 *p, s32 index) {
    if (p != record.data || index != selected || releases || *(s16 *)(p+20) != after) failure = 1;
    p[24] = 77;
    calls++;
    return answer;
}
#define SLOT(i) static s32 slot##i(u8 *p) { return callback(p, i); }
SLOT(0)
SLOT(1)
SLOT(2)
SLOT(3)
static s32 (*D_80089C18[])(u8 *) = {slot0, slot1, slot2, slot3};
static void func_1516972C(struct102 *p) {
    if ((u8 *)p != record.data || *(s16 *)(record.data+20) != after) failure = 2;
    releases++;
}
""" + body + """
int run(void) {
    const s32 timers[] = {-32768, -1, 0, 1, 5, 32767};
    const s32 ticks[] = {0, 1, 5, 32767};
    u8 *p = record.data;
    for (int flags=0; flags<256; flags++)
    for (selected=-1; selected<4; selected++)
    for (int i=0; i<6; i++)
    for (int j=0; j<4; j++)
    for (answer=-1; answer<=1; answer++) {
        calls = releases = 0;
        D_800BE9E4 = ticks[j];
        p[16] = flags;
        p[17] = selected;
        p[24] = 0;
        *(s16 *)(p+20) = timers[i];
        after = timers[i] - ((flags & 1) ? ticks[j] : 0);
        if (after < -32768) after += 65536;
        int expired = (flags & 1) && after < 0;
        int enabled = !expired && selected >= 0;
        updateTimedResource(p);
        if (failure || calls != enabled || releases != (expired || (enabled && !answer)) ||
            p[24] != 77*enabled || *(s16 *)(p+20) != after) return 1;
    }
    return 0;
}
""" + START

with tempfile.TemporaryDirectory() as tmp:
    exe = Path(tmp) / "resource"
    for opt in ("-O0", "-O2", "-O3"):
        sp.run(native_command(opt) + ["-mstackrealign", "-fno-strict-aliasing", "-xc", "-", "-o", exe],
               cwd=ROOT, input=program.encode(), check=True)
        sp.run([exe], check=True)
        print(opt, "92160 cases")
