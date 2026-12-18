#include <ultra64.h>
#include "functions.h"
#include "actor_commands.h"

extern u8 D_800BEAC0;
extern struct108 *D_800DBFF0;
extern f32 D_800BE6C0[], D_800BE6D0[];
extern f32 D_80096910, D_80096914, D_80096918, D_8009691C;
extern s8 D_800DCD30[][3];
f32 sinf(f32);
f32 cosf(f32);

/* Smooth the camera angles and pack a signed unit direction for this view. */
void func_1501B320(s32 view) {
    f32 x, z;
    f32 angle;
    /* Retain the stack copy across the first angle helper call. */
    volatile f32 blend;
    f32 pitch;
    f32 y, horizontal;
    f32 heading;

    if (!D_800BEAC0) {
        if (D_800DBFF0[view].unk698) {
            blend = D_80096910;
        } else if (D_800DBFF4.word) {
            blend = 1.0f;
        } else {
            blend = D_80096914;
        }
        /* Convert the vertical angle to a signed offset. */
        pitch = D_800DBFF0[view].unk388;
        heading = D_800DBFF0[view].unk380;
        if (pitch < 0.0f) {
            pitch += 360.0f;
        } else if (pitch >= 360.0f) {
            pitch -= 360.0f;
        }
        if (pitch > 180.0f) {
            pitch -= 360.0f;
        }

        D_800BE6C0[view] += (pitch - D_800BE6C0[view]) * blend;
        D_800BE6D0[view] += blend * func_15048A70(D_800BE6D0[view], heading);
        if (D_800BE6D0[view] < 0.0f) {
            D_800BE6D0[view] += 360.0f;
        } else if (D_800BE6D0[view] >= 360.0f) {
            D_800BE6D0[view] -= 360.0f;
        }

        /* Limit heading lag to a quarter turn before wrapping again. */
        angle = func_15048A70(D_800BE6D0[view], heading);
        if (fabsf(angle) > 90.0f) {
            D_800BE6D0[view] = heading - (angle < 0 ? -1 : 1) * 90.0f;
        }
        if (D_800BE6D0[view] < 0.0f) {
            D_800BE6D0[view] += 360.0f;
        } else if (D_800BE6D0[view] >= 360.0f) {
            D_800BE6D0[view] -= 360.0f;
        }

        /* Truncate each signed component after scaling to byte range. */
        angle = D_800BE6C0[view] * D_80096918;
        y = -sinf(angle);
        horizontal = cosf(angle);
        angle = D_800BE6D0[view] * D_8009691C;
        x = sinf(angle) * horizontal;
        z = cosf(angle) * horizontal;
        D_800DCD30[view][0] = (s32)(x * 127.0f);
        D_800DCD30[view][1] = (s32)(y * 127.0f);
        D_800DCD30[view][2] = (s32)(z * 127.0f);
    }
}

void func_1501B640(s32 arg0) {
    func_1501B320(arg0);
}

s32 func_1501B660() {
    return 0;
}
