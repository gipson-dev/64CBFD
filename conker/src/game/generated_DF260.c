#include <ultra64.h>
#include <string.h>
#include "structs.h"
s32 func_1509BE40(s32, ...);

/* Non-matching placeholders for the text-only asm slice asm/DF260.s. */

// Handwritten two-block 64-bit word transform.
#pragma GLOBAL_ASM("asm/nonmatchings/generated_DF260/func_150B1DB0.s")

/* Update event-driven actor flags and the attached record's target scalar. */
void func_150B1E20(void *actor) {
    void *temp_v0;

    if (func_1509BE40(1, 0x4054, 6, 0x9000) != 0) {
        (*(s32 *)((char *)(actor) + 0x84)) = (s32) ((*(s32 *)((char *)(actor) + 0x84)) | 0x10000);
    } else {
        (*(s32 *)((char *)(actor) + 0x84)) = (s32) ((*(s32 *)((char *)(actor) + 0x84)) & 0xFFFEFFFF);
    }
    if ((func_1509BE40(1, 0x405C, 6, 0x9000) == 0) && (func_1509BE40(1, 0x405B, 6, 0x2000) != 0) && ((*(s32 *)((char *)(actor) + 0x2C)) != 0x40)) {
        temp_v0 = (void *)(*(s32 *)((char *)(actor) + 0x3D0));
        (*(f32 *)((char *)(temp_v0) + 0x17C)) = (f32) ((*(f32 *)((char *)(temp_v0) + 0x180)) + 10.0f);
    }
}

typedef struct {
    f32 x, y, z;
} PayloadVectorDF260;

typedef struct {
    PayloadVectorDF260 position;
    f32 scalar;
} RandomVectorPayloadDF260;

s32 func_150ADA20(void);
struct260 *func_15149130(s16, s8, s8, s8, u8, u8, struct37 *, u8, s32);

/* Copy the spawn vector and submit a randomized-lifetime payload. */
void func_150B1EE0(u8 *owner, PayloadVectorDF260 *position, s32 unused2, s32 unused3) {
    RandomVectorPayloadDF260 payload;
    u8 *record;
    u32 lifetime;

    payload.position = *position;
    payload.scalar = 0.0f;
    lifetime = func_150ADA20() % 133U + 69U;
    record = (u8 *)func_15149130((s16)lifetime,
        -1, 0x49, -1, 1, 0, (struct37 *)0x10, owner[0xC], owner[1]);
    if (record != NULL) {
        memcpy(record + 0x28, &payload, sizeof(payload));
    }
}

extern f32 D_800BE9A4;
f32 func_150ADA68(void);

typedef struct { f32 x, y, z; } RandomParticlePointDF260;

typedef struct {
    u32 flags00, zero04;
    s16 code08, lifetime;
    u32 zero0C, zero10;
    u8 rgba14[4], rgba18[4];
    u8 value1C, paletteIndex;
    s16 value1E, value20, value22;
    f32 scale, extentX, extentY;
    RandomParticlePointDF260 position, velocity, acceleration;
    f32 parameter;
    u32 flags58, reserved5C;
    u8 value60, value61, value62;
    s8 value63, value64, value65;
    u8 reserved66[2];
    s16 reserved68;
    u8 reserved6A[2];
    f32 reserved6C;
} RandomParticleDefinitionDF260;

typedef struct {
    u8 first, second, width, height;
    f32 offsetX, offsetY, depth;
} RandomParticleExtraDF260;

typedef struct {
    RandomParticlePointDF260 position;
    f32 accumulator;
} RandomParticleEmitterDF260;

typedef struct {
    struct260 header;
    u8 reserved24[4];
    RandomParticleEmitterDF260 emitter;
} RandomParticleRecordDF260;

void *func_15130280(RandomParticleDefinitionDF260 *, u8, void *, s32, u8, s32);

/* Accumulate the slot 73 emission rate and attach the extra packet to kind-one particles. */
void func_150B1F90(struct260 *record) {
    f32 value;
    RandomParticleDefinitionDF260 definition;
    RandomParticleExtraDF260 extra;
    register RandomParticleEmitterDF260 *emitter;
    u8 *effect;

    emitter = (RandomParticleEmitterDF260 *)((u8 *)record + 0x28);
    value = func_150ADA68();
    emitter->accumulator += (0.0786f + value * 0.0346f) * D_800BE9A4;
    if (emitter->accumulator > 1.0f) {
        u8 firstFlag;

        /* Reuse the sampled value's slot for the zero motion components. */
        value = 0.0f;
        extra.first = 0;
        extra.second = 0;
        extra.depth = 0.979401f;
        definition.paletteIndex = 0x6C;
        definition.code08 = 0x5103;
        definition.flags00 = 0x200005;
        definition.value1E = 80;
        definition.value20 = 3;
        definition.flags58 = 0x90DE07;
        definition.value60 = 8;
        definition.value61 = 6;
        definition.zero04 = 0;
        definition.zero0C = 0;
        definition.zero10 = 0;
        definition.value62 = 22;
        definition.value63 = -1;
        definition.value64 = -1;
        definition.value65 = 0;
        definition.value22 = 80;
        definition.rgba14[0] = 103;
        definition.rgba14[1] = 108;
        definition.rgba14[2] = 108;
        definition.rgba14[3] = 255;
        definition.rgba18[0] = 22;
        definition.rgba18[1] = 11;
        definition.rgba18[2] = 0;
        definition.value1C = 255;
        definition.scale = 1.016479f;
        definition.position = emitter->position;
        definition.velocity.x = value;
        definition.velocity.y = value;
        definition.velocity.z = value;
        definition.acceleration.x = value;
        definition.acceleration.y = value;
        definition.acceleration.z = value;
        do {
            extra.width = func_150ADA20() % 5U + 4;
            extra.height = func_150ADA20() % 5U + 4;
            extra.offsetX = func_150ADA68() * 27.0f;
            extra.offsetY = func_150ADA68() * 27.0f;
            definition.parameter = func_150ADA68() * 0.209f + 0.135f;
            definition.flags58 &= ~0xC0U;
            firstFlag = (func_150ADA20() & 1U) ? 0x80 : 0;
            definition.flags58 |= ((func_150ADA20() & 1U) ? 0x40 : 0) | firstFlag;
            definition.rgba18[3] = func_150ADA20() % 101U + 100;
            definition.lifetime = func_150ADA20() % 78U + 126;
            definition.extentX = definition.extentY = func_150ADA68() * 503.0f + 405.0f;
            effect = func_15130280(&definition, 1, 0, sizeof(extra), ((u8 *)record)[0xC], ((u8 *)record)[1]);
            if (effect != 0) {
                memcpy(effect + 0xA8, &extra, sizeof(extra));
            }
            emitter->accumulator -= 1.0f;
        } while (emitter->accumulator > 1.0f);
    }
}

/* Apply script-selected actor scalars and status flags. */
void func_150B2340(s32 actorAddress) {
    s32 enabled;
    s32 blocker;
    enabled = func_1509BE40(0, func_1509BE40(0, 0x2007, 0xB7) | 0x2000, 0xBC);
    blocker = func_1509BE40(0, 0x2000, 0xBB);
    if (func_1509BE40(0, 0x5043, 0x1A) != 0) {
        if (func_1509BE40(0, 0x5045, 0x1A) != 0) {
            ((struct108 *)actorAddress)->unk84 |= 0x4000;
        }
        ((struct108 *)actorAddress)->unk84 |= 0x400000;
        ((struct108 *)actorAddress)->unk190 = 0.0f;
    } else if (func_1509BE40(1, 0x4030, 6, 0x2000) != 0) {
        ((struct108 *)actorAddress)->unk190 = 235.0f;
    } else {
        ((struct108 *)actorAddress)->unk348 = 114.0f;
        ((struct108 *)actorAddress)->unk34C = 114.0f;
        ((struct108 *)actorAddress)->unk374 = 384.0f;
        ((struct108 *)actorAddress)->unk190 = 60.0f;
    }
    if (enabled != 0 && blocker != -1) {
        ((struct108 *)actorAddress)->unk5F0 |= 0x100;
    } else {
        ((struct108 *)actorAddress)->unk5F0 &= ~0x100;
    }
}
