#include <ultra64.h>

extern f32 D_800BE9A4;
extern f32 D_800A2470, D_800A2474, D_800A2478, D_800A247C;
f32 func_15144B68(f32);
f32 sinf(f32);
void func_15108B80(u8 *);
void func_15108BC0(u8 *);

extern u8 D_800C35EA;
extern u8 *D_800C3958;
void func_15169260(void *, s32, s32, u8);
extern u8 D_80088C58[];
typedef struct { s32 a, b; } TwoWord135D00;
typedef struct { s32 a, b; u8 c; } EventPayload135D00;
extern s32 D_800BE9E4;
extern u8 D_80088C50[];

/* Non-matching placeholders for the text-only asm slice asm/135D00.s. */

s32 func_15108850() {
    return 0;
}

/* Advance the two phases and derive their sine-scaled offsets.
 * Refresh the owner timer and lookup value, then keep the callback active. */
s32 func_15108AB4(u8 *owner) {
    f32 *delta = &D_800BE9A4;
    f32 *state = (f32 *)(owner + *(s32 *)(owner + 0x50) + 0xF8);

    state[2] += D_800A2470 * *delta;
    state[3] += D_800A2474 * *delta;
    state[2] = func_15144B68(state[2]);
    state[3] = func_15144B68(state[3]);
    state[0] = sinf(state[2]) * D_800A2478;
    state[1] = sinf(state[3]) * D_800A247C;
    func_15108B80(owner);
    func_15108BC0(owner);
    return 1;
}

void func_15108B80(u8 *arg0) {
    s32 end = 0x3E7;
    u8 *temp_v0 = arg0 + *(s32 *) (arg0 + 0x50) + 0xF8;

    if (end != *(s32 *) (temp_v0 + 0x14)) {
        s32 t = *(s32 *) (temp_v0 + 0x1C) - D_800BE9E4;

        *(s32 *) (temp_v0 + 0x1C) = t;
        if (t < 0) {
            *(s32 *) (temp_v0 + 0x14) = end;
        }
    }
}

void func_15108BC0(u8 *arg0) {
    u8 *sub = arg0 + *(s32 *) (arg0 + 0x50) + 0xF8;
    s32 index = *(s32 *) (sub + 0x14);

    if (index == 0x3E7) {
        *(f32 *) (sub + 0x10) = 226.0f;
    } else {
        if (D_800C35EA == 1) {
            *(f32 *) (sub + 0x10) = *(f32 *) (D_800C3958 + index * 0x44 + 4);
        } else {
            *(f32 *) (sub + 0x10) = 226.0f;
        }
    }
}

extern f32 D_800A2480, D_800A2484, D_800A2488, D_800A248C;

/* Advance the two phases and derive their sine-scaled offsets.
 * Refresh the owner timer and lookup value, then publish the live state mode and keep the callback active. */
s32 func_15108C38(u8 *owner) {
    f32 *delta = &D_800BE9A4;
    f32 *state = (f32 *)(owner + *(s32 *)(owner + 0x50) + 0xF8);

    state[2] += D_800A2480 * *delta;
    state[3] += D_800A2484 * *delta;
    state[2] = func_15144B68(state[2]);
    state[3] = func_15144B68(state[3]);
    state[0] = sinf(state[2]) * D_800A2488;
    state[1] = sinf(state[3]) * D_800A248C;
    func_15108B80(owner);
    func_15108BC0(owner);
    if (*((u8 *)state + 0x20) != 0) {
        owner[0x12] = 4;
    } else {
        owner[0x12] = 2;
    }
    return 1;
}

extern f32 D_800A2490;
extern u8 D_800BE9C0;
void func_150A8050(f32 matrix[4][4],f32 x,f32 y,f32 z);
/* Scale the owner's rotation matrix, retain its height and publish the active slot. */
s32 func_15108D24(u8 *owner, s32 view) {
    f32 matrix[4][4];
    u8 *state;
    state = owner + *(s32 *)(owner + 0x50) + 0xF8;
    func_150A8050(matrix, *(f32 *)state, 0.0f, *(f32 *)(state + 4));
    matrix[3][1] = *(f32 *)(state + 0x10);
    matrix[0][0] *= D_800A2490;
    matrix[0][1] *= D_800A2490;
    matrix[0][2] *= D_800A2490;
    matrix[1][0] *= D_800A2490;
    matrix[1][1] *= D_800A2490;
    matrix[1][2] *= D_800A2490;
    matrix[2][0] *= D_800A2490;
    matrix[2][1] *= D_800A2490;
    matrix[2][2] *= D_800A2490;
    guMtxF2L(matrix, (Mtx *)(owner + ((u32)D_800BE9C0 << 6) + 0x78));
    return 1;
}

typedef struct { f32 x, y, z; } ProjectedPoint15108E10;
extern f32 D_800A2494;
void func_150A7960(f32 matrix[4][4], f32 x, f32 y, f32 z,
                  f32 *outX, f32 *outY, f32 *outZ);
s32 func_150AC9C0(f32, f32, f32, f32, f32, f32, s32, void *,
                  f32 *, f32 *, f32 *, f32 *, s32 *, s32, f32);

/* Project the state offset, resolve its collision position and publish the mode. */
s32 func_15108E10(u8 *owner) {
    u8 *state;
    u8 *model;
    f32 height;
    ProjectedPoint15108E10 projected;
    f32 matrix[4][4];
    /* Preserve retail's unused automatic storage before the ray temporaries. */
    u8 reservedMatrixTail[8];
    f32 deltaY;
    ProjectedPoint15108E10 position;

    model = *(u8 **)(owner + 0x18);
    state = model + *(s32 *)(model + 0x50) + 0xF8;
    func_150A8050(matrix, *(f32 *)state, 0.0f, *(f32 *)(state + 4));
    matrix[3][1] = *(f32 *)(state + 0x10);
    matrix[0][0] *= D_800A2494;
    matrix[0][1] *= D_800A2494;
    matrix[0][2] *= D_800A2494;
    matrix[1][0] *= D_800A2494;
    matrix[1][1] *= D_800A2494;
    matrix[1][2] *= D_800A2494;
    matrix[2][0] *= D_800A2494;
    matrix[2][1] *= D_800A2494;
    matrix[2][2] *= D_800A2494;
    func_150A7960(matrix, 0.0f, -1108.0f, 0.0f,
                  &projected.x, &projected.y, &projected.z);
    height = *(f32 *)(state + 0x10);
    deltaY = projected.y - height;
    if (func_150AC9C0(0.0f, height, 0.0f,
                      projected.x, deltaY, projected.z,
                      0, NULL, &position.x, &position.y, &position.z,
                      NULL, NULL, 0, 0.0f) == 0) {
        position = projected;
    }
    *(s16 *)(*(u8 **)(owner + 0x14) + 0xE) = (s32)position.x;
    *(s16 *)(*(u8 **)(owner + 0x14) + 0x10) = (s32)position.y;
    *(s16 *)(*(u8 **)(owner + 0x14) + 0x12) = (s32)position.z;
    if (state[0x20] != 0) {
        (*(u8 **)(owner + 0x14))[9] = 0;
    } else {
        (*(u8 **)(owner + 0x14))[9] = 1;
    }
    return 1;
}


void func_15108FFC(s32 arg0, s32 arg1, u8 arg2) {
    EventPayload135D00 payload;
    TwoWord135D00 tmp = *(TwoWord135D00 *) D_80088C50;

    payload.a = arg0;
    payload.b = arg1;
    payload.c = arg2;
    func_15169260(&tmp, 2, (s32) &payload, 0x1D);
}

void func_15109064(u8 *arg0, u8 *arg1, u8 arg2) {
    u8 *sub = arg0 + *(s32 *) (arg0 + 0x50) + 0xF8;

    switch (arg2) {
        case 0x1D:
            *(s32 *) (sub + 0x14) = *(s32 *) arg1;
            sub[0x18] = arg1[8];
            *(s32 *) (sub + 0x1C) = *(s32 *) (arg1 + 4);
            break;
        case 0x1E:
            if (sub[0x20] != 0) {
                sub[0x20] = 0;
            } else {
                sub[0x20] = 1;
            }
            break;
    }
}

void func_151090DC(void) {
    TwoWord135D00 tmp = *(TwoWord135D00 *) D_80088C58;

    func_15169260(&tmp, 2, 0, 0x1E);
}

extern f32 D_800A2498, D_800A249C, D_800A24A0, D_800A24A4;
f32 *func_15144B34(s32);
f32 fabsf(f32);
#pragma intrinsic (fabsf)

/* Publish the model matrix and project sixteen per-view vertex texture coordinates. */
s32 func_15109120(u8 *owner, s16 view) {
    f32 matrix[4][4];
    f32 *direction;
    u8 *state;
    Vtx *vertex;
    f32 axisX, axisZ;
    f32 inverse;
    f32 horizontalScale, verticalScale;
    f32 horizontal, vertical;
    f32 projected[3];
    s32 index;

    state = owner + *(s32 *)(owner + 0x50) + 0xF8;
    func_150A8050(matrix, *(f32 *)state, 0.0f, *(f32 *)(state + 4));
    matrix[3][1] = *(f32 *)(state + 0x10);
    matrix[0][0] *= D_800A2498;
    matrix[0][1] *= D_800A2498;
    matrix[0][2] *= D_800A2498;
    matrix[1][0] *= D_800A2498;
    matrix[1][1] *= D_800A2498;
    matrix[1][2] *= D_800A2498;
    matrix[2][0] *= D_800A2498;
    matrix[2][1] *= D_800A2498;
    matrix[2][2] *= D_800A2498;
    guMtxF2L(matrix, (Mtx *)(owner + ((u32)D_800BE9C0 << 6) + 0x78));
    direction = func_15144B34(view);
    /* Retail tests X/Y here, then constructs the horizontal axis using X/Z. */
    if (fabsf(direction[0]) > D_800A249C || fabsf(direction[1]) > D_800A249C) {
        inverse = direction[0] * direction[0];
        inverse = 1.0f / sqrtf(inverse + direction[2] * direction[2]);
        axisX = direction[2] * inverse;
        axisZ = -direction[0] * inverse;
    } else {
        axisX = 1.0f;
        axisZ = 0.0f;
    }
    horizontalScale = D_800A24A0;
    verticalScale = D_800A24A4;
    for (index = 0; index < 16; index++) {
        vertex = *(Vtx **)(owner + ((u32)D_800BE9C0 << 4) + (s32)view * 4 + 0x58) + index;
        func_150A7960(matrix, vertex->v.ob[0], vertex->v.ob[1], vertex->v.ob[2], &projected[0], &projected[1], &projected[2]);
        vertical = projected[1] * verticalScale + 81.0f;
        horizontal = (projected[0] * axisX + projected[2] * axisZ) * horizontalScale + 26.0f;
        vertex->v.tc[0] = (s32)(horizontal * 32.0f);
        vertex->v.tc[1] = (s32)(vertical * 32.0f);
    }
    return 1;
}
