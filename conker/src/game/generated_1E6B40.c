#include <ultra64.h>
#include "structs.h"

/* Recovered emitter constructor/update and remaining placeholders from asm/1E6B40.s. */

/* The callee is still a placeholder. Scaled vertical parameters use word ABI. */
s32 func_151B9690(s32 textureIndex, s32 orientation, s16 x, s16 y, s16 z,
    s32 unused, f32 heading, s32 headingRange, s32 verticalBase,
    s32 verticalRange, s32 speedBase, s16 speedRange, s16 spawnDistance,
    s16 packedHigh, s16 size, u8 view, s32 owner) {
    return 0;
}

s32 func_151B9964() {
    return 0;
}

typedef struct {
    u8 kind, owner;
    u8 unknown02[10];
    u8 view;
    u8 unknown0D[3];
    u32 positionAddress;
    u8 textureIndex, orientation;
    s16 x, y, z;
    s16 verticalBase, verticalRange;
    s16 speedBase, speedRange;
    s16 packedHigh, size, burstCount, remaining;
} RadialBurstEmitter1E6B40;
void *func_15167A68(s32, s32, s32, s32, u8, u8);

/* Create a type-7 radial emitter with its position source and burst parameters. */
void func_151B9BF0(s32 textureIndex, s32 orientation, s16 x, s16 y,
    s16 z, s16 verticalBase, s16 verticalRange, s16 speedBase, s16 speedRange, s16 packedHigh, s16 size, s16 burstCount,
    s16 remaining, u32 positionAddress, u8 view, s32 owner) {
    RadialBurstEmitter1E6B40 *record = func_15167A68(7, owner, 0x2C, 0, view, 1);

    if (record != NULL) {
        record->textureIndex = textureIndex;
        record->orientation = orientation;
        record->x = x;
        record->y = y;
        record->z = z;
        record->verticalBase = verticalBase;
        record->verticalRange = verticalRange;
        record->speedBase = speedBase;
        record->speedRange = speedRange;
        record->packedHigh = packedHigh;
        record->size = size;
        record->burstCount = burstCount;
        record->remaining = remaining;
        record->positionAddress = positionAddress;
    }
}

extern s32 D_800BE9E4;
void func_1516972C(struct102 *record);

/* Emit the configured radial burst, then four stronger particles, and age it. */
void func_151B9CB0(struct102 *base) {
    RadialBurstEmitter1E6B40 *record = (RadialBurstEmitter1E6B40 *)base;
    s16 x, y, z;
    s32 i;
    s32 remaining;
    RadialBurstEmitter1E6B40 *parameters = record;
    f32 *position = (f32 *)record->positionAddress;

    if (position == NULL) {
        x = record->x;
        y = record->y;
        z = record->z;
    } else {
        x = (s32)position[0];
        y = (s32)position[1];
        z = (s32)position[2];
    }
    for (i = 0; i < parameters->burstCount; i++) {
        func_151B9690(record->textureIndex, record->orientation, x, y, z, -80,
            0.0f, 360, record->verticalBase, record->verticalRange,
            record->speedBase, record->speedRange, 15,
            record->packedHigh, record->size, record->view,
            record->owner);
    }
    for (i = 0; i < 4; i++) {
        func_151B9690(record->textureIndex, record->orientation, x, y, z, -80,
            0.0f, 360, record->verticalBase * 3 / 2,
            record->verticalRange * 2, record->speedBase,
            record->speedRange, 15, record->packedHigh,
            record->size, record->view, record->owner);
    }
    remaining = record->remaining;
    remaining = (s32)((u32)remaining - (u32)D_800BE9E4);
    if (remaining < 0) {
        func_1516972C(base);
    } else {
        record->remaining = remaining;
    }
}
