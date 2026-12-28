#include <ultra64.h>

/* Cubic route interpolation and derivative helpers. */

/* Evaluate the four-point cubic route segment at the supplied fraction. */
f32 func_150497E0(f32 *points, s32 index, f32 fraction) {
    f32 center;
    f32 linear;
    f32 quadratic;
    f32 cubic;
    f32 offset;

    cubic = (((-0.5f * points[index]) + 1.5f * points[index + 1]) + -1.5f * points[index + 2]) +
        points[index + 3] * 0.5f;
    quadratic = ((points[index] + -2.5f * points[index + 1]) +
        (points[index + 2] + points[index + 2])) + points[index + 3] * -0.5f;
    linear = (-0.5f * points[index]) + points[index + 2] * 0.5f;
    center = points[index + 1];
    offset = ((cubic * fraction + quadratic) * fraction + linear) * fraction;
    center = offset + center;
    return center;
}

/* Evaluate a cubic route segment and publish its derivative. */
f32 func_150498A4(f32 *points, s32 index, f32 fraction, f32 *slope) {
    f32 center;
    f32 linear;
    f32 quadratic;
    f32 cubic;
    f32 offset;

    cubic = (((-0.5f * points[index]) + 1.5f * points[index + 1]) + -1.5f * points[index + 2]) +
        points[index + 3] * 0.5f;
    quadratic = ((points[index] + -2.5f * points[index + 1]) +
        (points[index + 2] + points[index + 2])) + points[index + 3] * -0.5f;
    linear = (-0.5f * points[index]) + points[index + 2] * 0.5f;
    /* The slope destination can overlap the input window. */
    center = points[index + 1];
    *slope = (cubic * 3.0f * fraction + (quadratic + quadratic)) * fraction + linear;
    offset = ((cubic * fraction + quadratic) * fraction + linear) * fraction;
    center = offset + center;
    return center;
}
