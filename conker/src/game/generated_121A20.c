#include <ultra64.h>
#include "functions.h"

/* Linked effects and remaining placeholders from asm/121A20.s. */

typedef struct {
    u8 pad0[0x24];
    u8 flags;
} Func150F4CFCState;

typedef struct {
    u8 *owner;
    f32 value;
    s8 selector;
    u8 variant;
    u8 padA[2];
} Func150F4D5CPayload;

typedef struct {
    f32 timer;
    struct17 start;
    f32 angle, rate, cosine, sine, radius;
    u8 flags; /* The three trailing bytes are copied unchanged. */
} LinkedMotion4570;

typedef struct {
    f32 width, height, scaleX, scaleY;
    struct17 rotation, axes, position, velocity, acceleration;
    f32 rate;
    u32 flags;
    s16 lifetime;
    u16 resource;
    u8 mode, padding59[3];
    s32 field5C;
    u8 color[8];
    u8 type68;
    s8 type69;
    u8 type6A, padding6B;
    s32 field6C;
    u8 field70, padding71;
    s16 field72, field74;
    u8 padding76[2];
    s32 field78;
} LinkedBurst4570;

struct ExtendedState15F680;
void *func_1513264C(u8 *, s32, s32, struct ExtendedState15F680 *, s32, u8, s32);
s32 func_15145128(struct17 *, struct17 *, f32 *, f32 *);
f32 cosf(f32);
f32 sinf(f32);
extern f32 D_800A1A64, D_800A1A68, D_800A1A6C, D_800A1A70;
extern f32 D_800A1A74, D_800A1A78, D_800A1A7C, D_800A1A80;

/* Initialize motion between the two attachment points and copy its state on success. */
void func_150F4570(f32 *firstPosition, f32 *secondPosition, u8 resource,
                  f32 duration, f32 reciprocalDuration, f32 scale,
                  u8 enabled, s32 lifetime, u8 slot, s32 context) {
    LinkedBurst4570 burst;
    struct17 unit, delta;
    f32 length, inverse;
    LinkedMotion4570 motion;
    u8 *object;


    delta.unk0 = secondPosition[0] - firstPosition[0];
    delta.unk4 = secondPosition[1] - firstPosition[1];
    delta.unk8 = secondPosition[2] - firstPosition[2];
    if (func_15145128(&delta, &unit, &length, &inverse)) {
        motion.flags = (enabled ? 1 : 0) | (lifetime ? 2 : 0);
        motion.timer = length * reciprocalDuration;
#if defined(__sgi) && !defined(__GNUC__)
        motion.start = *(struct17 *)firstPosition;
#else
        memcpy(&motion.start, firstPosition, sizeof(struct17));
#endif
        motion.angle = func_150ADA68() * D_800A1A64;
        motion.rate = func_150ADA68() * D_800A1A68 + D_800A1A6C;
        if (func_150ADA20() & 1) {
            motion.rate = -motion.rate;
        }
        motion.radius = func_150ADA68() * 21.0f + 13.0f;
        {
            f32 angle = func_150ADA68() * D_800A1A70;
            motion.cosine = cosf(angle);
            motion.sine = sinf(angle);
        }

        burst.height = burst.width = 1.0f;
        burst.scaleX = burst.scaleY = scale;
        burst.rotation.unk0 = func_150ADA68() * 360.0f;
        burst.rotation.unk4 = func_150ADA68() * 360.0f;
        burst.rotation.unk8 = func_150ADA68() * 360.0f;
        burst.axes.unk8 = burst.axes.unk4 = burst.axes.unk0 = 1.0f;
#if defined(__sgi) && !defined(__GNUC__)
        burst.position = *(struct17 *)firstPosition;
#else
        memcpy(&burst.position, firstPosition, sizeof(struct17));
#endif
        burst.velocity.unk0 = unit.unk0 * duration;
        burst.velocity.unk4 = unit.unk4 * duration;
        burst.velocity.unk8 = unit.unk8 * duration;
        burst.acceleration.unk0 = func_150ADA68() * D_800A1A74 + D_800A1A78;
        burst.acceleration.unk4 = 0.0f;
        burst.acceleration.unk8 = func_150ADA68() * D_800A1A7C + D_800A1A80;
        burst.rate = 0.0f;
        burst.flags = 0x14900;
        burst.lifetime = 300;
        burst.resource = resource;
        burst.mode = 8;
        burst.field5C = 0;
        burst.color[0] = 255;
        burst.color[1] = 22;
        burst.color[2] = 7;
        burst.color[3] = 0;
        burst.color[4] = 0;
        burst.color[5] = 0;
        burst.color[6] = 0;
        burst.color[7] = 0;
        burst.type68 = 2;
        burst.type69 = -1;
        burst.type6A = 2;
        burst.field6C = 0;
        burst.field70 = 0;
        burst.field72 = 1;
        burst.field74 = 255;
        burst.field78 = lifetime;

        object = func_1513264C((u8 *)&burst, 3, 255, NULL, sizeof(motion), slot, context);
        if (object != NULL) {
            memcpy(object + 0x170, &motion, sizeof(motion));
        }
    }
}

typedef struct { f32 timer, x, y, z, phase, rate, width, depth, scale; } TimedMotion150F48D0;
extern f32 D_800BE9A4;
void func_1514373C(f32, f32, f32 *, f32 *);
/* Advance the timed motion and return its embedded state address while active. */
s32 func_150F48D0(f32 *actor) {
    TimedMotion150F48D0 *state = (TimedMotion150F48D0 *)((u8 *)actor + 0x170);
    f32 b, a;
    state->timer -= D_800BE9A4;
    if (state->timer <= 0.0f) {
        return 0;
    }
    func_1514373C(state->phase, state->scale, &a, &b);
    state->phase += state->rate * D_800BE9A4;
    state->x += actor[0x44 / 4] * D_800BE9A4;
    state->y += actor[0x48 / 4] * D_800BE9A4;
    state->z += actor[0x4C / 4] * D_800BE9A4;
    actor[0x38 / 4] = state->x + a * state->width;
    actor[0x3C / 4] = state->y + b;
    actor[0x40 / 4] = state->z - a * state->depth;
    actor[0x20 / 4] += actor[0x50 / 4] * D_800BE9A4;
    actor[0x24 / 4] += actor[0x54 / 4] * D_800BE9A4;
    actor[0x28 / 4] += actor[0x58 / 4] * D_800BE9A4;
    return (s32)state;
}

extern f64 D_800A1A88, D_800A1A90;
f32 *func_15144B34(s32);
f32 func_15143E64(f32 *);

typedef struct {
    u8 pad[0x38];
    f32 x, y, z;
    u8 pad44[0x2C];
    u8 intensity;
    u8 pad71[0x17];
    u32 sound;
} LinkedActor4A38;

/* Adjust intensity by distance and update or start the positional sound. */
s32 func_150F4A38(u8 *actor) {
    LinkedMotion4570 *motion = (LinkedMotion4570 *)(actor + 0x170);
    f32 distance;

#if !defined(__sgi) || defined(__GNUC__)
    /* An inactive actor skips both distance consumers. */
    distance = 0.0f;
#endif

    if ((motion->flags & 1) || (motion->flags & 2)) {
        f32 *origin = func_15144B34(0);
        f32 delta[3];

        delta[0] = ((LinkedActor4A38 *)actor)->x - origin[0];
        delta[1] = ((LinkedActor4A38 *)actor)->y - origin[1];
        delta[2] = ((LinkedActor4A38 *)actor)->z - origin[2];
        distance = func_15143E64(delta);
    }

    if (motion->flags & 1) {
        if (distance < 500.0f) {
            actor[0x70] = 0;
        } else if (distance < 1200.0f) {
            actor[0x70] = (u32)((distance - 500.0f) * D_800A1A88 * D_800A1A90);
        } else {
            actor[0x70] = 255;
        }
    }

    if ((motion->flags & 2) && !(motion->flags & 4)) {
        if (((LinkedActor4A38 *)actor)->sound >> 16) {
            func_1000F9D4(((LinkedActor4A38 *)actor)->sound >> 16,
                          ((LinkedActor4A38 *)actor)->x, ((LinkedActor4A38 *)actor)->y,
                          ((LinkedActor4A38 *)actor)->z);
        } else if (distance < 200.0f) {
            u16 pitch = (func_150ADA20() & 0x3FFF) + 0x4000;
            u32 handle = func_10010F88(((LinkedActor4A38 *)actor)->sound & 0xFFFF,
                                       pitch, 0, 0, -1, ((LinkedActor4A38 *)actor)->x,
                                       ((LinkedActor4A38 *)actor)->y, ((LinkedActor4A38 *)actor)->z,
                                       10000, 20000);

            /* The sound service may have changed the low half of the packed word. */
            ((LinkedActor4A38 *)actor)->sound |= handle << 16;
        }
    }
    return 1;
}

void func_150F4CFC(u8 *arg0, s32 arg1, u8 arg2) {
    Func150F4CFCState *state = (Func150F4CFCState *) (arg0 + 0x170);

    if (arg2 == 0x4E) {
        arg0[0x71] = 0;
        state->flags |= 5;
    } else if (arg2 == 0x4F) {
        func_1516972C(arg0);
    }
}

void func_150F4D5C(u8 *arg0, s8 arg1, u8 arg2, u8 arg3, s32 arg4) {
    Func150F4D5CPayload payload;
    struct260 *object;

    payload.owner = arg0;
    payload.value = 0.0f;
    payload.selector = arg1;
    payload.variant = arg2;

    object = func_15149130(0x12C, -1, 0x56, -1, 0, 0,
                           (struct37 *)sizeof(payload), arg3, arg4);
    if (object != NULL) {
        memcpy((u8 *)object + 0x28, &payload, sizeof(payload));
    }
}

s32 func_150F4DEC() {
    return 0;
}
