#include <ultra64.h>

extern f32 func_1504A620(f32 value);
extern f32 func_1504A2B0(f32 value);

/* Preserve the retail power routine's zero and fractional-exponent cases. */
f32 func_1504A400(f32 base, f32 exponent) {
    f32 factor;

    if (base != 0.0f && exponent == 0.0f) return 1.0f;
    if (base == 0.0f) return 0.0f;
    if ((base == 0.0f && exponent == 0.0f) ||
        (base < 0.0f && exponent != (s32)exponent)) return 0.0f;

    if (exponent != (s32)exponent) {
        base = func_1504A2B0(func_1504A620(base) * exponent);
    } else if (exponent > 0.0f) {
        factor = base;
        exponent--;
        while (exponent--) base *= factor;
    } else {
        factor = 1.0f;
        while (exponent++) factor /= base;
        base = factor;
    }
    return base;
}
