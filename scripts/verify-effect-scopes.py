"""Check the live effect callbacks and the actor intersection query."""
import subprocess
import tempfile
import unittest
from pathlib import Path

from verify_ido_slots import GAME, check_compiler
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset
from tools.tests.test_game_projected_packet_draw import native_command
from tools.tests.test_game_row_destination_fill import START


def main():
    check_compiler({
        "build/src/game/generated_F8590.c.o": [("func_150CB1F4", 1496, 30)],
        "build/src/game/generated_1F4650.c.o": [("func_151C87E0", 444, 5)],
        "build/src/game/generated_1B7870.c.o": [("func_1518A5F4", 800, 7)],
    })
    elf = (GAME / "build/conker.us.elf").read_bytes()
    with (GAME / "conker.us.bin").open("rb") as rom:
        for entry, offset, size in [(0x150CB1F4, 0xF86A4, 1496),
                                    (0x151C87E0, 0x1F5C90, 444),
                                    (0x1518A5F4, 0x1B7AA4, 800)]:
            pos = elf_slot_offset(elf, entry, size)
            rom.seek(offset)
            assert elf[pos:pos+size] == rom.read(size)
    suite = unittest.defaultTestLoader.loadTestsFromNames([
        "tools.tests.test_game_tinted_surface_flash",
        "tools.tests.test_game_effect_motion_update",
    ])
    result = unittest.TextTestRunner(verbosity=2).run(suite)
    assert result.wasSuccessful() and result.testsRun == 4 and not result.skipped
    flash = (GAME / "src/game/generated_F8590.c").read_text()
    flash = flash[:flash.index("\n}", flash.index("void func_150CB1F4(")) + 2]
    with tempfile.TemporaryDirectory() as folder:
        target = Path(folder) / "flash.c"
        exe = target.with_suffix(".elf")
        for opt in ("-O0", "-O2", "-O3"):
            for mutant in (False, True):
                src = flash.replace("turn = -8;", "turn = -7;") if mutant else flash
                target.write_text(src + DRIVER + START)
                subprocess.run([*native_command(opt), "-mstackrealign", target, "-o", exe],
                               cwd=GAME.parent, check=True)
                assert subprocess.run([exe], timeout=5).returncode == (2 if mutant else 0)
    print("685 direct words, 42 bindings and native flash checks passed")


DRIVER = r'''
f32 D_800A05E0[3], D_800A05EC[3], D_800A05F8 = 2, D_800A05FC = 3, D_800A0600 = 1;
s32 D_800BE9E8, D_800D98E0;
static struct108 player;
struct108 *D_800DBFF0 = &player;
static int side, stage, bad, flashes, particles, releases;
static u8 joints[0xC00];
static struct { u8 prefix[0x7A]; u16 yaw; u8 pad[0x158]; u8 *matrix; } actor;
static struct { u8 prefix[0x128]; FlashMotionF8590 motion; } object;

void func_15143134(f32 *p, f32 *out, u8 *matrix) {
    if (matrix != joints + (side == 1 ? 0xA00 : 0xBC0)) bad = 1;
    out[0] = 10; out[1] = -20; out[2] = 30;
}
void func_1504715C(HeightResult71820 *s, HeightActor71820 *a) { s->height = 32; }
s32 func_15046C80(f32 *p, u16 m, f32 limit, HeightResult71820 *s) { return stage >= 2; }
void func_1512D748(struct108 *p, s32 a, s32 b) {}
void func_151D5404(f32 *p, f32 a, f32 b, f32 c, s32 d, s32 e, s32 f, s32 g) {}
s32 func_1518ABD0(u8 *p, s32 a, u8 b) { return stage == 4; }
void func_1516972C(struct102 *p) { releases++; }
void func_150CCD90(f32 z, f32 *r, f32 *g, f32 *b) { *r=11; *g=42; *b=213; }
s32 func_150ADA20(void) { return 0; }
f32 func_150ADA68(void) { return 0; }
void *memcpy(void *dst, const void *src, unsigned int n) {
    while (n--) ((u8 *)dst)[n] = ((const u8 *)src)[n];
    return dst;
}
u8 *func_1513D668(void *a, s32 b, u8 c, u8 d, u8 e, u8 f, s16 yaw, f32 h, f32 i,
                  s32 j, void *k, u8 l, s32 m, u8 n, s32 o) {
    SurfaceFlash *flash = a;
    if (flash->kind != (side == 1 ? 76 : 75) || flash->y != 42 ||
        flash->scaleX != 6 || yaw != (side == 1 ? 108 : 92)) bad = 1;
    flashes++;
    return stage >= 3 ? (u8 *)&object : NULL;
}
void func_1514C678(f32 x, f32 y, f32 z, f32 scale, s16 a, s16 b, s16 duration,
                   u8 kind, s32 c, f32 d, void *tint, u8 alpha) {
    u8 *rgb = tint;
    if (particles++ == 0) {
        if (kind != 14 || tint || duration != 10) bad = 1;
    } else if (kind != 15 || !rgb || rgb[0] != 11 || rgb[1] != 42 || rgb[2] != 213) bad = 1;
}
int run(void) {
    actor.yaw = 100 << 8;
    for (side = 1; side <= 2; side++) {
        for (stage = 0; stage < 5; stage++) {
            actor.matrix = stage ? joints : NULL;
            flashes = particles = releases = 0;
            object.motion.rate = 0;
            func_150CB1F4((u8 *)&actor, side, 0);
            if (bad || flashes != (stage >= 2) || particles != 2 * flashes ||
                releases != (stage == 3) || object.motion.rate != (stage >= 3 ? 180 : 0)) return 2;
        }
    }
    return 0;
}
'''

if __name__ == "__main__":
    main()
