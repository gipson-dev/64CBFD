#include <ultra64.h>

void func_151EFE00(f32 [4][4]);

/* Convert degrees to radians before constructing the alternate Euler rotation matrix. */
void func_15187D6C(f32 m[4][4], f32 x, f32 y, f32 z) {
    f32 sx, cx, sz, sy, cy, cz, t;
    x *= 0.01745329238f;
    y *= 0.01745329238f;
    z *= 0.01745329238f;
    sx = sinf(x); cx = cosf(x);
    sy = sinf(y); cy = cosf(y);
    sz = sinf(z); cz = cosf(z);
    func_151EFE00(m);
    t = sx * sy;
    m[1][2] = sx;
    m[0][0] = cy * cz - t * sz;
    m[0][1] = cy * sz + t * cz;
    m[0][2] = -sy * cx;
    m[1][0] = -cx * sz;
    m[1][1] = cx * cz;
    t = sx * cy;
    m[2][0] = sy * cz + t * sz;
    m[2][1] = sy * sz - t * cz;
    m[2][2] = cx * cy;
}
