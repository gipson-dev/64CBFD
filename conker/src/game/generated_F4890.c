#include <ultra64.h>

extern f32 D_800A04B0;
extern s32 D_800BE9E4;
void func_151616D0(u8, u8, s32);
s32 func_150ADA20(void);
u16 func_10010F30(s32, u16, u8, s16, u8);

/* Update intensity from the countdown and signal transitions into and out of state 2. */
s32 func_150C73E0(u8 *state, u8 *owner) {
    f32 intensity;
    f32 step;

    intensity = *(s32 *)(state + 0x3C) / 255.0f;
    if (*(s32 *)(state + 0x38) == 0) {
        state[0x13] = 12;
        if (*(s32 *)(owner + 0x2E4) != 0) {
            func_151616D0(17, 65, 0);
            *(s32 *)(owner + 0x2E4) = 0;
        }
        return 0;
    }
    if (*(s32 *)(state + 0x38) < 60) {
        intensity = ((*(s32 *)(state + 0x38) / 60.0f) * 0.25f) * (func_150ADA20() & 1U);
    } else if (*(s32 *)(state + 0x38) < 300) {
        step = (*(s32 *)(state + 0x38) - 60) / 240.0f;
        intensity = step * 0.75f + 0.25f;
    } else if (*(s32 *)(state + 0x38) < 330.0f) {
        step = .25f;
        if (intensity > 1.0f - step) {
            intensity = 0.25f;
        } else {
            intensity += step;
        }
    } else {
        intensity += (1.0f - intensity) * D_800A04B0;
    }
    if (D_800BE9E4 >= *(s32 *)(state + 0x38)) {
        *(s32 *)(state + 0x38) = 0;
    } else {
        *(s32 *)(state + 0x38) -= D_800BE9E4;
    }
    *(s32 *)(state + 0x3C) = (s32)(intensity * 255.0f);
    if (intensity != 0.0f) {
        if (state[0x13] != 2) {
            func_10010F30((func_150ADA20() & 7) + 0x44B, 32000, 64, 0, 0);
        }
        state[0x13] = 2;
        if (*(s32 *)(owner + 0x2E4) != 1) {
            func_151616D0(17, 64, 0);
            *(s32 *)(owner + 0x2E4) = 1;
        }
    } else {
        state[0x13] = 12;
        if (*(s32 *)(owner + 0x2E4) != 0) {
            func_151616D0(17, 65, 0);
            *(s32 *)(owner + 0x2E4) = 0;
        }
    }
    return 0;
}
