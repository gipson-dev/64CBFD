#include "game/bound_quad.h"

extern f32 D_800BE9A4;
s32 func_150ADA20(void);
f32 func_150ADA68(void);
extern f32 D_800AA89C, D_800AA8A0, D_800AA8A8;

/* Refresh the two axes and opacity independently, then ease toward the
 * dimensions supplied by the paired effect. */
s32 func_151BE210(u8 *effect) {
    BoundQuad1E73B0 *quad = (BoundQuad1E73B0 *)(effect + 0x110);

    quad->timerX -= D_800BE9A4;
    if (quad->timerX < 0.0f) {
        quad->timerX = func_150ADA68() * 4.0f;
        quad->targetX = func_150ADA68() * quad->rangeX + quad->baseX;
    }
    *(f32 *)(effect + 0x2C) += (quad->targetX - *(f32 *)(effect + 0x2C)) * D_800AA89C;
    quad->timerY -= D_800BE9A4;
    if (quad->timerY < 0.0f) {
        quad->timerY = func_150ADA68() * 9.0f;
        if (func_150ADA20() & 1) {
            quad->targetY = func_150ADA68() * quad->rangeY + quad->baseY;
        } else {
            quad->targetY = func_150ADA68() * quad->alternateRangeY + quad->baseY;
        }
    }
    *(f32 *)(effect + 0x30) += (quad->targetY - *(f32 *)(effect + 0x30)) * D_800AA8A0;
    quad->alphaTimer -= D_800BE9A4;
    if (quad->alphaTimer < 0.0f) {
        quad->alphaTimer = func_150ADA68() * 10.0f;
        quad->alphaTarget = func_150ADA68() * quad->alphaRange + quad->alphaBase;
    }
    quad->alpha += (quad->alphaTarget - quad->alpha) * D_800AA8A8;
    effect[0x5C] = (u32)quad->alpha;
    quad->width += (quad->targetWidth - quad->width) * 0.650000036f;
    quad->height += (quad->targetHeight - quad->height) * 0.650000036f;
    return 1;
}
