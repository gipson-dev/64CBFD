#include <ultra64.h>
extern f32 D_800A07A4;
extern u8 *D_80088870;

/* Non-matching placeholders for the text-only asm slice asm/FA360.s. */

s32 func_150CCEB0() {
    return 0;
}

s32 func_150CD17C() {
    return 0;
}

typedef struct {
    u8 retained00[0x2C];
    f32 halfWidth, halfHeight;
    f32 x, y, z;
    f32 rotationX, rotationY, rotationZ;
    f32 velocityX, velocityY, velocityZ;
    u8 retained58[0x68];
    Vtx vertexTemplate[4];
    u8 *buffers[4];
    u8 retained110[4];
    f32 field114;
    u8 retained118[0x38];
} TransformedQuadOwner150CD59C;
void func_151D5D60(void *, s16, s32, Vtx **, u8 *);
void *memcpy(void *, const void *, u32);
void func_150A8050(f32 [4][4], f32, f32, f32);
void func_150A7960(f32 [4][4], f32, f32, f32, f32 *, f32 *, f32 *);

/* Build four transformed positions while retaining template UV and colour. */
Vtx *func_150CD59C(void *inputOwner, s16 view) {
    TransformedQuadOwner150CD59C *owner = (TransformedQuadOwner150CD59C *)inputOwner;
    Vtx *cursor, *first;
    f32 matrix[4][4];
    f32 corners[4][3];
    u8 i;
    u8 fresh;
    f32 zero;

    func_151D5D60(owner->buffers, view, 0x40, &cursor, &fresh);
    first = cursor;
    if (cursor != NULL) {
        if (fresh) {
            memcpy(owner->buffers[view], owner->vertexTemplate, 0x40);
            memcpy(owner->buffers[view] + 0x40, owner->vertexTemplate, 0x40);
        }
    } else {
        return NULL;
    }
    zero = 0.0f;
    corners[0][0] = owner->halfWidth;
    corners[0][1] = owner->halfHeight;
    corners[0][2] = zero;
    corners[1][0] = -owner->halfWidth;
    corners[1][1] = owner->halfHeight;
    corners[1][2] = zero;
    corners[2][0] = -owner->halfWidth;
    corners[2][1] = -owner->halfHeight;
    corners[2][2] = zero;
    corners[3][0] = owner->halfWidth;
    corners[3][1] = -owner->halfHeight;
    corners[3][2] = zero;
    func_150A8050(matrix, owner->rotationX, owner->rotationY, owner->rotationZ);
    matrix[3][0] = owner->x;
    matrix[3][1] = owner->y;
    matrix[3][2] = owner->z;
    if (owner->field114 < zero) {
        matrix[3][0] += owner->velocityX;
        matrix[3][1] += owner->velocityY;
        matrix[3][2] += owner->velocityZ;
    }
    for (i = 0; i < 4; i++) {
        func_150A7960(matrix, corners[i][0], corners[i][1], zero,
                     &corners[i][0], &corners[i][1], &corners[i][2]);
        cursor->v.ob[0] = (s32)corners[i][0];
        cursor->v.ob[1] = (s32)corners[i][1];
        cursor->v.ob[2] = (s32)corners[i][2];
        cursor->v.flag = 0;
        cursor++;
    }
    return first;
}

s32 func_150CD7F8() {
    return 0;
}

void func_150CDB6C(s32 arg0) {
    if (arg0 >= 0) {
        if (arg0 < 0x100) {
            u8 *temp_v0 = D_80088870;

            if (temp_v0 != 0) {
                u8 *temp_v1 = temp_v0 + 0x28;

                *(f32 *) (temp_v1 + 4) = arg0 * D_800A07A4;
            }
        }
    }
}
