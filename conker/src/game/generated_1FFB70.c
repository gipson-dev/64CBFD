#include <ultra64.h>
#include "structs.h"
extern u8 *D_800DD0E0;

/* Non-matching placeholders for the text-only asm slice asm/1FFB70.s. */

void *func_15167A68(s32, s32, s32, s32, u8, u8);

typedef struct {
    u8 header[0xE];
    s16 field0E, id, field12, field14;
    s8 state;
} Entry1FFB70;

/* Create the active entry later located by ID in func_151D2718. */
void func_151D26C0(s16 id) {
    Entry1FFB70 *entry = func_15167A68(0x3C, 1, sizeof(Entry1FFB70), 0, 0xFF, 1);

    entry->field14 = 0;
    entry->field12 = 0;
    entry->field0E = 0;
    entry->state = 1;
    entry->id = id;
}

void func_151D2718(arg0)
s16 arg0;
{
    u8 *ptr = D_800DD0E0;
    s32 val = -2;

    if (ptr != 0) {
        do {
            if (arg0 == *(s16 *) (ptr + 0x10)) {
                *(s8 *) (ptr + 0x16) = val;
            }
            ptr = *(u8 **) (ptr + 8);
        } while (ptr != 0);
    }
}

extern s32 D_800BE9E4;
void func_1516972C(struct102 *);

/* Advance the entry fade and cycle its phase until it leaves the active range. */
void func_151D275C(Entry1FFB70 *entry) {
    entry->field0E += D_800BE9E4 * entry->state;
    if (entry->state > 0 && entry->field0E > 236) {
        entry->field14 = (u32)(296 - entry->field0E) << 2;
        if (entry->field14 < 0) {
            entry->field14 = 0;
        }
    } else {
        entry->field14 = entry->field0E * 2;
    }
    if (entry->field14 >= 128) {
        entry->field14 = 128;
    }
    entry->field12++;
    if (entry->field12 >= 256) {
        entry->field12 -= 256;
    }
    if (entry->field0E > 300 || entry->field0E < 0) {
        func_1516972C((struct102 *)entry);
    }
}

#pragma GLOBAL_ASM("asm/nonmatchings/generated_1FFB70/func_151D2830.s")
