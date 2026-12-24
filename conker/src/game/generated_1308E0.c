#include <ultra64.h>
#include "structs.h"

extern s32 D_800BE9F0;
s32 func_1509BE40(s32, ...);

/* Refresh water and script flags. The callback receives an o32 address word. */
void func_15103430(s32 actorAddress) {
    s32 queryFlags;
    struct108 *actor = (struct108 *)actorAddress;
    s32 category;
    s32 specialCategory;

    specialCategory = 0x34;
    queryFlags = actor->unk23D | 0x9000;

    if (actor->unk3D0->in_water == 1) {
        actor->unk84 |= 0x01000000;
    } else {
        actor->unk84 &= ~0x01000000;
    }
    category = D_800BE9F0;
    if (specialCategory == category) {
        if (func_1509BE40(1, 0x406D, 6, queryFlags)) {
            actor->unk84 |= 0x200;
        } else {
            actor->unk84 &= ~0x200;
        }
    } else if (category == 0x30) {
        if (func_1509BE40(1, 0x403C, 6, queryFlags) ||
            func_1509BE40(1, 0x403D, 6, queryFlags)) {
            actor->unk84 |= 0x200;
        } else {
            actor->unk84 &= ~0x200;
        }
    } else if (category == 0x2D) {
        if (func_1509BE40(1, 0x4053, 6, queryFlags) ||
            func_1509BE40(1, 0x4054, 6, queryFlags) ||
            func_1509BE40(1, 0x4056, 6, queryFlags) ||
            func_1509BE40(1, 0x4057, 6, queryFlags)) {
            actor->unk84 |= 0x20000000;
        } else {
            actor->unk84 &= ~0x20000000;
        }
        if (func_1509BE40(1, 0x4058, 6, 0x9000) ||
            func_1509BE40(1, 0x4059, 6, 0x9000)) {
            actor->unk84 |= 0x80000000U;
        } else {
            actor->unk84 &= ~0x80000000U;
        }
    } else if (specialCategory == category) {
        if (func_1509BE40(1, 0x406E, 6, queryFlags)) {
            actor->unk84 |= 0x20000000;
        } else {
            actor->unk84 &= ~0x20000000;
        }
    }
}
