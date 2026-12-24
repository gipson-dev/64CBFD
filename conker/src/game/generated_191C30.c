#include <ultra64.h>
#include <string.h>
#include "game/effect_preset.h"
f32 func_15165BB0(u8 *, f32 *, f32, f32, f32);

/* Non-matching placeholders for the text-only asm slice asm/191C30.s. */

extern u8 D_800DCDE0[];

extern struct108 *D_800DBFF0;
void *func_15167A68(s32, s32, s32, s32, u8, u8);

struct Effect15164780 {
    u8 header[0x10];
    u8 descriptor[0x38];
    f32 values[6];
    u8 enabled[6];
    u8 pad66[2];
};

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

typedef struct {
    struct17 channels[4];
    f32 firstScale;
    f32 interval;
    f32 secondScale;
} EffectProfile15165628;

extern f32 D_800A6B58, D_800A6B5C, D_800A6B60, D_800A6B64;
extern f32 D_800A6B68, D_800A6B6C, D_800A6B70, D_800A6B74;
extern f32 D_800A6B78, D_800A6B7C, D_800A6B80, D_800A6B84;
extern f32 D_800A6B88, D_800A6B8C, D_800A6B90, D_800A6B94;
extern f32 D_800A6B98, D_800A6B9C, D_800A6BA0, D_800A6BA4;
extern f32 D_800A6BA8, D_800A6BAC, D_800A6BB0, D_800A6BB4;
extern f32 D_800A6BB8, D_800A6BBC, D_800A6BC0, D_800A6BC4;
extern f32 D_800A6BC8, D_800A6BCC, D_800A6BD0, D_800A6BD4;
extern f32 D_800A6BD8, D_800A6BDC, D_800A6BE0, D_800A6BE4;
extern f32 D_800A6BE8, D_800A6BEC, D_800A6BF0, D_800A6BF4;
extern f32 D_800A6BF8, D_800A6BFC, D_800A6C00, D_800A6C04;
extern f32 D_800A6C08, D_800A6C0C, D_800A6C10, D_800A6C14;
extern f32 D_800A6C18, D_800A6C1C, D_800A6C20, D_800A6C24;
extern f32 D_800A6C28, D_800A6C2C, D_800A6C30, D_800A6C34;
extern f32 D_800A6C38, D_800A6C3C, D_800A6C40, D_800A6C44;
extern f32 D_800A6C48, D_800A6C4C, D_800A6C50, D_800A6C54;
extern f32 D_800A6C58, D_800A6C5C, D_800A6C60;

Effect15164780 *func_15165628(EffectProfile15165628 *, u8, s8, s32, u8, s32);

/* Presets 5 and 6 append the caller's position and distance parameters. */
Effect15164780 *func_15164F0C(u8 kind, u8 view, const EffectRange *range, u8 slot, s32 row) {
    switch (kind) {
    case 7: {
        EffectProfile15165628 profile;

        profile.channels[0].unk0 = 8.0f;
        profile.channels[0].unk4 = 12.0f;
        profile.channels[0].unk8 = 9.0f;
        profile.channels[1].unk0 = 0.5f;
        profile.channels[1].unk4 = D_800A6B58;
        profile.channels[1].unk8 = D_800A6B5C;
        profile.channels[2].unk0 = D_800A6B60;
        profile.channels[2].unk4 = D_800A6B64;
        profile.channels[2].unk8 = D_800A6B68;
        profile.channels[3].unk0 = D_800A6B6C;
        profile.channels[3].unk4 = D_800A6B70;
        profile.channels[3].unk8 = D_800A6B74;
        profile.firstScale = 4.0f;
        profile.interval = 10.0f;
        profile.secondScale = 16.0f;
        return func_15165628(&profile, view, -1, 0, slot, row);
    }
    case 0: {
        EffectProfile15165628 profile;

        profile.channels[0].unk0 = 10.0f;
        profile.channels[0].unk4 = 4.0f;
        profile.channels[0].unk8 = 7.0f;
        profile.channels[1].unk0 = D_800A6B78;
        profile.channels[1].unk4 = D_800A6B7C;
        profile.channels[1].unk8 = D_800A6B80;
        profile.channels[2].unk0 = D_800A6B84;
        profile.channels[2].unk4 = D_800A6B88;
        profile.channels[2].unk8 = D_800A6B8C;
        profile.channels[3].unk0 = D_800A6B90;
        profile.channels[3].unk4 = D_800A6B94;
        profile.channels[3].unk8 = D_800A6B98;
        profile.firstScale = 6.0f;
        profile.interval = 17.0f;
        profile.secondScale = 48.0f;
        return func_15165628(&profile, view, -1, 0, slot, row);
    }
    case 1: {
        EffectProfile15165628 profile;

        profile.channels[0].unk0 = 20.0f;
        profile.channels[0].unk4 = 19.0f;
        profile.channels[0].unk8 = 53.0f;
        profile.channels[1].unk0 = 0.0f;
        profile.channels[1].unk4 = 0.0f;
        profile.channels[1].unk8 = D_800A6B9C;
        profile.channels[2].unk0 = D_800A6BA0;
        profile.channels[2].unk4 = D_800A6BA4;
        profile.channels[2].unk8 = D_800A6BA8;
        profile.channels[3].unk0 = 0.0f;
        profile.channels[3].unk4 = 0.0f;
        profile.channels[3].unk8 = D_800A6BAC;
        profile.firstScale = 3.0f;
        profile.interval = 5.0f;
        profile.secondScale = 30.0f;
        return func_15165628(&profile, view, -1, 0, slot, row);
    }
    case 2: {
        EffectProfile15165628 profile;

        profile.channels[0].unk0 = 10.0f;
        profile.channels[0].unk4 = 7.0f;
        profile.channels[0].unk8 = 6.0f;
        profile.channels[1].unk0 = D_800A6BB0;
        profile.channels[1].unk4 = D_800A6BB4;
        profile.channels[1].unk8 = D_800A6BB8;
        profile.channels[2].unk0 = D_800A6BBC;
        profile.channels[2].unk4 = D_800A6BC0;
        profile.channels[2].unk8 = D_800A6BC4;
        profile.channels[3].unk0 = D_800A6BC8;
        profile.channels[3].unk4 = D_800A6BCC;
        profile.channels[3].unk8 = D_800A6BD0;
        profile.firstScale = 2.0f;
        profile.interval = 27.0f;
        profile.secondScale = 15.0f;
        return func_15165628(&profile, view, -1, 0, slot, row);
    }
    case 3: {
        EffectProfile15165628 profile;

        profile.channels[0].unk0 = 7.0f;
        profile.channels[0].unk4 = 11.0f;
        profile.channels[0].unk8 = 5.0f;
        profile.channels[1].unk0 = D_800A6BD4;
        profile.channels[1].unk4 = D_800A6BD8;
        profile.channels[1].unk8 = D_800A6BDC;
        profile.channels[2].unk0 = D_800A6BE0;
        profile.channels[2].unk4 = D_800A6BE4;
        profile.channels[2].unk8 = D_800A6BE8;
        profile.channels[3].unk0 = D_800A6BEC;
        profile.channels[3].unk4 = D_800A6BF0;
        profile.channels[3].unk8 = D_800A6BF4;
        profile.firstScale = 5.0f;
        profile.interval = 15.0f;
        profile.secondScale = 12.0f;
        return func_15165628(&profile, view, -1, 0, slot, row);
    }
    case 4: {
        EffectProfile15165628 profile;

        profile.channels[0].unk0 = 8.0f;
        profile.channels[0].unk4 = 17.0f;
        profile.channels[0].unk8 = 4.0f;
        profile.channels[1].unk0 = D_800A6BF8;
        profile.channels[1].unk4 = D_800A6BFC;
        profile.channels[1].unk8 = D_800A6C00;
        profile.channels[2].unk0 = D_800A6C04;
        profile.channels[2].unk4 = D_800A6C08;
        profile.channels[2].unk8 = D_800A6C0C;
        profile.channels[3].unk0 = D_800A6C10;
        profile.channels[3].unk4 = D_800A6C14;
        profile.channels[3].unk8 = D_800A6C18;
        profile.firstScale = 5.0f;
        profile.interval = 3.0f;
        profile.secondScale = 45.0f;
        return func_15165628(&profile, view, 0, 0, slot, row);
    }
    case 5: {
        EffectProfile15165628 profile;
        Effect15164780 *effect;

        profile.channels[0].unk0 = 15.0f;
        profile.channels[0].unk4 = 10.0f;
        profile.channels[0].unk8 = 19.0f;
        profile.channels[1].unk0 = D_800A6C1C;
        profile.channels[1].unk4 = D_800A6C20;
        profile.channels[1].unk8 = D_800A6C24;
        profile.channels[2].unk0 = D_800A6C28;
        profile.channels[2].unk4 = D_800A6C2C;
        profile.channels[2].unk8 = D_800A6C30;
        profile.channels[3].unk0 = D_800A6C34;
        profile.channels[3].unk4 = D_800A6C38;
        profile.channels[3].unk8 = D_800A6C3C;
        profile.firstScale = 5.0f;
        profile.interval = 5.0f;
        profile.secondScale = 25.0f;
        effect = func_15165628(&profile, view, 1, sizeof(*range), slot, row);
        if (effect != NULL) {
            memcpy((u8 *)effect + 0x108, range, sizeof(*range));
        }
        return effect;
    }
    case 6: {
        EffectProfile15165628 profile;
        Effect15164780 *effect;

        profile.channels[0].unk0 = 15.0f;
        profile.channels[0].unk4 = 10.0f;
        profile.channels[0].unk8 = 19.0f;
        profile.channels[1].unk0 = D_800A6C40;
        profile.channels[1].unk4 = D_800A6C44;
        profile.channels[1].unk8 = D_800A6C48;
        profile.channels[2].unk0 = D_800A6C4C;
        profile.channels[2].unk4 = D_800A6C50;
        profile.channels[2].unk8 = D_800A6C54;
        profile.channels[3].unk0 = D_800A6C58;
        profile.channels[3].unk4 = D_800A6C5C;
        profile.channels[3].unk8 = D_800A6C60;
        profile.firstScale = 5.0f;
        profile.interval = 5.0f;
        profile.secondScale = 25.0f;
        effect = func_15165628(&profile, view, 1, sizeof(*range), slot, row);
        if (effect != NULL) {
            memcpy((u8 *)effect + 0x108, range, sizeof(*range));
        }
        return effect;
    }
    }
}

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
