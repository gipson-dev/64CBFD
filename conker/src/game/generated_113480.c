#include <ultra64.h>
#include "structs.h"

/* Recovered routines and remaining placeholder for asm/113480.s. */

typedef struct {
    u8 kind, retained01;
    s16 mode, lifetime;
    u8 retained06[2];
    s32 field08, field0C;
    u8 red, green, blue, alpha;
    f32 width, height;
    struct17 position, direction;
    f32 field34, speed, field3C;
    s32 flags;
    u8 subtype, opacity;
    u8 retained46[18];
} CrossingEffectRequest150E5FD0;
typedef struct {
    u8 flags, retained01[3];
    f32 normal[3];
    f32 auxiliary10, auxiliary14;
    u8 retained18[16];
    f32 side;
    s8 callback;
    u8 retained2D[3];
} CrossingEffectState150E5FD0;
s32 func_150AC9C0(f32, f32, f32, f32, f32, f32, s32, void *,
                  f32 *, f32 *, f32 *, f32 *, s32 *, s32, f32);
u8 func_15145C90(s32);
f32 func_15144A74(f32 *, f32 *);
s32 func_150ADA20(void);
void *func_1513D524(void *, u8, u8, u8, u8, u8, s32, u8, s32);
void *memcpy(void *, const void *, u32);

/* Create a moving effect; preserve crossing data for eligible hit zones.
 * The request is the factory's 0x58-byte descriptor, followed by a 0x30-byte
 * effect state. Retail forwards the retained bytes in both packets. */
void *func_150E5FD0(struct17 *position, struct17 *direction, f32 speed,
                    f32 width, f32 height, u8 channel, s32 context,
                    u8 trace, u8 subtype, s16 lifetime, s8 callback) {
    void *created;
    CrossingEffectRequest150E5FD0 request;
    CrossingEffectState150E5FD0 state;
    s32 zone;
    f32 delta[3];

    request.kind = 0x41;
    request.mode = 0x2301;
    request.field08 = 0;
    request.field0C = 0;
    request.red = 0;
    request.green = 0;
    request.blue = 0;
    request.alpha = 255;
    request.opacity = 255;
    request.width = width;
    request.lifetime = lifetime;
    request.subtype = subtype;
    request.height = height;
    request.position = *position;
    request.direction = *direction;
    request.field34 = 0.0f;
    request.speed = speed;
    request.field3C = 0.0f;
    request.flags = 1;
    state.flags = 0;
    state.callback = callback;
    if (trace && func_150AC9C0(position->unk0, position->unk4, position->unk8,
                direction->unk0, direction->unk4, direction->unk8,
                (s32)&state.auxiliary10, &state.auxiliary14,
                &state.normal[0], &state.normal[1], &state.normal[2],
                NULL, &zone, 0, 0.0f) && func_15145C90(zone)) {
        state.flags |= 1;
        delta[0] = state.normal[0] - request.position.unk0;
        delta[1] = state.normal[1] - request.position.unk4;
        delta[2] = state.normal[2] - request.position.unk8;
        state.side = func_15144A74(delta, state.normal) < 0.0f ? -1.0f : 1.0f;
    }
    created = func_1513D524(&request, 15, 21, 0, 15,
                           ((func_150ADA20() & 1) ? 2 : 0) |
                           ((func_150ADA20() & 1) ? 1 : 0),
                           48, channel, context);
    if (created != NULL) {
        memcpy((u8 *)created + 0x110, &state, 48);
    }
    return created;
}


extern f32 D_800BE9A4;
extern s32 (*D_80088A10[])(u8 *);
f32 func_15144A74(f32 *, f32 *);
/* Advance motion and dispatch the configured crossing effect when its sign changes. */
s32 func_150E6230(u8 *actor) {
    u8 *state = actor + 0x110;
    f32 delta[3];
    f32 speed, vx, vy, vz, sign;
    s8 result = 1;
    if (state[0] & 1) {
        delta[0] = *(f32 *)(state + 4) - *(f32 *)(actor + 0x34);
        delta[1] = *(f32 *)(state + 8) - *(f32 *)(actor + 0x38);
        delta[2] = *(f32 *)(state + 12) - *(f32 *)(actor + 0x3C);
        sign = func_15144A74(delta, (f32 *)(state + 4)) < 0.0f ? -1.0f : 1.0f;
        if (sign != *(f32 *)(state + 0x28)) {
            s8 selector = *(s8 *)(state + 0x2C);
            result = 0;
            if (selector != -1) {
                result = (s8)D_80088A10[selector](actor);
            }
        }
    }
    speed = *(f32 *)(actor + 0x50);
    vx = *(f32 *)(actor + 0x40) * speed;
    vy = *(f32 *)(actor + 0x44) * speed;
    vz = *(f32 *)(actor + 0x48) * speed;
    *(f32 *)(actor + 0x34) += vx * D_800BE9A4;
    *(f32 *)(actor + 0x38) += vy * D_800BE9A4;
    *(f32 *)(actor + 0x3C) += vz * D_800BE9A4;
    return result;
}

s32 func_150E63A0() {
    return 0;
}

s32 func_150E679C(u8 *arg0) {
    s32 temp_v0 = *(s16 *)(arg0 + 0x1C);

    if (temp_v0 < 8) {
        s32 temp_v1 = temp_v0 << 5;
        if (temp_v1 < *(u8 *)(arg0 + 0x5C)) {
            *(u8 *)(arg0 + 0x5C) = temp_v1;
        }
    }
    return 1;
}

typedef struct {
    s32 flags;
    s16 lifetime;
    u8 kind;
    u8 pad7;
    s32 value8;
    s32 valueC;
    u8 value10, value11, value12, value13, value14, value15;
    u8 pad16[2];
    s32 resource;
    u8 pad1C[12];
} ActorEffectDescriptor;
s32 func_150ADA20(void);
struct210 *func_1513C73C(s32, u8, u8, s32, f32, f32, f32, f32, f32, u8, u8, s32, u8, s32);

/* Submit an effect descriptor using the actor's live position and tags. */
s32 func_150E67D0(u8 *actor) {
    f32 *position;
    f32 range;
    ActorEffectDescriptor descriptor;

    descriptor.kind = 0x3A;
    descriptor.flags = 1;
    descriptor.lifetime = 100;
    descriptor.value8 = 0;
    descriptor.valueC = 0;
    descriptor.value10 = 255;
    descriptor.value11 = 255;
    descriptor.value12 = 0;
    descriptor.value13 = 0;
    descriptor.value14 = 0;
    descriptor.value15 = 255;
    descriptor.resource = 0x130001;
    range = 50.0f;
    position = (f32 *)(actor + 0x110);
    func_1513C73C((s32)&descriptor, 0, 0, (s32)(position + 5),
                 position[1], position[2], position[3], range, range,
                 func_150ADA20() & 255, 0, 0, actor[0xC], actor[1]);
    return 0;
}
