#include <ultra64.h>
#include "structs.h"

extern f32 D_80088990[4];
extern f32 D_800889A0[4];
extern f32 D_800889B0[4];
extern s32 D_800889C0[4];
extern s32 D_800889D0[4];

s32 func_1509BE40(s32 count, ...);
s32 func_1509BFB0(s32 count, ...);
void func_150495B0(f32 *position, f32 target, f32 *velocity,
                   f32 strength, f32 damping, f32 deltaTime);

/* Smooth four script channels and publish their byte values and view flags. */
void func_150E1860(struct108 *view) {
    s32 active;
    s32 channel;

    active = 0;
    view->unk84 |= 0x10;
    for (channel = 0; channel < 4; channel++) {
        if (func_1509BE40(1, D_800889C0[channel], 6, 0x9000)) {
            D_800889A0[channel] = 192.0f;
            active = 1;
            view->unk84 |= 0x80021010;
        } else {
            D_800889A0[channel] = 255.0f;
        }
        func_150495B0(&D_80088990[channel], D_800889A0[channel], &D_800889B0[channel],
                      4.0f, 6.0f, view->unk7B4);
        func_1509BFB0(1, D_800889D0[channel], 0x12, (u8)(u32)D_80088990[channel]);
    }
    if (!active) {
        view->unk84 &= 0x7FFDEFFF;
    }
    if (func_1509BE40(1, 0x403D, 6, 0x2000)) {
        view->unk84 &= 0x7FFFFFFF;
    } else {
        view->unk84 |= 0x80000000;
    }
}
