#ifndef GAME_OSCILLATION_H
#define GAME_OSCILLATION_H

#include <ultra64.h>

typedef struct {
    f32 x, y, z;
} OscillationVector15159890;

typedef struct
#ifdef __GNUC__
__attribute__((__may_alias__))
#endif
{
    f32 center;
    u8 firstPhase, secondPhase;
    s8 firstVelocity, secondVelocity;
    f32 firstRadius, secondRadius;
    f32 maximumHeight, heightScale;
    u8 firstOffsetPhase, secondOffsetPhase;
    u8 firstOffsetVelocity, secondOffsetVelocity;
    f32 firstOffsetRadius, secondOffsetRadius, heightLimit;
} OscillationPayload151596BC;

typedef struct {
    u32 flags, secondaryFlags;
    u16 kind, randomSize;
    u32 zero0C, zero10;
    u8 channel[8];
    u8 alpha, style;
    s16 duration, count, control22;
    f32 intensity, scale0, scale1;
    OscillationVector15159890 position, zeroVector, velocity;
    f32 scalar;
    u32 options, retained5C;
    u8 variant0, variant1, variant2;
    s8 variant3, variant4;
    u8 variant5, retained66[10];
} PairedEmitterRequest1515AB88;

#endif
