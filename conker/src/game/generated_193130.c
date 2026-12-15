#include <ultra64.h>

extern f32 D_800A6C70;
extern s32 D_800BE9E4;
f32 func_150AD78C(f32);
f32 func_150AD780(f32);

/* Place indexed vertex pairs at opposite horizontal offsets, then advance the angle. */
void func_15165C80(f32 *position, void *vertices, f32 scale, f32 *phase,
                   f32 maximum, f32 minimum, u8 *indices, u8 count) {
    Vtx *v = vertices;
    f32 *increment = phase;
    f32 y;
    f32 x;
    f32 sampleY;
    f32 speed;
    f32 positionValue;
    f32 sampleX;
    f32 angle;
    s32 half;
    s16 dx;
    s16 dy;
    s32 i;

    positionValue = *position;
    angle = positionValue * D_800A6C70;
    speed = *increment;
    sampleY = func_150AD78C(angle);
    y = sampleY * scale;
    sampleX = func_150AD780(angle);
    x = sampleX * scale;
    half = (s32)count >> 1;
    count = half;
    dx = (s16)x;
    dy = (s16)y;
    for (i = 0; i < count; i++) {
        v[indices[i]].v.ob[0] = -dx;
        v[indices[i]].v.ob[1] = dy;
        v[indices[i + count]].v.ob[0] = dx;
        v[indices[i + count]].v.ob[1] = dy;
    }

    *position += speed * D_800BE9E4;
    if (*position >= maximum) {
        *increment = -speed;
        *position = maximum;
    } else if (*position <= minimum) {
        *increment = -speed;
        *position = minimum;
    }
}
