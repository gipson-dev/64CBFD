#ifndef GAME_SCRIPT_EFFECT_PRESET_H
#define GAME_SCRIPT_EFFECT_PRESET_H

#include "structs.h"

/* The script presets use the 0x11C-byte input layout consumed by func_151994B8.
 * Keep the two local points and the three parameter blocks in descriptor order. */
typedef struct {
    s32 count;
    struct127 *owner;
    u8 ownerId, matrixIndex, pad0A[2];
    f32 localPoint[3], localEnd[3];
    f32 field24[5];
    s8 setupIndex, field39, field3A, soundIndex, field3C, field3D;
    u8 initialValue, pad3F;
    f32 field40[3];
    s8 field4C;
    u8 pad4D[3], childA, childB, childC, childD, flags, pad55[3];
    struct {
        f32 field58[2];
        s16 field60[2];
        f32 field64[10];
        s16 field8C[2];
        f32 field90;
        u8 field94[2], pad96[2];
        f32 field98;
    } first;
    struct {
        f32 field9C[5];
        s32 fieldB0[2];
        s16 fieldB8[2];
        f32 fieldBC[7];
        s16 fieldD8[4];
    } second;
    struct {
        f32 fieldE0[5];
        s16 fieldF4[4];
        f32 fieldFC[7];
        s16 field118[2];
    } third;
} ScriptEffectPreset;

u8 *func_151994B8(s32, void *, u8, s32);

#endif
