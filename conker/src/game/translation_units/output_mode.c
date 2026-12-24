#include <ultra64.h>

/* Compute the primary four output components for the selected mode. */
void func_151441A4(s16 *out0, s16 *out1, s16 *out2, s16 *out3,
    u8 input0, u8 input1, u8 input2, u8 input3,
    u8 direct0, u8 direct1, u8 direct2, u8 direct3, u8 scale, u8 mode) {
    switch (mode) {
    case 2:
        *out0 = direct0;
        *out1 = direct1;
        *out2 = direct2;
        *out3 = direct3;
        break;
    case 0:
        *out3 = 0;
        *out0 = *out1 = *out2 = *out3;
        break;
    case 1:
        *out2 = 0;
        *out0 = *out1 = *out2;
        *out3 = direct3;
        break;
    case 3:
        *out0 = (input0 * scale) >> 8;
        *out1 = (input1 * scale) >> 8;
        *out2 = (input2 * scale) >> 8;
        *out3 = 0;
        break;
    case 4:
        *out0 = (input0 * scale) >> 8;
        *out1 = (input1 * scale) >> 8;
        *out2 = (input2 * scale) >> 8;
        *out3 = 0;
        break;
    default:
        *out0 = (input0 * scale) >> 8;
        *out1 = (input1 * scale) >> 8;
        *out2 = (input2 * scale) >> 8;
        *out3 = 0;
        break;
    }
}
