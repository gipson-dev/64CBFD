#include <ultra64.h>
extern s16 D_800D99F0[3];
extern const f32 D_800A1060;
extern u8 *D_800DBE3C;
extern s32 D_800DBE4C;
extern u32 *D_800DBE5C;
s32 func_150ADA20(void);
s32 func_1510F8D8(s32, s32, s32, u32 *);
u32 func_1510F8CC(u32);
void func_150E4550(f32, f32, f32, s32, u32, u8 *, s32);

/* Try terrain points around the captured center and submit classified effects. */
void func_150E42F8(s32 attempts) {
    s32 x;
    s32 y;
    s32 z;
    s32 centerX;
    u32 kind;
    s32 centerZ;
    s32 iteration;
    s32 index;
    f32 noHeight;
    u32 triangleAddress;

    centerX = D_800D99F0[0];
    centerZ = D_800D99F0[2];
    triangleAddress = 0;
    iteration = 0;
    if (attempts > 0) {
        noHeight = D_800A1060;
        do {
            x = func_150ADA20() % 500 + centerX;
            z = func_150ADA20() % 500 + centerZ;
            y = func_1510F8D8(x, 10000, z, &triangleAddress);
            if ((f32)y != noHeight && triangleAddress != 0) {
                index = (s32)((u32)triangleAddress - (u32)D_800DBE3C) / 12;
                if (index >= 0 && index < D_800DBE4C) {
                    kind = func_1510F8CC(D_800DBE5C[index]);
                    if (kind != 0) {
                        func_150E4550((f32)x, (f32)y, (f32)z, 0, kind, (u8 *)triangleAddress, 255);
                    }
                }
            }
            iteration++;
        } while (iteration != attempts);
    }
}
