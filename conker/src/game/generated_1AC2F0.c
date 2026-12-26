#include <ultra64.h>
#include "structs.h"
extern u8 D_800BE616, D_800DDE3C[];
extern f32 D_800A72B4;
extern f32 D_800D9D10[][4][4];
extern f32 D_800A7280, D_800A7284, D_800A7288;
void func_150A7A00(f32 matrix[4][4], f32 x, f32 y, f32 z,
    f32 *outX, f32 *outY, f32 *outZ, f32 *outW);
typedef struct {
    u8 padding00[4]; f32 width, height;
    f32 extentX, extentY;
    u8 padding14[0x10];
    f32 top, bottom, left, right;
    u8 padding34[0x14C];
} OverlayViewport1AC2F0;
extern u8 *D_800BE628;
#define OVERLAY_VIEWS_1AC2F0 ((OverlayViewport1AC2F0 *)D_800BE628)
extern s8 D_800DDDAC[];
extern u8 D_800DDDC0[];
extern u16 D_800DDE10[];
extern s32 D_80082FA0;
extern u8 D_800DDD9C[];
extern u8 D_800DDD90[];
extern s32 D_800BE9E4;
extern u8 D_800DDD8C;
extern u8 D_800DDD8B;
extern u8 D_800DDD8A;
extern u8 D_800DDD89;
extern u8 D_800DDD88;
extern u16 D_800DDE08;
extern s32 D_800DDE28[];
extern s32 D_800DDDB0[];
extern u8 D_800DDDA0[];
extern f32 D_800DDDC8[];
extern f32 D_800DDDD8[];
extern f32 D_800DDDE8[][2];
extern u8 D_800DDE1C[];
extern u8 D_800DDE20[];
extern f32 D_800A72AC;
extern f32 D_800A72B0;

/* Non-matching placeholders for the text-only asm slice asm/1AC2F0.s. */

/* Publish a channel's RGB transition when its mode or active state requires it. */
void func_1517EE40(s32 red, s32 green, s32 blue, s32 duration, s8 mode, s32 channel) {
    u8 *color;

    if (mode != D_800DDDAC[channel] ||
        D_800DDDB0[channel] < D_800DDE28[channel] ||
        D_800DDDC0[channel] != 0) {
        color = &D_800DDDA0[channel * 3];
        color[1] = green;
        color[2] = blue;
        color[0] = red;
        D_800DDE28[channel] = duration;
        D_800DDDB0[channel] = 0;
        D_800DDDAC[channel] = mode;
        D_800DDDC0[channel] = 0;
    }
}

/* Return the channel's signed progress, preserving the 32-bit scaled product. */
s32 func_1517EF00(s32 channel) {
    s32 progress;

    if (D_800DDDC0[channel] != 0) {
        progress = D_800DDDC0[channel];
    } else {
        if (D_800DDE28[channel] != 0) {
            progress = (s32)((u32)D_800DDDB0[channel] * 255U) / D_800DDE28[channel];
            if (progress > 255) {
                progress = 255;
            }
        } else {
            progress = 255;
        }
        if (D_800DDDAC[channel] == 0) {
            progress = (s32)(255U - (u32)progress);
        }
    }
    return progress;
}

s32 func_1517EFAC(s32 arg0) {
    if (func_1517EF00(arg0) == 0xFF) {
        return 1;
    }
    return 0;
}

/* Test whether every live channel has positive progress or float state. */
s32 func_1517EFDC(void) {
    s32 channel;
    s32 active = -1;

    for (channel = 0; channel <= D_80082FA0; channel++) {
        if (func_1517EF00(channel) > 0 || D_800DDDC8[channel] > 0.0f) {
            active++;
        }
    }
    if (active == D_80082FA0) {
        return 1;
    }
    return 0;
}

/* Append the channel's RGBA overlay using the live viewport bounds. */
Gfx *func_1517F08C(Gfx *commands, s32 alpha, s32 red, s32 green, s32 blue, s32 channel) {

    gDPPipeSync(commands++);
    gDPSetCombineMode(commands++, G_CC_PRIMITIVE, G_CC_PRIMITIVE);
    gDPSetPrimColor(commands++, 0, 0, red, green, blue, alpha);
    /* The overlay uses coverage-save with the SDK translucent blender. */
    gDPSetOtherMode(commands++, G_CYC_1CYCLE | G_TP_NONE | G_TF_BILERP |
        G_TC_FILT | G_CD_DISABLE | G_AD_DISABLE | 0xF,
        G_ZS_PRIM | CVG_DST_SAVE | ((G_RM_XLU_SURF | G_RM_XLU_SURF2) & ~CVG_DST_SAVE));
    gDPFillRectangle(commands++,
        (u32)OVERLAY_VIEWS_1AC2F0[channel].left,
        (u32)OVERLAY_VIEWS_1AC2F0[channel].top,
        (u32)OVERLAY_VIEWS_1AC2F0[channel].right,
        (u32)OVERLAY_VIEWS_1AC2F0[channel].bottom);
    return commands;
}

s32 func_1517F3A0(s32 arg0, s32 arg1) {
    s32 mapped = func_1517EF00(arg1);

    if (mapped == 0) {
        return arg0;
    }

    return (s32)func_1517F08C(
        (Gfx *)arg0,
        mapped,
        D_800DDDA0[arg1 * 3],
        D_800DDDA0[arg1 * 3 + 1],
        D_800DDDA0[arg1 * 3 + 2],
        arg1);
}

s32 func_1517F40C(s32 arg0) {
    if (D_800DDDB0[arg0] >= D_800DDE28[arg0]) {
        return 1;
    }
    return 0;
}

/* Advance the channel until its elapsed ticks equal the duration. */
void func_1517F448(s32 channel) {
    s32 *elapsed = &D_800DDDB0[channel];
    s32 ticks;

    if (D_800DDE28[channel] != (ticks = *elapsed)) {
        *elapsed = ticks + D_800BE9E4;
    }
}

void func_1517F488(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5) {
    u8 *ptr = D_800DDD90 + arg5 * 3;

    ptr[0] = arg0;
    ptr[1] = arg1;
    ptr[2] = arg2;
    D_800DDD9C[arg5] = arg3;
    D_800DDE10[arg5] = arg4;
}

s32 func_1517F4D8(s32 arg0, s32 arg1) {
    u8 *ptr;

    if (D_800DDE10[arg1] == 0) {
        return arg0;
    }

    if (D_800DDD9C[arg1] == 0) {
        return arg0;
    }

    ptr = D_800DDD90 + arg1 * 3;
    return (s32)func_1517F08C((Gfx *)arg0, D_800DDD9C[arg1], ptr[0], ptr[1], ptr[2], arg1);
}

extern f32 func_15048A40(u8);
extern u8 D_8008D010[][6];

/* Append the timed full-screen palette overlay, with optional sine opacity.
 * Retail reads an untouched blend home when sine mode is disabled. The local
 * layout preserves that N64 stack read; this branch has no portable C value.
 * Keep it for matching rather than silently initializing it to zero. */
Gfx *func_1517F564(Gfx *commands) {
    s32 alpha;
    f32 initialBlend[3];
    f32 blend;
    u32 initialAlpha;
    u8 *colors;
    s32 red, green, blue;

    if (D_800DDE08 == 0) return commands;
    initialAlpha = D_800DDD8B;
    if (initialAlpha == 0) return commands;
    alpha = initialAlpha;
    if (D_800DDD8C != 0) {
        alpha = (s32)((f32)(u32)D_800DDD8B *
            ((func_15048A40(D_800DDD89) + 1.0f) * 0.5f));
        blend = 0.0f;
    } else {
        blend = initialBlend[0];
    }
    colors = D_8008D010[D_800DDD8A];
    red = (s32)((f32)(u32)colors[0] + blend * (f32)(colors[3] - colors[0]));
    green = (s32)((f32)(u32)colors[1] + blend * (f32)(colors[4] - colors[1]));
    blue = (s32)((f32)(u32)colors[2] + blend * (f32)(colors[5] - colors[2]));
    return func_1517F08C(commands, alpha, red, green, blue, 0);
}


void func_1517F720(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    D_800DDE08 = arg1;
    D_800DDD88 = arg2;
    D_800DDD89 = 0;
    D_800DDD8A = arg0;
    D_800DDD8B = arg3;
    D_800DDD8C = arg4;
}

void func_1517F75C(void) {
    s32 i;

    for (i = 0; i <= D_80082FA0; i++) {
        if (D_800BE9E4 < D_800DDE10[i]) {
            D_800DDE10[i] -= D_800BE9E4;
        } else {
            D_800DDE10[i] = 0;
        }
    }
}

/* Count down the overlay and advance its pulse even on the final tick. */
void func_1517F7B4(void) {
    s32 elapsedTicks;
    if (D_800DDE08 != 0) {
        if (D_800BE9E4 < D_800DDE08) {
            elapsedTicks = D_800BE9E4;
            D_800DDE08 -= elapsedTicks;
        } else {
            D_800DDE08 = 0;
        }
        D_800DDD89 += D_800DDD88 * D_800BE9E4;
    }
}

/* Project or accept screen coordinates, clamp, and publish relative offsets. */
void func_1517F814(s32 screenSpace, f32 x, f32 y, f32 z, s32 view) {
    f32 projectedX;
    f32 projectedY;
    f32 projectedZ;
    f32 divisor;
    f32 lower;
    OverlayViewport1AC2F0 *record;

    if (screenSpace == 0) {
        func_150A7A00((f32 (*)[4])((u8 *)D_800D9D10 + (u32)view * 64U),
            x, y, z, &projectedX, &projectedY, &projectedZ, &divisor);
        if (divisor == 0.0f) {
            divisor = 1.0f;
        }
        record = &OVERLAY_VIEWS_1AC2F0[view];
        projectedX = (record->extentX * projectedX) / divisor;
        projectedY = (record->extentY * projectedY) / divisor;
        projectedX += record->extentX;
        projectedY = record->extentY - projectedY;
        projectedX += record->left;
        projectedY += record->top;
    } else {
        projectedX = x;
        projectedY = y;
        record = &OVERLAY_VIEWS_1AC2F0[view];
    }
    if (10000.0f < projectedX) {
        lower = -10000.0f;
        projectedX = 10000.0f;
    } else {
        lower = -10000.0f;
        if (projectedX < lower) {
            projectedX = lower;
        }
    }
    if (10000.0f < projectedY) {
        projectedY = 10000.0f;
    } else if (projectedY < lower) {
        projectedY = lower;
    }
    D_800DDDE8[view][0] = projectedX - record->extentX;
    D_800DDDE8[view][1] = projectedY - record->extentY;
}

/* Sort and clip signed endpoints, then append one fill rectangle. */
Gfx *func_1517F9F4(Gfx *commands, s32 left, s32 top, s32 right, s32 bottom, s32 view) {
    s32 scratch;
    OverlayViewport1AC2F0 *record;
    s32 clipTop, clipBottom, clipRight;
    s32 clipped;

    if (right < left) {
        scratch = left;
        left = right;
        right = scratch;
    }
    if (bottom < top) {
        scratch = top;
        top = bottom;
        bottom = scratch;
    }
    record = &OVERLAY_VIEWS_1AC2F0[view];
    /* Sorting scratch now holds the left clip bound. */
    scratch = (s32)record->left;
    clipTop = (s32)record->top;
    clipRight = (s32)record->right;
    clipBottom = (s32)record->bottom;
    if (top >= clipBottom || clipTop >= bottom || left >= clipRight || scratch >= right) {
        return commands;
    }
    clipped = left < scratch ? scratch : clipRight < left ? clipRight : left;
    left = clipped;
    clipped = top < clipTop ? clipTop : clipBottom < top ? clipBottom : top;
    top = clipped;
    clipped = right < scratch ? scratch : clipRight < right ? clipRight : right;
    right = clipped;
    clipped = bottom < clipTop ? clipTop : clipBottom < bottom ? clipBottom : bottom;
    bottom = clipped;
    gDPFillRectangle(commands++, left, top, right, bottom);
    return commands;
}

/* Draw the reflected corners of a viewport overlay, compensating for subpixel offsets. */
Gfx *func_1517FB9C(Gfx *commands, s32 size, s32 textureSize, f32 gapX, f32 gapY, s32 view) {
    f32 cx, cy, x, y, right, bottom;
    s32 textureSpan;
    f32 ratio;
    s32 s, t;
    u16 step;

    cx = D_800DDDE8[view][0] + OVERLAY_VIEWS_1AC2F0[view].extentX;
    cy = D_800DDDE8[view][1] + OVERLAY_VIEWS_1AC2F0[view].extentY;

    /* The low five bits of each origin compensate for subpixel positioning. */
    y = cy + gapY;
    x = cx + gapX;
    bottom = cy + gapY + size;
    right = cx + gapX + size;
    s = (s32)(x * 32.0f) & 31;
    t = (s32)(y * 32.0f) & 31;
    /* The SDK uses the low 16 bits as a signed texture derivative. */
    ratio = (f32)textureSize / size;
    step = (u32)(ratio * 1024.0f);
    textureSpan = textureSize * 32;
    gSPScisTextureRectangle(commands++, (s32)x * 4, (s32)y * 4, (s32)right * 4, (s32)bottom * 4,
                            G_TX_RENDERTILE, s + textureSpan, t + textureSpan, -step, -step);

    bottom = cy - gapY;
    right = cx - gapX;
    y = cy - gapY - size;
    x = right - size;
    s = (s32)(x * 32.0f) & 31;
    t = (s32)(y * 32.0f) & 31;
    gSPScisTextureRectangle(commands++, (s32)x * 4, (s32)y * 4, (s32)right * 4, (s32)bottom * 4,
                            G_TX_RENDERTILE, 31 - s, 31 - t, step, step);

    bottom = cy - gapY;
    x = cx + gapX;
    y = cy - gapY - size;
    right = cx + gapX + size;
    s = (s32)(x * 32.0f) & 31;
    t = (s32)(y * 32.0f) & 31;
    gSPScisTextureRectangle(commands++, (s32)x * 4, (s32)y * 4, (s32)right * 4, (s32)bottom * 4,
                            G_TX_RENDERTILE, s + textureSpan, 31 - t, -step, step);

    y = cy + gapY;
    right = cx - gapX;
    bottom = cy + gapY + size;
    x = cx - gapX - size;
    s = (s32)(x * 32.0f) & 31;
    t = (s32)(y * 32.0f) & 31;
    gSPScisTextureRectangle(commands++, (s32)x * 4, (s32)y * 4, (s32)right * 4, (s32)bottom * 4,
                            G_TX_RENDERTILE, 31 - s, t + textureSpan, step, -step);
    return commands;
}

extern u8 D_800DDE40, D_800C35EA, D_800DDD78[];
extern f32 *D_800DDE44, *D_800DDE48, *D_800DDE4C;
extern Gfx D_8008D018[];
extern s32 D_80090298[];
u32 func_1510D0EC(s32, s32 *, s32, s32);

#define MASK_VIEW OVERLAY_VIEWS_1AC2F0[view]
#define MASK_X (D_800DDDE8[view][0] + MASK_VIEW.extentX)
#define MASK_Y (D_800DDDE8[view][1] + MASK_VIEW.extentY)
#define MASK_BRACKET(x0, y0, x1, y1) \
    top = center[1] + (y0); left = center[0] + (x0); \
    bottom = center[1] + (y1); right = center[0] + (x1); \
    commands = func_1517F9F4(commands, left - pass, top - pass, right + pass, bottom + pass, view)
#define MASK_TEXTURE(index, fmt, depth, last, bits) \
    gDPSetTextureImage(commands++, fmt, G_IM_SIZ_16b, 1, func_1510D0EC(D_80090298[index], NULL, 3, 0)); \
    gDPSetTile(commands++, fmt, G_IM_SIZ_16b, 0, 0, G_TX_LOADTILE, 0, 0, 0, 0, 0, 0, 0); \
    gDPLoadBlock(commands++, G_TX_LOADTILE, 0, 0, last, 0); \
    gDPSetTile(commands++, fmt, depth, 8, 0, G_TX_RENDERTILE, 0, G_TX_CLAMP, bits, 0, G_TX_CLAMP, bits, 0)

/* Draw the closing viewport mask and optional two-pass sight. */
Gfx *func_15180580(Gfx *commands, s32 view) {
    f32 amount, offset;

    if (D_800DDE40) {
        if (D_800C35EA == 1) {
            amount = *D_800DDE44 * 0.01f;
            if (amount > 1.0f) amount = 1.0f;
            else if (amount < 0.0f) amount = 0.0f;
            offset = *D_800DDE48 * 0.01f;
            D_800DDDE8[view][0] = OVERLAY_VIEWS_1AC2F0->width * offset;
            offset = -(*D_800DDE4C * 0.01f);
            D_800DDDE8[view][1] = OVERLAY_VIEWS_1AC2F0->height * offset;
        } else amount = 1.0f;
    } else amount = D_800DDDC8[view];
    if (amount == 0.0f) return commands;

    gSPDisplayList(commands++, D_8008D018);
    gDPPipeSync(commands++);
    gDPSetFillColor(commands++, 0x00010001);
    gDPSetPrimColor(commands++, 0, 0, 0, 0, 0, 255);
    gDPSetCombineMode(commands++, G_CC_PRIMITIVE, G_CC_PRIMITIVE);
    gDPSetOtherMode(commands++, 0x0CFF, 0x0F0A4004);
    gSPClearGeometryMode(commands++, 0x001F0001);
    gSPSetGeometryMode(commands++, 0x00200004);

    if (amount < 1.0f) {
        s32 pad[2];
        s16 edgeTop, edgeLeft, edgeBottom, edgeRight;
        s16 bottom, top, right, left;
        s32 radius, pass;
        s32 center[2];

        edgeTop = MASK_VIEW.top;
        edgeLeft = MASK_VIEW.left;
        edgeBottom = MASK_VIEW.bottom;
        edgeRight = MASK_VIEW.right;
        radius = (s16)(-399.0f * amount + 400.0f);
        /* Fill the four bands outside the opening. The helper sorts both axes. */
        top = MASK_Y - radius;
        commands = func_1517F9F4(commands, edgeLeft, edgeTop, edgeRight, top, view);
        bottom = MASK_Y + radius;
        commands = func_1517F9F4(commands, edgeLeft, bottom, edgeRight, edgeBottom, view);
        bottom = MASK_Y - radius;
        top = MASK_Y + radius;
        left = MASK_X - radius;
        commands = func_1517F9F4(commands, edgeLeft, bottom, left, top, view);
        bottom = MASK_Y - radius;
        right = MASK_X + radius;
        top = MASK_Y + radius;
        commands = func_1517F9F4(commands, right, bottom, edgeRight, top, view);

        if (D_800DDE1C[view]) {
            gDPPipeSync(commands++);
            gDPSetOtherMode(commands++, 0x2C0F, 0x0F0A4004);
            gDPSetCombineMode(commands++, G_CC_PRIMITIVE, G_CC_PRIMITIVE);
            gDPSetPrimColor(commands++, 0, 0, 0, 0, 0, 255);
            for (pass = 0; pass < 2; pass++) {
                top = MASK_VIEW.extentY - 1;
                bottom = MASK_VIEW.extentY + 1;
                commands = func_1517F9F4(commands, edgeLeft - pass, top - pass,
                                         edgeRight + pass, bottom + pass, view);
                left = MASK_VIEW.extentX - 1;
                right = MASK_VIEW.extentX + 1;
                commands = func_1517F9F4(commands, left - pass, edgeTop - pass,
                                         right + pass, edgeBottom + pass, view);
                /* The bracket endpoints retain their original direction on each side. */
                if (D_800DDE1C[view] == 1) {
                    center[0] = MASK_X;
                    center[1] = MASK_Y;
                    MASK_BRACKET(-60, -60, -30, -58);
                    MASK_BRACKET(-60, -60, -58, -30);
                    MASK_BRACKET(58, -30, 60, -60);
                    MASK_BRACKET(30, -58, 60, -60);
                    MASK_BRACKET(60, 60, 58, 30);
                    MASK_BRACKET(60, 60, 30, 58);
                    MASK_BRACKET(-60, 60, -58, 30);
                    MASK_BRACKET(-60, 60, -30, 58);
                }
                if (!pass) {
                    gDPPipeSync(commands++);
                    gDPSetOtherMode(commands++, 0x2C0F, 0x00504244);
                    gDPSetFillColor(commands++, 0);
                    gDPSetPrimColor(commands++, 0, 0, 255, 255, 255, 0);
                }
            }
        }
        gDPPipeSync(commands++);
        gDPSetCombineLERP(commands++, 0, 0, 0, 0, 0, 0, 0, TEXEL0, 0, 0, 0, 0, 0, 0, 0, TEXEL0);
        gSPTexture(commands++, 0xFFFF, 0xFFFF, 0, 0, G_ON);
        MASK_TEXTURE(1, G_IM_FMT_I, G_IM_SIZ_8b, 2047, 6);
        gDPSetTileSize(commands++, 0, 2, 2, 254, 254);
        gDPSetOtherMode(commands++, 0x002CFF, 0x005011C4);
        commands = func_1517FB9C(commands, radius, 64, 0, 0, view);
        if (D_800DDE1C[view]) {
            gDPPipeSync(commands++);
            MASK_TEXTURE(2, G_IM_FMT_IA, G_IM_SIZ_8b, 2047, 6);
            commands = func_1517FB9C(commands, radius / 2, 64, 0, 0, view);
            if (D_800DDE1C[view] == 2) {
                gDPSetCombineMode(commands++, G_CC_DECALRGBA, G_CC_DECALRGBA);
                /* Cycle through three frames of the animated sight. */
                MASK_TEXTURE(3 + D_800DDD78[view], G_IM_FMT_RGBA, G_IM_SIZ_16b, 1023, 5);
                commands = func_1517FB9C(commands, radius / 4, 32, 32.0f, 28.0f, view);
                commands = func_1517FB9C(commands, radius / 4, 32, 28.0f, 32.0f, view);
                if (D_800DDD78[view] < 2) D_800DDD78[view]++;
                else D_800DDD78[view] = 0;
            }
        }
    } else {
        gDPFillRectangle(commands++, (u32)MASK_VIEW.left, (u32)MASK_VIEW.top,
                          (u32)MASK_VIEW.right, (u32)MASK_VIEW.bottom);
    }
    gSPSetGeometryMode(commands++, G_ZBUFFER);
    return commands;
}

#undef MASK_TEXTURE
#undef MASK_BRACKET
#undef MASK_Y
#undef MASK_X
#undef MASK_VIEW

extern u8 D_800DDD70[], D_800DDD74[], D_800BE9B4;
extern u16 D_800DDD80[];
extern f32 D_800A7260[], D_800A7270[];
typedef struct {
    s32 type;
    u8 pad04[0x10];
    f32 x, y, z;
    u8 pad20[0x130];
    f32 scale;
    u8 pad154[0x80];
    f32 (*matrix)[4][4];
    u8 pad1D8[0x144];
    u8 *effect;
    u8 pad320[0xC];
} OverlayActor151814FC;
extern OverlayActor151814FC D_800CC2D0[];
void func_150A7960(f32 matrix[4][4], f32, f32, f32, f32 *, f32 *, f32 *);
f32 fabsf(f32);
#pragma intrinsic (fabsf)

/* Retail reloads the effect pointer for each write to its state or timer. */
#define OVERLAY_EFFECT(n) (*(u8 *volatile *)&D_800CC2D0[n].effect)

/* Advance the view overlay, following the actor when projection is active. */
void func_151814FC(void) {
    s32 i;
    f32 (*matrix)[4][4];
    f32 wave;
    f32 height;
    f32 x, y, z;
    f32 oldX, oldY;
    f32 speed, diff;
    f32 unused[4]; /* Keep the second amplitude in its retail spill slot. */
    f32 wave2;

    for (i = 0; i <= D_80082FA0; i++) {
        if (D_800DDE20[i]) {
            D_800DDDC8[i] += D_800DDDD8[i] * D_800BE9E4;
            if (!D_800CC2D0[i].effect) {
                D_800DDDC8[i] = 1.0f;
            } else if (D_800CC2D0[i].effect[0x120] == 3) {
                if (D_800DDDC8[i] >= D_800A7260[D_80082FA0]) {
                    D_800DDDC8[i] = D_800A7260[D_80082FA0];
                    OVERLAY_EFFECT(i)[0x120] = 4;
                    D_800DDD70[i] = 30;
                    D_800DDD74[i] = 0;
                }
            } else if (D_800CC2D0[i].effect[0x120] == 4) {
                if (D_800DDD70[i]) {
                    if (D_800DDD70[i] >= D_800BE9E4) D_800DDD70[i] -= D_800BE9E4;
                    else D_800DDD70[i] = 0;
                    D_800DDD74[i] += D_800BE9E4 * 20;
                    wave = D_800DDD70[i] < 30 ? D_800DDD70[i] * 0.01f / 30.0f : 0.01f;
                    D_800DDDC8[i] = D_800A7260[D_80082FA0] + func_15048A40(D_800DDD74[i]) * wave;
                } else {
                    D_800DDDC8[i] = D_800A7260[D_80082FA0];
                    OVERLAY_EFFECT(i)[0x120] = 5;
                }
            } else if (D_800CC2D0[i].effect[0x120] == 5) {
                D_800DDDC8[i] = D_800A7260[D_80082FA0];
            } else if (D_800CC2D0[i].effect[0x120] == 6) {
                D_800DDDD8[i] = 0.009f;
                if (D_800DDDC8[i] >= D_800A7270[D_80082FA0]) {
                    D_800DDDC8[i] = D_800A7270[D_80082FA0];
                    OVERLAY_EFFECT(i)[0x120] = 7;
                    *(u16 *)(OVERLAY_EFFECT(i) + 0x124) = 30;
                    D_800DDDD8[i] = 0.0f;
                }
            } else if (D_800CC2D0[i].effect[0x120] == 8) {
                D_800DDDD8[i] = 0.004f;
                if (D_800DDDC8[i] >= 1.0f) {
                    D_800DDDC8[i] = 1.0f;
                    OVERLAY_EFFECT(i)[0x120] = 9;
                }
            }
        } else if (D_800DDE3C[i]) {
            D_800DDDC8[i] += D_800DDDD8[i] * D_800BE9E4;
            matrix = D_800CC2D0[i].matrix;
            if (matrix) {
                if (D_800CC2D0[i].type == 1) matrix = D_800CC2D0[i].matrix + 12;
                height = D_800CC2D0[i].scale * 40.0f;
                func_150A7960(*matrix, 0.0f, height, 0.0f, &x, &y, &z);
            } else {
                x = D_800CC2D0[i].x;
                y = D_800CC2D0[i].y;
                z = D_800CC2D0[i].z;
            }
            /* Limit lag in screen space before interpolating the center. */
            oldX = D_800DDDE8[i][0];
            oldY = D_800DDDE8[i][1];
            func_1517F814(0, x, y, z, i);
            x = D_800DDDE8[i][0];
            y = D_800DDDE8[i][1];
            speed = D_800BE9B4 ? 1.0f : 0.05f;
            diff = x - oldX;
            if (fabsf(diff) > 15.0f) {
                diff = (diff < 0 ? -1 : 1) * 15.0f;
                oldX = x - diff;
            }
            diff *= speed;
            oldX += diff;
            diff = y - oldY;
            if (fabsf(diff) > 11.25f) {
                diff = (diff < 0 ? -1 : 1) * 11.25f;
                oldY = y - diff;
            }
            diff *= speed;
            oldY += diff;
            D_800DDDE8[i][0] = oldX;
            D_800DDDE8[i][1] = oldY;
            if (D_800DDE3C[i] == 1) {
                if (D_800DDDC8[i] <= 0.9f) {
                    D_800DDD70[i] = 30;
                    D_800DDDC8[i] = 0.9f;
                    D_800DDDD8[i] = 0.0f;
                    D_800DDE3C[i] = 2;
                }
            } else if (D_800DDE3C[i] == 2) {
                if (D_800DDD70[i]) {
                    if (D_800DDD70[i] >= D_800BE9E4) D_800DDD70[i] -= D_800BE9E4;
                    else D_800DDD70[i] = 0;
                    D_800DDD74[i] -= D_800BE9E4 * 20;
                    wave2 = D_800DDD70[i] < 30 ? D_800DDD70[i] * 0.01f / 30.0f : 0.01f;
                    D_800DDDC8[i] = 0.9f + func_15048A40(D_800DDD74[i]) * wave2;
                } else {
                    D_800DDDC8[i] = 0.9f;
                    D_800DDE3C[i] = 3;
                    D_800DDD80[i] = 60;
                }
            } else if (D_800DDE3C[i] == 3) {
                if (D_800DDD80[i] > D_800BE9E4) {
                    D_800DDD80[i] -= D_800BE9E4;
                } else {
                    D_800DDE3C[i] = 4;
                    D_800DDDD8[i] = -0.009f;
                }
            } else if (D_800DDDC8[i] <= 0.0f) {
                D_800DDE3C[i] = 0;
                D_800DDDC8[i] = 0.0f;
            }
        } else if (D_800DDDD8[i] != 0.0f) {
            if (D_800DDDD8[i] > 0.0f) {
                if (D_800DDDC8[i] >= 1.0f) {
                    D_800DDDD8[i] = 0.0f;
                    D_800DDDC8[i] = 1.0f;
                }
            } else if (D_800DDDC8[i] <= 0.0f) {
                D_800DDDD8[i] = 0.0f;
                D_800DDDC8[i] = 0.0f;
            }
            D_800DDDC8[i] += D_800DDDD8[i] * D_800BE9E4;
        }
    }
}
#undef OVERLAY_EFFECT

s32 func_15181CC8(s32 arg0) {
    if (0.0f == D_800DDDC8[arg0]) {
        return 1;
    }
    return 0;
}

void func_15181D00(s32 arg0, s32 arg1) {
    if (arg1 == 0) {
        D_800DDDC8[arg0] = 0.0f;
    } else {
        D_800DDDD8[arg0] = 0.0f;
        D_800DDDC8[arg0] = D_800A72AC;
        D_800DDDE8[arg0][0] = 0.0f;
        D_800DDDE8[arg0][1] = 0.0f;
    }
    D_800DDE1C[arg0] = arg1;
}

void func_15181D70(s32 arg0) {
    D_800DDDD8[arg0] = D_800A72B0;
    D_800DDDC8[arg0] = 0.0f;
    D_800DDDE8[arg0][0] = 0.0f;
    D_800DDDE8[arg0][1] = 0.0f;
    D_800DDE20[arg0] = 1;
}

void func_15181DC8(s32 view) {
    /* The rate uses an integer zero, distinct from the remaining float resets. */
    D_800DDDD8[view] = 0;
    D_800DDDC8[view] = 0.0f;
    D_800DDDE8[view][0] = 0.0f;
    D_800DDDE8[view][1] = 0.0f;
    D_800DDE20[view] = 0;
}

/* Reset a channel to its mode-dependent overlay defaults. */
void func_15181E18(s32 channel) {
    u8 *color;
    f32 *projected;

    if (D_800BE616 != 0) {
        color = &D_800DDDA0[channel * 3];
        color[0] = 0;
        color[1] = 0;
        color[2] = 0;
        D_800DDE28[channel] = 25;
        D_800DDDB0[channel] = 0;
        D_800DDDAC[channel] = 0;
        D_800DDDC0[channel] = 0;
        return;
    }
    D_800DDE3C[channel] = 1;
    D_800DDDC8[channel] = 1.0f;
    projected = D_800DDDE8[channel];
    projected[0] = 0.0f;
    projected[1] = 0.0f;
    D_800DDDD8[channel] = D_800A72B4;
}

extern s32 D_800DDE18;
extern f32 D_800A72B8, D_800A72BC, D_800A72C0;
extern s32 D_800902C8, D_800902CC;
u32 func_1510D0EC(s32, s32 *, s32, s32);

#define LOAD_EDGE_15181EE0(dl, id) \
    gDPSetTextureImage(dl++, G_IM_FMT_I, G_IM_SIZ_16b, 1, func_1510D0EC(id, NULL, 3, 0)); \
    gDPSetTile(dl++, G_IM_FMT_I, G_IM_SIZ_16b, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0); \
    gDPLoadBlock(dl++, 7, 0, 0, 2047, 0); \
    gDPSetTile(dl++, G_IM_FMT_I, G_IM_SIZ_4b, 8, 0, 0, 0, G_TX_CLAMP, 7, 0, G_TX_CLAMP, 7, 0); \
    gDPSetTileSize(dl++, 0, 2, 2, 510, 254)

/* Fill the upper and lower viewport bands and texture their moving edges. */
Gfx *func_15181EE0(Gfx *commands) {
    s32 pad[2]; /* Retail frame reserves eight bytes above the clipping bounds. */
    s16 top, left, bottom, right;
    s32 upper, lower;
    s16 x0, y0, x1, y1;
    s32 dsdx;
    f32 span;
    s32 dtdy;
    f32 amount;

    if (!D_800DDE18) {
        return commands;
    }
    amount = *(f32 *)D_800DDE18;
    amount *= D_800A72B8;
    amount = amount < 0.0f ? 0.0f : amount > 1.0f ? 1.0f : amount;
    if (amount == 0.0f) {
        return commands;
    }

    gDPPipeSync(commands++);
    gDPSetFillColor(commands++, 0x00010001);
    gSPClearGeometryMode(commands++, 0x001F0001);
    gSPSetGeometryMode(commands++, 0x00200004);
    gDPSetOtherMode(commands++, G_CYC_FILL | 0x2C0F, G_ZS_PRIM);
    top = OVERLAY_VIEWS_1AC2F0->top;
    left = OVERLAY_VIEWS_1AC2F0->left;
    bottom = OVERLAY_VIEWS_1AC2F0->bottom;
    right = OVERLAY_VIEWS_1AC2F0->right;
    span = OVERLAY_VIEWS_1AC2F0->height * D_800A72BC;
    span += 30.0f;
    span *= amount;
    upper = OVERLAY_VIEWS_1AC2F0->top - 30.0f + span;
    commands = func_1517F9F4(commands, left, top, right, (s16)upper, 0);
    span = OVERLAY_VIEWS_1AC2F0->height * (1.0f - D_800A72C0);
    span += 30.0f;
    span *= amount;
    lower = OVERLAY_VIEWS_1AC2F0->bottom + 30.0f - span;
    commands = func_1517F9F4(commands, left, (s16)lower, right, bottom, 0);

    /* Black edges use the texture alpha and a 30-pixel transition. */
    gDPPipeSync(commands++);
    gSPTexture(commands++, 0xFFFF, 0xFFFF, 0, 0, G_ON);
    gDPSetOtherMode(commands++, 0x002CFF, 0x005011C4);
    gDPSetCombineLERP(commands++, 0, 0, 0, 0, 0, 0, 0, TEXEL0, 0, 0, 0, 0, 0, 0, 0, TEXEL0);

    LOAD_EDGE_15181EE0(commands, D_800902C8);
    dsdx = (128.0f / OVERLAY_VIEWS_1AC2F0->width) * 1024.0f;

    x0 = left;
    y0 = (s16)upper;
    x1 = right;
    y1 = (s16)(upper + 30);
    dtdy = 546;
    gSPScisTextureRectangle(commands++, x0 * 4, y0 * 4, x1 * 4, y1 * 4,
                            G_TX_RENDERTILE, 0, 0, dsdx, dtdy);

    LOAD_EDGE_15181EE0(commands, D_800902CC);

    x0 = left;
    y0 = (s16)(lower - 30);
    x1 = right;
    y1 = (s16)lower;
    dtdy = 546;
    gSPScisTextureRectangle(commands++, x0 * 4, y0 * 4, x1 * 4, y1 * 4,
                            G_TX_RENDERTILE, 0, 0, dsdx, dtdy);
    gSPSetGeometryMode(commands++, G_ZBUFFER);
    return commands;
}
#undef LOAD_EDGE_15181EE0

struct260 *func_15149130(s16, s8, s8, s8, u8, u8, struct37 *, u8, s32);

/* Queue a per-player color overlay with a linear fade. */
void func_15182670(u8 red, u8 green, u8 blue, u8 intensity, volatile s16 duration,
                   u8 player, u8 selector, s32 context) {
    struct260 *record;
    struct {
        u8 red, green, blue, intensity, player, pad;
        s16 step;
    } flash;

    /* Retail reloads the signed duration for the divide and allocation. */
    if (duration > 0) {
        flash.red = red;
        flash.green = green;
        flash.blue = blue;
        flash.intensity = intensity;
        flash.player = player;
        flash.step = intensity / duration;
        /* The allocator treats argument seven as the payload size. */
        record = func_15149130(duration, -1, 0x39, 3, 1, 0, (struct37 *)8, selector, context);
        if (record != NULL) {
            memcpy((u8 *)record + 0x28, &flash, 8);
        }
    }
}

void func_15182748(u8 *arg0) {
    *(u8 *)(arg0 + 0x2B) = *(s16 *)(arg0 + 0xE) * *(s16 *)(arg0 + 0x2E);
}

s32 func_15182768(s32 arg0, u8 *arg1, s16 arg2) {
    u8 *values = arg1 + 0x28;

    if (arg2 == arg1[0x2C]) {
        arg0 = (s32)func_1517F08C((Gfx *)arg0, values[3], values[0], values[1], values[2], values[4]);
    }
    return arg0;
}
