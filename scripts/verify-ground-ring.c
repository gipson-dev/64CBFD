/* Native SDK32 fixture for the production ground effect body. */
#include <ultra64.h>
#include "structs.h"
#include "game/height_result_71820.h"
/* TYPES */

static RingPlayer150C8A68 D_800DBFF0[1];
static s32 D_800BE9E8;
static u16 D_800C3E7C;
static f32 D_800A05A0, D_800A05A4, D_800A05A8;
static struct127 actor;
static int hit, rings, tiles, bursts, failed;
static u32 checked[1];
#define func_15193CA0 checked
#define func_151942B0 (checked + 1)
#define CHECK(expr) do { if (!(expr)) failed = 42; } while (0)

static void func_1504715C(HeightResult71820 *s, struct127 *a) { CHECK(a == &actor); }
static void func_1512D748(RingPlayer150C8A68 *p, s32 a, s32 b) { CHECK(a == 7 && b == 1); }
static s32 func_15046C80(struct17 *p, u16 a, f32 y, HeightResult71820 *s) {
    CHECK(p->unk4 == 100 && y == -300);
    s->height = 32;
    return hit;
}
static void func_150CCD90(f32 z, f32 *r, f32 *g, f32 *b) { *r = 42; *g = 56; *b = 78; }
static void func_151D5404(struct17 *p, f32 a, f32 b, f32 c, s32 d, s32 e, s32 f, s32 g) {}
static void *func_150C88D0(RingDescriptor150C88D0 *r, s32 bytes, u8 priority, s32 group) {
    rings++;
    CHECK(bytes == 0 && priority == 255 && group == 1);
    CHECK(r->point.unk0 == actor.x_position && r->point.unk8 == actor.z_position);
    CHECK(r->point.unk4 == (hit ? 32 : -10));
    CHECK(r->active == 1 && r->finish == -1 && r->growth == D_800A05A4);
    CHECK(r->count == 13 && r->lifetime == 101 && r->fadeStart == 88 && r->fadeEnd == 19);
    CHECK(r->fadeIn == D_800A05A0 / 13 && r->fadeOut == D_800A05A0 / 19);
    CHECK(r->emissionRate == D_800A05A8 && r->emission == 1 && r->update == 0);
    return 0;
}
static f32 func_151423D8(u8 angle) { return angle == 192; }
static f32 func_150ADA68(void) { return 0; }
static s32 func_150ADA20(void) { return 0; }
static struct210 *func_1513C5B0(void *ptr, void *colors, u8 a, u8 b, f32 x, f32 y, f32 z,
                                f32 w, f32 h, u8 angle, u8 c, s32 d, u8 e, s32 f) {
    GroundTile *tile = ptr;
    GroundColor *color = colors;
    CHECK(tile->id == 81 + tiles && tile->kind == 0x701 && tile->flags == 0x408);
    CHECK(x == actor.x_position + (tiles < 2 ? 176 : -176) && y == 42);
    CHECK(z == actor.z_position + (tiles % 2 ? -176 : 176) && w == 176 && h == 176);
    for (int i = 0; i < 4; i++)
        CHECK(color[i].red == 42 && color[i].green == 56 && color[i].blue == 78);
    tiles++;
    return 0;
}
static void func_150CA930(struct17 *p) { bursts++; }
static void func_1514C678(f32 x, f32 y, f32 z, f32 rate, s16 a, s16 b, s16 duration,
                          u8 c, s32 d, f32 e, void *ptr, u8 f) {
    u8 *tint = ptr;
    CHECK(duration == 10 && tint[0] == 42 && tint[1] == 56 && tint[2] == 78);
    bursts++;
}

/* BODY */

__attribute__((force_align_arg_pointer)) void _start(void) {
    actor.unk180 = -10;
    for (int i = 0; i < 96; i++) {
        int present = i % 3 != 0;
        hit = i % 3 == 2;
        rings = tiles = bursts = 0;
        actor.x_position = i - 40;
        actor.z_position = -i;
        D_800A05A0 = i * 0.25f;
        D_800A05A4 = 1.5f + i;
        D_800A05A8 = 0.125f * i;
        checked[0] = ~0x79844C6Bu ^ (i & 1);
        D_800C3E7C = 1;
        func_150CA150(present ? &actor : 0);
        CHECK(D_800C3E7C == (!present || !(i & 1)));
        CHECK(rings == present && tiles == hit * 4 && bursts == hit * 2);
    }
    __asm__ volatile("int $0x80" : : "a"(1), "b"(failed) : "memory");
    __builtin_unreachable();
}
