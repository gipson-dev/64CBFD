#ifndef GAME_MOTION_SAMPLER_H
#define GAME_MOTION_SAMPLER_H

#include <ultra64.h>

typedef struct { f32 x, z; } MotionPoint151CD7BC;
typedef struct {
    f32 radiusX, radiusZ, phaseX, phaseZ, rateX, rateZ;
    MotionPoint151CD7BC position;
    f32 elapsed, baseWidth, amplitude, phase, rate;
    f32 width, previous, cycle, pending, limit;
    s32 identity;
    u8 variant, reserved4D[3];
} MotionState151CD7BC;
typedef struct {
    f32 x, y, z, velocity, width;
    s16 alpha;
    u8 reserved16[2];
    f32 cycle;
} MotionSample151CD7BC;
typedef struct {
    u8 reserved00[0x10];
    f32 x, y, z;
    u8 reserved1C[9], capacity, reserved26[6];
    s8 count, first, end;
    u8 reserved2F[0x65];
    MotionSample151CD7BC *samples;
    MotionState151CD7BC *state;
} MotionOwner151CD7BC;

#endif
