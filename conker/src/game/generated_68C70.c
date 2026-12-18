#include <ultra64.h>
#include "structs.h"

/* Recovered routines and remaining placeholders for asm/68C70.s. */

extern u8 D_800CC5CB[];
extern void *allocate_memory(s32 size, s32 arg1, s32 arg2, s32 arg3);
extern s32 func_150ADA20(void);

typedef struct {
    u8 pad0[0x44];
    f32 unk44;
    u8 pad48[4];
    u16 unk4C;
    u8 pad4E[2];
} struct_1503B7C0;

void func_1503B7C0(struct127 *object) {
    object->unk31C->unk11C = allocate_memory(0x50, 1, 0, 0);
    bzero(object->unk31C->unk11C, 0x50);
    ((struct_1503B7C0 *)object->unk31C->unk11C)->unk44 = 30.0f;
    ((struct_1503B7C0 *)object->unk31C->unk11C)->unk4C =
        func_150ADA20() % 30U;
}

extern u16 D_8009877C, D_8009877E;
extern u16 D_80098780[88], D_80098830[3], D_80098836[];
/* Set the ID-classification flag for objects in interaction state one. */
void func_1503B840(struct127 *object) {
    u16 *cursor;
    u16 *end;
    u32 identity;
    s32 index;

    if (object->interaction_state != 1) {
        return;
    }
    end = D_80098836;
    identity = object->unk84.uh;
    cursor = D_80098830;
    do {
        if (identity == *cursor++) {
            object->unk2FB |= 2;
            return;
        }
    } while ((u32)cursor < (u32)end);
    if (identity == D_8009877C) {
        object->unk2FB |= 1;
        return;
    }
    if (identity == D_8009877E) {
        object->unk2FB |= 1;
        return;
    }
    for (index = 0; index < 88; index++) {
        if (identity == D_80098780[index]) {
            object->unk2FB |= 1;
            return;
        }
    }
}

s32 func_1503B95C(s32 arg0, u8 *arg1) {
    s32 flags = D_800CC5CB[arg0 * 0x32C];

    if (flags & 2) {
        arg1[0x4E] = 0;
        return 0;
    }
    if (flags & 1) {
        return 0;
    }
    return 1;
}

s32 func_1503B9BC() {
    return 0;
}

typedef f32 ChainMatrix[4][4];
typedef struct {
    struct17 points[5];
    u8 pad3C[0x12];
    u8 timer;
} ChainState1503CB98;

extern struct127 D_800CC2D0[26];
f32 sqrtf(f32);
void func_150A9B0C(ChainMatrix, f32, f32, f32, f32, f32, f32);
void func_150440A0(ChainMatrix, f32, f32, f32, f32, f32, f32, f32, f32, f32);
void func_15043EC8(ChainMatrix, f32, f32, f32, f32, f32, f32);

/* Orient and scale matrices 24 through 27 along a five-point chain. */
void func_1503CB98(s32 slot, s32 mode, f32 blend, ChainState1503CB98 *state) {
    struct127 *owner;
    struct17 up;
    struct17 *upVector = &up;
    f32 length;
    f32 squaredLength;
    f32 inverse;
    f32 x, y, z, tx, ty, tz;
    ChainMatrix initial;
    struct17 old[5];
    struct17 *p;
    ChainMatrix *current;
    ChainMatrix *prev;
    s32 i;
    s32 j;
    s32 matrixOffset;
    s32 pointOffset;
    ChainMatrix *matrices;
    struct17 *sample;

    owner = &D_800CC2D0[slot];
    func_150A9B0C(initial, owner->unkB8, owner->unk40, owner->unkC4, 1.0f, 1.0f, 1.0f);
    p = state->points;
    matrixOffset = 24 * sizeof(ChainMatrix);
    i = 0;
    pointOffset = 0;
    do {
        matrices = (ChainMatrix *)owner->unk1D4;
        current = (ChainMatrix *)((u8 *)owner->unk1D4 + matrixOffset);
        prev = i == 0 ? &initial : (ChainMatrix *)((u8 *)matrices + matrixOffset - sizeof(ChainMatrix));
        upVector->unk0 = (*prev)[1][0];
        upVector->unk4 = (*prev)[1][1];
        upVector->unk8 = (*prev)[1][2];
        squaredLength = up.unk8 * up.unk8 + (up.unk0 * up.unk0 + up.unk4 * up.unk4);
        length = sqrtf(squaredLength);
        if (length != 0.0f) {
            inverse = 1.0f / length;
            up.unk0 *= inverse;
            up.unk4 *= inverse;
            up.unk8 *= inverse;
        }

        x = p[0].unk0;
        y = p[0].unk4;
        z = p[0].unk8;
        tx = p[1].unk0;
        ty = p[1].unk4;
        tz = p[1].unk8;
        if (mode == 2) {
            sample = (struct17 *)((u8 *)old + pointOffset);
            if (i == 0) {
                /* Snapshot all four translations before the first write. */
                for (j = 0; j < 4; j++) {
                    ChainMatrix *row = &matrices[24 + j];
                    old[j].unk0 = (*row)[3][0];
                    old[j].unk4 = (*row)[3][1];
                    old[j].unk8 = (*row)[3][2];
                }
                /* Extrapolate the fifth point from the last segment. */
                old[4].unk0 = (old[3].unk0 - old[2].unk0) + old[3].unk0;
                old[4].unk4 = (old[3].unk4 - old[2].unk4) + old[3].unk4;
                old[4].unk8 = (old[3].unk8 - old[2].unk8) + old[3].unk8;
            }
            x += (sample[0].unk0 - x) * blend;
            y += (sample[0].unk4 - y) * blend;
            z += (sample[0].unk8 - z) * blend;
            tx += (sample[1].unk0 - tx) * blend;
            ty += (sample[1].unk4 - ty) * blend;
            tz += (sample[1].unk8 - tz) * blend;
        }
        /* Avoid a vertical or zero-length look direction. */
        if (x == tx && z == tz) {
            x += 1.0f;
        }
        func_150440A0(*current, x, y, z, tx, ty, tz, up.unk0, up.unk4, up.unk8);
        func_15043EC8(*current, owner->xz_scale, owner->y_scale, owner->xz_scale, x, y, z);
        p++;
        matrixOffset += sizeof(ChainMatrix);
        i++;
        pointOffset += sizeof(struct17);
    } while (p < state->points + 4);
    if (mode != 2) {
        state->timer = 30;
    }
}
