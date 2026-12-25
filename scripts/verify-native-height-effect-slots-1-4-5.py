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

source = (ROOT / "conker/src/game/generated_1D6E80.c").read_text()
bodies = [re.search(r"^void func_" + name + r"\(u8 \*owner\) \{.*?^\}", source, re.M | re.S).group()
          for name in ("151A9AA4", "151A9DC0", "151A9EC0")]
h = """
#include <ultra64.h>
#include "cbfd_function_names.h"
static f32 D_800A8F78=-9500, D_800A8F84=-9500, D_800A8F88=-9500;
static u32 ownerWords[32], actorWords[96], alternate[96];
static u8 *original=(u8*)actorWords, *request=(u8*)ownerWords;
static s32 failed, hit, mutate, slot, calls;
static f32 top;
s32 func_15045800(f32 *v, u16 zero, f32 depth, void *result) {
    f32 expected=top>-9500 ? top+100 : 200;
    if(calls || v[0]!=12 || v[1]!=expected || v[2]!=-3 || depth!=expected-300 ||
       zero || result!=request+52) failed=1;
    *(f32*)result=39.5f;
    if(mutate) {
        *(u8**)(request+24)=(u8*)alternate;
        request[1]=255;
        request[12]=77;
        v[0]=-8; v[1]=-9; v[2]=-10;
    }
    calls=1;
    return hit;
}
void func_151ABE40(f32 *v, void *result, s32 kind, u8 category, s32 id) {
    if(calls!=1 || v[0]!=(mutate?-8:12) || v[1]!=39.5f || v[2]!=(mutate?-10:-3) ||
       result!=request+52 || kind!=(slot==1?3:2) || category!=(mutate?77:2) || id!=(mutate?255:3)) failed=2;
    calls=12;
}
u16 func_10010FFC(s32 zero,s32 category,u16 code,s16 d,u8 e,void *actor) {
    if(calls!=12 || zero || category!=(slot==5?8:17) || code!=(slot==5?0x6978:0x5208) ||
       d || e || actor!=original) failed=3;
    calls=123;
    return 0;
}
void func_151AA264(u8 *actor,f32 *value) {
    if(actor!=original || value!=(f32*)(request+52) || *value!=39.5f) failed=4;
    calls=calls*10+4;
}
void func_151ABE00(u8 *actor) {
    if(actor!=original) failed=5;
    calls=calls*10+5;
}
""" + "\n".join(bodies) + """
int run(void) {
    s32 i,expected;
    *(f32*)(original+20)=12;
    *(f32*)(original+24)=50;
    *(f32*)(original+28)=-3;
    for(slot=1;slot<=5;slot++) {
        if(slot==2 || slot==3) continue;
        for(i=-100;i<=100;i++) for(hit=-1;hit<=1;hit++) for(mutate=0;mutate<2;mutate++) {
            calls=0;
            *(u8**)(request+24)=original;
            request[1]=3;
            request[12]=2;
            *(f32*)(original+280)=top=-9500+i*0.5f;
            if(slot==1) probeHeightEffectSlot1(request);
            if(slot==4) probeHeightEffectSlot4(request);
            if(slot==5) probeHeightEffectSlot5(request);
            expected=hit?123:1;
            if(slot==5) expected=expected*10+4;
            if(slot!=4) expected=expected*10+5;
            if(calls!=expected) return 6;
        }
    }
    return failed;
}
""" + START

with tempfile.TemporaryDirectory() as tmp:
    exe = Path(tmp) / "named"
    for opt in ("-O0", "-O2", "-O3"):
        sp.run(native_command(opt) + ["-mstackrealign", "-fno-math-errno", "-fno-strict-aliasing",
               "-xc", "-", "-o", exe], cwd=ROOT, input=h.encode(), check=True)
        sp.run([exe], check=True)
        print(opt, "passed")
