#include <ultra64.h>
#include "structs.h"
#include <string.h>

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

/* Recovered effect callbacks and remaining placeholders from asm/135D00.s. */

typedef struct {
    u8 field0, field1, field2, pad3;
    s16 field4;
    u8 pad6[2];
    s32 field8, fieldC, field10, field14, field18, field1C, field20;
    u8 field24, field25, pad26[10];
    s32 field30, field34;
    u8 field38;
} EffectDescriptor1513BAE8;

typedef struct {
    f32 offsetX, offsetY, phaseX, phaseY, scale;
    s32 lookupIndex;
    u8 tag, retained19[3];
    s32 countdown;
    u8 active, retained21[3];
} PhaseEffectState15108850;

/* The linked owner word precedes the child header in one scratch object. */
typedef struct { u8 *owner; Header header; } PhaseEffectLink135D00;

s32 func_1513B5E0(EffectDescriptor1513BAE8 *, u8, s32, u8, s32);
struct225 *func_1516037C(Header *, struct226 *, s32, u8, s32);

/* The allocation extends beyond the fixed struct132 header. */
typedef u8 OwnerBytes135D00[];

/* Create asset427/428 phase states and link a child to the first successful root.
 * Keep retained descriptor/state bytes untouched for the original byte copies. */
void func_15108850(s32 sourceWord) {
    u8 *created;
    EffectDescriptor1513BAE8 firstDescriptor;
    PhaseEffectState15108850 firstState;
    PhaseEffectLink135D00 childLink;
    struct225 *child;
    f32 zero = 0.0f;
    EffectDescriptor1513BAE8 secondDescriptor;
    PhaseEffectState15108850 secondState;

    firstState.scale = 226.0f;
    firstState.lookupIndex = 999;
    firstState.tag = 255;
    firstState.countdown = -1;
    firstState.active = 1;
    firstDescriptor.field2 = 1;
    firstDescriptor.field4 = 300;
    firstDescriptor.field30 = 9;
    firstState.offsetX = zero;
    firstState.offsetY = zero;
    firstState.phaseX = zero;
    firstState.phaseY = zero;
    firstDescriptor.field0 = 0;
    firstDescriptor.field1 = 0;
    firstDescriptor.field34 = 427;
    firstDescriptor.field8 = 1;
    firstDescriptor.fieldC = 0x220205;
    firstDescriptor.field10 = 0x40600;
    firstDescriptor.field24 = 0;
    firstDescriptor.field25 = 0;
    firstDescriptor.field14 = 1;
    firstDescriptor.field18 = 54;
    firstDescriptor.field1C = 128;
    firstDescriptor.field20 = 32;
    firstDescriptor.field38 = 1;
    created = (u8 *)(u32)func_1513B5E0(&firstDescriptor, 1, sizeof(firstState), 255, 1);
    if (created != NULL) {
        memcpy(&(*(OwnerBytes135D00 *)created)[*(u32 *)(created + 0x50) + 0xF8], &firstState, sizeof(firstState));
        {
            enum { CHILD_LIFETIME = 300, CHILD_KIND = 19 };

            childLink.owner = created;
            childLink.header.unk0 = 2;
            childLink.header.unk1 = 8;
            childLink.header.unk2 = CHILD_LIFETIME;
            childLink.header.unk4 = CHILD_KIND;
            child = func_1516037C(&childLink.header, (struct226 *)(u32)sourceWord, sizeof(childLink.owner), 255, 1);
            if (child != NULL) {
                memcpy((u8 *)child + 0x18, &childLink.owner, sizeof(childLink.owner));
            }
        }
    }
    secondState.scale = 226.0f;
    secondState.lookupIndex = 999;
    secondState.tag = 255;
    secondState.countdown = -1;
    secondState.active = 1;
    secondDescriptor.field1 = 1;
    secondDescriptor.field2 = 4;
    secondDescriptor.field4 = 300;
    secondDescriptor.field30 = 9;
    secondState.offsetX = zero;
    secondState.offsetY = zero;
    secondState.phaseX = zero;
    secondState.phaseY = zero;
    secondDescriptor.field0 = 0;
    secondDescriptor.field34 = 428;
    secondDescriptor.field8 = 1;
    secondDescriptor.fieldC = 0x220205;
    secondDescriptor.field10 = 0x40600;
    secondDescriptor.field24 = 0;
    secondDescriptor.field25 = 0;
    secondDescriptor.field14 = 1;
    secondDescriptor.field18 = 54;
    secondDescriptor.field1C = 128;
    secondDescriptor.field20 = 32;
    secondDescriptor.field38 = 1;
    created = (u8 *)(u32)func_1513B5E0(&secondDescriptor, 1, sizeof(secondState), 255, 1);
    if (created != NULL) {
        memcpy(&(*(OwnerBytes135D00 *)created)[*(u32 *)(created + 0x50) + 0xF8], &secondState, sizeof(secondState));
    }
}

/* Advance the two phases and derive their sine-scaled offsets.
 * Refresh the owner timer and lookup value, then keep the callback active. */
s32 func_15108AB4(u8 *owner) {
    f32 *delta = &D_800BE9A4;
    f32 *state = (f32 *)(&(*(OwnerBytes135D00 *)owner)[*(s32 *)(owner + 0x50) + 0xF8]);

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

/* A negative countdown marks the lookup index as expired. */
void func_15108B80(u8 *owner) {
    u8 *sub = &(*(OwnerBytes135D00 *)owner)[*(s32 *)(owner + 0x50) + 0xF8];

    if (0x3E7 != *(s32 *)(sub + 0x14)) {
        *(s32 *)(sub + 0x1C) -= (u32)D_800BE9E4;
        if (*(s32 *)(sub + 0x1C) < 0) {
            *(s32 *)(sub + 0x14) = 0x3E7;
        }
    }
}

typedef struct {
    u8 pad0[4];
    f32 value;
    u8 pad8[0x3C];
} TableEntry15108BC0;

/* Use the fallback value for an expired index or an inactive table. */
void func_15108BC0(u8 *owner) {
    u8 *sub = &(*(OwnerBytes135D00 *)owner)[*(s32 *)(owner + 0x50) + 0xF8];
    s32 index = *(s32 *) (sub + 0x14);

    if (index == 0x3E7) {
        *(f32 *) (sub + 0x10) = 226.0f;
    } else {
        if (D_800C35EA == 1) {
            TableEntry15108BC0 *entry = (TableEntry15108BC0 *)D_800C3958 + index;
            *(f32 *) (sub + 0x10) = entry->value;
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
    f32 *state = (f32 *)(&(*(OwnerBytes135D00 *)owner)[*(s32 *)(owner + 0x50) + 0xF8]);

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
typedef struct {
    u8 pad0[0x50];
    s32 stateOffset;
} MatrixOwner135D00;

/* Scale the owner's rotation matrix, retain its height and publish the active slot. */
s32 func_15108D24(u8 *owner, s32 view) {
    f32 matrix[4][4];
    u8 *state;
    state = (u8 *)((size_t)owner + 0xF8 + ((MatrixOwner135D00 *)owner)->stateOffset);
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
    guMtxF2L(matrix, ((Mtx *)(owner + 0x78)) + D_800BE9C0);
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
    f32 *height;
    ProjectedPoint15108E10 projected;
    f32 matrix[4][4];
    /* Keep the twelve-byte gap between the ray output and the matrix. */
    u8 reservedMatrixTail[12];
    ProjectedPoint15108E10 position;

    model = *(u8 **)(owner + 0x18);
    state = &(*(OwnerBytes135D00 *)model)[*(s32 *)(model + 0x50) + 0xF8];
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
    height = (f32 *)(state + 0x10);
    {
        f32 deltaY = projected.y - *height;

        if (func_150AC9C0(0.0f, *height, 0.0f,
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
}


void func_15108FFC(s32 arg0, s32 arg1, u8 arg2) {
    EventPayload135D00 payload;
    TwoWord135D00 tmp = *(TwoWord135D00 *) D_80088C50;

    payload.a = arg0;
    payload.b = arg1;
    payload.c = arg2;
    func_15169260(&tmp, 2, (s32) &payload, 0x1D);
}

void func_15109064(struct132 *owner, s32 payloadAddress, u8 command) {
    u8 *sub = &(*(OwnerBytes135D00 *)owner)[*(s32 *)((u8 *)owner + 0x50) + 0xF8];
    u8 *payload = (u8 *)payloadAddress;

    /* Share the default return with the copy path to preserve its delay slot. */
    switch (command) {
        default:
            goto done;
        case 0x1D:
            *(s32 *) (sub + 0x14) = *(s32 *) payload;
            sub[0x18] = payload[8];
            *(s32 *) (sub + 0x1C) = *(s32 *) (payload + 4);
        done:
            return;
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

    state = &(*(OwnerBytes135D00 *)owner)[*(s32 *)(owner + 0x50) + 0xF8];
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
    guMtxF2L(matrix, (Mtx *)&(*(OwnerBytes135D00 *)owner)[((u32)D_800BE9C0 << 6) + 0x78]);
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
#if defined(__sgi) && !defined(__GNUC__)
    /* Retail stores the two texture scales together at D_800A24A0. */
    horizontalScale = 0.213000014f;
    verticalScale = 0.35800001f;
#else
    horizontalScale = D_800A24A0;
    verticalScale = D_800A24A4;
#endif
    for (index = 0; index < 16; index++) {
        vertex = *(Vtx **)&(*(OwnerBytes135D00 *)owner)[((u32)D_800BE9C0 << 4) + (s32)view * 4 + 0x58] + index;
        func_150A7960(matrix, vertex->v.ob[0], vertex->v.ob[1], vertex->v.ob[2], &projected[0], &projected[1], &projected[2]);
        vertical = projected[1] * verticalScale + 81.0f;
        horizontal = (projected[0] * axisX + projected[2] * axisZ) * horizontalScale + 26.0f;
        vertex->v.tc[0] = (s32)(horizontal * 32.0f);
        vertex->v.tc[1] = (s32)(vertical * 32.0f);
    }
    return 1;
}
