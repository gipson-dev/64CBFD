#include <ultra64.h>

typedef struct {
    u8 retained00[0x2F8];
    f32 x, y, z;
} View112F90;

extern View112F90 *D_800DBFF0;
extern s32 D_80088A04, D_800BE9E4;
extern s32 D_800D9A04, D_800D9A08, D_800D9A0C, D_800D9A10, D_800D9A14;
extern const f32 D_800A1170, D_800A1174, D_800A1178, D_800A117C, D_800A1180, D_800A1184;
s32 func_151EF610(void);
void func_150E4514(s32);
f32 sinf(f32);
f32 cosf(f32);
void func_150E1AB0(s32, f32, f32, f32, f32, f32, f32, f32, f32,
    f32, f32, s16, u16, s8, s16, s16, void *, u8, u8,
    s32, u8, u8, f32, f32, f32, f32, f32, f32);

/* Update the intensity envelope and emit camera-relative pairs of quads. */
void func_150E5AE0(void) {
    s32 count;
    s32 chance;
    s32 i;
    s32 angleA, angleB;
    f32 radiansA, radiansB;
    f32 x, y, z;
    f32 targetX, targetY, targetZ;
    f32 cosineB;

    if (D_80088A04 == 1) {
        D_800D9A10 += D_800BE9E4;
        if (D_800D9A10 > 130) {
            D_800D9A10 = -(func_151EF610() % 30);
        }
        if (D_800D9A10 > 30) {
            if (D_800D9A14 < D_800D9A0C) {
                D_800D9A14 += D_800BE9E4 * 2;
            }
        } else if (D_800D9A14 > D_800BE9E4) {
            D_800D9A14 -= D_800BE9E4;
        } else {
            D_80088A04 = 0;
            D_800D9A14 = 0;
        }
        /* Each full group of ten emits once. Only the final group needs a draw. */
        count = (D_800D9A14 + 10) / 10;
        chance = D_800D9A14 + 1;
        func_150E4514(D_800D9A14);
        for (i = 0; i < count; i++, chance -= 10) {
            if (chance >= 10 || ((func_151EF610() % 11) - chance) == 0) {
                angleA = (func_151EF610() % D_800D9A08) * 2 - D_800D9A08 + D_800D9A04;
                angleB = (func_151EF610() % D_800D9A08) * 2 - D_800D9A08 + D_800D9A04;
                targetY = func_151EF610() % 200;
                y = func_151EF610() % 200 + targetY - 100.0f;
                /* Raise both ends for nearby angles before flipping one end. */
                if (angleA > angleB - 5.0f && angleA < angleB + 5.0f) {
                    y += 150.0f;
                    targetY += 150.0f;
                }
                if (func_151EF610() % 2) {
                    angleA += 180.0f;
                } else {
                    angleB += 180.0f;
                }
                radiansA = angleA * D_800A1170;
                x = sinf(radiansA) * D_800A1174;
                z = cosf(radiansA) * D_800A1178;
                radiansB = angleB * D_800A117C;
                targetX = sinf(radiansB) * D_800A1180;
                cosineB = cosf(radiansB);
                x += D_800DBFF0->x;
                y += D_800DBFF0->y;
                z += D_800DBFF0->z;
                targetZ = cosineB * D_800A1184 + D_800DBFF0->z;
                targetX += D_800DBFF0->x;
                targetY += D_800DBFF0->y;
                func_150E1AB0(0, x, y, z, targetX, targetY, targetZ, 160.0f, 10.0f,
                              4.0f, 360.0f, 15, 0x43, 0, 0, 0, NULL, 0, 0, -1, 0, 0,
                              0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);
            }
        }
    }
}
