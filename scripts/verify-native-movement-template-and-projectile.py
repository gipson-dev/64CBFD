"""Compile the named C routines with 32-bit pointers and modeled external helpers."""
from pathlib import Path
import re
import struct
import shutil
import subprocess as sp
import sys
import tempfile

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT))
from tools.tests.test_game_projected_packet_draw import native_command
from tools.tests.test_game_row_destination_fill import START

from tools.tests import game_template_instance_150121c0_reference as template

source = (ROOT / "conker/src/game/generated_1EF500.c").read_text()
h = """
#include <ultra64.h>
#include "cbfd_function_names.h"
"""
for name in ("ProjectileMotion151C43E0", "ProjectileTrace151C43E0"):
    end = source.index("} " + name + ";") + len(name)+3
    h += source[source.rindex("typedef struct {", 0, end):end] + "\n"

h += """
static ProjectileMotion151C43E0 motion;
static f32 coords[16], expected;
static u8 saved, other, target;
static int query, impact, hit, bad;
static void func_15081690(u8 *owner, f32 x, f32 y, f32 z, f32 a, f32 b, f32 c,
                          void *out, f32 distance, s32 one, s32 zero, s32 mask,
                          s32 filter, s32 pad, s32 parameter) {
    ProjectileTrace151C43E0 *trace = out;
    bad |= owner!=&saved || x!=1 || y!=2 || z!=3 || a!=4 || b!=5 || c!=6;
    bad |= distance!=expected || one!=1 || zero || mask!=!(motion.flags & 8);
    bad |= filter!=-5 || pad || parameter!=75;
    query++;
    motion.owner=&other;
    trace->target=&target;
    trace->hit=hit;
}
static void func_151C2EF0(void *actor, u8 *owner, u8 *projectile, f32 *point, f32 *normal, void *out) {
    ProjectileTrace151C43E0 *trace = out;
    bad |= actor!=&target || owner!=&saved || projectile!=(u8 *)coords;
    bad |= point!=trace->point || normal!=trace->normal || query!=1;
    impact++;
}
"""
h += re.search(r"^s32 func_151C43E0\([^;{}]*\) \{.*?^\}", source, re.M | re.S)[0]
h += """
int run(void) {
    int flags, speed, left, active, blocked;
    coords[13]=1; coords[14]=2; coords[15]=3;
    motion.direction[0]=4; motion.direction[1]=5; motion.direction[2]=6;
    motion.filter=-5; motion.parameter=75;
    for(flags=0;flags<256;flags++) for(hit=0;hit<4;hit++)
    for(speed=-2;speed<2;speed++) for(left=0;left<4;left++){
        motion.flags=flags; motion.speed=speed; motion.remaining=left; motion.owner=&saved;
        expected=speed*(left<2?left:2);
        active=(flags&4) && expected!=0;
        blocked=active && hit>=2;
        query=impact=0;
        if(traceProjectileStep((u8 *)coords,&motion,2)!=!blocked) return 1;
        if(bad || query!=active || impact!=blocked) return 2;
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

    fixtures = ROOT / "tools/tests/fixtures"
    prefix = "game_template_instance_150121c0_"
    base = Path(tmp)
    for name in ("native_runtime.c", "native_runtime.h"):
        shutil.copyfile(fixtures/(prefix+name), base/name)
    src = (ROOT / "conker/src/game_3F670.c").read_text()
    start = src.index("void func_1510F800")
    (base/"types.h").write_text(src[:start].replace("#include <string.h>", '#include "native_runtime.h"'))
    target = base/"target.c"
    target.write_text('#include "types.h"\n#include "cbfd_function_names.h"\n'
                      'void *template_copy(void *,const void *,unsigned);\n'
                      + src[start:].replace("memcpy(", "template_copy("))
    caller = base/"caller.c"
    caller.write_text('#include <ultra64.h>\nextern void createTemplateInstance(s32);\n'
                      'void call_target(s32 word){createTemplateInstance(word);}\n')
    vectors = base/"vectors.bin"
    cases = list(template.cases())
    assert len(cases) == 720
    with vectors.open("wb") as stream:
        stream.write(struct.pack("<I", len(cases)))
        for c in cases:
            expected, _, _ = template.reference(template.fixture(c), c)
            stream.write(struct.pack("<9I", c.word, c.x, c.z, c.outcome, c.mutate,
                                     c.seed, c.rm, c.leaf, int(c.connected)))
            stream.write(template.initialized(c))
            stream.write(template.data(expected, template.OUTPUT, 512))
            stream.write(template.data(expected, template.MATRIX, 64))
    for opt in ("-O0", "-O2", "-O3"):
        sp.run(native_command(opt) + ["-I", tmp, "-flto", "-fno-builtin", "-fstrict-aliasing",
               "-frounding-math", "-ffp-contract=off", "-fsanitize=undefined",
               "-fsanitize-undefined-trap-on-error", target, caller,
               fixtures/(prefix+"native_harness.c"), base/"native_runtime.c", "-o", exe],
               cwd=ROOT, check=True)
        sp.run([exe, vectors], check=True)
        print(opt, "720 templates passed")
