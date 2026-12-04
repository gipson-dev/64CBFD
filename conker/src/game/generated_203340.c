#include <ultra64.h>

extern u8 D_80038080;
extern s32 D_800BE570;
extern u8 D_800BE574;
extern u8 D_800BE575;
extern s32 D_800BE9F0;

void func_100043B4(s32 *, u32);

/* Retail C recoveries and remaining placeholders for asm/203340.s. */

s32 func_151D5E90() {
    return 0;
}

extern s32 D_800BE620;
extern s32 D_800BE624;

/* Soften the captured RGBA5551 framebuffer using cached original neighbors.
 * Retail keeps the two leading pixels and reads one backed trailing pixel.
 * Preserve the existing o32 integer-address ABI and observed width return. */
s32 func_151D61B0(s32 framebuffer_address) {
    s32 height = D_800BE624;
    s32 width = D_800BE620;
    u16 *row = (u16 *)framebuffer_address;
    u16 *current;
    u16 left;
    u16 center;
    u16 right;
    s32 y;
    s32 x;
    s32 red;
    u16 green;
    s32 blue;

    for (y = 0; y < height; y++) {
        current = row + 1;
        center = row[1];
        right = row[2];
        for (x = 1; x < width - 1; x++) {
            left = center;
            center = right;
            right = current[2];
            red = ((center >> 11) & 31) + ((left >> 12) & 15) + ((right >> 12) & 15);
            /* Preserve the halfword channel accumulation before packing. */
            green = (u16)(((center >> 6) & 31) + ((left >> 7) & 15)) + ((right >> 7) & 15);
            blue = (u16)(((center >> 1) & 31) + ((left >> 2) & 15)) + ((right >> 2) & 15);
            current[1] = ((red & 62) << 10) | ((green & 62) << 5) | (blue & 62) | 1;
            current++;
        }
        row += width;
    }
    return width;
}

s32 func_151D6418() {
    return 0;
}

void func_151D66F0(s32 arg0, s32 arg1) {
    if ((D_800BE9F0 == 6) && (D_80038080 == 0)) {
        return;
    }

    if (arg1 == 0) {
        arg0 = 0;
    }

    D_800BE574 = arg0;
    if (arg0 != 0) {
        D_800BE575 = arg1;
    } else {
        D_800BE575 = 0;
    }

    if ((arg0 == 0) && (D_800BE570 != 0)) {
        func_100043B4((s32 *)D_800BE570, 3);
        D_800BE570 = 0;
    }
}

s32 func_151D6778() {
    return 0;
}
