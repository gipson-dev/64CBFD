#include <ultra64.h>

#include "functions.h"
#include "variables.h"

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

typedef struct { u16 ids[9]; } RegionModels0;
extern RegionModels0 D_800960F0;

/* Mode 0 selects one of nine models and scales the smaller group separately. */
void func_1500C2F0(u8 *region, f32 density) {

    f32 lowerDistance;
    f32 reserved[2];
    struct171 tmp;
    f32 sample;
    RegionModels0 choices;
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
            /* Keep the model copy, height calculation and angle draw in
             * separate IDO blocks for the loop registers and clock delay slot. */
            goto selectModels;
selectModels:
            choices = D_800960F0;
            func_15008340((struct134 *)region, &tmp.unk30, &tmp.unk38, &tmp.unk4, &tmp.unk0);
            goto sampleHeight;
sampleHeight:
            span = tmp.unk4 - tmp.unk0;
            sample = EFFECT_SAMPLE();
            tmp.unk40 = tmp.unk34 = (sample * (1.0f / 65535.0f) * (span * 0.5f)) + (tmp.unk0 + (span * 0.25f));

            {
                f32 upperDistance = fabsf(tmp.unk40 - tmp.unk4);
                lowerDistance = fabsf(tmp.unk40 - tmp.unk0);
                span = lowerDistance < upperDistance ? lowerDistance : upperDistance;
            }
            sample = EFFECT_SAMPLE();
            tmp.unk54 = ((sample * (1.0f / 65535.0f) * 0.75f) + 0.25f) * span;

            goto sampleAngle;
sampleAngle:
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
