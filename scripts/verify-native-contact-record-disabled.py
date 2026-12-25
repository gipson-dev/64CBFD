"""Compile the named C routine with 32-bit pointers and a modeled contact table."""
from pathlib import Path
import re
import subprocess as sp
import sys
import tempfile

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT))
from tools.tests.test_game_projected_packet_draw import native_command
from tools.tests.test_game_row_destination_fill import START

source = (ROOT / "conker/src/game/generated_CDE80.c").read_text()
end = source.index("} GeneratedCDE80Record;") + len("} GeneratedCDE80Record;")
record = source[source.rindex("typedef struct {", 0, end):end]
body = re.search(r"void func_150A2864\([^;{}]*\) \{.*?\n\}", source, re.S)[0]
h = """
#include "cbfd_function_names.h"
#include <ultra64.h>
""" + record + """
static GeneratedCDE80Record D_800D3098[192];
static s32 D_800D3094;
static u64 D_800D30F0[49];
#define D_800D3270 D_800D30F0[48]
""" + body + """
int run(void) {
    int ids[] = {0,63,64,127,128,191,0x1005};
    int statuses[] = {0,1,257,-1};
    u8 *bytes = (u8 *)&D_800D3098;
    if (sizeof(GeneratedCDE80Record) != 52) return 1;
    for (int i=0; i<7; ++i) for (int j=0; j<4; ++j) for (int valid=0; valid<2; ++valid) {
        int index = ids[i] & 4095;
        D_800D3094 = valid ? 192 : index;
        for (int k=0; k<192*52; ++k) bytes[k]=165;
        for (int k=0; k<49; ++k) D_800D30F0[k]=~(u64)k;
        setContactRecordDisabled(ids[i], statuses[j]);
        for (int k=0; k<192*52; ++k)
            if (bytes[k] != (valid && k==index*52+20 ? (u8)statuses[j] : 165)) return 2;
        for (int k=0; k<49; ++k) {
            u64 expected = ~(u64)k;
            if (k<48 && statuses[j]==1 && k%3==index/64) expected &= ~(1ULL << (index%64));
            if (D_800D30F0[k]!=expected) return 3;
        }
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
