#include <ultra64.h>

#include "functions.h"
#include "variables.h"

f32 func_150489B0(u8 angle) {
#if defined(__sgi) && !defined(__GNUC__)
    /* Retail addresses the same quarter-wave table from four linker anchors.
     * Scale first, then negate the byte offset on the reflected quadrants. */
    s32 offset = angle * (s32)sizeof(f32);
    f32 result;

    if (angle >= 65) {
        if (angle >= 129) {
            if (angle >= 193) {
                result = *(f32 *)((u32)D_8009A620 + (-offset));
            } else {
                result = -*(f32 *)((u32)D_8009A020 + offset);
            }
        } else {
            result = -*(f32 *)((u32)D_8009A420 + (-offset));
        }
    } else {
        result = D_8009A220[angle];
    }
    return result;
#else
    /* Keep native reads within the table and preserve negative zero at 192. */
    if (angle <= 64) return D_8009A220[angle];
    if (angle <= 128) return -D_8009A220[128 - angle];
    if (angle <= 192) return -D_8009A220[angle - 128];
    return D_8009A220[256 - angle];
#endif
}

f32 func_15048A40(u8 angle) {
    /* A quarter turn back maps sine to the byte-angle cosine table. */
    s32 phase = angle - 0x40;

    return func_150489B0((u8)phase);
}

f32 func_15048A70(f32 arg0, f32 arg1) {
    f32 tmp = arg0 - arg1;
    if (tmp > 180.0f) {
        arg0 -= 360.0f;
    } else {
        if (tmp <= -180.0f) {
            arg1 -= 360.0f;
        }
    }
    return arg1 - arg0;
}

s32 func_15048AD0(s32 arg0, s32 arg1) {
    s32 temp_v0 = arg0 - arg1;
    if (temp_v0 >= 181) {
        arg0 = arg0 - 360;
    } else {
        if (temp_v0 < -179) {
            arg1 = arg1 - 360;
        }
    }
    return arg1 - arg0;
}
