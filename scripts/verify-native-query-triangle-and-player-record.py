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
geometry = (game / "generated_71820.c").read_text()
records = (game / "generated_B3020.c").read_text()
h = """
#include <ultra64.h>
#include "cbfd_function_names.h"
static s8 D_8008FD90;
static u8 *D_8008FDD4;
"""
h += re.search(r"typedef struct QueryVertex71820 .*?} QueryVertex71820;", geometry, re.S)[0] + "\n"
for text, name in [(geometry, "func_1504452C"), (records, "func_1508B194")]:
    h += re.search(r"^\w+ " + name + r"\([^;{}]*\) \{.*?^\}", text, re.M | re.S)[0] + "\n"

h += """
static QueryVertex71820 points[3][3];
static s16 table[1024];
int run(void) {
    QueryVertex71820 *vertices[3];
    struct { s32 before; f32 xyz[3][3]; s32 after; } out;
    int i, j, k, m;
    static const f32 coefficients[][2] = {{0,1},{1,0},{-1,0},{.5f,-.25f}};
    static const s16 values[] = {-32768,-1,0,32767};
    static const s8 limits[] = {-1,0,3,127};
    for (i = 0; i < 3; i++) {
        vertices[i] = &points[i][1];
        for (j = 0; j < 3; j++) {
            points[i][j].x = i * 7 - 30000 + j;
            points[i][j].y = j * 3 - i;
            points[i][j].z = 32000 - 11 * i - j;
        }
    }
    for (k = 0; k < 4; k++) for (j = 0; j < 3; j++) {
        f32 s = coefficients[k][0], c = coefficients[k][1];
        out.before = out.after = 27;
        transformQueryTriangle(vertices, out.xyz, s, c, 3, -4, 5, (j - 1) * 16);
        if (out.before != 27 || out.after != 27) return 1;
        for (i = 0; i < 3; i++) {
            f32 x = points[i][j].x - 3, y = points[i][j].y + 4, z = points[i][j].z - 5;
            if (out.xyz[i][0] != x*c + z*s || out.xyz[i][1] != y ||
                out.xyz[i][2] != z*c - x*s) return 2;
        }
    }
    for (k = 0; k < 4; k++) for (i = -2; i <= 127; i++) for (m = 0; m < 4; m++) {
        int offset = 56 + i * 6;
        D_8008FD90 = limits[k];
        D_8008FDD4 = i < limits[k] ? (u8 *)table : 0;
        table[offset] = values[m];
        if (readPlayerRecordHalfword(i) != (i < limits[k] ? values[m] : 0)) return 3;
        if (table[offset] != values[m]) return 4;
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
