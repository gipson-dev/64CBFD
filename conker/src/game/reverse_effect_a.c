#include <ultra64.h>
extern f32 D_800A9DD4, D_800A9DD8, D_800A9DDC, D_800A9DE0;
s32 func_150ADA20(void);
f32 func_150ADA68(void);
void *func_151D9014(void *,f32 *,u8,f32,s16,u8,f32,u8,f32,f32,u8,s32,u8,u8,u8,s32);

/* Reverse the incoming velocity. Draw the variant before the four effect parameters. */
void *func_151AF388(f32 *position, f32 x, f32 y, f32 z, u8 selector) {
    f32 size;
    f32 velocity[3];
    u8 variant;
#ifdef __sgi
    f32 scale = 0.13000001f;
#else
    f32 scale = D_800A9DD4;
#endif
    u32 alpha, duration;
    f32 first;
    f32 second;
    velocity[0] = -x * scale;
    velocity[1] = -y * scale;
    velocity[2] = -z * scale;
    if (func_150ADA20() & 1) {
        variant = 1;
    } else {
        variant = 0;
    }
    first = func_150ADA68();
    duration = (u32)func_150ADA20();
    alpha = (u32)func_150ADA20();
    second = func_150ADA68();
    size = D_800A9DD8;
    return func_151D9014(position, velocity, 0,
        first * D_800A9DDC + D_800A9DE0,
        (duration & 15U) + 10, alpha % 45U + 137,
        second * 202.0f + 142.0f, variant,
        size, size, 0, 0, 1, 0, selector, 1);
}
