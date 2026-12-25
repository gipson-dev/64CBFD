"""Compare the SDK32 position and scale wrapper with signed division and overlap tests."""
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
import unittest
from tools.tests import test_game_oriented_record_overlap as overlap

suite = unittest.defaultTestLoader.loadTestsFromModule(overlap)
result = unittest.TextTestRunner().run(suite)
assert result.wasSuccessful() and result.testsRun >= 6 and not result.skipped
source = (ROOT / "conker/src/game/generated_71820.c").read_text()
start = source.index("typedef struct PositionScaleRecord71820 {")
end = source.index("} PositionScaleRecord71820;", start) + len("} PositionScaleRecord71820;")
body = source.index("s32 func_15044CE4(")
program = """
#include <ultra64.h>
#include "cbfd_function_names.h"
""" + source[start:end] + """
static PositionScaleRecord71820 record;
static s16 coordinates[] = {-3, 33, 8192}, scale;
static s32 calls;
s32 func_15044B78(PositionScaleRecord71820 *p) {
    int q = scale < 0 ? -((-scale) >> 5) : scale >> 5;
    calls++;
    if (p != &record || p->x != -3 || p->y != 33 || p->z != 8192 ||
        p->scaleX != q || p->scaleY != q || p->scaleZ != q) __builtin_trap();
    return scale;
}
""" + source[body:source.index("\n}", body)+2] + """
static int run(void) {
    record.position = coordinates;
    record.scale = &scale;
    for (int i=-32768; i<=32767; i++) {
        scale = i;
        if (updatePositionAndTestOverlap(&record) != i) return 1;
    }
    return calls != 65536;
}
""" + START

with tempfile.TemporaryDirectory() as tmp:
    exe = Path(tmp) / "overlap"
    for opt in ("-O0", "-O2", "-O3"):
        sp.run(native_command(opt) + ["-mstackrealign", "-xc", "-", "-o", exe],
               cwd=ROOT, input=program.encode(), check=True)
        sp.run([exe], check=True)
        print(opt, "65536 signed scales")
