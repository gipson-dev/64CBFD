#include <ultra64.h>
#include "structs.h"

extern f32 D_80088990[4];
extern f32 D_800889A0[4];
extern f32 D_800889B0[4];
extern s32 D_800889C0[4];
extern s32 D_800889D0[4];

s32 func_1509BE40(s32 count, ...);
void func_1509BFB0(s32 count, s32 key, s32 command, ...);
void func_150495B0(f32 *position, f32 target, f32 *velocity,
                   f32 strength, f32 damping, f32 deltaTime);

/* Smooth four script channels and publish their byte values and view flags. */
void func_150E1860(struct108 *view) {
    f32 *target;
    f32 *current;
    s32 *output;
    s32 *query;
    f32 *velocity;
    s32 active;
    s32 *limit;

    view->unk84 |= 0x10;
    active = 0;
    query = D_800889C0;
    target = D_800889A0;
    current = D_80088990;
    velocity = D_800889B0;
    output = D_800889D0;
    limit = &D_800889D0[4];
    do {
        if (func_1509BE40(1, *query, 6, 0x9000)) {
            *target = 192.0f;
            active = 1;
            view->unk84 |= 0x80021010;
        } else {
            *target = 255.0f;
        }
        func_150495B0(current, *target, velocity, 4.0f, 6.0f,
                     view->unk7B4);
        func_1509BFB0(1, *output, 0x12, (u8)(u32)*current);
        output++;
        query++;
        target++;
        current++;
        velocity++;
    } while (output != limit);
    if (!active) {
        view->unk84 &= 0x7FFDEFFF;
    }
    if (func_1509BE40(1, 0x403D, 6, 0x2000)) {
        view->unk84 &= 0x7FFFFFFF;
    } else {
        view->unk84 |= 0x80000000;
    }
}
