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
    "func_151D2F00": "src/game_1FFF60.c",
    "func_151B1AB0": "src/game/generated_1DD500.c",
    "func_1518AB60": "src/game/generated_1B7EC0.c",
    "func_1518AADC": "src/game/generated_1B7EC0.c",
    "func_15192920": "src/game/generated_1BFDD0.c",
    "func_15192D48": "src/game/generated_1BFDD0.c"
}
h = """
#include "cbfd_function_names.h"
#include <ultra64.h>
#include "structs.h"
#define check(x) do { if (!(x)) return 1; } while (0)
static u32 storage[32];
static int fail, calls, expected, bad;
#define memcpy __builtin_memcpy
static void *func_15167A68(s32 kind,s32 ctx,s32 size,s32 mode,u8 channel,u8 enabled) {
    calls++;
    if (kind!=expected || mode!=1 || enabled!=1) bad=1;
    if (kind==62) {
        if (size!=80 || channel!=196 || ctx!=9) bad=1;
    } else if (size!=(kind==29 ? 40 : 32) || channel!=255 || ctx) bad=1;
    return fail ? NULL : storage;
}
static void *func_151491F4(s16 life,s8 id,s8 kind,u8 mode,u8 tag,s32 size,u8 selector,s32 param) {
    calls++;
    if (kind!=expected || id!=-1 || mode!=1 || tag!=kind-4+(kind==24 ? 2 : 0) || size!=12) bad=1;
    if (kind==24) {
        if (life!=-3 || selector!=202 || param!=77) bad=1;
    } else if (life!=(kind==20 ? 35 : 60) || selector!=255 || param!=1) bad=1;
    return fail ? NULL : storage;
}
"""
for key, path in sources.items():
    source = (ROOT / "conker" / path).read_text()
    for name in {"func_1518AADC": ["Generated1B7EC0Command1D"],
                 "func_1518AB60": ["Generated1B7EC0Command1E"],
                 "func_15192920": ["Generated1BFDD0Payload"],
                 "func_151B1AB0": ["Generated1DD500Payload"]}.get(key, []):
        end = source.index("} " + name + ";") + len(name) + 3
        h += source[source.rindex("typedef struct", 0, end):end] + "\n"
    h += re.search(r"^[\w *]+?\b" + key + r"\([^;{}]*\) \{.*?^\}", source, re.M | re.S)[0] + "\n"

h += """
int run(void) {
    static u8 owner[64];
    u8 *out=(u8 *)storage;
    int i;
    Generated1B7EC0Command1D *a;
    Generated1B7EC0Command1E *b;
    struct224 *c;
    owner[59]=222;
    owner[8]=255;
    spawnOwnerEffect14(NULL);
    spawnOwnerEffect15(NULL);
    check(!createTimedOwnerEffect18(NULL,-3,202,77) && !calls);
    for(fail=0;fail<=1;fail++) {
        expected=29;
        a=createOwnerCommand1D(4,-5,197);
        if(fail) check(!a);
        else check(a && a->owner==4 && a->unk22==-5 && a->unk20==-5 && a->selector==197);
        expected=30;
        b=createOwnerCommand1E(7,198);
        if(fail) check(!b);
        else check(b && b->owner==7 && !b->unk14 && !b->unk18 && b->selector==198);
        expected=62;
        c=createCommand3EFromHeader(owner,32,196,9);
        if(fail) check(!c);
        else check(c && out[24]==253 && !c->unk20 && !c->unk24 && !c->unk28);
        for(i=0;i<3;i++) {
            storage[10]=storage[11]=storage[12]=0xFFFFFFFF;
            expected=i==0 ? 20 : i==1 ? 21 : 24;
            if(!i) spawnOwnerEffect14(owner);
            else if(i==1) spawnOwnerEffect15(owner);
            else check(createTimedOwnerEffect18(owner,-3,202,77)==(fail ? NULL : storage));
            if(fail) check(storage[10]==0xFFFFFFFF && storage[12]==0xFFFFFFFF);
            else check(*(void **)(out+40)==owner && out[44]==222 && !storage[12]);
        }
    }
    check(!bad && calls==12);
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
