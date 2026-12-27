#ifndef CBFD_PARTICLE_UPDATE_H
#define CBFD_PARTICLE_UPDATE_H

#include <ultra64.h>

typedef struct {
    f32 x, y, z;
} Vec151303EC;
typedef struct {
    u8 pad[26];
    s16 life;
    s32 frame, step;
    u8 pad36[7], alpha, pad44, sprite;
    s16 fade, decay, resize;
    f32 rate, width, height;
    Vec151303EC pos;
    u8 pad76[12];
    Vec151303EC velocity;
    f32 gravity;
    u32 flags;
    u8 pad108[6];
    s8 update, finish;
} Particle151303EC;

#endif
