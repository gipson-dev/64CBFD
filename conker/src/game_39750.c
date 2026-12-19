#include <ultra64.h>

#include "functions.h"
#include "variables.h"

/* Generated placeholder declarations. */
s32 func_1500C8D0();
s32 func_1500CE4C();
/* End generated placeholder declarations. */

void func_1500C2A0(void) {
    s32 i;

    for (i = 0; i < 233; i++) {
        D_800DC468[i] = 0;
    }

    D_800DC460 = 0;
    D_800DC464 = 0;
    D_800DC63C = 0;
}


/* Non-matching C placeholders for asm/nonmatchings/game_39750/func_1500C8D0.s. */
s32 func_1500C8D0() {
    return 0;
}
/* Non-matching C placeholders for asm/nonmatchings/game_39750/func_1500CE4C.s. */
s32 func_1500CE4C() {
    return 0;
}

void func_15008340(struct134 *, f32 *, f32 *, f32 *, f32 *);
void func_1510F800(s32);
void *func_15132A4C(void *, s32, s32, s32, u8, s32);

/* Preserve the clock-before-random order on native hosts. */
#if defined(__GNUC__)
static u32 effectSample(void) {
    u32 ticks = osGetCount();
    return (u16)(ticks * (u32)func_150ADA20());
}
#define EFFECT_SAMPLE() effectSample()
#else
#define EFFECT_SAMPLE() ((u16)(osGetCount() * (u32)func_150ADA20()))
#endif

/* Emit effects in the middle half of the sampled vertical interval. */
void func_1500D3AC(u8 *region, f32 density) {

    f32 lowerDistance;
    f32 reserved[2];
    struct171 tmp;
    f32 upperDistance;
    f32 sample;
    f32 span;
    f32 remaining;

    remaining = func_1514462C((struct134 *)region) * density * 2e-7f;

    if (remaining > 1.0f) {
        tmp.unk8 = 1.0f;
        tmp.unkC = 1.0f;
        tmp.unk24 = 1.0f;
        tmp.unk28 = 1.0f;
        tmp.unk2C = 1.0f;
        tmp.unk58 = 19776;
        tmp.unk5C = 300;
        tmp.unk60 = 0;
        *(u8 *)&tmp.unk68 = 255;
        tmp.unk69 = 14;
        tmp.unk6A = 0;
        tmp.unk6B = 0;
        tmp.unk6C = 0;
        tmp.unk6D = 0;
        tmp.unk6E = 0;
        tmp.unk6F = 0;
        tmp.unk70 = 2;
        tmp.unk72 = 0;
        tmp.unk74 = 0;
        tmp.unk78 = 0;
        tmp.unk7A = 1;
        tmp.unk7C = 0xFF;
        tmp.unk5E = 0x53;
        tmp.unk4C = 0.0f;

        do {
            func_15008340((struct134 *)region, &tmp.unk30, &tmp.unk38, &tmp.unk4, &tmp.unk0);
            span = tmp.unk4 - tmp.unk0;
            sample = EFFECT_SAMPLE();
            tmp.unk34 = tmp.unk40 = (sample * (1.0f / 65535.0f) * (span * 0.5f)) + (tmp.unk0 + (span * 0.25f));

            upperDistance = fabsf(tmp.unk40 - tmp.unk4);
            lowerDistance = fabsf(tmp.unk40 - tmp.unk0);

            span = lowerDistance < upperDistance ? lowerDistance : upperDistance;
            sample = EFFECT_SAMPLE();
            tmp.unk54 = ((sample * (1.0f / 65535.0f) * 0.75f) + 0.25f) * span;

            sample = EFFECT_SAMPLE();
            tmp.unk3C = ((sample * (1.0f / 65535.0f)) + (sample * (1.0f / 65535.0f))) * 3.1415927f;

            sample = EFFECT_SAMPLE();
            tmp.unk44 = (sample * (1.0f / 65535.0f) * 0.013f) + 0.00500000035f;

            sample = EFFECT_SAMPLE();
            tmp.unk18 = sample * (1.0f / 65535.0f) * 360.0f;

            sample = EFFECT_SAMPLE();
            tmp.unk1C = sample * (1.0f / 65535.0f) * 360.0f;

            sample = EFFECT_SAMPLE();
            tmp.unk20 = sample * (1.0f / 65535.0f) * 360.0f;

            sample = EFFECT_SAMPLE();
            tmp.unk48 = sample * (1.0f / 65535.0f) * 1.6f;

            sample = EFFECT_SAMPLE();
            tmp.unk50 = sample * (1.0f / 65535.0f) * 1.6f;

            sample = EFFECT_SAMPLE();
            tmp.unk10 = tmp.unk14 = (sample * (1.0f / 65535.0f) * 0.25f) + 1.0f;

            func_1510F800(0);
            tmp.unk64 = (s32)func_1510FD20(tmp.unk30, tmp.unk38);
            /* The first two floats are sampling bounds, outside the effect descriptor. */
            func_15132A4C(&tmp.unk8, 3, 0xFF, 0, 0xFF, 1);

        } while ((remaining -= 1.0f) > 1.0f);
    }
}

typedef struct { u16 ids[14]; } RegionModels;
extern RegionModels D_80096104;
/* Mode 4 chooses one of 14 region models and shrinks model 57. */
void func_1500D8C8(u8 *region, f32 density) {

    f32 lowerDistance;
    f32 reserved[2];
    struct171 tmp;
    f32 upperDistance;
    RegionModels choices;
    f32 sample;
    f32 span;
    f32 remaining;

    remaining = func_1514462C((struct134 *)region) * density * 2e-6f;

    if (remaining > 1.0f) {
        tmp.unk8 = 1.0f;
        tmp.unkC = 1.0f;
        tmp.unk24 = 1.0f;
        tmp.unk28 = 1.0f;
        tmp.unk2C = 1.0f;
        tmp.unk58 = 19776;
        tmp.unk5C = 300;
        tmp.unk60 = 0;
        *(u8 *)&tmp.unk68 = 255;
        tmp.unk69 = 14;
        tmp.unk6A = 0;
        tmp.unk6B = 0;
        tmp.unk6C = 0;
        tmp.unk6D = 0;
        tmp.unk6E = 0;
        tmp.unk6F = 0;
        tmp.unk70 = 2;
        tmp.unk72 = 0;
        tmp.unk74 = 0;
        tmp.unk78 = 0;
        tmp.unk7A = 1;
        tmp.unk7C = 0xFF;
        tmp.unk4C = 0.0f;

        do {
            choices = D_80096104;
            func_15008340((struct134 *)region, &tmp.unk30, &tmp.unk38, &tmp.unk4, &tmp.unk0);
            span = tmp.unk4 - tmp.unk0;
            sample = EFFECT_SAMPLE();
            tmp.unk34 = tmp.unk40 = (sample * (1.0f / 65535.0f) * (span * 0.5f)) + (tmp.unk0 + (span * 0.25f));

            upperDistance = fabsf(tmp.unk40 - tmp.unk4);
            lowerDistance = fabsf(tmp.unk40 - tmp.unk0);

            span = lowerDistance < upperDistance ? lowerDistance : upperDistance;
            sample = EFFECT_SAMPLE();
            tmp.unk54 = ((sample * (1.0f / 65535.0f) * 0.75f) + 0.25f) * span;

            sample = EFFECT_SAMPLE();
            tmp.unk3C = ((sample * (1.0f / 65535.0f)) + (sample * (1.0f / 65535.0f))) * 3.1415927f;

            sample = EFFECT_SAMPLE();
            tmp.unk44 = (sample * (1.0f / 65535.0f) * 0.013f) + 0.00500000035f;

            sample = EFFECT_SAMPLE();
            tmp.unk18 = sample * (1.0f / 65535.0f) * 360.0f;

            sample = EFFECT_SAMPLE();
            tmp.unk1C = sample * (1.0f / 65535.0f) * 360.0f;

            sample = EFFECT_SAMPLE();
            tmp.unk20 = sample * (1.0f / 65535.0f) * 360.0f;

            sample = EFFECT_SAMPLE();
            tmp.unk48 = sample * (1.0f / 65535.0f) * 1.6f;

            sample = EFFECT_SAMPLE();
            tmp.unk50 = sample * (1.0f / 65535.0f) * 1.6f;

#if defined(__GNUC__)
            {
                u32 ticks = osGetCount();
                tmp.unk5E = choices.ids[(ticks * (u32)func_150ADA20()) % 14U];
            }
#else
            tmp.unk5E = choices.ids[(osGetCount() * (u32)func_150ADA20()) % 14U];
#endif
            sample = EFFECT_SAMPLE();
            tmp.unk10 = tmp.unk14 = (sample * (1.0f / 65535.0f) * 0.25f) + 0.5f;
            if (57 == (u16)tmp.unk5E) {
                tmp.unk10 *= 0.35f;
                tmp.unk14 *= 0.35f;
            }

            func_1510F800(0);
            tmp.unk64 = (s32)func_1510FD20(tmp.unk30, tmp.unk38);
            /* The first two floats are sampling bounds, outside the effect descriptor. */
            func_15132A4C(&tmp.unk8, 3, 0xFF, 0, 0xFF, 1);

        } while ((remaining -= 1.0f) > 1.0f);
    }
}

#include "libc/string.h"
void *func_15130280(void *, u8, void *, s32, u8, s32);
/* Full products select integer ranges. The fractional draws only use the low half. */
#if defined(__GNUC__)
static u32 regionProduct(void) {
    u32 ticks = osGetCount();
    return ticks * (u32)func_150ADA20();
}
#define REGION_PRODUCT() regionProduct()
#else
#define REGION_PRODUCT() (osGetCount() * (u32)func_150ADA20())
#endif

typedef struct {
    u8 reserved[8];
    f32 bottom;
    f32 top;
    u8 pad20[0x4];
    f32 size;
    s8 unk28;
    s8 unk29;
    s8 variantX;
    s8 variantY;
    f32 width;
    f32 height;
    f32 scaleX;
    f32 scaleY;
    u8 pad3C[0x4];
    s32 descriptorFlags;
    s32 unk44;
    s16 type;
    s16 lifetime;
    s32 unk4C;
    s32 unk50;
    u8 unk54;
    u8 unk55;
    u8 unk56;
    u8 unk57;
    u8 unk58;
    u8 unk59;
    u8 unk5A;
    u8 unk5B;
    u8 unk5C;
    u8 unk5D;
    s16 unk5E;
    s16 unk60;
    s16 unk62;
    f32 unk64;
    f32 sizeX;
    f32 sizeY;
    f32 x;
    f32 y;
    f32 z;
    f32 velocityX;
    f32 velocityY;
    f32 velocityZ;
    f32 angle;
    f32 centerY;
    f32 rate;
    f32 radius;
    s32 flags;
    s32 leaf;
    s8 unkA0;
    s8 unkA1;
    s8 unkA2;
    s8 unkA3;
    s8 unkA4;
    s8 unkA5;
} RegionEffect5;
/* Mode 5 submits a descriptor and copies 28 bytes of per-child state on success. */
void func_1500DE88(u8 *region, f32 density) {
    f32 lower, upper, span, sample;
    RegionEffect5 tmp;
    f32 remaining;
    remaining = func_1514462C((struct134 *)region) * density * 2e-6f;
    if (remaining > 1.0f) {
        tmp.type = 20739;
        tmp.descriptorFlags = 0x200005;
        tmp.unk57 = 0xFF;
        tmp.unk5C = 0xFF;
        tmp.unk44 = 0;
        tmp.unk4C = 0;
        tmp.unk50 = 0;
        tmp.unk55 = 0;
        tmp.unk56 = 0;
        tmp.unk59 = 0;
        tmp.unk5A = 0;
        tmp.velocityX = 0.0f;
        tmp.velocityY = 0.0f;
        tmp.velocityZ = 0.0f;
        tmp.unk62 = 1;
        tmp.unk64 = 1.0f;
        tmp.lifetime = 300;
        tmp.unk5E = 1;
        tmp.unk60 = 0xFF;
        tmp.unkA0 = 8;
        tmp.unkA1 = 6;
        tmp.unkA2 = 23;
        tmp.unkA3 = -1;
        tmp.unkA4 = -1;
        tmp.unkA5 = 0;
        tmp.unk28 = 0;
        tmp.unk29 = 0;
        tmp.scaleX = 1.0f;
        tmp.scaleY = 1.0f;
        tmp.unk5D = 108;

        do {

            u8 *child;
            sample = EFFECT_SAMPLE();

            tmp.size = tmp.sizeX = tmp.sizeY = (sample * (1.0f / 65535.0f) * 600.0f) + 200.0f;

            tmp.unk5B = REGION_PRODUCT() % 0x47U + 0x32;
            tmp.variantX = REGION_PRODUCT() % 3U;
            tmp.variantY = REGION_PRODUCT() % 3U;

            sample = EFFECT_SAMPLE();
            tmp.width = ((sample * (1.0f / 65535.0f) * 0.15f) + 0.3f) * tmp.size;

            sample = EFFECT_SAMPLE();
            tmp.height = ((sample * (1.0f / 65535.0f) * 0.15f) + 0.3f) * tmp.size;

#if defined(__GNUC__)
            {
                s32 first = (func_150ADA20() & 1) ? 64 : 0;
                s32 second = (func_150ADA20() & 1) ? 128 : 0;
                tmp.flags = first | second | 0x82C000;
            }
#else
            tmp.flags = ((func_150ADA20() & 1) ? 64 : 0) | ((func_150ADA20() & 1) ? 128 : 0) | 0xC000 |
                        0x20000 | 0x800000;
#endif
            tmp.unk58 = (REGION_PRODUCT() % 0x38U) + 0x50;
            tmp.unk54 = (REGION_PRODUCT() % 0x2EU) + 0xB4;
            func_15008340((struct134 *)region, &tmp.x, &tmp.z, &tmp.top, &tmp.bottom);

            span = tmp.top - tmp.bottom;
            sample = EFFECT_SAMPLE();
            tmp.y = tmp.centerY = sample * (1.0f / 65535.0f) * (span * 0.5f) + (tmp.bottom + span * 0.25f);
            upper = fabsf(tmp.centerY - tmp.top);
            lower = fabsf(tmp.centerY - tmp.bottom);
            span = lower < upper ? lower : upper;
            sample = EFFECT_SAMPLE();
            tmp.radius = (sample * (1.0f / 65535.0f) * 0.75f + 0.25f) * span;
            sample = EFFECT_SAMPLE();
            tmp.angle = (sample * (1.0f / 65535.0f) + sample * (1.0f / 65535.0f)) * 3.1415927f;
            sample = EFFECT_SAMPLE();
            tmp.rate = sample * (1.0f / 65535.0f) * 0.0100000007f + 0.002f;
            func_1510F800(0);
            tmp.leaf = (s32)func_1510FD20(tmp.x, tmp.z);
            child = func_15130280(&tmp.descriptorFlags, 2, NULL, 28, 255, 1);
            if (child)
                memcpy(child + 168, &tmp.size, 28);
        } while ((remaining -= 1.0f) > 1.0f);
    }
}

typedef struct { u16 ids[9]; } RegionModels0;
extern RegionModels0 D_800960F0;

/* Mode 0 selects one of nine models and scales the smaller group separately. */
void func_1500C2F0(u8 *region, f32 density) {

    f32 lowerDistance;
    f32 reserved[2];
    struct171 tmp;
    f32 upperDistance;
    RegionModels0 choices;
    f32 sample;
    f32 span;
    f32 remaining;

    remaining = func_1514462C((struct134 *)region) * density * 2e-6f;

    if (remaining > 1.0f) {
        tmp.unk8 = 1.0f;
        tmp.unkC = 1.0f;
        tmp.unk24 = 1.0f;
        tmp.unk28 = 1.0f;
        tmp.unk2C = 1.0f;
        tmp.unk58 = 23872;
        tmp.unk5C = 300;
        tmp.unk60 = 0;
        *(u8 *)&tmp.unk68 = 255;
        tmp.unk69 = 14;
        tmp.unk6A = 0;
        tmp.unk6B = 0;
        tmp.unk6C = 0;
        tmp.unk6D = 0;
        tmp.unk6E = 0;
        tmp.unk6F = 0;
        tmp.unk70 = 2;
        tmp.unk72 = 0;
        tmp.unk74 = 0;
        tmp.unk78 = 0;
        tmp.unk7A = 1;
        tmp.unk7C = 0xFF;
        tmp.unk4C = 0.0f;

        do {
            u16 model;
            choices = D_800960F0;
            func_15008340((struct134 *)region, &tmp.unk30, &tmp.unk38, &tmp.unk4, &tmp.unk0);
            span = tmp.unk4 - tmp.unk0;
            sample = EFFECT_SAMPLE();
            tmp.unk34 = tmp.unk40 = (sample * (1.0f / 65535.0f) * (span * 0.5f)) + (tmp.unk0 + (span * 0.25f));

            upperDistance = fabsf(tmp.unk40 - tmp.unk4);
            lowerDistance = fabsf(tmp.unk40 - tmp.unk0);

            span = lowerDistance < upperDistance ? lowerDistance : upperDistance;
            sample = EFFECT_SAMPLE();
            tmp.unk54 = ((sample * (1.0f / 65535.0f) * 0.75f) + 0.25f) * span;

            sample = EFFECT_SAMPLE();
            tmp.unk3C = ((sample * (1.0f / 65535.0f)) + (sample * (1.0f / 65535.0f))) * 3.1415927f;

            sample = EFFECT_SAMPLE();
            tmp.unk44 = (sample * (1.0f / 65535.0f) * 0.013f) + 0.00500000035f;

            sample = EFFECT_SAMPLE();
            tmp.unk18 = sample * (1.0f / 65535.0f) * 360.0f;

            sample = EFFECT_SAMPLE();
            tmp.unk1C = sample * (1.0f / 65535.0f) * 360.0f;

            sample = EFFECT_SAMPLE();
            tmp.unk20 = sample * (1.0f / 65535.0f) * 360.0f;

            sample = EFFECT_SAMPLE();
            tmp.unk48 = sample * (1.0f / 65535.0f) * 1.6f;

            sample = EFFECT_SAMPLE();
            tmp.unk50 = sample * (1.0f / 65535.0f) * 1.6f;

            model = choices.ids[REGION_PRODUCT() % 9U];
            tmp.unk5E = model;
            if (model == 75 || model == 72 || model == 78 ||
                model == 79 || model == 80 || model == 81) {
                sample = EFFECT_SAMPLE();
                tmp.unk10 = tmp.unk14 = sample * (1.0f / 65535.0f) * 0.25f + 0.5f;
            } else {
                sample = EFFECT_SAMPLE();
                tmp.unk10 = tmp.unk14 = sample * (1.0f / 65535.0f) * 0.25f + 1.0f;
            }
            func_1510F800(0);
            tmp.unk64 = (s32)func_1510FD20(tmp.unk30, tmp.unk38);
            /* The first two floats are sampling bounds, outside the effect descriptor. */
            func_15132A4C(&tmp.unk8, 3, 0xFF, 0, 0xFF, 1);

        } while ((remaining -= 1.0f) > 1.0f);
    }
}

#undef REGION_PRODUCT
#undef EFFECT_SAMPLE
