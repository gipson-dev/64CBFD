#ifndef GAME_SIDE_EFFECT_RING_H
#define GAME_SIDE_EFFECT_RING_H

#include <ultra64.h>

typedef struct { f32 x, y, z; } SidePosition1519F1C8;
typedef struct {
    SidePosition1519F1C8 position;
    s16 lifetime;
    u16 flags;
    s32 mode;
    u8 reserved14, count, reserved16[6];
} SideRequest1519F1C8;
typedef struct {
    u8 *state;
    u8 kind, reserved05[3];
    f32 scale, phase;
    SidePosition1519F1C8 position;
    f32 elapsed, referenceX, referenceZ;
    s16 zero28;
    u8 red, green, blue, reserved2D;
    s16 duration, alpha, width, height;
    u8 reserved36[2];
    f32 speed, limit;
    u8 style, first, second, third, fourth, fifth;
    s16 zero46, count, command;
    f32 rate;
} SidePayload1519F1C8;

typedef struct {
    f32 x, z, height, phase;
    s16 alpha, delay, light, reserved16, lifetime, reserved1A;
    f32 velocityX, velocityZ;
} SideEntry1519F4F0;
typedef struct {
    f32 height;
    s16 vertices[9], reserved16;
    u32 metadata;
    u8 flags, state;
    u16 reserved1E;
    s32 value;
} SideFloor1519F4F0;
typedef struct {
    u8 reserved00[0x25], capacity, reserved26[6];
    s8 count, head, tail;
    u8 reserved2F[0x25];
    f32 position[3];
    SideFloor1519F4F0 floor;
    u8 reserved84[0x10];
    SideEntry1519F4F0 *entries;
    SidePayload1519F1C8 *payload;
    s32 reserved9C;
} SideEffect1519F4F0;

#endif
