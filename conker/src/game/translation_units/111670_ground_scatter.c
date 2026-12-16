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

typedef struct {
    u16 sprite;
    u16 image;
    u8 chance;
    u8 secondary;
    u8 minimum;
    u8 range;
} GroundStyle111670;

typedef struct {
    Vtx vertices[8];
    u32 value80;
    u16 width, height;
    u32 value88;
    s16 x, y, z;
    s16 lifetime, remaining;
    s16 initialHeight;
    u16 flags;
    u8 pad9A[6];
    u8 textureIndex, mode, tag, padA3;
    u8 alpha;
    u8 padA5[3];
} GroundSprite111670;

extern GroundStyle111670 D_800A1070[];
extern f32 D_800A111C[];
extern u16 D_800A1110[][2];
extern u8 D_800D9963[][28];
void func_15171D4C(f32, f32, f32, s16, u16, u8, f32, s32, s32, s32, s32, s32, u8, s32);
void func_15171F04(f32, f32, f32, void *, s16, u16, u8, s32, s32, s32, s32, u8, s32);
void func_150E4E04(f32, f32, f32, s32, s32, u8 *, s32);
void func_151C329C(f32 *, s32, s32);
void func_1516865C(void *, u8, u8, u8, u8);
void *func_15168800(void *, u8, s32);

/* Emit the surface's quad, optional secondary effect and one-frame sprite. */
void func_150E4550(f32 x, f32 y, f32 z, s32 mode, u32 kind, u8 *triangle, s32 slot) {
    s32 scale;
    s32 lifetime;
    s32 flag;
    GroundSprite111670 sprite;
    f32 position[3];
    GroundStyle111670 *style;

    lifetime = 120;
    flag = 0;
    /* Forward the high bit only to the secondary effect. */
    if (kind & 0x8000) {
        kind ^= 0x8000;
        flag = 0x8000;
    }
    style = &D_800A1070[kind];
    if (style->image) {
        scale = func_151EF610() % style->range + style->minimum + 1;
        if (mode != 1) {
            lifetime = 30;
        }
        scale = (s32)(D_800A111C[mode] * scale);
        /* Image 19 always uses the fixed quad, even with a triangle. */
        if (style->image == 19) {
            func_15171D4C(x, y, z, 30, 0, 19, 0.0f, 0, scale, 15, 85, 0, 255, 0);
        } else if (triangle) {
            func_15171F04(x, y, z, triangle, lifetime, 0xB5AD, style->image, scale, 0, 0, 0, 255, 0);
        } else {
            func_15171D4C(x, y, z, lifetime, 0xB5AD, style->image, 0.0f, 0, scale, 0, 0, 0, 255, 0);
        }
    }
    if (style->secondary) {
        func_150E4E04(x, y, z, style->secondary | flag, mode, triangle, slot);
    }
    /* Slot 255 suppresses the per-slot byte update on either outcome. */
    if (mode && func_151EF610() % 100 < style->chance) {
        position[0] = x;
        position[1] = y + 20.0f;
        position[2] = z;
        func_151C329C(position, 255, 1);
        if (slot != 255) {
            D_800D9963[slot][0] = 100;
        }
    } else if (slot != 255) {
        D_800D9963[slot][0] = 0;
    }
    if (style->sprite) {
        bzero(&sprite, sizeof(sprite));
        sprite.x = x;
        sprite.y = y;
        sprite.z = z;
        sprite.tag = 13;
        sprite.textureIndex = style->sprite;
        sprite.width = D_800A1110[mode][0];
        sprite.height = D_800A1110[mode][1];
        sprite.flags = 0x2A00;
        sprite.lifetime = 1;
        sprite.remaining = 1;
        sprite.alpha = 255;
        func_1516865C(&sprite, 180, 180, 180, 255);
        func_15168800(&sprite, 255, 0);
    }
}
