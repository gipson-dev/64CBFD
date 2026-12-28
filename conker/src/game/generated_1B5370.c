#include <ultra64.h>
extern f32 D_800DF70C[];

/* Five 36-byte color effects share a mode-specific state block. */

typedef struct ColorEffectRecord15187EC0 {
    u8 startRed;
    u8 startGreen;
    u8 startBlue;
    u8 targetRed;
    u8 targetGreen;
    u8 targetBlue;
    u8 currentRed;
    u8 currentGreen;
    u8 currentBlue;
    u8 padding[3];
    f32 blend;
    s32 mode;
    f32 rate;
    struct {
        s32 reserved;
        union { f32 phase; s32 step; } progress;
        union { f32 limit; s32 timer; } control;
    } state;
} ColorEffectRecord15187EC0;

extern ColorEffectRecord15187EC0 D_800DF700[];
extern s32 D_800DF7B4;

/* Append a color-effect record to the five-entry pool; return its index or -1. */
s32 func_15187EC0(s32 mode, f32 rate, u8 startRed, u8 startGreen,
                  u8 startBlue, u8 targetRed, u8 targetGreen, u8 targetBlue) {
    if (D_800DF7B4 < 5) {
        D_800DF700[D_800DF7B4].rate = rate;
        D_800DF700[D_800DF7B4].mode = mode;
        D_800DF700[D_800DF7B4].startRed = D_800DF700[D_800DF7B4].currentRed = startRed;
        D_800DF700[D_800DF7B4].startGreen = D_800DF700[D_800DF7B4].currentGreen = startGreen;
        D_800DF700[D_800DF7B4].startBlue = D_800DF700[D_800DF7B4].currentBlue = startBlue;
        D_800DF700[D_800DF7B4].targetRed = targetRed;
        D_800DF700[D_800DF7B4].targetGreen = targetGreen;
        D_800DF700[D_800DF7B4].targetBlue = targetBlue;
        bzero(&D_800DF700[D_800DF7B4].state, sizeof(D_800DF700[D_800DF7B4].state));
        return ++D_800DF7B4 - 1;
    }
    return -1;
}

s32 func_15187F90(void) {
    bzero(D_800DF700, 0xB4);
    D_800DF7B4 = 0;
}

void func_15187FC0(s32 arg0, s32 *arg1) {
    u8 *temp_v0;

    if (arg0 < D_800DF7B4) {
        if (arg0 >= 0) {
            temp_v0 = (u8 *)&D_800DF700[arg0];
            arg1[0] = temp_v0[6];
            arg1[1] = temp_v0[7];
            arg1[2] = temp_v0[8];
        }
    }
}

void func_15188010(s32 arg0, f32 *arg1) {
    if (arg0 < D_800DF7B4) {
        if (arg0 >= 0) {
            *arg1 = *(f32 *) ((u8 *) D_800DF70C + arg0 * 36);
        }
    }
}

void func_1518804C(s32 arg0, f32 arg1) {
    if (arg0 < D_800DF7B4) {
        if (arg0 >= 0) {
            if (arg1 > 1.0f) {
                arg1 = 1.0f;
            } else if (arg1 < 0.0f) {
                arg1 = 0.0f;
            }
            *(f32 *)((u8 *)D_800DF70C + arg0 * 36) = arg1;
        }
    }
}

extern f32 D_800BE9A4;
extern s32 D_800BE9E4;
extern u8 D_800A7390[];
s32 func_151EF610(void);
f32 sinf(f32);

/* Advance the active color effects and cache the interpolated RGB values. */
void func_151880C0(void) {
    s32 i;

    for (i = 0; i < D_800DF7B4; i++) {
        switch (D_800DF700[i].mode) {
        /* Manual blend set by func_1518804C. */
        case 0:
            break;
        /* Sinusoidal blend, with phase in radians. */
        case 1:
            D_800DF700[i].blend = (sinf(D_800DF700[i].state.progress.phase) + 1.0f) * 0.5f;
            D_800DF700[i].state.progress.phase += D_800DF700[i].rate * D_800BE9A4;
            if (D_800DF700[i].state.progress.phase >= 6.2831855f) {
                D_800DF700[i].state.progress.phase -= 6.2831855f;
            }
            break;
        /* A negative timer holds the flash on before the next delay. */
        case 2:
            if (D_800DF700[i].state.control.timer == 0) {
                D_800DF700[i].state.control.timer = -8;
                D_800DF700[i].blend = 1.0f;
            } else if (D_800DF700[i].state.control.timer < 0) {
                D_800DF700[i].state.control.timer += D_800BE9E4;
                if (D_800DF700[i].state.control.timer >= 0) {
                    D_800DF700[i].blend = 0.0f;
                    if (++D_800DF700[i].state.progress.step >= 8U) {
                        D_800DF700[i].state.progress.step = 0;
                    }
                    D_800DF700[i].state.control.timer = D_800A7390[D_800DF700[i].state.progress.step];
                }
            } else {
                D_800DF700[i].state.control.timer -= D_800BE9E4;
                if (D_800DF700[i].state.control.timer < 0) {
                    D_800DF700[i].state.control.timer = 0;
                }
            }
            break;
        /* Alternate rising and falling ramps with randomized holds. */
        case 3:
            switch (D_800DF700[i].state.progress.step) {
            case 0:
                D_800DF700[i].blend += D_800DF700[i].rate * D_800BE9E4;
                if (D_800DF700[i].blend >= D_800DF700[i].state.control.limit) {
                    D_800DF700[i].blend = D_800DF700[i].state.control.limit;
                    if (D_800DF700[i].state.control.limit == 1.0f) {
                        D_800DF700[i].state.control.limit = ((func_151EF610() & 1) == 0) ? 0.0f : 0.5f;
                        D_800DF700[i].state.progress.step = 2;
                    } else {
                        D_800DF700[i].state.progress.step = 1;
                        D_800DF700[i].state.control.timer = func_151EF610() % 30 + 30;
                    }
                }
                break;
            case 1:
                D_800DF700[i].state.control.timer -= D_800BE9E4;
                if (D_800DF700[i].state.control.timer <= 0) {
                    D_800DF700[i].state.progress.step = (func_151EF610() % 2) * 2;
                    if (D_800DF700[i].state.progress.step == 0) {
                        D_800DF700[i].state.control.limit = 1.0f;
                    } else {
                        D_800DF700[i].state.control.limit = 0.0f;
                    }
                }
                break;
            case 2:
                D_800DF700[i].blend -= D_800DF700[i].rate * D_800BE9E4;
                if (D_800DF700[i].blend <= D_800DF700[i].state.control.limit) {
                    D_800DF700[i].blend = D_800DF700[i].state.control.limit;
                    if (D_800DF700[i].state.control.limit == 0.0f) {
                        D_800DF700[i].state.progress.step = 3;
                        D_800DF700[i].state.control.timer = func_151EF610() % 30 + 30;
                    } else {
                        D_800DF700[i].state.progress.step = 1;
                        D_800DF700[i].state.control.timer = func_151EF610() % 30 + 30;
                    }
                }
                break;
            case 3:
                D_800DF700[i].state.control.timer -= D_800BE9E4;
                if (D_800DF700[i].state.control.timer <= 0) {
                    D_800DF700[i].state.progress.step = 0;
                    D_800DF700[i].state.control.limit = ((func_151EF610() & 1) == 0) ? 0.5f : 1.0f;
                }
                break;
            }
            break;
        }
        D_800DF700[i].currentRed = D_800DF700[i].startRed + (D_800DF700[i].targetRed - D_800DF700[i].startRed) * D_800DF700[i].blend;
        D_800DF700[i].currentGreen = D_800DF700[i].startGreen + (D_800DF700[i].targetGreen - D_800DF700[i].startGreen) * D_800DF700[i].blend;
        D_800DF700[i].currentBlue = D_800DF700[i].startBlue + (D_800DF700[i].targetBlue - D_800DF700[i].startBlue) * D_800DF700[i].blend;
    }
}
