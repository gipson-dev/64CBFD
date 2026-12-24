#ifndef CONKER_GAME_EMITTER_H
#define CONKER_GAME_EMITTER_H

#include "game/trail.h"

typedef struct {
    u8 header[0x10];
    u8 *matrices[2];
    u8 ownerId, reserved19[3];
    u8 *owner;
    u8 matrixIndex, reserved21[3];
    f32 offset[3], radius;
    f32 rate;
    s16 lifetime;
    u8 flags, kind;
    s8 predicate;
    u8 reserved3D[3];
    Position161520 position;
    f32 inverseDiameter, elapsed;
} Emitter1513418C;

typedef struct {
    f32 scale;
    u8 first0, first1, first2, first3;
    f32 firstX, firstY, firstRange, firstRate;
    u8 second0, second1, second2, second3;
    f32 secondX, secondY;
    f32 height; /* The two trail callbacks leave this payload word untouched. */
} TrailParticlePayload;

typedef struct {
    u32 flags, unused04;
    u16 kind, randomSize;
    u32 unused0c, unused10;
    u8 channel[8];
    u8 alpha, color;
    s16 duration, count, zero22;
    f32 zero24, scale0, scale1;
    Position161520 position, velocity, delta;
    f32 angle;
    u32 options, untouched5c;
    u8 variant0, variant1, variant2;
    s8 variant3;
    u8 untouched64[12];
} TrailParticleDescriptor;

s32 func_150ADA20(void);
f32 func_150ADA68(void);
void *func_151303BC(void *, u8, s32);

#endif
