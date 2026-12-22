#include <ultra64.h>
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

#pragma GLOBAL_ASM("asm/nonmatchings/generated_1FFB70/func_151D275C.s")

#pragma GLOBAL_ASM("asm/nonmatchings/generated_1FFB70/func_151D2830.s")
