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

game = ROOT / "conker/src/game"
source = (game / "generated_B3020.c").read_text()
h = """
#include <ultra64.h>
#include "cbfd_function_names.h"
static u8 *D_800872A0;
static s8 D_8008FD90;
static s32 D_800D23B0;
static u8 D_800CC2D0[4*0x32C] __attribute__((aligned(4)));
"""
for name in ("func_150881CC", "func_1508CA88", "func_1508DAEC"):
    h += re.search(r"^s32 " + name + r"\([^;{}]*\) \{.*?^\}", source, re.M | re.S)[0] + "\n"

h += """
static f32 records[6][33];
static s32 state[0x1800/4], expected[0x1800/4];
#define field(mem, offset) mem[(offset)/4]
int run(void) {
    int i, j, k, old, next, mode, flags, slot, n, index;
    s8 *cursor = (s8 *)state + 0x1703;
    if (readRecordFixed8Value(0) != 0 || queryOrReleaseSlotRecord(0,1) != 0) return 1;
    D_800872A0 = (u8 *)records;
    for (i=0;i<6;i++) {
        records[i][0] = (i-3)*1.25f + .001953125f;
        if (readRecordFixed8Value(i) != (s32)(records[i][0]*256.0f)) return 2;
    }
    D_800D23B0 = (s32)state;
    for (i=-128;i<=127;i++) for (old=-128;old<=127;old++) {
        D_8008FD90 = i;
        *cursor = old;
        next = old == 127 ? -128 : old+1;
        if (next >= i) next = 0;
        if (advanceRoundRobinPlayer() != next || *cursor != next) return 3;
    }
    for (slot=0;slot<4;slot++) for (index=-1;index<8;index++)
    for (mode=-1;mode<=2;mode++) for (flags=0;flags<4;flags++) {
        f32 *position = (f32 *)(D_800CC2D0 + slot*0x32C + 0x14);
        position[0] = -7.75f;
        position[1] = -53.5f;
        position[2] = 8.25f;
        n = index*4;
        for (j=0;j<0x1800/4;j++) state[j] = j+10;
        field(state,0xEB0+slot*4) = index;
        field(state,0xEAC) = 93;
        field(state,0x11F4+n) = flags;
        for (j=0;j<0x1800/4;j++) expected[j] = state[j];
        if (queryOrReleaseSlotRecord(slot,mode) != (index>=0 && mode<0)) return 4;
        if (index>=0 && mode>=0) {
            field(expected,0xEB0+slot*4) = -1;
            if (!(flags&2)) {
                field(expected,0xF70+n) = field(expected,0x10F0+n) = -1;
                field(expected,0x1070+n) = mode==1 ? 4 : 93;
                if (mode==1) {
                    field(expected,0x12F4+n) = 300;
                    field(expected,0x1374+n) = -7;
                    field(expected,0x13F4+n) = -3;
                    field(expected,0x1474+n) = 8;
                }
            }
        }
        for (k=0;k<0x1800/4;k++) if (state[k]!=expected[k]) return 5;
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
