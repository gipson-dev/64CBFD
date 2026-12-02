#include <ultra64.h>

typedef struct {
    u8 pad0[0x14];
    s32 direction;
    u8 pad18[0xC];
    u32 ticks;
    f32 angle;
} PivotSteering1512D390;

extern f32 D_800BE9A4;
extern f32 D_800A36E0;
void func_1508EF80(f32 *, f32 *, f32, f32 *);

/* Accelerate or damp the actor's steering angle, then rotate around its pivot. */
void func_1512D390(u8 *actor) {
    u16 buttons;
    PivotSteering1512D390 *state;

    buttons = **(u16 **)(actor + 0x36C);
    state = (PivotSteering1512D390 *)(actor + 0x69C);
    if ((buttons & 3) && !(*(u32 *)(actor + 0x84) & 0x200000)) {
        if (*(u32 *)(actor + 0x698) == 0) {
            *(s32 *)(actor + 0x6B0) = (buttons & 1) ? 1 : -1;
            state->ticks++;
            state->angle += (f32)*(s32 *)(actor + 0x6B0) * 0.5f * D_800BE9A4;
            state->angle = state->angle < -10.0f ? -10.0f :
                state->angle > 10.0f ? 10.0f : state->angle;
            if (*(u32 *)(actor + 0x2C) & 0x400) {
                state->ticks = 20;
            } else {
                func_1508EF80((f32 *)(actor + 0x2F8), (f32 *)(actor + 0x2A4),
                    state->angle * D_800BE9A4 / 2.5f, (f32 *)(actor + 0x2F8));
            }
        }
    } else if (state->angle != 0.0f) {
        state->angle -= state->angle * D_800A36E0 * D_800BE9A4;
        func_1508EF80((f32 *)(actor + 0x2F8), (f32 *)(actor + 0x2A4),
            state->angle * D_800BE9A4 / 2.5f, (f32 *)(actor + 0x2F8));
    }
}
