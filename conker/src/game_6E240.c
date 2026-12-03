#include <ultra64.h>
#include "functions.h"
#include "variables.h"

/* Generated placeholder declarations. */
void func_15040D9C(u32);
s32 func_15040FCC();
/* End generated placeholder declarations. */

void func_15040D90(s32 arg0) {

}

/* Preserve the carried buffer cursor across all marker pixel updates. */
void func_15040D9C(u32 column) {
    u32 row;
    u32 index;
    u16 *cursor;

    cursor = (u16 *)D_8002AAE8[!D_800BE9C0];
    for (row = 0; row < 8; row++) {
        for (index = 0; index < 8; index++) {
            cursor[column + index + (u32)D_800BE620 * (row + 225) + 200] = 0xF800;
            cursor = (u16 *)D_8002AAE8[D_800BE9C0];
            cursor[column + index + (u32)D_800BE620 * (row + 225) + 200] = 0xF800;
            cursor = (u16 *)D_800BE9C4;
            cursor[column + index + (u32)D_800BE620 * (row + 225) + 200] = 0;
        }
    }
}

/* Non-matching C placeholders for asm/nonmatchings/game_6E240/func_15040FCC.s. */
s32 func_15040FCC() {
    return 0;
}

void func_1504129C(void) {
    s32 i = 0;
    do {} while (++i < 0x18000000);
}
