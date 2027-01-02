/* SDK32 fixture for the command 42 surface effect creator. */
#include <ultra64.h>
#include "game/effect_preset.h"
#include "structs.h"
/* TYPES */

static struct127 actor;
static struct { u8 header[0x110]; SurfaceEffectPayload payload; } effect;
static u8 D_800A1EEC[1], D_800A4AA0[1];
static vertex D_800A5480;
static f32 D_800A1F30, D_800A1F34, D_800A1F38, D_800A1F3C;
static int failed, hit, allocated, requests, children, decals, ctx;
static u8 channel;
static f32 y;
#define CHECK(c) do { if (!(c)) failed = 42; } while (0)

void *memcpy(void *dst, const void *src, u32 size) {
    for (u32 i = 0; i < size; i++) ((u8 *)dst)[i] = ((const u8 *)src)[i];
    return dst;
}
static void func_1504715C(SurfaceQuery *q, struct127 *a) {
    CHECK(a == &actor);
    *q = (SurfaceQuery){0};
}
static s32 func_15046C80(f32 *p, u16 a, f32 floor, SurfaceQuery *q) {
    CHECK(*p == actor.x_position && floor == -10000);
    q->height = 24;
    q->vertices[0] = 17;
    return hit;
}
static s32 func_1505D024(struct127 *a, s32 type, u16 angle, s32 mode) { return 0; }
static f32 func_150ADA68(void) { return 0; }
static u16 func_1000FA64(u16 id, s16 x, s16 h, s16 z, s32 a, u16 b, s16 c,
                          s32 d, void *e, s32 f, s32 g, s32 j) {
    CHECK(id == 0x69E && h == y);
    return 0x1234;
}
static void *func_1513D2F0(void *ptr, void *table, u8 a, u8 mode, u8 b, u8 c, u8 d,
                           s32 e, s32 f, s32 size, u8 slot, s32 context) {
    SurfaceEffectRequest *r = ptr;
    CHECK(table == D_800A1EEC && mode == 43 && size == 92);
    CHECK(r->position.y == y && r->kind == 89 && slot == channel && context == ctx);
    requests++;
    return allocated ? &effect : NULL;
}
static void *func_1516284C(void *child, s32 *xyz, s32 a, s32 b, s32 c, s32 d, u8 e,
                           u8 f, s32 kind, u8 slot, s32 context) {
    CHECK(xyz[0] == actor.x_position && xyz[1] == y && xyz[2] == actor.z_position);
    CHECK(kind == 23 && slot == channel && context == ctx);
    children++;
    return &actor;
}
static void *func_1513D594(void *ptr, void *table, u8 a, u8 b, u8 c, u8 d, s16 e,
                           f32 w, f32 h, s32 f, void *vertices, s32 g, s32 j, u8 k,
                           s32 l, u8 slot, s32 context) {
    SurfaceEffectRequest *r = ptr;
    CHECK(children == 1 && hit && table == D_800A4AA0);
    CHECK(r->kind == 3 && r->mode == 0 && r->type == 0x3103 && r->life == 300);
    CHECK(r->width == 1 && r->height == 1 && r->flags == 0x04EC0008);
    CHECK(r->position.x == actor.x_position && r->position.z == actor.z_position);
    CHECK(r->position.y == 29 && slot == channel && context == ctx);
    CHECK(w == 50 && h == 50 && *(s16 *)vertices == 17);
    decals++;
    return &effect;
}

/* BODY */

__attribute__((force_align_arg_pointer)) void _start(void) {
    for (int i = 0; i < 128; i++) {
        int active = i & 1;
        hit = (i >> 1) & 1;
        allocated = (i >> 2) & 1;
        channel = i & 8 ? 255 : 7;
        ctx = i & 16 ? 1 : 19;
        requests = children = decals = 0;
        actor.unk7 = 254 + active;
        actor.x_position = i - 42;
        actor.y_position = i + 6;
        actor.z_position = -i;
        y = hit ? 24 : actor.y_position;
        func_150FCFD4(&actor, channel, ctx);
        CHECK(requests == active && children == active * allocated && decals == children * hit);
        if (children) {
            CHECK(effect.payload.grounded == hit && effect.payload.handles[0] == 0x1234);
            CHECK(effect.payload.objects[0] == &actor);
            CHECK(effect.payload.objects[1] == (hit ? &effect : NULL));
        }
    }
    __asm__ volatile("int $0x80" : : "a"(1), "b"(failed) : "memory");
    __builtin_unreachable();
}
