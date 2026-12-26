"""Verify the actor opacity pass, command stream and overflow rollback."""
import subprocess
import tempfile
from pathlib import Path

from verify_ido_slots import GAME, check_compiler
from tools.tests.test_game_actor_draw_match import ActorDrawTests, cases
from tools.tests.test_game_projected_packet_draw import native_command


# The guest oracle checks complete packets and call arguments. Exercise the
# changed tail on native32 with exact-fit, one-short and spare-capacity buffers.
FIXTURE = r"""
#include <ultra64.h>
Gfx D_80083D40[1], D_80083EC0[1], output[32], other[32];
Gfx *D_800BE9C8[] = {output, other};
u8 D_800D9C10[256], D_800BE9C0;
s32 D_800BEBA4;
Mtx matrix;
static u32 storage[40];
Gfx *func_1511FC2C(Gfx *p, f32 a, f32 b, f32 c, f32 d, s32 v) { return p; }
Gfx *func_1511FC44(Gfx *p, f32 a, f32 b, f32 c, s32 v) { return p; }
Gfx *func_1510CDB8(Gfx *p, s32 a, s32 b, s32 c) { return p + 1; }
Gfx *func_1510D8C0(Gfx *p, u8 *actor) { return p + 1; }
Gfx *func_150CF5E8(Gfx *p) { return p + 1; }
Gfx *func_150A50C0(Gfx *list, Gfx *p, u8 *data, s32 a, s32 b, u32 addr) { return p + 1; }
"""

DRIVER = r"""
static int check(void) {
    u8 *actor = (u8 *)storage;
    actor[0x4F] = 16;
    *(Gfx **)(actor + 0x1C) = other;
    for (int page = 0; page < 2; page++) {
        Gfx *base = D_800BE9C8[page];
        D_800BE9C0 = page;
        for (int opacity = 0; opacity <= 255; opacity++) {
            actor[0x8A] = opacity;
            actor[0x8B + page] = 255;
            for (int limit = 12; limit <= 14; limit++) {
                for (int i = 0; i < 32; i++) {
                    base[i].words.w0 = 1;
                    base[i].words.w1 = 1;
                }
                D_800BEBA4 = limit;
                Gfx *end = func_151137D4(base, actor, &matrix, page, 0, 0);
                if (end != (opacity && limit >= 13 ? base + 13 : base)) return 1;
                if (!opacity) {
                    if (base[0].words.w0 != 1) return 2;
                    continue;
                }
                if (base[11].words.w0 != 0xD9EEFFFF || base[11].words.w1) return 3;
                if (base[12].words.w0 != 0xE7000000 || base[12].words.w1) return 4;
                if (base[13].words.w0 != 1 || base[13].words.w1 != 1) return 5;
            }
        }
    }
    return 0;
}

void _start(void) {
    __asm__ volatile("int $0x80" : : "a"(1), "b"(check()) : "memory");
    __builtin_unreachable();
}
"""


def main():
    name = 'func_151137D4'
    check_compiler({'build/src/game/generated_13D350.c.o': [(name, 1204, 23)]})
    ActorDrawTests().test_draw()
    source = (GAME / 'src/game/generated_13D350.c').read_text()
    start = source.index('Gfx *func_151137D4(Gfx *gfx,')
    body = source[start:source.index('\n}', start) + 2]
    with tempfile.TemporaryDirectory(dir='/tmp') as tmp:
        src, exe = Path(tmp) / 'actor.c', Path(tmp) / 'actor'
        src.write_text(FIXTURE + body + DRIVER)
        for opt in ('-O0', '-O2', '-O3'):
            subprocess.run([*native_command(opt), '-fno-strict-aliasing', src, '-o', exe],
                           cwd=GAME.parent, check=True)
            subprocess.run([exe], check=True)
    print(f'Actor pass passed {sum(1 for _ in cases())} guest and {3 * 2 * 256 * 3} native cases')


if __name__ == '__main__':
    main()
