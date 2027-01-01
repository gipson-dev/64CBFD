#include <ultra64.h>

s32 func_150AD9A0(s32, s32, s32);
u16 func_1000FA64(u16, s16, s16, s16, s32, u16, s16, s32, void *, s32, s32, s32);
s32 func_150E3020(s32, s32, s32, s32, s32, s32, s32, f32,
                 s32, f32, f32, f32, s32, s16);

#include "structs.h"
extern f32 D_800BE9A4;
extern f32 D_800A1050;
extern f32 D_800A1054;

typedef struct {
    u8 type;
    u8 pad1[0xF];
    f32 x;
    f32 y;
    f32 z;
} Generated1104D0Actor;

extern Generated1104D0Actor *D_800D99D0[8];

void func_151C3B0C(void *, f32, f32, f32, f32, u8, u8, u8);
f32 func_150484A0(f32, f32);
s32 func_1505D1C4(f32, f32, f32, s32, s32, u16, s32, s32);

/* Restored functions and remaining placeholders for asm/1104D0.s. */

typedef struct {
    Generated1104D0Actor header;
    f32 target[3];
    f32 soundPosition[3];
    f32 step;
    f32 initialY;
    s32 context;
    s32 kind;
    s32 timer;
    u8 slot;
    u8 reserved49;
    u16 soundHandle;
    f32 field4C;
    f32 field50;
    f32 field54;
    u8 reserved58[0x14];
    s32 field6C;
    u8 field70;
    u8 field71;
    u8 reserved72[2];
    s32 field74;
    s32 field78;
    s16 selector;
    u8 reserved7E[2];
} SlotEffect150E3020;

void *func_15167A68(s32, s32, s32, s32, u8, u8);
extern f32 D_800A1030;

/* Initialize an effect and use its first free slot, retaining the full-table fallback. */
s32 func_150E3020(s32 x, s32 y, s32 z, s32 targetX, s32 targetY, s32 targetZ,
                  s32 kind, f32 step, s32 context, f32 soundX, f32 soundY,
                  f32 soundZ, s32 field78, s16 selector) {
    SlotEffect150E3020 *effect;
    s32 i;

    effect = func_15167A68(0x27, 0, 0x80, 1, 255, 1);
    if (effect == NULL) {
        return 0;
    }
    effect->field4C = 0.0f;
    effect->field50 = 0.0f;
    effect->field54 = D_800A1030;
    effect->field6C = 0;
    effect->field70 = 0;
    effect->field71 = 0;
    effect->field74 = 0;
    effect->selector = selector;
    effect->field78 = field78;
    effect->header.x = (f32)x;
    effect->header.y = (f32)y;
    effect->header.z = (f32)z;
    effect->target[0] = (f32)targetX;
    effect->target[1] = (f32)targetY;
    effect->target[2] = (f32)targetZ;
    effect->soundPosition[0] = soundX;
    effect->soundPosition[1] = soundY;
    effect->soundPosition[2] = soundZ;
    effect->step = step;
    effect->initialY = (f32)y;
    effect->context = context;
    effect->kind = kind;
    effect->timer = 0;
    effect->soundHandle = 0;
    for (i = 0; i < 8; i++) {
        if (D_800D99D0[i] == NULL) {
            D_800D99D0[i] = &effect->header;
            effect->slot = i;
            return (s32)effect;
        }
    }
    effect->slot = 0;
    return (s32)effect;
}

/* Create a distance-scaled effect and return its one-based slot handle. */
s32 func_150E3208(s32 x, s32 y, s32 z, s32 targetX, s32 targetY,
                  s32 targetZ, s32 kind, s32 duration) {
    u8 *effect;
    f32 step;

    step = (f32)func_150AD9A0((s32)((u32)x - (u32)targetX),
                            (s32)((u32)y - (u32)targetY),
                            (s32)((u32)z - (u32)targetZ)) / (f32)duration;
    effect = (u8 *)func_150E3020(x, y, z, targetX, targetY, targetZ,
                               kind, step, 0, 0.0f, 0.0f, 0.0f, 0, -99);
    if (effect != NULL) {
        return effect[0x48] + 1;
    }
    return 0;
}

s32 func_150E32D0(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, f32 arg5) {
    s32 temp_v0;

    temp_v0 = func_150E3020(arg0, arg1, arg2, 0, 0, 0, arg4, arg5, arg3,
                            0.0f, 0.0f, 0.0f, 0, -99);
    if (temp_v0 != 0) {
        return *(u8 *) (temp_v0 + 0x48) + 1;
    }
    return 0;
}

void func_150E3340(f32 *arg0, s32 *arg1, s32 arg2, s16 arg3) {
    func_150E3020(arg1[0], arg1[1], arg1[2], arg1[0], arg1[1], arg1[2],
                  0x1A, 10.0f, 0, arg0[0], arg0[1], arg0[2], arg2, arg3);
}

extern void func_1000E7A0(u32 flags, s32 value);

/* A zero contribution ends the positional sound callback. */
s32 func_150E33CC(s32 arg0, s32 arg1, s32 *contribution, s32 arg3) {
    s32 value = *contribution;

    if (value == 0) {
        return 1;
    }
    /* The full-width mask keeps IDO's argument move in the call delay slot. */
    func_1000E7A0(2, (u32)value & ~0U);
    return 0;
}

/* Create an effect with an attached positional sound and return its slot. */
s32 func_150E3414(s32 soundX, s32 soundY, s32 soundZ,
                  s32 x, s32 y, s32 z, s32 context, s32 kind, f32 step) {
    s32 effect;

    effect = func_150E3020(x, y, z, 0, 0, 0, kind, step, context,
                           (f32)soundX, (f32)soundY, (f32)soundZ, 0, -99);
    if (effect != 0) {
        *(u16 *)(effect + 0x4A) = func_1000FA64(
            0x2D0, (s16)soundX, (s16)soundY, (s16)soundZ,
            0x5DC0, 0x1770, 0x3E8, (s32)func_150E33CC,
            NULL, 0, 0, 0);
        return *(u8 *)(effect + 0x48) + 1;
    }
    return 0;
}

void func_100111C8(u16 handle);
u16 func_10010F88(s32, u16, s16, u8, s32, s16, s16, s16, s16, s16);
void func_1516972C(struct102 *actor);

/* Clear the matching actor slot, replace an active sound, then release the actor. */
void func_150E3514(u8 *actor) {
    s32 slot;
    slot = *(u8 *)(actor + 0x48);
    if (slot >= 0 && (u8 *)D_800D99D0[slot] == actor) {
        D_800D99D0[slot] = NULL;
    }
    if (*(u16 *)(actor + 0x4A) != 0) {
        func_100111C8(*(u16 *)(actor + 0x4A));
        *(u16 *)(actor + 0x4A) = 0;
        func_10010F88(0x2D7, 0x5DC0, 0, 0, 0,
                     (s32)*(f32 *)(actor + 0x28),
                     (s32)*(f32 *)(actor + 0x2C),
                     (s32)*(f32 *)(actor + 0x30), 1000, 6000);
    }
    func_1516972C((struct102 *)actor);
}

extern u8 D_800DCE50[0x340];
extern s8 D_800DD190;
extern void *D_800DD198[];

/* Release matching effect slots while preserving the nested list iterator. */
void func_150E35DC(s32 handle) {
    s32 row;
    u8 *node;
    handle = (s32)((u32)handle - 1u);

    for (row = 0; row < 2;) {
        node = *(u8 **)(D_800DCE50 + row * 0x1A0 + 0x9C);
        D_800DD190++;
        while (node != NULL) {
            D_800DD198[D_800DD190] = *(void **)(node + 8);
            if (handle == -1 || handle == node[0x48]) {
                func_150E3514(node);
            }
            node = D_800DD198[D_800DD190];
        }
        row++;
        D_800DD190--;
        /* Finish the depth store before IDO preloads the next row. */
        goto nextRow;
nextRow:
        ;
    }
}

void func_150E36BC(s32 arg0, s32 *arg1, s32 *arg2, s32 *arg3) {
    Generated1104D0Actor *actor;

    arg0--;
    if ((arg0 >= 0) && (arg0 < 8)) {
        actor = D_800D99D0[arg0];
        if ((actor != NULL) && (actor->type == 0x27)) {
            *arg1 = actor->x;
            *arg2 = actor->y;
            *arg3 = actor->z;
        }
    }
}

typedef struct {
    s16 values[9];
} SlotSurface;

typedef struct {
    s32 flags;
    f32 distance;
    vertex destination, previous, origin, start, direction;
    SlotSurface surface;
    s16 index;
    u8 state, enabled, reserved;
    s32 owner, context;
} SlotEmission;

extern f32 D_800A1034, D_800A1038, D_800A103C, D_800A1040;
extern f32 D_800A1044;
extern s32 D_800BE9E4;
f32 sqrtf(f32);
#pragma intrinsic (sqrtf)
s32 func_150ADA20(void);
f32 func_150ADA68(void);
void func_15143874(s16, f32, f32 *, f32 *);
s32 func_15046C80(vertex *, u16, f32, f32 *);
s32 func_15145128(vertex *, vertex *, f32 *, f32 *);
void *func_151C229C(void *, vertex *, void *, vertex *, u8, void *,
    f32, f32, f32, f32, f32, u8, s32, u8, u8, u8, u8, u8, u8,
    s8, s32, f32, u8, s8, s32, u8, s32);
void func_15103254(s16, u8, f32, vertex *, u8, u8, s32);

/* Move the slot effect and distribute emissions along this frame's path. */
void func_150E3738(struct102 *actor) {
    u32 shadeDraw;
    vertex old, next, delta, travel;
    f32 distance, step, scale;
    s32 emitted = 0;
    vertex probe, hit;
    f32 fraction;
    vertex start, direction;
    f32 remaining;
    u8 *target;
    f32 dz, dx, inverse;
    f32 *point;
    s32 angleOrMode;
    SlotEmission packet;
    f32 spread;
    u32 sample;
    SlotEffect150E3020 *effect = (SlotEffect150E3020 *)actor;

    /* Expiration releases the slot but the current update still runs. */
    if (effect->selector != -99) {
        effect->selector -= D_800BE9E4;
        if (effect->selector < 0) func_150E3514((u8 *)effect);
    }
    old = *(vertex *)&effect->header.x;
    target = (u8 *)effect->context;
    if (target) {
        if (!*(s32 *)target) {
            func_150E3514((u8 *)effect);
            return;
        }
        effect->target[0] = *(f32 *)(target + 20);
        effect->target[1] = *(f32 *)(target + 24);
        effect->target[2] = *(f32 *)(target + 28);
    } else if ((point = (f32 *)effect->field78) != NULL) {
        effect->target[0] = point[0];
        effect->target[1] = point[1];
        effect->target[2] = point[2];
    }
    delta.x = effect->target[0] - effect->header.x;
    delta.y = effect->target[1] - effect->header.y;
    delta.z = effect->target[2] - effect->header.z;
    distance = sqrtf(delta.x * delta.x + delta.y * delta.y + delta.z * delta.z);
    step = effect->step * D_800BE9E4;
    /* A tracked target gets a short continuation after contact. */
    if (!effect->field78) {
        if (!effect->timer) {
            if (distance <= step) {
                if (effect->context) {
                    effect->timer = 30;
                    effect->context = 0;
                    effect->target[0] += delta.x * 500.0f;
                    effect->target[1] += delta.y * 500.0f;
                    effect->target[2] += delta.z * 500.0f;
                } else {
                    func_150E3514((u8 *)effect);
                    return;
                }
            }
        } else if ((effect->timer -= D_800BE9E4) <= 0) {
            func_150E3514((u8 *)effect);
            return;
        }
    }
    if (distance != 0.0f) {
        scale = step / distance;
        travel.x = scale * delta.x;
        travel.y = scale * delta.y;
        travel.z = scale * delta.z;
        next.x = old.x + travel.x;
        next.y = old.y + travel.y;
        next.z = old.z + travel.z;
    } else {
        next = *(vertex *)effect->target;
        travel = delta;
    }
    *(vertex *)&effect->header.x = next;
    effect->field4C += (D_800A1034 + func_150ADA68() * D_800A1038) * D_800A103C * D_800BE9A4;
    while (effect->field4C > 1.0f) {
        /* Sample along the segment and project the offset onto the ground. */
        fraction = func_150ADA68();
        start = *(vertex *)effect->soundPosition;
        angleOrMode = func_150ADA20();
        func_15143874(angleOrMode & 255, func_150ADA68() * 129.0f, &dx, &dz);
        probe.x = fraction * travel.x + old.x + dx;
        probe.y = fraction * travel.y + old.y + 200.0f;
        probe.z = fraction * travel.z + old.z + dz;
        /* IDO folds this jump and finishes all three coordinates before the copy. */
        goto copyProbe;
copyProbe:
        hit = probe;
        if (func_15046C80(&probe, 0, probe.y - 1000.0f, &effect->field54)) hit.y = effect->field54;
        direction.x = hit.x - start.x;
        direction.y = hit.y - start.y;
        direction.z = hit.z - start.z;
        if (func_15145128(&direction, &direction, &remaining, &inverse)) {
            distance = func_150ADA68() * D_800BE9A4;
            scale = 190.0f * distance;
            start.x += direction.x * scale;
            start.y += direction.y * scale;
            start.z += direction.z * scale;
            remaining -= scale;
        }
        packet.flags = 0;
        packet.distance = remaining;
        packet.destination = hit;
        packet.previous = hit;
        packet.origin = hit;
        packet.start = start;
        packet.direction = direction;
        packet.surface = *(SlotSurface *)effect->reserved58;
        packet.index = 0;
        packet.state = 0;
        packet.enabled = 1;
        packet.reserved = 0;
        if (effect->field71 == 2 || effect->field71 == 3) packet.owner = effect->field74;
        else packet.owner = 0;
        packet.context = effect->field6C;
        spread = func_150ADA68();
        fraction = func_150ADA68();
        sample = func_150ADA20();
        /* Retry the first emission mode until allocation succeeds. */
        angleOrMode = emitted || effect->field78 ? 2 : 1;
        if (func_151C229C(&start, NULL, NULL, NULL, 0, &packet, 190.0f, D_800A1040,
                          spread * 50.0f + 10.0f, fraction * 191.0f + 160.0f, 80.0f, sample % 176 + 80,
                          0, 0, 0, 0, 0, 0, 1, angleOrMode, effect->kind, 0.0f, 255, -1, 0, ((u8 *)effect)[12], ((u8 *)effect)[1])) {
            emitted = 1;
        }
        effect->field4C -= 1.0f;
    }
    if (effect->field78) return;
    effect->field50 += (56.0f + func_150ADA68() * 235.0f) * D_800A1044 * D_800BE9A4;
    while (effect->field50 > 1.0f) {
        /* Draw the effect ID, shade and scale in that order. */
        sample = func_150ADA20();
        shadeDraw = func_150ADA20();
        func_15103254((sample & 3) + 6, shadeDraw % 156 + 100, func_150ADA68() * 1548.0f + 1093.0f,
                      (vertex *)effect->soundPosition, 255, ((u8 *)effect)[12], ((u8 *)effect)[1]);
        effect->field50 -= 1.0f;
    }
}

/* Submit this actor's position and direction as object slot 25. */
void func_150E4010(u8 *actor) {
    u8 *extension;

    extension = actor + 0x110;
    if (*(s32 *)(actor + 0x1B4) != 0) {
        func_1505D1C4(*(f32 *)(extension + 0x30),
                      *(f32 *)(extension + 0x34),
                      *(f32 *)(extension + 0x38),
                      *(s32 *)(extension + 0xA4) | 0x60000,
                      -1,
                      (((u32)(func_150484A0(*(f32 *)(extension + 0x60),
                                            *(f32 *)(extension + 0x64)) *
                                D_800A1050) & 0xFFFF) - 0x4000) | 1,
                      0, 0);
    }
}

void func_150E411C(void *arg0) {
    func_151C3B0C(arg0, 0.352000028f, 0.701000035f, 0.566000044f, D_800A1054,
                  0xFF, 0xFF, 0xFF);
}

s32 func_150E4174(u8 *arg0) {
    *(f32 *) (arg0 + 0x2C) = *(f32 *) (arg0 + 0x4C) * D_800BE9A4 + *(f32 *) (arg0 + 0x2C);
    *(f32 *) (arg0 + 0x30) = *(f32 *) (arg0 + 0x54) * D_800BE9A4 + *(f32 *) (arg0 + 0x30);
    return 1;
}
