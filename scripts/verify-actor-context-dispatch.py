"""Check the unguarded actor dispatcher and both passes with modeled helpers."""
from pathlib import Path
import struct
import subprocess
import tempfile

from verify_ido_slots import GAME, check_compiler
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset, symbol_rows
from tools.experiments.game_paired_ground_constructor_match import payload
from tools.experiments.game_path_heading_turn_roles import bound_blob
from tools.tests import test_game_actor_context_dispatch_match as t
from tools.tests.test_game_projected_packet_draw import native_command
from tools.tests.test_game_row_destination_fill import START

OBJ = "build/src/game/generated_71820.c.o"
NAME = "func_15044380"
HARNESS = r"""
f32 D_800CBDF4, D_800CBDF8;
u8 D_800CBDD3, D_80089120[4], D_800DBE62;
static ContextActor71820 actor;
static u32 eligible, count, trace[16], error;
static u32 values[] = {0x7fffffff, 0x80000000, 0xffffffff, 0x12345678};

static void record(u32 event) {
    if (count < 16) trace[count++] = event;
    else error = 1;
}
static void check(void *p, f32 x, f32 y, f32 z) {
    if (x != 1.25f || y != -7.5f || z != 3.75f || p != &actor) error = 1;
}
void func_15044660(void *p, f32 x, f32 y, f32 z) {
    check(p, x, y, z);
    if (actor.state || D_800CBDF4 != -32768.0f || D_800CBDF8 != -32768.0f) error = 1;
    D_800CBDD3 = 0xe7;
}
void func_1510F800(s32 i) {
    record(i);
    D_800CBDD3 = i;
    D_800DBE62 = (eligible & (1u << i)) ? 255 : 0;
}
s32 func_150AB1F0(f32 x, f32 y, f32 z, void *p, s32 mode) {
    check(p, x, y, z);
    if (mode != -31 || !D_800DBE62) error = 1;
    record(4 + D_800CBDD3);
    return (s32)values[D_800CBDD3];
}
void func_150AC3E4(f32 x, f32 y, f32 z, void *p, s32 mode) {
    check(p, x, y, z);
    if (mode || !D_800DBE62) error = 1;
    record(8 + D_800CBDD3);
}

static int run(void) {
    for (int mask = 0; mask < 16; mask++)
    for (eligible = 0; eligible < 16; eligible++)
    for (int skip = 0; skip < 2; skip++)
    for (int second = 0; second < 2; second++) {
        u32 expected[16], n = 0, total = 0;
        for (int i = 0; i < 4; i++) D_80089120[i] = mask & (1 << i) ? 1 : 2;
        for (int step = 0; step < (second ? 7 : 4); step++) {
            int i = step < 4 ? 3-step : step-4;
            if (!(mask & (1 << i)) || (skip && i == 3)) continue;
            expected[n++] = i;
            if (!(eligible & (1 << i))) continue;
            expected[n++] = (step < 4 ? 4 : 8) + i;
            if (step < 4) total += values[i];
        }
        expected[n++] = 0;
        actor.flags = skip << 9;
        actor.state = 255;
        D_800CBDD3 = 0xab;
        D_800CBDF4 = D_800CBDF8 = 0;
        count = 0;
        u32 result = func_15044380(1.25f, -7.5f, 3.75f, &actor, -31, -second);
        if (error || result != total || count != n || D_800CBDD3 != 0xe7) return 1;
        for (u32 j = 0; j < n; j++) if (trace[j] != expected[j]) return 1;
    }
    return 0;
}
"""


def native(tmp):
    source = (GAME / "src/game/generated_71820.c").read_text()
    header = "#include <ultra64.h>\nvoid func_1510F800(s32);\n" + source[
        source.index("typedef struct ContextActor71820"):source.index("extern HeightCandidate71820")]
    start = source.index("s32 func_15044380(")
    body = source[start:source.index("\n}", start)+2]

    def run(opt, code):
        exe = tmp / "native"
        args = native_command(opt) + ["-mstackrealign", "-x", "c", "-", "-o", exe]
        subprocess.run(args, input=(header + code + HARNESS + START).encode(),
                       cwd=GAME.parent, check=True)
        return subprocess.run([exe]).returncode

    for opt in ("-O0", "-O2", "-O3"):
        assert run(opt, body) == 0
    for old, new in [("total +=", "total ="), ("context < 3", "context < 2"),
                     ("0x200", "0x100"), ("= savedContext;", "= savedContext + 1;")]:
        assert run("-O2", body.replace(old, new)) == 1
    print("3072 native cases and four controls passed", flush=True)


def verify(tmp):
    check_compiler({OBJ: [(NAME, 428, 20)]})
    elf = (GAME / "build/conker.us.elf").read_bytes()
    symbols = {name: row[1] for _, name, row, _ in symbol_rows(elf) if name}
    words = tuple(bound_blob(*payload(GAME / OBJ, NAME), symbols))
    at = elf_slot_offset(elf, t.ENTRY, 428)
    retail = (GAME / "conker.us.bin").read_bytes()
    assert words == struct.unpack_from(">107I", elf, at) == struct.unpack_from(">107I", retail, 0x71830)
    native(tmp)

    # Reuse the behavioral assertions only. All three code streams are identical.
    class Direct(t.GameActorContextDispatchMatchTests):
        def models(self, **case):
            return t.ContextOracle(words, **case).run()

    suite = Direct()
    suite.test_three_way_all_enable_bytes_gates_passes_and_complete_coverage()
    suite.test_three_way_helper_mutations_and_post_prepare_context_save()
    print("6144 gate cases, 40 helper changes, all 107 words reached")


if __name__ == "__main__":
    if not __debug__:
        raise SystemExit("Enable assertions")
    with tempfile.TemporaryDirectory(dir="/tmp") as directory:
        verify(Path(directory))
