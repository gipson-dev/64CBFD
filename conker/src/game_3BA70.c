#include <ultra64.h>

#include "functions.h"
#include "variables.h"

void func_15008E10(s32 source);

extern u8 D_800DCA20, D_800DCA28;
extern f32 D_800DCA24, D_800DCA2C;

/* Generated placeholder declarations. */
void func_1500E5C0(void);
void func_1500E738(void);
void func_1500E8C0(void);
/* End generated placeholder declarations. */

void func_15012470(void);
extern void *D_800D9894;
extern void *D_800D98D0[4];
extern u8 *D_80088870;

/* Reset the game session counters, records, and related state.
 * Separate counters let IDO unroll both byte clears in the retail order.
 */
void func_1500E5C0(void) {
    s32 i;
    s32 j;

    func_15012470();
    func_15008A10();
    func_15012770();
    for (i = 0; i < 20; i++) {
        D_800E0950[i] = 0;
    }
    D_800D9921 = 0;
    D_800D9920 = 0;
    D_800D9928 = 0;
    D_800D9938 = 0;
    D_800D9929 = 0;
    D_800D9939 = 0;
    for (j = 0; j < 12; j++) {
        D_800D992A[j] = 0;
        D_800D993A[j] = 0;
    }
    D_800D9890 = 0;
    D_800D9894 = NULL;
    D_800D98D0[0] = NULL;
    /* IDO folds this jump and schedules the scalar clear before the slot stores. */
    goto clearRemainingSlots;
clearRemainingSlots:
    D_800D98D0[1] = NULL;
    D_800D98D0[2] = NULL;
    D_800D98D0[3] = NULL;
    D_80088870 = NULL;
    bzero(D_800BE500, 5);
    D_800D9950[2] = 0;
    /* IDO folds this jump and preserves the retail instruction order. */
    goto clearSessionFlags;
clearSessionFlags:
    D_800D9950[1] = 0;
    D_800D9950[0] = 0;
    D_80088980 = 0;
    D_800D9AA0[0] = NULL;
    D_800D9AA0[1] = NULL;
    D_800D9AA0[2] = NULL;
    D_800BE4F0 = NULL;
    D_80088B40 = 0;
}

void func_1500E70C(s32 arg0) {
    if (arg0 == 0x2B) {
        func_15011C70();
    }
}

/* Set the view scaling selectors and factors from the active configuration. */
void func_1500E738(void) {
    switch (D_80082FA0) {
        case 0: D_800DCA20 = 0; D_800DCA24 = 1.0f; break;
        case 1: D_800DCA20 = 1; D_800DCA24 = 0.5f; break;
        case 2: case 3: D_800DCA20 = 2; D_800DCA24 = 0.25f; break;
    }
    switch (D_8008FD8C) {
        case 2: D_800DCA28 = 1; D_800DCA2C = 0.5f; break;
        case 3: case 4: D_800DCA28 = 2; D_800DCA2C = 0.25f; break;
        case 5: case 6: case 7: case 8: D_800DCA28 = 3; D_800DCA2C = 0.125f; break;
        case 9: case 10: case 11: case 12: case 13: case 14: case 15: case 16:
            D_800DCA28 = 4; D_800DCA2C = 0.0625f; break;
        case 1: default: D_800DCA28 = 0; D_800DCA2C = 1.0f; break;
    }
}

void func_1500E890(void) {
    func_15008E00();
    func_15008E10(0);
    func_15008E10(1);
}

/* The copy provider reads this aligned descriptor through memcpy only. */
typedef struct {
    u8 retained00[0x08];
    f32 positionX;
    f32 positionY;
    f32 positionZ;
    f32 velocityX;
    f32 velocityY;
    f32 velocityZ;
    u8 retained20[0x30];
} MotionEffectDescriptor15189900;

typedef struct {
    u16 field00;
    u16 field02;
    s16 field04;
    u16 field06;
    f32 positionX;
    f32 positionY;
    f32 positionZ;
    f32 velocityX;
    f32 velocityY;
    f32 velocityZ;
    f32 field20;
    f32 field24;
    f32 field28;
    f32 field2C;
    f32 field30;
    f32 field34;
    s16 field38;
    s16 field3A;
    f32 field3C;
    f32 field40;
    s16 field44;
    s16 field46;
    s32 field48;
    s32 field4C;
} StartupMotionFields1500E8C0;

void func_15189900(MotionEffectDescriptor15189900 *, u8);

/* Stage both startup channels, submit the motion preset and start its sound. */
void func_1500E8C0(void) {
    func_15195AA8(D_800B0E00[0], D_800902E8, 0, -1, 0, 0, 0, -6);
    func_15195AA8(D_800B0E04, D_800902E8, 0, -1, 0, 1, 0, -6);

    {
        StartupMotionFields1500E8C0 preset;
        s32 soundPosition;

        preset.field28 = D_80096210;
        preset.field30 = 5.0f;
        preset.field34 = 6.0f;
        preset.field20 = 8.0f;
        preset.field24 = 7.0f;
        preset.field2C = 0.0f;
        preset.field48 = 3;
        preset.field4C = 2;
        preset.field00 = 0x34;
        preset.field02 = 0x12;
        preset.field04 = -0x28;
        preset.field06 = 0xF;
        preset.field38 = 0x9B;
        preset.field3A = 0x64;
        preset.field44 = 0x29;
        preset.field46 = 0x29;
        preset.positionZ = 400.0f;
        preset.field3C = D_80096214;
        preset.field40 = D_80096218;
        preset.positionX = 800.0f;
        preset.positionY = D_8009621C;
        preset.velocityX = 0.0f;
        preset.velocityY = 0.0f;
        preset.velocityZ = 900.0f - preset.positionZ;
        func_15189900((MotionEffectDescriptor15189900 *)&preset, 1);

        if (D_800BE9F0 == 6) {
            soundPosition = 52;
        } else {
            soundPosition = 7;
        }
        func_1000FA64(0x61F, (s16)soundPosition, 0, 0, 12000, 1000, 400,
                      (s32)func_1000EF40, NULL, 0, 72, 0);
    }
}

void func_1500EAA0(void) {
    func_15195AA8(D_800B0E00[0], D_80090320, 0, -1, 0, 0, 0, -8);
    func_15195AA8(D_800B0E00[1], D_80090320, 0, -1, 0, 1, 0, -8);
}
