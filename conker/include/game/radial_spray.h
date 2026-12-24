#ifndef GAME_RADIAL_SPRAY_H
#define GAME_RADIAL_SPRAY_H

#include "structs.h"

typedef struct {
    struct17 position;
    f32 velocityX, accelerationX, velocityZ, accelerationY, accelerationZ;
    s16 resource0, resource1, lifetime;
    u8 red, green, blue, alpha;
    s16 flags;
    u8 shade, secondaryAlpha, option, variant;
    u32 extra;
    u8 category, retainedPadding[3];
    f32 rate, phase, coefficient0, coefficient1;
} RandomEffectParams1514AD9C;

void func_1514B034(struct17 *, u8, s32);

#endif
