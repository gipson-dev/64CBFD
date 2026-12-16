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

typedef struct {
    s32 fixedHeight;
    u32 *offsets;
    u8 *vertices;
    s32 reserved;
} GroundHit111670;

typedef struct {
    s16 x, y, z;
    u8 attributes[10];
} GroundVertex111670;

extern s32 D_800DBEF0;
extern u8 *D_800DBEF4;
extern u8 D_800BE9C0;
extern GroundHit111670 D_800D3300[];
extern const f32 D_800A1128;
void func_1510F800(s32);
void func_150A44F0(s32, s16 *, s32);
s32 func_151EF610(void);
s32 func_150A43E0(s32, s32, s32, s16 *);
void func_1511490C(f32 matrix[4][4], u8 *);
void func_150A7960(f32 matrix[4][4], f32, f32, f32, f32 *, f32 *, f32 *);

/* Script command 9 samples up to five positions. Stop at the first occupied
 * position. Strict comparison keeps the last listed triangle on a tie. */
void func_150E4928(u8 *record) {
    s16 slot;
    s32 index;
    /* Retain the guest's initial clear and the three loop-exit spills. */
    volatile s32 reserved;
    s32 attempts;
    GroundVertex111670 *points[3];
    u32 *volatile selected;
    volatile s32 selectedX;
    f32 height;
    volatile s32 selectedZ;
    s32 best;
    volatile u32 surface;
    s32 count;
    GroundVertex111670 transformed[3];
    f32 tx, ty, tz;
    f32 matrix[4][4];
    s32 x, z;
    u32 *triangle;

    height = D_800A1128;
    index = (s32)((u32)record - (u32)D_800DBEF4) / 0xA0;
    attempts = 5;
    if (index < D_800DBEF0 && index >= 0) {
        slot = index;
        reserved = 0;
        func_1510F800(2);
        func_150A44F0(1, &slot, 0);
#ifdef __GNUC__
        /* Native builds have no incoming guest stack slot. */
        triangle = NULL;
#else
        /* Retail reads the previous stack word before the first query. */
        triangle = selected;
#endif
        do {
            x = *(s16 *)(record + 0x10);
            z = *(s16 *)(record + 0x14);
            if (*(u16 *)(record + 0x50)) {
                x = x + (func_151EF610() % *(u16 *)(record + 0x50)) * 2 - *(u16 *)(record + 0x50);
                z = z + (func_151EF610() % *(u16 *)(record + 0x50)) * 2 - *(u16 *)(record + 0x50);
            }
            count = func_150A43E0(x, z, 1, &slot);
            if (count) {
                best = -0x800000;
                while (count--) {
                    if (best < D_800D3300[count].fixedHeight) {
                        best = D_800D3300[count].fixedHeight;
                        triangle = D_800D3300[count].offsets;
                        height = best * (1.0f / 256.0f);
                    }
                }
                attempts = 0;
                count = 1;
            } else {
                attempts--;
            }
        } while (attempts);

        selected = triangle;
        selectedX = x;
        selectedZ = z;
        if (count) {
#ifdef __GNUC__
            /* A minimum-only list leaves the guest pointer indeterminate.
             * Never derive a native table index from a missing triangle. */
            if (!triangle && *(u32 **)(record + 0x44)) {
                return;
            }
#endif
            if (*(u32 **)(record + 0x44)) {
                index = (s32)((u32)triangle - (u32)D_800DBE3C);
                surface = (*(u32 **)(record + 0x44))[index / 12 - *(u16 *)(record + 0x58)];
            } else {
                surface = *(u32 *)(record + 0x40);
            }
            func_1511490C(matrix, record);
            if (triangle) {
                /* Resolve byte offsets against the active vertex buffer. */
                index = triangle[0];
                index += ((u32 *)(record + 0x20))[D_800BE9C0];
                points[0] = (GroundVertex111670 *)index;
                index = triangle[1];
                index += ((u32 *)(record + 0x20))[D_800BE9C0];
                points[1] = (GroundVertex111670 *)index;
                index = triangle[2];
                index += ((u32 *)(record + 0x20))[D_800BE9C0];
                points[2] = (GroundVertex111670 *)index;

                /* Only XYZ is written in each 16-byte vertex. */
                for (index = 0; index < 3; index++) {
                    func_150A7960(matrix, points[index]->x, points[index]->y, points[index]->z, &tx, &ty, &tz);
                    transformed[index].x = tx;
                    transformed[index].y = ty;
                    transformed[index].z = tz;
                    points[index] = &transformed[index];
                }
                triangle = (u32 *)points;
            }
            func_150E4550(x, height, z, 1, func_1510F8CC(surface), (u8 *)triangle, 0);
        }
    }
}
