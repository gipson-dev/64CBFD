#ifndef GAME_OWNER_POSITION_EFFECT_H
#define GAME_OWNER_POSITION_EFFECT_H

#include "structs.h"

typedef struct { f32 x, y, z; } OwnerEffectVector150F802C;
typedef struct {
    f32 position[3];
    f32 direction[3];
    u8 retained18[0x2C];
} OwnerEffectRecord150F802C;
typedef struct {
    OwnerEffectRecord150F802C *owner;
    f32 position[3];
    f32 zero10;
} OwnerEffectTail150F802C;
typedef struct {
    f32 scale[2];
    f32 extent[2];
    f32 direction[3];
    f32 unitScale[3];
    union { f32 position[3]; struct17 origin; };
    union { f32 zeroVelocity[3]; f32 velocity[3]; };
    OwnerEffectVector150F802C reference;
    f32 zero4C;
    u32 flags;
    s16 parameter;
    u16 resourceId;
    u8 zero58, padding59[3];
    u32 zero5C;
    u8 value60, value61, zero62, zero63, zero64, zero65, zero66, zero67, zero68;
    u8 padding69, zero6A, padding6B;
    union { u32 zero6C; struct127 *owner; };
    union { u8 zero70; u8 ownerId; };
    u8 padding71;
    u16 value72, value74;
    u8 padding76[2];
    union { u32 zero78; u32 soundHandle; };
} OwnerEffectDescriptor150F802C;
typedef struct ExtendedState15F680 ExtendedState15F680;
extern OwnerEffectVector150F802C D_800A5480;
void *func_1513264C(u8 *,s32,s32,ExtendedState15F680 *,s32,u8,s32);

#endif
