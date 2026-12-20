#include <ultra64.h>
extern u8 D_80084494;
extern s8 D_80084490;
extern s32 D_8008448C;
extern f32 D_800C6850;
extern s32 D_80084488;

typedef struct ControllerAxes1503F9F0 { u16 buttons; s8 x, y; } ControllerAxes1503F9F0;
extern ControllerAxes1503F9F0 **D_800BE728;
extern s16 D_80084484;
/* Sample the controller axes every fifth tick, consuming movement outside the dead zone. */
void func_1503F9F0(s16 slot, s16 *x, s16 *y) {
    s16 countdown;
    ControllerAxes1503F9F0 *pad;
    s32 value;

    pad = D_800BE728[slot];
    countdown = D_80084484 - 1;
    if (countdown != 0) {
        D_80084484 = countdown;
        *x = 0;
        *y = 0;
    } else {
        /* The table lookup has consumed slot; reuse its signed local for X. */
        slot = pad->x;
        D_80084484 = 5;
        if (slot < -20 || slot > 20) {
            *x = slot;
        } else {
            *x = 0;
        }
        value = pad->y;
        if (value < -20 || value > 20) {
            *y = value;
        } else {
            *y = 0;
        }
        pad->x = 0;
        pad->y = 0;
        *x = *x < -1 ? -1 : *x > 1 ? 1 : *x;
        *y = *y < -1 ? -1 : *y > 1 ? 1 : *y;
    }
}

void func_1503FB08(void) {
    D_80084488 = 0;
    D_800C6850 = 0.0f;
    D_8008448C = 0;
    D_80084490 = 0x1E;
    D_80084494 = 0;
}

f32 fabsf(f32);
#pragma intrinsic (fabsf)
extern u16 D_800BE710;
extern u8 D_80084498;
extern s32 D_800BE9E4, D_800BE620;
extern u8 *D_800D2E4C;
extern Gfx D_800859A0[];
extern u8 D_80098930[], D_80098944[], D_80098948[], D_8008449C[];

s32 func_1509CB68(void);
void func_15017790(void);
void func_150177F8(void);
s32 func_1509CA98(u32 key);
s32 func_1509CA10(s32 index);
s32 func_1509CA78(s32 index);
void func_150428D4(u8 *text, s32 *width, s32 *height, s32 *offset);
Gfx *func_150417AC(Gfx *, f32, f32, u8 *, u8, u8, u8, u8, f32, f32, s32);

/* Scroll the task list and return the chosen task, -1 to exit or -2 to keep drawing. */
s32 func_1503FB40(Gfx **dl, u16 cancel, u16 select) {
    u16 buttons = D_800BE710;
    u8 visible;
    u8 first;
    s16 stickX, stickY;
    u8 alpha = 0;
    u8 line = 0;
    s32 y;
    s32 row = 0;
    s32 width = 0;
    s32 height = 0;
    s32 offset;
    s32 count;
    s32 current;
    s32 task;
    u8 *label;
    s32 extraHeight;
    f32 x, textY;
    s32 dotWidth, dotHeight;
    f32 dotX, dotY;
    s32 step;

    /* The task table must contain at least one entry for wraparound. */
    count = func_1509CB68();
    gSPDisplayList((*dl)++, D_800859A0);
    visible = count < 19 ? count : 19;
    y = 1;
    /* Hold both shoulder buttons to reset tasks and suppress selection for 60 ticks. */
    if (!D_8008448C && (buttons & 0x20) && (buttons & 0x10)) {
        D_8008448C = 60;
        func_15017790();
        func_150177F8();
    }
    if (D_8008448C) {
        buttons = 0;
        D_8008448C -= D_800BE9E4;
        if (D_8008448C <= 0) {
            D_8008448C = 0;
        }
    }
    if ((buttons & select) &&
        !(D_800D2E4C[func_1509CA98(D_80084498 + 1) >> 3] & (1 << (func_1509CA98(D_80084498 + 1) & 7)))) {
        return func_1509CA98(D_80084498 + 1);
    }
    if ((buttons & cancel) || (buttons & 0x4000)) {
        return -1;
    }
    func_1503F9F0(0, &stickX, &stickY);
    if (D_80084488) {
        D_800C6850 += 1.25f * (D_80084488 * D_800BE9E4);
        D_800C6850 = D_800C6850 < -11.0f ? -11.0f : D_800C6850 > 11.0f ? 11.0f : D_800C6850;
        if (fabsf(D_800C6850) >= 11.0f) {
            step = (D_800BE728[0]->buttons & 0x2000) ? 3 : 1;
            if (D_80084488 == 1) {
                D_80084498 -= step;
                if (D_80084498 > count) {
                    D_80084498 += count;
                }
            } else if (D_80084488 == -1) {
                D_80084498 = (D_80084498 + step) % count;
            }
            D_80084488 = 0;
            D_800C6850 = 0.0f;
        }
    } else if ((buttons & 4) || stickY == -1) {
        D_80084488 = -1;
        D_800C6850 = 0.0f;
    } else if ((buttons & 8) || stickY == 1) {
        D_80084488 = 1;
        D_800C6850 = 0.0f;
    }
    first = D_80084498 - (u8)((visible - 1) >> 1);
    if (first > count) {
        first += count;
    }
    D_80084490 -= D_800BE9E4;
    if (D_80084490 <= 0) {
        D_80084490 = 30;
        D_80084494 ^= 1;
    }

    do {
        current = first;
        task = func_1509CA98(first + 1);
        if (D_8008448C) {
            label = D_80098930;
            func_150428D4(label, &width, &height, &offset);
        } else {
            func_150428D4((u8 *)func_1509CA10(task), &width, &height, &offset);
            if (D_800D2E4C[task >> 3] & (1 << (task & 7))) {
                if (D_80084498 == current) {
                    label = D_80084494 ? D_80098948 : (u8 *)func_1509CA10(task);
                    func_150428D4(label, &width, &extraHeight, &offset);
                } else {
                    label = (u8 *)func_1509CA10(task);
                }
            } else {
                label = (u8 *)func_1509CA10(task);
            }
        }
        x = D_800BE620 * 0.5f - (width >> 1);
        textY = y + 1.0f + D_800C6850;
        if (func_1509CA78(task) & 0x80000000) {
            func_150428D4(D_80098944, &dotWidth, &dotHeight, &offset);
            dotX = D_800BE620 * 0.5f - (dotWidth >> 1);
            dotY = y + 1.0f + D_800C6850;
            /* The separator inherits the preceding row alpha. */
            *dl = func_150417AC(*dl, dotX, dotY, D_80098944, 255, 255, 255, alpha,
                                  4096.0f, 4096.0f, strlen((char *)D_80098944));
            y += dotHeight;
            textY += dotHeight;
        }
        if (row < 3) {
            alpha = row * 64 + 64;
        } else if (row > visible - 3) {
            alpha = (visible - row) * 64;
        } else {
            alpha = 255;
        }
        if (!label) {
            label = D_8008449C;
        }
        if (!D_8008448C && (D_80084498 != current || D_80084488)) {
            *dl = func_150417AC(*dl, x, textY, label, 255, 255, 255, alpha,
                                  4096.0f, 4096.0f, strlen((char *)label));
        } else {
            *dl = func_150417AC(*dl, x, textY, label, 255, 0, 0, alpha,
                                  4096.0f, 4096.0f, strlen((char *)label));
        }
        first++;
        first %= count;
        row++;
        y += height;
        line++;
    } while (line < visible);
    return -2;
}
