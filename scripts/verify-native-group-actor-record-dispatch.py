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

from tools.tests.game_group_record_actor_dispatch_native import TEST

source = (ROOT / "conker/src/game/generated_49D30.c").read_text()
begin = source.index("typedef struct GroupActorRecord15022528 {")
end = source.index("\n}", source.index("void func_15022528(s32 group) {", begin)) + 2
h = """
#include <ultra64.h>
#include "cbfd_function_names.h"
typedef struct struct127 struct127;
extern u16 *D_800C35D0[], *D_800C35C8[];
extern u8 *D_800C35F0[], D_800C363A[];
u8 *func_15083E90(u8);
void func_1502178C(void *, s32, s32);
"""
# Keep the production update ABI while using the fixture's state and call log.
fixture = TEST.replace("s32 func_1502178C(u8*actor", "void func_1502178C(void*actor")
fixture = fixture.replace("actor-(u8*)actual.actors", "(u8*)actor-(u8*)actual.actors")
fixture = fixture.replace("return 0x12345678;", "return;")
h += source[begin:end] + "\n" + fixture + START

with tempfile.TemporaryDirectory() as tmp:
    exe = Path(tmp) / "named"
    for opt in ("-O0", "-O2", "-O3"):
        sp.run(native_command(opt) + ["-mstackrealign", "-fno-builtin", "-fno-strict-aliasing",
               "-xc", "-", "-o", exe], cwd=ROOT, input=h.encode(), check=True)
        sp.run([exe], check=True)
        print(opt, "passed")
