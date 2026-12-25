"""Compare SDK32 record values and interaction requests with retail MIPS."""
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

def body(unit, signature):
    text = (ROOT / "conker/src" / (unit + ".c")).read_text()
    start = text.index(signature)
    return text[start:text.index("\n}", start)+2] + "\n"

guest = runpy.run_path(str(ROOT / "scripts/verify-record-value-and-actor-interaction.py"))
rom = (ROOT / "conker/conker.us.bin").read_bytes()
values, interactions = guest["exercise"](rom[0x2D4B0:0x2275E0], rom[0x2275E0:0x255880],
                                         rom[0x1000:0x1000+164048])
program = """
#include <ultra64.h>
#include "structs.h"
#include "cbfd_function_names.h"
static const struct {s32 index, whole; f32 fraction; u32 expected;} cases[] = {
""" + ",\n".join("{%d,%d,%sf,%dU}" % row for row in values) + """
};
static const u32 requests[][4] = {
""" + ",\n".join("{%d,%d,%d,%d}" % row for row in interactions) + """
};
u8 *D_800872A0;
static union {u32 align; u8 bytes[26*132];} records;
s8 D_8008FD8C;
s32 D_800CC268;
u8 D_800C3E78;
struct127 D_800CC2D0[26];
static struct127 actor;
static struct126 attachment;
static s32 calls, selected, error;

void func_1505959C(struct127 *source, s32 index) {
    struct127 *p = &D_800CC2D0[selected];
    calls++;
    if (source != &actor || index != selected || p->unk13C != (u8)(D_800C3E78+100)
        || p->xz_velocity != 0 || attachment.unk18 != 0) error = 1;
}
""" + body("game/generated_B3020", "s32 func_15088218(s32 index) {") + body(
    "game_83300", "void func_150597FC(struct127 *actor) {") + """
static int run(void) {
    unsigned i;
    if (getRecordValueInSixteenths(0)) return 1;
    D_800872A0 = records.bytes;
    for (i=0; i<sizeof cases/sizeof *cases; i++) {
        u8 *r = records.bytes + cases[i].index*132;
        *(f32 *)(r+8) = cases[i].fraction;
        *(s16 *)(r+36) = cases[i].whole;
        if ((u32)getRecordValueInSixteenths(cases[i].index) != cases[i].expected) return 2;
    }
    for (i=0; i<sizeof requests/sizeof *requests; i++) {
        int gate = requests[i][1];
        struct127 *p;
        selected = requests[i][0];
        p = &D_800CC2D0[selected];
        calls = 0;
        D_8008FD8C = gate == 18 ? selected : 26;
        D_800CC268 = gate == 17 ? 0 : 0x3ffffff;
        D_800C3E78 = requests[i][2];
        p->interaction_state = gate == 13 ? 0x10001 : 1;
        p->unk31C = &attachment;
        p->health = gate != 2;
        p->xz_velocity = 2;
        p->unk13C = gate == 11;
        p->disable_run = gate == 12;
        p->stunned = gate == 14;
        p->unk127 = gate == 15 ? 255 : 0;
        ((u8*)p)[0x128] = gate == 9 || gate == 21;
        p->unk28 = gate == 6 ? -1.0f : -0.0f;
        attachment.unk18 = 0x1234;
        attachment.unk27 = gate == 1;
        attachment.unk19B = gate == 8;
        actor.id = (gate==9 || gate==20) ? 0xA9 : (gate==10 || gate==21) ? 0xA8 : gate==19 ? 0x57 : 16;
        actor.stunned = gate!=4 && gate!=16 && gate!=19;
        actor.unk13D = gate == 3;
        actor.unk25C = gate==7 ? 0 : gate==16 ? 0x1008 : 8;
        actor.unk28 = gate == 5;
        requestActorInteraction(&actor);
        if (error || (u32)calls != requests[i][3]) return 3;
        if (!calls && (p->unk13C != (gate==11) || p->xz_velocity != 2 || attachment.unk18 != 0x1234)) return 4;
        p->interaction_state = 0;
    }
    return 0;
}
""" + START

with tempfile.TemporaryDirectory() as tmp:
    exe = Path(tmp) / "requests"
    for opt in ("-O0", "-O2", "-O3"):
        sp.run(native_command(opt) + ["-mstackrealign", "-fno-strict-aliasing", "-xc", "-", "-o", exe],
               cwd=ROOT, input=program.encode(), check=True)
        sp.run([exe], check=True)
        print(opt, "106 record values and 2288 interaction requests")
