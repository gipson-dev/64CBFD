#include <ultra64.h>
#include "game/radial_spray.h"

s32 func_150ADA20(void);
f32 func_150ADA68(void);

/* The K&R definition takes four default-promoted byte arguments. */
void *func_15149550(RandomEffectParams1514AD9C *, int, int, int, int, s32);

extern f32 D_800A5808, D_800A580C;
void func_15143874(s16, f32, f32 *, f32 *);

void func_1514B034(struct17 *position, u8 opacity, s32 group) {
    f32 remaining;
    RandomEffectParams1514AD9C params;
    f32 firstScale;
    f32 secondScale;
    s32 angle;
    u32 channel = opacity;

    remaining = (func_150ADA68() * 20.0f + 29.0f) * D_800A5808 * D_800A580C;
    /* Fractional counts stop at one. Each pass reuses the original height. */
    if (remaining > 1.0f) {
        params.resource0 = 0x6231;
        params.resource1 = 0x1A4D;
        params.position.unk4 = position->unk4;
        params.red = 0;
        params.green = 0;
        params.blue = 0;
        params.alpha = 0xFF;
        params.secondaryAlpha = 0xFF;
        params.option = 0;
        params.variant = 1;
        params.extra = 0;
        params.flags = 1;
        params.category = 0x1C;
        params.phase = 0.0f;

        do {
            angle = func_150ADA20();
            func_15143874(angle & 255, func_150ADA68() * 42.0f, &params.position.unk0, &params.position.unk8);
            params.position.unk0 += position->unk0;
            params.position.unk8 += position->unk8;
            params.coefficient0 = (func_150ADA68() * 16.0f + 29.0f) * 0.001f;
            params.coefficient1 = (func_150ADA68() * 600.0f + 400.0f) * 0.001f;
            firstScale = (func_150ADA68() * 1205.0f + 304.0f) * 0.001f;
            secondScale = func_150ADA68();
            params.velocityX = 22.6f * firstScale;
            params.velocityZ = 13.786f * firstScale;
            secondScale = (secondScale * 1006.0f + 504.0f) * 0.001f;
            params.accelerationX = 57.969f * secondScale;
            params.accelerationY = 42.714f * secondScale;
            params.accelerationZ = 118.763f * secondScale;
            params.lifetime = (u32)func_150ADA20() % 31U + 20;
            params.rate = func_150ADA68() * 497.0f * 0.001f;
            params.shade = (u32)func_150ADA20() % 156U + 100;
            func_15149550(&params, 10, 0, 0, channel, group);
            remaining -= 1.0f;
        } while (remaining > 1.0f);
    }
}
