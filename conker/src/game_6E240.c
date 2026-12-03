#include <ultra64.h>
#include "functions.h"
#include "variables.h"

/* Generated placeholder declarations. */
void func_15040D9C(u32);
void func_15040FCC(u32);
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

/* Draw an outline in the captured framebuffers and clear its interior. */
void func_15040FCC(u32 column) {
    s32 column_index;
    s32 row_index;
    u32 pixel_row;
    u16 *other;
    u16 *current;
    u16 *scratch;

    other = (u16 *)D_8002AAE8[!D_800BE9C0];
    current = (u16 *)D_8002AAE8[D_800BE9C0];
    scratch = (u16 *)D_800BE9C4;
    for (column_index = 0; column_index < 8; column_index++) {
        u32 pixel_index = column + column_index + (u32)D_800BE620 * 225 + 200;
        other[pixel_index] = 0xF800;
        current[pixel_index] = 0xF800;
        scratch[pixel_index] = 0;
    }
    for (row_index = 1; row_index < 7; row_index++) {
        for (column_index = 0; column_index < 14; column_index += 7) {
            u32 pixel_index;
            pixel_row = row_index + 225;
            pixel_index = column + column_index + (u32)D_800BE620 * pixel_row + 200;
            other[pixel_index] = 0xF800;
            current[pixel_index] = 0xF800;
            scratch[pixel_index] = 0;
        }
    }
    for (row_index = 1; row_index < 7; row_index++) {
        for (column_index = 1; column_index < 7; column_index++) {
            u32 pixel_index;
            pixel_row = row_index + 225;
            pixel_index = column + column_index + (u32)D_800BE620 * pixel_row + 200;
            other[pixel_index] = 0;
            current[pixel_index] = 0;
            scratch[pixel_index] = 0;
        }
    }
    for (column_index = 0; column_index < 8; column_index++) {
        u32 pixel_index;
        pixel_row = row_index + 225;
        pixel_index = column + column_index + (u32)D_800BE620 * pixel_row + 200;
        other[pixel_index] = 0xF800;
        current[pixel_index] = 0xF800;
        scratch[pixel_index] = 0;
    }
}

void func_1504129C(void) {
    s32 i = 0;
    do {} while (++i < 0x18000000);
}
