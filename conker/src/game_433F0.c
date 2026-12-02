#include <ultra64.h>
#include "functions.h"
#include "variables.h"

s32 func_151E5FAC(void);

void func_15015F40(s16 arg0, s32 arg1) {
    switch (arg1) {
        case 0x1A:
        case 0x24:
        case 0x2B:
        case 0x2D:
        case 0x30:
        case 0x33:
        case 0x34:
        case 0x3F:
            D_800BE616 = 1;
            D_800BE9E8 = func_151E5FAC() - 1;
            break;
        default:
            D_800BE616 = 0;
            D_800BE9E8 = arg0 - 1;
            break;
    }
}

extern s32 D_800BE658, D_800BE65C, D_800BE660;
extern s16 D_800BE668[];

/* Set the screen dimensions, subview dimensions and viewport center table. */
s32 func_15015FBC(s32 width, s32 height) {
    s32 *widths;
    s32 *heights;
    s32 halfWidth, halfHeight, quarterWidth, quarterHeight;
    s16 threeQuarterWidth, threeQuarterHeight;
    s16 *points;

    D_800BE638 = width;
    D_800BE650 = height;
    widths = D_800BE63C;
    heights = D_800BE654;
    do {
        widths[0] = width;
        heights[0] = height;
        if ((u32)heights < (u32)&D_800BE660) {
            if ((u32)heights >= (u32)&D_800BE658) {
                widths[0] = width >> 1;
            }
            if ((u32)heights >= (u32)D_800BE654) {
                heights[0] >>= 1;
            }
        }
        widths[1] = width;
        heights[1] = height;
        if ((u32)heights < (u32)&D_800BE65C) {
            if ((u32)heights >= (u32)D_800BE654) {
                widths[1] = width >> 1;
            }
            if ((u32)heights >= (u32)&D_800BE650) {
                heights[1] >>= 1;
            }
        }
        heights += 2;
        widths += 2;
    } while (heights != D_800BE654 + 4);

    quarterHeight = height >> 2;
    threeQuarterHeight = quarterHeight * 3;
    quarterWidth = width >> 2;
    halfWidth = width >> 1;
    halfHeight = height >> 1;
    points = D_800BE668;
    points[0] = halfWidth; points[1] = halfHeight;
    points[2] = halfWidth; points[3] = halfHeight;
    points[4] = halfWidth; points[5] = halfHeight;
    points[6] = halfWidth; points[7] = halfHeight;
    threeQuarterWidth = quarterWidth * 3;
    points[8] = halfWidth; points[9] = halfHeight;
    points[10] = halfWidth; points[11] = quarterHeight;
    points[12] = halfWidth; points[13] = threeQuarterHeight;
    points[14] = halfWidth; points[15] = halfHeight;
    points[16] = 0; points[17] = 0;
    points[18] = 0; points[19] = 0;
    points[20] = quarterWidth; points[21] = quarterHeight;
    points[22] = threeQuarterWidth; points[23] = quarterHeight;
    points[24] = halfWidth; points[25] = threeQuarterHeight;
    points[26] = halfWidth; points[27] = halfHeight;
    points[28] = 0; points[29] = 0;
    points[30] = quarterWidth; points[31] = quarterHeight;
    points[32] = threeQuarterWidth; points[33] = quarterHeight;
    points[34] = quarterWidth; points[35] = threeQuarterHeight;
    points[36] = threeQuarterWidth; points[37] = threeQuarterHeight;
    points[38] = halfWidth; points[39] = halfHeight;
    return halfWidth;
}
