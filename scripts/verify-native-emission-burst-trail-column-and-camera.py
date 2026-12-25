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

import runpy
import struct
import unittest
from unittest.mock import patch
from tools.tests import game_actor_emission_pair_150b0348_match_native as actor
from tools.tests import game_actor_emission_pair_150b0348_match_guest as emission
from tools.tests import game_record_column_effect_15013778_native as column
from tools.tests import game_source_heading_trail_151945cc_native as trail
from tools.tests import test_game_composite_burst_callback as burst

if not __debug__:
    raise SystemExit("Enable Python assertions")
game = ROOT / "conker/src/game"
profiles = ("-O0", "-O2", "-O3")
shared = runpy.run_path(str(Path(__file__).with_name("verify-emission-burst-trail-column-and-camera.py")))
retail = (ROOT / "conker/conker.us.bin").read_bytes()
data = retail[0x2275E0:0x255880]


def compile_cases(text):
    with tempfile.TemporaryDirectory() as tmp:
        exe = Path(tmp) / "check"
        for opt in profiles:
            sp.run(native_command(opt) + ["-mstackrealign", "-fno-builtin", "-fno-strict-aliasing",
                   "-xc", "-", "-o", exe], cwd=ROOT, input=text.encode(), check=True)
            sp.run([exe], check=True)


class BurstProfiles(burst.CompositeBurstTests):
    def run_host(self, body):
        compile_cases(self.fixture + "int run(void) {\n" + body + "\nreturn 0;\n}\n" + START)


suite = unittest.defaultTestLoader.loadTestsFromTestCase(BurstProfiles)
result = unittest.TextTestRunner().run(suite)
assert result.wasSuccessful() and result.testsRun == 2 and not result.skipped

source = (game / "generated_1C1150.c").read_text()
body = re.search(r"^void func_151945CC\([^;{]*\) \{.*?^\}", source, re.M | re.S).group()
compile_cases(trail.PRE + trail.BASE_TYPES + "\n" + trail.screen.TYPES + "\n" + body + "\n" + trail.HARNESS + START)
print("Trail and burst passed", flush=True)

source = (game / "generated_FE9E0.c").read_text()
body = re.search(r"^void func_150D1530\([^;{]*\) \{.*?^\}", source, re.M | re.S).group()
h = """
#include <ultra64.h>
#include "structs.h"
#include "cbfd_function_names.h"
static struct108 camera;
static struct127 target;
s32 D_800BE9F0;
f32 D_800A08D0=0.125f, D_800A08D4=4;
static s32 accepted, active, extra, count, failed;
s32 func_15123934(struct108 *p,s32 a,s32 b,s32 c,s32 d) {
    if(p!=&camera || a!=8 || b || c!=17 || d!=3) failed=1;
    count++;
    return accepted;
}
s32 func_151239CC(struct108 *p,s32 mode) {
    if(p!=&camera || mode!=3) failed=2;
    count++;
    return accepted;
}
s32 func_1509BE40(s32 n,...) {
    count++;
    if(n==1) return extra;
    if(n!=(D_800BE9F0==50?4:5)) failed=3;
    return active;
}
""" + body + """
int run(void) {
    int mode,speed,flag,special,flags;
    f32 angle,distance,s;
    camera.unk3D0=&target;
    camera.unk134=17;
    camera.unk23D=2;
    for(mode=0;mode<3;mode++) for(speed=-10;speed<=180;speed++)
    for(flag=0;flag<2;flag++) for(special=0;special<2;special++) for(accepted=0;accepted<2;accepted++)
    for(active=0;active<2;active++) for(extra=0;extra<2;extra++) {
        count=0;
        D_800BE9F0=special?50:0;
        target.unk81=camera.unk23C=flag;
        target.xz_velocity=speed;
        camera.unk2C=mode==2?64:0;
        camera.unk5F0=mode?128:0;
        camera.unk84=flags=flag?0x10001006:6;
        camera.unk190=angle=17;
        camera.unk1A4=camera.unk1A8=distance=13;
        updateSpeedCamera(&camera);
        if(count!=(mode==2?0:mode+1+special)) return 4;
        if(mode==1) {
            s=(speed<0?0:speed>170?170:speed)*0.125f;
            distance=4*s+10;
            if(camera.unk374!=280-194*s || camera.unk348!=75+34*s || camera.unk34C!=75+34*s) return 5;
            if(accepted) flags=(flags|0x1300080)&~6;
            if(active) flags|=0x10000000;
            else {flags&=~0x10000000; angle=flag?-30:123;}
        } else if(!mode && accepted) angle=distance=0;
        if(mode!=2 && special) flags=extra?flags|0x1000:flags&~0x1000;
        if(camera.unk84!=flags || camera.unk190!=angle || camera.unk1A4!=distance || camera.unk1A8!=distance) return 6;
    }
    return failed;
}
""" + START
compile_cases(h)
print("Camera passed", flush=True)

source = (game / "generated_DC6B0.c").read_text()
words = list(struct.unpack_from(">177I", retail, 0x2D4B0+0xB0348))
inputs = shared["emission_inputs"](data, emission)
with tempfile.TemporaryDirectory() as temp, patch.object(emission, "globals_bytes", lambda: inputs), \
        patch.object(actor, "globals_bytes", lambda: inputs):
    root, driver, count = actor.prepare(source, words)
    for opt in profiles:
        assert actor.run_native(root, driver, opt[1:], opt, Path(temp))["exit_code"] == 0
    print(count, "emission cases per profile", flush=True)

values = shared["column_inputs"](data, column.g)
with tempfile.TemporaryDirectory() as temp, patch.object(column.g, "calibration", lambda: values):
    column.check_source(game.parent / "game_40490.c", Path(temp), True)
