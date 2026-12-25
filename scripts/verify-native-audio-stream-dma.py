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

source = (ROOT / "conker/src/libultra/audio/game_21FC90.c").read_text()
body = re.search(r"^s32 func_151F3C4C\([^;{}]*\) \{.*?^\}", source, re.M | re.S)[0]
assert body.split(" {")[0] + ";" in (ROOT / "conker/include/functions.h").read_text()
h = """
#include <n_libaudio.h>
#include "cbfd_function_names.h"
static N_ALSynth synth;
N_ALSynth *n_syn = &synth;
_Static_assert(__builtin_offsetof(N_ALSynth, dma)==0x24, "synth DMA offset");
static s32 D_800E0D80=0x500000, D_800E0DE0=16, D_800E0DE4;
static s32 error, stage, start, amount, success, mutate;
static u8 output[32];
static s32 transfer(s32 address, s32 len, void *state) {
    if (stage++ != 1 || address != 0x500000+start || len != amount || state) error=1;
    return success ? 0x120000 : 0;
}
static ALDMAproc create(void *state) {
    if (stage++ != 0 || !state) error=1;
    return transfer;
}
static void invalidate(void *src, s32 len) {
    if (stage++ != 2 || (u32)src != 0x80120000 || len != amount) error=1;
}
static void copyBytes(void *src, void *dst, s32 len) {
    s32 i;
    if (stage++ != 3 || (u32)src != 0x80120000 || dst != output || len != amount) error=1;
    for (i=0; i<len; i++) output[i]=i;
    D_800E0DE4 += mutate;
}
#define osInvalDCache invalidate
#define bcopy copyBytes
""" + body + """
int run(void) {
    static const s32 offsets[]={-1,0,9,16}, lengths[]={0,1,7,16,27};
    s32 cursor, i, j, k, copied;
    synth.dma=create;
    for (cursor=0; cursor<=16; cursor++) for (i=0; i<4; i++) for (j=0; j<5; j++)
    for (success=0; success<2; success++) for (mutate=0; mutate<2; mutate++) {
        stage=0;
        D_800E0DE4=cursor;
        start=i ? offsets[i] : cursor;
        amount=lengths[j] > 16-start ? 16-start : lengths[j];
        copied=amount*success;
        for (k=0; k<32; k++) output[k]=255;
        if (func_151F3C4C(91,output,lengths[j],offsets[i]) != copied) return 1;
        if (error || stage != 2+2*success || D_800E0DE4 != start+copied+success*mutate) return 2;
        for (k=0; k<32; k++) if (output[k] != (k<copied ? k : 255)) return 3;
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
