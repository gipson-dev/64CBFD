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

from tools.tests import game_trail_record_update_151b77f4_native as trail
from tools.tests import game_type_parameter_defaults_151216f8_native as defaults

if not __debug__:
    raise SystemExit("Enable Python assertions")
src = ROOT / "conker/src"
for module, unit in [(trail, "generated_1E37D0.c"), (defaults, "generated_14D110.c")]:
    with tempfile.TemporaryDirectory() as tmp:
        module.check_source((src / "game" / unit).read_text(), Path(tmp), True)

source = (src / "init_1AAE0.c").read_text()
body = re.search(r"^u8 func_1001ADA4\([^;]+?\) \{.*?^\}", source, re.M | re.S).group()
h = """
#include <n_libaudio.h>
#include "n_seqp.h"
#include "cbfd_function_names.h"
""" + body + """
static N_ALSeqPlayer player;
static N_ALVoice voice;
static N_ALEventListItem items[4];
int run(void) {
    ALLink *alloc = &player.evtq.allocList, *pool = &player.evtq.freeList;
    ALLink *first = (ALLink *)&items[0], *mid = (ALLink *)&items[1];
    ALLink *last = (ALLink *)&items[2], *old = (ALLink *)&items[3];
    int t;
    for (t=4; t<=6; t++) {
        alloc->next = first;
        first->prev = alloc;
        first->next = mid;
        mid->prev = first;
        mid->next = last;
        last->prev = mid;
        last->next = 0;
        pool->next = old;
        old->prev = pool;
        items[0].delta = 2;
        items[1].delta = 3;
        items[2].delta = 7;
        items[1].evt.type = AL_NOTE_END_EVT;
        items[1].evt.msg.note.voice = &voice;
        if (checkVoiceNoteKill(&player, &voice, t) != (t < 5)) return 1;
        if (t < 5) {
            if (first->next != last || last->prev != first || items[2].delta != 10) return 2;
            if (pool->next != mid || mid->prev != pool || mid->next != old || old->prev != mid) return 3;
        } else if (first->next != mid || last->prev != mid || pool->next != old || items[2].delta != 7) return 4;
    }
    alloc->next = 0;
    return checkVoiceNoteKill(&player, &voice, 0) != 1;
}
""" + START

with tempfile.TemporaryDirectory() as tmp:
    exe = Path(tmp) / "named"
    for opt in ("-O0", "-O2", "-O3"):
        sp.run(native_command(opt) + ["-mstackrealign", "-I", "conker/src/libultra/audio", "-I", "conker/src/libultra/os", "-I", "conker/src/libultra/io", "-fno-strict-aliasing",
               "-xc", "-", "-o", exe], cwd=ROOT, input=h.encode(), check=True)
        sp.run([exe], check=True)
        print(opt, "passed")
