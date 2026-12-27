"""Verify the three scene node callbacks with an unused pointer argument."""
from pathlib import Path
import struct
import subprocess
import tempfile
import unittest

from verify_ido_slots import GAME, check_compiler
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset
from tools.tests.game_scene_node_update_15030468_callers import caller_replay
from tools.tests.test_game_projected_packet_draw import native_command

OWNER = "src/game/generated_5D2C0.c"
SLOTS = [(2, 0x15031E2C, 80, 2), (15, 0x150337E4, 84, 4), (20, 0x15033E00, 40, 0)]


def guest():
    rom = (GAME / "conker.us.bin").read_bytes()
    elf = (GAME / "build/conker.us.elf").read_bytes()

    def linked(address, size):
        offset = elf_slot_offset(elf, address, size)
        code = elf[offset:offset + size]
        retail = address - 0x15000000 + 0x2D4B0
        assert code == rom[retail:retail + size]
        return code

    table = elf_slot_offset(elf, 0x800841C0, 27 * 4)
    for slot, address, size, _ in SLOTS:
        assert struct.unpack_from(">I", elf, table + 4 * slot)[0] == address
        linked(address, size)
    linked(0x1502C164, 64)
    caller_replay(unittest.TestCase(), rom, linked(0x15030468, 0x68C))


HARNESS = r"""
typedef s32 (*Callback)(u8 *, u8 *);
static Callback callbacks[] = {func_15031E2C, func_150337E4, func_15033E00};

static int run(void) {
    static const int order[] = {0, 1, 2, 2, 1, 0};
    u8 node[128] __attribute__((aligned(4))), actor[32] = {0};
    int i, step, phase, which;
    for (i = 0; i < 256; ++i) {
        D_800902BC[0] = 0x12340000 + i;
        D_800902BC[1] = 0x8000 + i;
        D_800902BC[2] = -1 - i;
        *(s32 *)(node + 56) = i % 6;
        for (step = 0; step < 12; ++step) {
            phase = (i % 6 + step) % 6;
            if (callbacks[0](node, actor) || *(s32 *)(node + 56) != (phase + 1) % 6 ||
                *(s16 *)(node + 24) != (s16)D_800902BC[order[phase]]) return 1;
        }
        D_800BE9E4 = i % 5;
        phase = i % 16 + D_800BE9E4;
        which = (i / 16) & 1;
        *(s32 *)(node + 56) = i % 16;
        *(s32 *)(node + 60) = which;
        which ^= phase >= 16;
        if (callbacks[1](node, actor) || *(s32 *)(node + 56) != (phase >= 16 ? 0 : phase) ||
            *(s32 *)(node + 60) != which || *(s16 *)(node + 24) != D_800902FC[which]) return 2;
        actor[5] = i;
        if (callbacks[2](node, actor) != (i == 3)) return 3;
    }
    return 0;
}
__attribute__((force_align_arg_pointer)) void _start(void) {
    int status = run();
    asm volatile("int $0x80" :: "a"(1), "b"(status));
    __builtin_unreachable();
}
"""


def native(source):
    bodies = []
    for _, address, _, _ in SLOTS:
        start = source.index(f"s32 func_{address:08X}(")
        bodies.append(source[start:source.index("\n}", start) + 2])
    prefix = '#include <ultra64.h>\ns32 D_800902BC[3], D_800902FC[2] = {11, 37}, D_800BE9E4;\n'
    with tempfile.TemporaryDirectory(dir="/tmp") as tmp:
        path = Path(tmp) / "nodes.c"
        exe = path.with_suffix(".exe")
        for old, new, result in [("", "", 0), ("5 - index", "index - 3", 1),
                                 (">= 0x10", "> 0x10", 2), ("actor[5] == 3", "actor[5] == 4", 3)]:
            body = "\n".join(bodies)
            assert old in body
            path.write_text(prefix + body.replace(old, new) + HARNESS)
            for opt in (["-O2"] if result else ["-O0", "-O2", "-O3"]):
                subprocess.run(native_command(opt) + ["-fno-strict-aliasing", str(path), "-o", str(exe)],
                               cwd=GAME.parent, check=True)
                assert subprocess.run([exe]).returncode == result


if __name__ == "__main__":
    check_compiler({f"build/{OWNER}.o": [(f"func_{pc:08X}", size, count)
                                         for _, pc, size, count in SLOTS]})
    guest()
    native((GAME / OWNER).read_text())
    print("Three direct callbacks, 36 guest cases, 3584 native calls per profile and three controls passed")
