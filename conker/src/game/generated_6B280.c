#include <ultra64.h>
#include "structs.h"

/* Indexed resource records from asm/6B280.s. */

extern struct160 *D_800C6650;
extern s32 D_800C6654;

void func_1503DDD0(s32 index) {
    if ((index < 0) || ((u32)index >= (u32)D_800C6654)) {
        return;
    }

    D_800C6650[index].unk6 = 2;
    /* Only a contiguous run of marked records can leave the active range. */
    index = D_800C6654 - 1;
    while (D_800C6654 != 0 && ((u16)D_800C6650[index].unk6 & 2)) {
        --D_800C6654;
        index--;
    }
}
