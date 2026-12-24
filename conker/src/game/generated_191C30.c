#include <ultra64.h>
#include <string.h>
#include "structs.h"
f32 func_15165BB0(u8 *, f32 *, f32, f32, f32);

/* Non-matching placeholders for the text-only asm slice asm/191C30.s. */

extern u8 D_800DCDE0[];

extern struct108 *D_800DBFF0;
void *func_15167A68(s32, s32, s32, s32, u8, u8);

typedef struct {
    u8 header[0x10];
    u8 descriptor[0x38];
    f32 values[6];
    u8 enabled[6];
    u8 pad66[2];
} Effect15164780;

/* Reserve the caller's trailing data after the six-channel effect header. */
Effect15164780 *func_15164780(u8 *descriptor, s32 extra, u8 slot, s32 row) {
    Effect15164780 *effect;
    struct108 *view = descriptor[6] + D_800DBFF0;

    if (view->unk3D0 != NULL && view->unk3D0->unk31C != NULL && view->unk3D0->unk31C->unk198 != 0) {
        return NULL;
    }
    effect = func_15167A68(0x39, row, extra + 0x68, 1, slot, 1);
    if (effect == NULL) {
        return NULL;
    }
    memcpy(effect->descriptor, descriptor, 0x38);
    effect->enabled[0] = 1;
    effect->enabled[1] = 1;
    effect->enabled[2] = 1;
    effect->enabled[3] = 1;
    effect->enabled[4] = 1;
    effect->enabled[5] = 1;
    effect->values[0] = 0.0f;
    effect->values[1] = 0.0f;
    effect->values[2] = 0.0f;
    effect->values[3] = 0.0f;
    effect->values[4] = 0.0f;
    effect->values[5] = 0.0f;
    return effect;
}

void func_15164888(u8 *arg0) {
    arg0[0x10] |= 2;
}

#pragma GLOBAL_ASM("asm/nonmatchings/generated_191C30/func_1516489C.s")

void func_15164EE4(void) {
    bzero(D_800DCDE0, 0x60);
}

#pragma GLOBAL_ASM("asm/nonmatchings/generated_191C30/func_15164F0C.s")

typedef struct {
    struct17 channels[4];
    f32 firstScale;
    f32 interval;
    f32 secondScale;
} EffectProfile15165628;

typedef struct {
    struct17 first[4];
    struct17 second[4];
    EffectProfile15165628 original;
    f32 elapsed;
} EffectData15165628;

typedef struct {
    u8 flags;
    u8 phase;
    s8 mode;
    u8 pad3; /* Retail leaves the two padding bytes untouched. */
    s16 duration;
    u8 view;
    u8 pad7;
    f32 values[12];
} EffectDescriptor15165628;

/* Build the two scaled sets for the preset and keep the original values.
 * The second set exchanges the two channels in each pair. */
Effect15164780 *func_15165628(EffectProfile15165628 *profile, u8 view, s8 mode,
                              s32 extra, u8 slot, s32 row) {
    EffectDescriptor15165628 descriptor;
    EffectData15165628 data;
    f32 first;
    f32 second;
    Effect15164780 *effect;

    if (!profile->firstScale || !profile->secondScale) {
        return NULL;
    }
    first = 1.0f / profile->firstScale;
    second = 1.0f / profile->secondScale;
    descriptor.flags = 4;
    descriptor.phase = 0;
    descriptor.duration = 300;
    descriptor.view = view;
    descriptor.mode = mode;
    descriptor.values[0] = 0.0f;
    descriptor.values[1] = 0.0f;
    descriptor.values[2] = 0.0f;
    descriptor.values[3] = 0.0f;
    descriptor.values[4] = 0.0f;
    descriptor.values[5] = 0.0f;
    descriptor.values[6] = 0.0f;
    descriptor.values[7] = 0.0f;
    descriptor.values[8] = 0.0f;
    descriptor.values[9] = 0.0f;
    descriptor.values[10] = 0.0f;
    descriptor.values[11] = 0.0f;

#define SCALE_CHANNEL(dst, src, factor) do { \
    (dst).unk0 = (src).unk0 * (factor); \
    (dst).unk4 = (src).unk4 * (factor); \
    (dst).unk8 = (src).unk8 * (factor); \
} while (0)
    SCALE_CHANNEL(data.first[0], profile->channels[0], first);
    SCALE_CHANNEL(data.first[1], profile->channels[1], first);
    SCALE_CHANNEL(data.first[2], profile->channels[2], first);
    SCALE_CHANNEL(data.first[3], profile->channels[3], first);
    SCALE_CHANNEL(data.second[1], profile->channels[0], second);
    SCALE_CHANNEL(data.second[0], profile->channels[1], second);
    SCALE_CHANNEL(data.second[3], profile->channels[2], second);
    SCALE_CHANNEL(data.second[2], profile->channels[3], second);
#undef SCALE_CHANNEL

    data.original.channels[0] = profile->channels[0];
    data.original.channels[1] = profile->channels[1];
    data.original.channels[2] = profile->channels[2];
    data.original.channels[3] = profile->channels[3];
    data.original.firstScale = profile->firstScale;
    data.original.interval = profile->interval;
    data.original.secondScale = profile->secondScale;
    data.elapsed = 0.0f;

    effect = func_15164780((u8 *)&descriptor, extra + sizeof(data), slot, row);
    if (effect != NULL) {
        memcpy(effect + 1, &data, sizeof(data));
    }
    return effect;
}

#pragma GLOBAL_ASM("asm/nonmatchings/generated_191C30/func_151658DC.s")

/* Forward the stored position, range and falloff to the distance evaluator. */
f32 func_15165B80(u8 *record) {
    return func_15165BB0(record, (f32 *)(record + 0x108), *(f32 *)(record + 0x114),
                         *(f32 *)(record + 0x118), *(f32 *)(record + 0x11C));
}

f32 *func_15144B34(s32);
f32 func_15143E64(f32 *);

/* Fade linearly outside the inner radius, clamping only beyond the range. */
f32 func_15165BB0(u8 *record, f32 *position, f32 radius, f32 range, f32 falloff) {
    f32 *origin;
    f32 delta[3];
    f32 distance;
    f32 result;

    origin = func_15144B34(record[0x16]);
    delta[0] = position[0] - origin[0];
    delta[1] = position[1] - origin[1];
    delta[2] = position[2] - origin[2];
    distance = func_15143E64(delta);
    if (distance < radius) {
        result = 1.0f;
    } else if (distance > radius + range) {
        result = 0.0f;
    } else {
        result = 1.0f - (distance - radius) * falloff;
    }
    return result;
}
