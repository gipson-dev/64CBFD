#include <ultra64.h>

typedef struct {
    s8 reserved00[8];
    f32 fade;
    s8 reserved0C[20];
    u16 actions[5];
    s8 reserved2A[2];
    s8 page, reserved2D;
    s8 stickX[4], stickY[4], repeatX[4], repeatY[4];
    s8 mode, submenu, previousSubmenu, field41;
} TitleInputView;

extern u8 **D_800E0BD8;
extern s32 D_800BE9E4;
extern s8 *D_8008FDD4;
extern s8 D_8008FE6C[23], D_8008FE84[23], D_800E0BE0[28];
extern s8 D_800E0BE3, D_8008FDE4, D_8008FDE0;
extern u8 D_8008FE34;
extern f32 D_8008FE38, D_8008FE3C, D_8008FDE8;

void func_1504332C(u8, u8, u8, u8);
void func_15042D94(s32, s32, u8, u8 *, ...);
void func_150432FC(s16, s16);
void func_15042E3C(char *, ...);
u16 func_10010F30(s32, u16, u8, s16, u8);

extern s8 D_800AB64C[], D_800E0A84;
extern s16 D_800E0A82;
extern char D_800AB89C[], D_800AB8A0[], D_800AB8A4[], D_800AB8A8[], D_800AB8AC[];
extern char D_800AB8B0[], D_800AB8B4[], D_800AB8B8[], D_800AB8BC[];
extern u8 D_800AB8C4[], D_800AB8C8[];
extern f32 D_800AB9E4, D_800AB9E8, D_800ABA1C, D_800ABA20, D_800ABA24, D_800ABA28;
f32 sinf(f32);
f32 func_150497E0(f32 *, s32, f32);

#define SETTING_KEYS (((TitleInputView *)D_8008FDD4)->actions[0])
#define SETTING_TEXT(index) ((char *)D_800E0BD8[index])

/* Draw the enabled settings, then apply directional input and advance the cursor. */
void func_151E3344(u32 mask, s32 carousel, s32 arrows, u8 opacity, s8 fade) {
    s32 count;
    s32 i;
    s32 x, y;
    s32 visible;
    s32 top;
    s32 cursor;
    s32 pad0;
    s32 forward;
    s32 pad1;
    s32 half;
    s32 rows;
    s32 spacing;
    s32 value;
    s32 kind;
    s32 highlight;
    s32 alpha;
    s32 next;
    f32 xs[14], ys[14];
    f32 fraction;
    s8 fadedValue;
    s32 oldIndex;
    s32 oldValue;
    s32 pad2[2];

    /* Both callers supply a nonempty mask. The carousel uses three wrap points. */
    count = 0;
    for (i = 0; i < 23; i++) {
        if (mask & (1 << i))
            count++;
    }
    half = count >> 1;
    if (arrows && D_8008FDE8 != 0.0f)
        SETTING_KEYS &= ~3;
    top = 70;
    if (carousel) {
        rows = half;
        if (count >= 4 && (count & 1))
            rows++;
        spacing = 130 / (rows + 1);
        if (count >= 4)
            spacing -= 5;

        /* Close the spline at both ends for the four-point interpolator. */
        for (i = 0; i < count; i++) {
            next = i + 1;
            ys[i + 1] = top;
            if (i == 0) {
                xs[next] = 148;
                top += spacing;
            } else if (i < half) {
                xs[next] = 222;
                top += spacing;
                if (i + 1 != half || (count & 1))
                    top += 16;
            } else if (i == half) {
                if (count & 1) {
                    xs[next] = 222;
                } else {
                    xs[next] = 148;
                    top -= spacing;
                }
            } else {
                xs[next] = 74;
                top -= spacing + 16;
            }
        }
        top = 70;
        xs[0] = xs[count];
        ys[0] = ys[count];
        xs[count + 1] = xs[1];
        ys[count + 1] = ys[1];
        xs[count + 2] = xs[2];
        ys[count + 2] = ys[2];
        fraction = sinf(D_8008FE38 * D_800AB9E4 - D_800AB9E8) * 0.5f + 0.5f;
        half = 0;
        for (i = 0; i < 23; i++) {
            if (i < D_8008FE34 && (mask & (1 << i)))
                half++;
        }
        if (half >= count)
            half = 0;
    }
    if (fade) {
        D_800E0A82 += 92;
        if (D_800E0A82 > 255)
            D_800E0A82 = 255;
        alpha = D_800E0A82;
        if (alpha < 0)
            alpha = -alpha;
        alpha = (opacity * alpha) >> 8;
        if (alpha >= 254)
            alpha = 255;
        if (D_800E0A82 < 0)
            fadedValue = D_800E0A84;
        else
            fadedValue = D_800E0BE0[D_8008FE34];
    } else {
        D_800E0A82 = 255;
        alpha = opacity;
    }

    highlight = 0;
    cursor = 0;
    visible = 0;
    for (i = 0; i < 23; i++) {
        kind = D_800AB64C[cursor + 1];
        if (mask & (1 << i)) {
            value = D_800E0BE0[i];
            if (i == D_8008FE34)
                highlight = visible;
            if (carousel) {
                x = func_150497E0(xs, half, fraction);
                y = func_150497E0(ys, half, fraction);
                if (--half < 0)
                    half += count;
            } else {
                x = 148;
                y = top;
                top += 34;
            }
            func_1504332C(255, 255, 255, alpha);
            func_150432FC(x, y);
            if (D_800AB64C[cursor] >= 0) {
                func_15042E3C(SETTING_TEXT(D_800AB64C[cursor]));
            } else if (D_800AB64C[cursor] < -1) {
                func_150432FC(x, y + 9);
                func_15042E3C(D_800AB89C, -D_800AB64C[cursor]);
                func_150432FC(x, y + 22);
            }
            if (i == D_8008FE34 && D_8008FE38 <= 0.0f) {
                func_1504332C(255, 255, 255, alpha);
                if (fade)
                    value = fadedValue;
            } else if (fade) {
                func_1504332C(255, 255, 255, opacity);
            } else {
                func_1504332C(255, 255, 255, opacity >> 2);
            }
            if (kind < 0) {
                if (kind < -1)
                    func_15042E3C(D_800AB8A0, value - kind);
            } else {
                switch (kind) {
                case 127:
                    func_15042E3C(SETTING_TEXT(value != 0));
                    break;
                case 126:
                    func_15042E3C(D_800AB8A4, value);
                    break;
                case 122:
                    if (value == 0)
                        func_15042E3C(D_800AB8A8, SETTING_TEXT(115));
                    else
                        func_15042E3C(D_800AB8AC, value);
                    break;
                case 123:
                    if (D_800E0BE3 >= 3)
                        func_15042E3C(D_800AB8B0, SETTING_TEXT(45));
                    else
                        func_15042E3C(D_800AB8B4, value);
                    break;
                case 124:
                    func_15042E3C(D_800AB8B8, value * 1000);
                    break;
                case 125:
                    if (value >= 3)
                        func_15042E3C(D_800AB8BC, value, SETTING_TEXT(114));
                    else
                        func_15042E3C(SETTING_TEXT(115));
                    break;
                default:
                    func_15042E3C(SETTING_TEXT(D_800AB64C[cursor + value + 1]));
                    break;
                }
            }
            visible++;
        }

        /* Only enumerated values carry additional string indices. */
        switch (kind) {
        case 122:
        case 123:
        case 124:
        case 125:
        case 126:
        case 127:
            cursor += 2;
            break;
        default:
            if (kind >= 0)
                cursor += D_8008FE84[i] + 2;
            else
                cursor += 2;
            break;
        }
        if (D_800E0BE0[i] < D_8008FE6C[i]) {
            D_800E0BE0[i] = D_8008FE6C[i];
            D_8008FDE0 = 1;
        }
        if (D_800E0BE0[i] > D_8008FE84[i]) {
            D_800E0BE0[i] = D_8008FE84[i];
            D_8008FDE0 = 1;
        }
    }
    /* The descriptor walk is complete. Reuse its cursor for the selected setting. */
    cursor = D_8008FE34;
    forward = 1;
    if (D_800E0A82 != 255)
        SETTING_KEYS = 0;
    oldIndex = cursor;
    oldValue = D_800E0BE0[cursor];
    if (D_8008FE38 <= 0.0f) {
        i = 0;
        if (carousel) {
            if (SETTING_KEYS & 1) {
                D_800E0BE0[cursor]++;
                D_8008FDE0 = 1;
                i = 1;
            } else if (SETTING_KEYS & 2) {
                D_800E0BE0[cursor]--;
                D_8008FDE0 = 1;
                i = 1;
            } else if (SETTING_KEYS & 8) {
                D_8008FE3C = D_800ABA1C;
            } else if (SETTING_KEYS & 4) {
                if (--cursor < 0)
                    cursor += 23;
                D_8008FE3C = D_800ABA20;
                forward = 0;
                D_8008FE38 = 1.0f;
            }
            if (i && cursor == 2)
                D_800E0BE0[3] = 2;
        } else {
            if (SETTING_KEYS & 4) {
                D_800E0BE0[cursor]--;
                D_8008FDE0 = 1;
                i = 1;
            } else if (SETTING_KEYS & 8) {
                D_800E0BE0[cursor]++;
                D_8008FDE0 = 1;
                i = 1;
            } else if (SETTING_KEYS & 2) {
                D_8008FE3C = 1.0f;
            } else if (SETTING_KEYS & 1) {
                if (--cursor < 0)
                    cursor += 23;
                D_8008FE38 = 0.0f;
                forward = 0;
            }
            if (i && cursor == 2)
                D_800E0BE0[3] = 2;
        }
        if (SETTING_KEYS & 15)
            func_10010F30(0x4FF, 18000, 64, 0, 0);
        if (D_800E0BE0[cursor] < D_8008FE6C[cursor]) {
            D_800E0BE0[cursor] = D_8008FE84[cursor];
            D_8008FDE0 = 1;
        }
        if (D_800E0BE0[cursor] > D_8008FE84[cursor]) {
            D_800E0BE0[cursor] = D_8008FE6C[cursor];
            D_8008FDE0 = 1;
        }
    }
    D_8008FE38 += D_8008FE3C * D_800BE9E4;
    if (D_8008FE38 >= 1.0f) {
        if (++cursor >= 23)
            cursor -= 23;
        D_8008FE3C = 0.0f;
        D_8008FE38 = 0.0f;
    } else if (D_8008FE38 <= 0.0f) {
        D_8008FE3C = 0.0f;
        D_8008FE38 = 0.0f;
    }
    while (forward && !(mask & (1 << cursor))) {
        if (++cursor >= 23)
            cursor -= 23;
    }
    while (!forward && !(mask & (1 << cursor))) {
        if (--cursor < 0)
            cursor += 23;
    }
    if (cursor == oldIndex && oldValue != D_800E0BE0[cursor]) {
        D_800E0A82 = -255;
        D_800E0A84 = oldValue;
    }
    D_8008FE34 = cursor;
    /* The two arrow widths coincide even while the row changes. */
    if (arrows) {
        x = 100;
        y = 100;
        i = (x + D_8008FDE8 * (y - x)) * 0.5f;
        value = (70 + D_8008FDE4 * 34) + D_8008FDE8 * ((highlight - D_8008FDE4) * 34);
        i += 20.0f * sinf(D_8008FDE8 * D_800ABA24);
        func_1504332C(255, 255, 255, opacity);
        func_15042D94(i + 148, value, 1, D_800AB8C4, 26);
        func_15042D94(148 - i, value, 1, D_800AB8C8, 26);
        if (highlight != D_8008FDE4) {
            D_8008FDE8 += D_800ABA28 * D_800BE9E4;
            if (D_8008FDE8 >= 1.0f) {
                D_8008FDE4 = highlight;
                D_8008FDE8 = 0.0f;
            }
        }
    }
}
#undef SETTING_KEYS
#undef SETTING_TEXT
