#include <ultra64.h>

#include "functions.h"
#include "variables.h"

/* Generated placeholder declarations. */
s32 func_1500C2F0();
s32 func_1500C8D0();
s32 func_1500CE4C();
s32 func_1500DE88();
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


/* Non-matching C placeholders for asm/nonmatchings/game_39750/func_1500C2F0.s. */
s32 func_1500C2F0() {
    return 0;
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

#undef EFFECT_SAMPLE


/* Non-matching C placeholders for asm/nonmatchings/game_39750/func_1500DE88.s. */
s32 func_1500DE88() {
    return 0;
}
// NON-MATCHING: not a bad start..
// void func_1500DE88(s32 arg0, f32 arg1) {
//
//     f32 temp_f0;    // tmp
//     f32 phi_f10;    // tmp
//     f32 temp_f12;   // another tmp
//     f32 temp_f22;   // D_800961B4
//     f32 temp_f28;   // D_800961B0
//     f32 temp_f30;   // D_800961AC
//     struct21 *temp_v0;    // dummy struct
//     s32 phi_v1;
//     struct170 tmp;
//
//
//     f32 phi_f24 = func_1514462C(arg0) * arg1 * D_800961A8;
//
//     if (phi_f24 > 1.0f) {
//         tmp.unk48 = 20739;
//         tmp.unk40 = 0x200005;
//         tmp.unk57 = 0xFF;
//         tmp.unk5C = 0xFF;
//         tmp.unk44 = 0.0f;
//         tmp.unk4C = 0.0f;
//         tmp.unk50 = 0.0f;
//         tmp.unk55 = 0;
//         tmp.unk56 = 0;
//         tmp.unk59 = 0;
//         tmp.unk5A = 0;
//         tmp.unk7C = 0.0f;
//         tmp.unk80 = 0.0f;
//         tmp.unk84 = 0.0f;
//         tmp.unk62 = 1;
//         tmp.unk64 = 1.0f;
//         tmp.unk4A = 300;
//         tmp.unk5E = 1;
//         tmp.unk60 = 0xFF;
//         tmp.unkA0 = 8;
//         tmp.unkA1 = 6;
//         tmp.unkA2 = 23;
//         tmp.unkA3 = -1;
//         tmp.unkA4 = -1;
//         tmp.unkA5 = 0;
//         tmp.unk28 = 0;
//         tmp.unk29 = 0;
//         tmp.unk34 = 1.0f;
//         tmp.unk38 = 1.0f;
//         tmp.unk5D = 108;
//
//         temp_f30 = D_800961AC;
//         temp_f28 = D_800961B0;
//         temp_f22 = D_800961B4;
//
//         do {
//             phi_f10 = (u16) (osGetCount() * func_150ADA20()) ;
//
//             tmp.unk68 = tmp.unk6C = tmp.unk24 = (phi_f10 * temp_f22 * 600.0f) + 200.0f;
//
//             tmp.unk5B = (osGetCount() * func_150ADA20()) % 0x47U + 0x32;
//             tmp.unk2A = (osGetCount() * func_150ADA20()) % 3U;
//             tmp.unk2B = (osGetCount() * func_150ADA20()) % 3U;
//
//             phi_f10 = (u16) (osGetCount() * func_150ADA20());
//             tmp.unk2C = ((phi_f10 * temp_f22 * temp_f28) + temp_f30) * tmp.unk24;
//
//             phi_f10 = (u16) (osGetCount() * func_150ADA20());
//             tmp.unk30 = ((phi_f10 * temp_f22 * temp_f28) + temp_f30) * tmp.unk24;
//
//             if ((func_150ADA20() & 1) != 0) {
//                 tmp.unk0 = 0x40;
//             } else {
//                 tmp.unk0 = 0;
//             }
//
//             if ((func_150ADA20() & 1) != 0) {
//                 phi_v1 = 0x80;
//             } else {
//                 phi_v1 = 0;
//             }
//             tmp.unk98 = phi_v1 | tmp.unk0 | 0xC000 | 0x20000 | 0x800000;
//             tmp.unk58 = ((osGetCount() * func_150ADA20()) % 0x38U) + 0x50;
//             tmp.unk54 = ((osGetCount() * func_150ADA20()) % 0x2EU) + 0xB4;
//             func_15008340(arg0, &tmp.unk70, &tmp.unk78, &tmp.unk1C, &tmp.unk18);
//
//             phi_f10 = (u16) (osGetCount() * func_150ADA20());
//
//             temp_f0 = tmp.unk1C - tmp.unk18;
//             tmp.unk8C = (phi_f10 * temp_f22 * (temp_f0 * 0.5f)) + (tmp.unk18 + (temp_f0 * 0.25f));
//             tmp.unk74 = fabsf(tmp.unk8C - tmp.unk1C);
//             temp_f0 = fabsf(tmp.unk74 - tmp.unk18);
//             if (tmp.unk74 < temp_f0) {
//                 temp_f0 = tmp.unk74;
//             }
//
//             phi_f10 = (u16) (osGetCount() * func_150ADA20());
//             tmp.unk94 = ((phi_f10 * temp_f22 * 0.75f) + 0.25f) * span;
//
//             phi_f10 = (u16) (osGetCount() * func_150ADA20());
//             temp_f0 = phi_f10 * temp_f22;
//             tmp.unk88 = (temp_f0 + temp_f0) * D_800961B8;
//
//             phi_f10 = (u16) (osGetCount() * func_150ADA20());
//             tmp.unk90 = (phi_f10 * temp_f22 * D_800961BC) + D_800961C0;
//             func_1510F800(0);
//             tmp.unk9C = func_1510FD20(tmp.unk70, tmp.unk78);
//             temp_v0 = func_15130280(&tmp.unk40, 2, 0, 28, 255, 1);
//             if (temp_v0 != NULL) {
//                 memcpy(&temp_v0->unkA8, &tmp.unk24, 28); // memcpy  temp_v0->A8 ?
//             }
//             phi_f24 -= 1.0f;
//         }
//         while (phi_f24 > 1.0f);
//     }
// }
