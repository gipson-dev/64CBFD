#include <ultra64.h>

extern s32 D_800DCD10[];

/* Store a signed 16.16 coefficient after saturation. */
void func_1515F040(f32 value, s32 index) {
    if (32767.0f <= value) {
        value = 32767.0f;
    } else if (value < -32768.0f) {
        value = -32768.0f;
    }
    value *= 65536.0f;
    D_800DCD10[index] = (s32) value;
}
