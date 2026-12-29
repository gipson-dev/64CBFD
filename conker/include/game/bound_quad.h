#ifndef GAME_BOUND_QUAD_H
#define GAME_BOUND_QUAD_H

#include <ultra64.h>

typedef struct {
    u8 *owner;
    u8 identity, index, pad06[2];
    f32 baseX, baseY, rangeX, rangeY;
    f32 targetX, targetY, alternateRangeY;
    f32 timerX, timerY;
    f32 alphaBase, alphaRange, alphaTarget, alphaTimer, alpha;
    f32 width, height, targetWidth, targetHeight;
    u8 *record;
    f32 scale;
    u8 flags;
} BoundQuad1E73B0;

s32 func_151BE210(u8 *effect);

#endif
