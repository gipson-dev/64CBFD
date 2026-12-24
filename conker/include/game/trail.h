#ifndef CONKER_GAME_TRAIL_H
#define CONKER_GAME_TRAIL_H

#include <ultra64.h>

typedef struct { f32 x, y, z; } Position161520;

typedef struct {
    u8 header[0x10];
    u32 flags;
    u8 reserved14[4], identity, reserved19[3];
    u8 *actor;
    u8 joint, reserved21[3];
    Position161520 localA, localB;
    u8 options, reserved3D;
    s16 duration, delay, lifetime;
    u8 reserved44[2];
    s8 begin, emit, sample;
    u8 reserved49[3];
    f32 rate;
    u8 reserved50;
    s8 update;
    u8 reserved52[2];
    s16 timer;
    u8 reserved56[2];
    Position161520 previousA, previousB;
    f32 amount, value, elapsed;
} Trail161520;

#endif
