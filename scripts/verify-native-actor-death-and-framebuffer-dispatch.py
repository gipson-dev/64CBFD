"""Compare the SDK32 actor and framebuffer dispatchers with retail traces."""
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
guest = runpy.run_path(str(ROOT / "scripts/verify-actor-death-and-framebuffer-dispatch.py"))
rom = (ROOT / "conker/conker.us.bin").read_bytes()
actors, tasks = guest["exercise"](rom[0x2D4B0:0x2275E0], rom[0x2275E0:0x255880], rom[0x1000:0x1000+164048])
assert len(actors) == 5120 and len(tasks) == 1080


def body(unit, signature):
    source = (ROOT / "conker/src" / (unit + ".c")).read_text()
    start = source.index(signature)
    return source[start:source.index("\n}", start)+2] + "\n"


def table(name, rows):
    data = ",\n".join("{" + ",".join(str(v)+"U" for v in row) + "}" for row in rows)
    return f"static const u32 {name}[][{len(rows[0])}] = {{\n{data}\n}};\n"


program = """
#include <ultra64.h>
#include "sched.h"
#include "structs.h"
#include "cbfd_function_names.h"
static struct127 actor;
static struct124 definition;
static s16 zones[256];
struct124 *D_800D1C90[187];
s16 *D_800D2110 = zones;
OSScTask *D_8002AC50;
OSMesgQueue D_8003B1E8;
u8 D_8003A582, D_8003B238, D_8003B239, D_8003B23A;
static OSScTask task;
static s32 answer, empty, busy;
static u32 trace, shift;
static void record(u32 id, int valid) {
    if (!valid || shift >= 32) __builtin_trap();
    trace |= id << shift;
    shift += 4;
}
void func_15060F28(struct127 *p, s32 v) { record(1, p == &actor && v == 1); }
void func_1505D2B8(struct127 *p, u8 v) { record(2, p == &actor && v == 9); }
void func_151669A0(s32 x, s32 y, s32 z, f32 scale, u8 a, s32 b) {
    record(3, x == -3 && y == 51 && z == 7 && scale == 0.5f && a == 255 && !b);
}
s32 func_1507D754(struct127 *p) {
    record(4, p == &actor);
    definition.data.i.unk0 ^= 255;
    return answer;
}
void func_15055B0C(struct127 *p, s32 v) { record(5, p == &actor && v == 1200); }
void func_15053694(struct127 *p) { record(6, p == &actor); }
void func_150536D0(struct127 *p) { record(7, p == &actor); }
s32 osRecvMesg(OSMesgQueue *q, OSMesg *msg, s32 mode) {
    record(8, q == &D_8003B1E8 && msg == (OSMesg *)&D_8002AC50 && !mode);
    if (empty) return -1;
    D_8002AC50 = &task;
    return 0;
}
void *osViGetCurrentFramebuffer(void) { record(9, 1); return busy == 1 ? &actor : NULL; }
void *osViGetNextFramebuffer(void) { record(10, 1); return busy == 2 ? &actor : NULL; }
void func_10004F00(void) { record(11, D_8002AC50 == &task); }
void func_10004FE0(void) { record(12, 1); }
"""
program += body("game_77AD0", "s32 func_15053430(struct127 *actor) {")
program += body("init_49E0", "void func_10004DB0(void) {")
program += table("actorRows", actors) + table("taskRows", tasks)
program += """
static int run(void) {
    D_800D1C90[186] = &definition;
    actor.x_position = -3.75f;
    actor.y_position = 1.5f;
    actor.z_position = 7.25f;
    actor.unk13F = 255;
    for (int i=0; i<5120; i++) {
        const u32 *row = actorRows[i];
        trace = shift = 0;
        actor.id = row[0];
        definition.data.i.unk0 = row[1];
        actor.unk10E = row[2];
        answer = row[3];
        actor.interaction_state = zones[255] = 0;
        if (dispatchActorDeathTransition(&actor) != (s32)row[4] || trace != row[5] ||
            actor.interaction_state != (s32)row[6] || zones[255] != (s32)row[7]) return 1;
    }
    task.framebuffer = &actor;
    for (int i=0; i<1080; i++) {
        const u32 *row = taskRows[i];
        trace = shift = 0;
        D_8003A582 = row[0];
        D_8002AC50 = row[0] ? &task : NULL;
        empty = row[1];
        busy = row[2];
        D_8003B23A = row[3];
        D_8003B238 = row[4];
        D_8003B239 = row[5];
        dispatchFramebufferTask();
        if (trace != row[6] || D_8003A582 != (s32)row[7] || D_8003B239 != row[8]) return 2;
    }
    return 0;
}
""" + START

with tempfile.TemporaryDirectory() as tmp:
    exe = Path(tmp) / "dispatch"
    for opt in ("-O0", "-O2", "-O3"):
        sp.run(native_command(opt) + ["-mstackrealign", "-fno-strict-aliasing", "-xc", "-", "-o", exe],
               cwd=ROOT, input=program.encode(), check=True)
        sp.run([exe], check=True)
        print(opt, len(actors), "actor cases", len(tasks), "task cases")
