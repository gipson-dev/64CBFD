#include <ultra64.h>
extern u8 D_80085930;
extern u8 D_80085931;
extern u8 D_80085932;
extern u8 D_80085933[];
extern f32 D_80098AFC;
extern f32 D_80098B00;
extern f32 D_80098B04;
extern f32 D_80098B08;
extern f32 D_80098B0C;

/* Text and icon display-list routines. */

extern u8 D_800848D0[];
extern u8 D_80084930[];

s32 func_15041480(u8 arg0);
Gfx *func_15041508(Gfx *, s32, s32, s32);

Gfx *func_150412C0(Gfx *displayList) {
    gSPTexture(displayList++, 0xFFFF, 0xFFFF, 0, G_TX_RENDERTILE, G_ON);
    gDPPipeSync(displayList++);
    gDPSetCombineMode(displayList++, G_CC_DECALRGBA, G_CC_DECALRGBA);
    gDPSetOtherMode(displayList++, G_TF_BILERP | G_TC_FILT | 0xF, 0x55204C);
    gDPSetTextureImage(displayList++, G_IM_FMT_I, G_IM_SIZ_16b, 64, D_80084930);
    gDPLoadTextureBlock_4b(displayList++, D_80084930, G_IM_FMT_I, 64, 128,
        0, G_TX_WRAP, G_TX_WRAP, 0, 0, G_TX_NOLOD, G_TX_NOLOD);
    return displayList;
}

/* Advance one eight-pixel cell per nonzero character. */
Gfx *func_150413FC(Gfx *displayList, s32 x, s32 y, u8 *text) {
    s32 rowY;
    u8 *cursor;
    u32 xCursor;

    rowY = y;
    cursor = text;
    xCursor = x;

    while (*cursor != 0) {
        displayList = func_15041508(displayList, xCursor, rowY, func_15041480(*cursor));
        cursor++;
        xCursor += 8;
    }
    return displayList;
}

s32 func_15041480(u8 arg0) {
    s32 i;

    for (i = 0; i != 0x50; i += 4) {
        if (arg0 == D_800848D0[i]) {
            return i;
        }
        if (arg0 == D_800848D0[i + 1]) {
            return i + 1;
        }
        if (arg0 == D_800848D0[i + 2]) {
            return i + 2;
        }
        if (arg0 == D_800848D0[i + 3]) {
            return i + 3;
        }
    }
    return i;
}

Gfx *func_15041508(Gfx *displayList, s32 x, s32 y, s32 glyph) {
    u32 textureS;
    textureS = ((u32)(glyph % 8) * 8) << 5;
    gSPTextureRectangle(displayList++,
        (u32)x << 2, (u32)y << 2, ((u32)x + 8) << 2, ((u32)y + 12) << 2,
        G_TX_RENDERTILE, textureS,
        ((u32)((glyph - (glyph % 8)) / 8) * 12) << 5, 0x400, 0x400);
    return displayList;
}

void func_150415E0(s32 code, s32 *width, s32 *height, f32 *scale,
    s32 *mode, f32 *factor) {
    if (code >= 0xA8 && code < 0x100) {
        *factor = 1.0f;
        switch (code) {
            case 0xA8:
            case 0xA9:
                *width = 32;
                *height = 18;
                *scale = D_80098AFC;
                *mode = 1;
                return;
            case 0xAA:
            case 0xAB:
            case 0xAC:
            case 0xAD:
                *width = 32;
                *height = 27;
                *scale = 2.0f;
                *mode = 1;
                *factor = D_80098B00;
                return;
            case 0xAE:
                *width = 16;
                *height = 17;
                *scale = D_80098B04;
                *mode = 1;
                return;
            case 0xAF:
            case 0xB0:
                *width = 46;
                *height = 16;
                *scale = 2.0f;
                *mode = 1;
                return;
            case 0xB6:
            case 0xB7:
            case 0xB8:
            case 0xB9:
                *width = 16;
                *height = 12;
                *scale = 2.0f;
                *mode = 0;
                return;
            case 0xBA:
                *mode = 0;
                *scale = D_80098B08;
                *width = 55;
                *height = 12;
                return;
            case 0xB1:
                *width = 38;
                *height = 24;
                *scale = 2.0f;
                *mode = 1;
                *factor = D_80098B0C;
                return;
            default:
                *width = 12;
                *height = 16;
                *scale = 2.0f;
                *mode = 0;
                return;
        }
    }
    *scale = 0.0f;
    *width = 0;
    *height = 0;
}

typedef struct {
    u8 width, height, x, y;
} BlockInfo42DC0;
extern BlockInfo42DC0 *D_80085994[];
extern f32 D_800380A0, D_800380A4;
s32 func_15042C40(u8 character);

typedef struct {
    u8 pad00[0x14];
    f32 scaleX, scaleY;
    u8 pad1C[8];
    f32 top, bottom, left, right;
    u8 pad34[0x14C];
} TextView6E770;

typedef struct {
    s16 coordinates[3], extentX, extentY;
    u8 alpha, animationStep, animationFrame, flipFlags;
    u8 paddingE[2];
    void *descriptor;
} TextIcon6E770;

extern TextView6E770 *D_800BE628;
extern s32 D_80082FA4, D_800BE9E4, D_800BEBA4;
extern u8 D_800BE9C0, D_800D2DAB;
extern Gfx *D_800BE9C8[];
extern u16 D_800CBD4E;
extern u8 D_800CBD50, D_800CBD57, D_800CBD58[], D_800CBD5C, D_800CBD5D, D_800CBD5E;
/* Blue and the pulse flag occupy bytes 1 and 3 of the shared color state. */
#ifdef __GNUC__
#define D_800CBD59 D_800CBD58[1]
#define D_800CBD5B D_800CBD58[3]
#else
extern u8 D_800CBD59, D_800CBD5B;
#endif
extern u8 *D_80085990[];
extern Gfx D_800859A0[], D_800873D0[], D_80087408[];
extern u32 D_800A4AC8[], D_800D2CA0;
extern u8 D_800915DC[];
extern u8 D_800915EC[];
extern u8 D_8009160C[];
extern u8 D_8009161C[];
extern u8 D_8009162C[];
extern u8 D_800915FC[];
extern u8 D_8009163C[];
extern u8 D_8009164C[];
extern u8 D_8009165C[];
extern u8 D_800916AC[];
extern u8 D_800916C8[];
extern u8 D_800916E4[];
extern u8 D_80091700[];
extern u8 D_80091710[];
extern u8 D_80091720[];
extern u8 D_80091730[];
extern u8 D_80091740[];
extern u8 D_80091750[];
extern u8 D_80091764[];
extern u8 D_80091690[];
s32 func_15094F70(s32, void *, s32, u8 *, s32, s32, s32, s32, s32);
Gfx *func_15095A48(Gfx *, TextIcon6E770 *, f32, f32);
#define TEXT_VIEW D_800BE628[D_80082FA4]
#define TEXT_GLYPH D_80085994[metrics.font][code]

/* Draw a counted run of glyphs, formatting commands and inline icons. */
Gfx *func_150417AC(Gfx *dl, f32 x, f32 y, u8 *inText, u8 red, u8 green, u8 blue, u8 alpha, f32 scaleX,
                   f32 scaleY, s32 length) {
    u8 code;
    void *icon;
    TextIcon6E770 packet;
    u32 frame;
    u8 raw;
    s32 ix, iy;
    s32 width, height, previousWidth, previousHeight;
    f32 left;
    s32 top, spanX, spanY;
    s32 index;
    f32 right;
    s32 bottom;

    s32 baseR, baseG, baseB;
    u8 currentR, currentG, currentB, currentA, drawAlpha;
    u8 phase;
    f32 sx, sy, rise;
    f32 wave, fade;
    s32 regular;
    Gfx *start;
    struct {
        f32 shift;
        s32 font;
    } metrics;
    s32 mode;
    f32 factor, halfX, halfY;

    s32 fracT;

    u8 *text = inText;
    if (!text)
        return dl;
    scaleX = scaleX * TEXT_VIEW.scaleX * D_800380A0;
    scaleY = scaleY * TEXT_VIEW.scaleY * D_800380A4;
    previousWidth = previousHeight = -1;
    width = 0;
    index = 0;
    gDPPipeSync(dl++);
    gDPSetPrimColor(dl++, 1, 0, red, green, blue, alpha);
    D_800CBD57 = red;
    D_800CBD58[0] = green;
    D_800CBD59 = blue;
    D_800CBD58[2] = alpha;
    D_800CBD5B = 0;
    D_800CBD5D = 0;
    currentR = baseR = red;
    currentG = baseG = green;
    currentB = baseB = blue;
    drawAlpha = currentA = alpha;
    phase = 0;
    D_800CBD5E += D_800BE9E4 * 6;
    code = 0;
    fade = 0;
    metrics.font = 0;
    height = 0;
    wave = 0;
    icon = NULL;
    frame = 0;
    while (index < length) {
        /* A full buffer rolls back only this character. */
        start = dl;
        if ((D_800CBD57 != currentR) != 0 || D_800CBD58[0] != currentG || D_800CBD59 != currentB ||
            D_800CBD58[2] != currentA) {
            D_800CBD57 = currentR;
            D_800CBD58[0] = currentG;
            D_800CBD59 = currentB;
            D_800CBD58[2] = currentA;
            drawAlpha = currentA;
            gDPSetPrimColor(dl++, 1, 0, D_800CBD57, D_800CBD58[0], D_800CBD59, D_800CBD58[2]);
        }
        if (D_800CBD5B) {
            drawAlpha = (D_800CBD58[2] - 127) * fade + 127.0f;
            if (D_800CBD58[2] < drawAlpha)
                drawAlpha = D_800CBD58[2];
            gDPSetPrimColor(dl++, 1, 0, D_800CBD57, D_800CBD58[0], D_800CBD59, drawAlpha);
        }
        if (D_800CBD5D) {
            wave = (cosf(((D_800CBD5E + phase) & 255) * 0.024543693f) + 1.0f) * 1.5f;
            phase += 78;
        }
        raw = text[index]; /* The repeat marker bypasses mapping and keeps the previous glyph. */
        if (raw == 0xBC) {
            D_800CBD50 = 0xFF;
        } else {
            metrics.font = 0;
            code = func_15042C40(raw);
            if (code >= 0xA1)
                D_800CBD50 = code;
            else
                D_800CBD50 = 0xFF;
        }
        switch (D_800CBD50) {
        case 0xA1:
            D_800CBD5B = 0;
            D_800CBD5D = 0;
            currentR = baseR;
            currentG = baseG;
            currentB = baseB;
            break;
        case 0xA2:
            currentR = 255;
            currentG = 0;
            currentB = 0;
            break;
        case 0xA3:
            currentR = 0;
            currentG = 255;
            currentB = 0;
            break;
        case 0xA4:
            currentR = 0;
            currentG = 0;
            currentB = 255;
            break;
        case 0xA5:
            currentR = 255;
            currentG = 255;
            currentB = 0;
            break;
        case 0xA6:
            D_800CBD5B = 1;
            D_800CBD5C += D_800BE9E4 * 8;
            fade = (cosf((u32)D_800CBD5C * 0.024543693f) + 1.0f) * 0.5f;
            break;
        case 0xA7:
            D_800CBD5D = 1;
            break;
        case 0xA8:
            icon = D_800915DC;
            frame = 0;
            break;
        case 0xA9:
            icon = D_800915EC;
            frame = 0;
            break;
        case 0xAE:
            icon = D_800915FC;
            frame = 0;
            break;
        case 0xAF:
            icon = D_8009160C;
            frame = 0;
            break;
        case 0xB0:
            icon = D_8009161C;
            frame = 0;
            break;
        case 0xAA:
            icon = D_8009162C;
            frame = 0;
            break;
        case 0xAB:
            icon = D_8009163C;
            frame = 0;
            break;
        case 0xAC:
            icon = D_8009164C;
            frame = 0;
            break;
        case 0xAD:
            icon = D_8009165C;
            frame = 0;
            break;
        case 0xB2:
            icon = D_800916AC;
            frame = (D_800CBD4E >> 8) & 3;
            break;
        case 0xB4:
            icon = D_800916C8;
            frame = (D_800CBD4E >> 8) & 3;
            break;
        case 0xB3:
            icon = D_800916E4;
            frame = (D_800CBD4E >> 8) & 3;
            break;
        case 0xB5:
            icon = D_80091700;
            frame = (D_800CBD4E >> 8) & 3;
            break;
        case 0xB6:
            icon = D_80091710;
            frame = 0;
            break;
        case 0xB7:
            icon = D_80091720;
            frame = 0;
            break;
        case 0xB8:
            icon = D_80091730;
            frame = 0;
            break;
        case 0xB9:
            icon = D_80091740;
            frame = 0;
            break;
        case 0xBA:
            icon = D_80091750;
            frame = 0;
            break;
        case 0xBB:
            icon = D_80091764;
            frame = (D_800CBD4E >> 10) & 1;
            break;
        case 0xB1:
            icon = D_80091690;
            frame = (D_800CBD4E >> 8) % 10;
            break;
        }
        gDPPipeSync(dl++);
        if (metrics.font != 1) {
            regular = 0;
            if (code == 0x60)
                x += 4.0f * D_800380A0;
            else if (code >= 0xA1 && code < 0xA8) {
            } else if (code >= 0xA8 && code < 0x100) {
                func_150415E0(code, &width, &height, &metrics.shift, &mode, &factor);
                if (D_800CBD5D)
                    metrics.shift += wave;
                halfX = TEXT_VIEW.scaleX * ((width >> 1) * factor) * D_800380A0;
                halfY = TEXT_VIEW.scaleY * ((height >> 1) * factor) * D_800380A4;
                x += halfX;
                y += halfY;
                packet.flipFlags = 0;
                packet.alpha = drawAlpha;
                packet.extentX = scaleX * factor;
                packet.extentY = scaleY * factor;
                gSPDisplayList(dl++, D_800873D0);
                D_800D2DAB = 1;
                gDPSetOtherMode(dl++, G_TF_BILERP | G_TC_FILT | 0x3F,
                                D_800A4AC8[51] | D_800A4AC8[50] | 4);
                if (!mode)
                    gDPSetCombine(dl++, 0xFFB3FF, 0xFF65FEFF);
                frame <<= 8;
                dl = (Gfx *)func_15094F70((s32)dl, icon, frame, (u8 *)&packet, 0, 0, 0, 2, 3);
                if (D_800D2CA0 != 0x80000000)
                    dl = func_15095A48(dl, &packet, x, y - metrics.shift);
                gSPDisplayList(dl++, D_80087408);
                gSPDisplayList(dl++, D_800859A0);
                D_800D2DAB = 0;
                y -= halfY;
                x += halfX * 0.5f;
                goto glyph;
            } else
                regular = 1;
        } else
            regular = 1;
    glyph:
        if (regular) {
            width = TEXT_GLYPH.width;
            height = TEXT_GLYPH.height;
            sx = scaleX * (1.0f / 4096.0f);
            sy = scaleY * (1.0f / 4096.0f);
            rise = 0;
            if (D_800CBD5D)
                rise += wave;
            x += (u32)TEXT_GLYPH.x * D_800380A0 * sx;
            y += ((u32)TEXT_GLYPH.y - rise) * D_800380A4 * sy;
            if (TEXT_VIEW.left <= x + width * D_800380A0 && x < TEXT_VIEW.right &&
                TEXT_VIEW.top <= y + height * D_800380A4 && y < TEXT_VIEW.bottom) {
                s32 textureOffset = code * 224;
                ix = (s32)scaleX;
                iy = (s32)scaleY;

                if (width != previousWidth || height != previousHeight) {
                    gDPSetTile(dl++, G_IM_FMT_I, G_IM_SIZ_8b, (width + 7) >> 3, 0, 3, 0, G_TX_CLAMP, 0,
                               0, G_TX_CLAMP, 0, 0);
                    gDPSetTileSize(dl++, 3, 0, 0, (((width + 7) & 0xFFF8) - 1) << 2, height << 2);
                }
                gDPSetTextureImage(dl++, G_IM_FMT_I, G_IM_SIZ_16b, 1,
                                   D_80085990[metrics.font] + textureOffset);
                gDPLoadBlock(dl++, 1, 0, 0, (((((width + 7) & 0xFFF8) * (height + 1)) + 1) >> 1) - 1,
                             0);
                left = x * 4.0f;
                top = (s32)y;
                spanX = (width * ix) / 4096;
                spanY = (height * iy) / 4096;
                fracT = (0x20000 - (s32)((y - top) * 32.0f) * 4096) / iy;
                right = left + (f32)(spanX) * 4.0f;
                bottom = ((s32)(f32)(spanY) + top) * 4;

                gSPScisTextureRectangle(dl++, left, top * 4, right, bottom, 3, 0, fracT, 0x400000 / ix,
                                        0x400000 / iy);
            }
            /* Retail restores Y with sx and advances X with sy. */
            y -= ((u32)TEXT_GLYPH.y - rise) * D_800380A4 * sx;
            x += (TEXT_GLYPH.width - 1) * D_800380A0 * sy;
        }
        index++;
        previousWidth = width;
        previousHeight = height;
        if (dl && ((dl - D_800BE9C8[D_800BE9C0]) > D_800BEBA4 ? 1 : 0)) {
            gDPPipeSync(dl++);
            return start;
        }
    }
    return dl;
}
#undef TEXT_VIEW
#undef TEXT_GLYPH
#ifdef __GNUC__
#undef D_800CBD59
#undef D_800CBD5B
#endif




/* Measure the widest line and the sum of line heights, including embedded icons. */
void func_150428D4(u8 *text, s32 *width, s32 *height, s32 *offset) {
    s32 lineHeight;
    u8 code;
    s32 widest;
    s32 start;
    s32 raw;
    struct {
        f32 factor;
        s32 mode;
        f32 shift;
        s32 h, w;
        volatile s32 regular;
    } metrics;
    s32 regular;
    s32 size;

    if (text == NULL) {
        return;
    }
    *width = 0;
    *height = 0;
    *offset = 0;
    widest = 0;
    lineHeight = 0;
    start = 0;
    if (!*text) *height += 12;
    while (text[start]) {
        raw = text[start];
        if (raw == 0xBC) {
            /* Skip both the control byte and its argument. */
            start += 2;
        } else {
            code = func_15042C40(text[start]);
            if (code == 0x60) {
                regular = 0;
                *width += 4U;
                if (lineHeight < 12) lineHeight = 12;
            } else if (code >= 0xA1 && code < 0xA8) {
                regular = 0;
            } else if (code >= 0xA8 && code < 0x100) {
                /* The icon call shares a stack record with the font flag.
                 * Capture the flag before writing through the output pointers. */
                func_150415E0((metrics.regular = 0, code), &metrics.w, &metrics.h,
                              &metrics.shift, &metrics.mode, &metrics.factor);
                regular = metrics.regular;
                *width += metrics.w * metrics.factor;
                size = (s32)((s32)(metrics.h * metrics.factor) - metrics.shift) + 1;
                if (lineHeight < size) lineHeight = size;
                if (*offset < metrics.shift) *offset = metrics.shift;
            } else if (code < 0xA1) {
                regular = 0;
                if (text[start] == 10) {
                    if (widest < *width) widest = *width;
                    *width = 0;
                    if (lineHeight < 12) lineHeight = 12;
                    *height += (u32)lineHeight;
                    lineHeight = 0;
                } else regular = 1;
            } else regular = 0;
            if (regular) {
                *width = D_80085994[0][code].x + (D_80085994[0][code].width + (u32)*width) - 1;
                size = D_80085994[0][code].height + D_80085994[0][code].y;
                if (size >= lineHeight) lineHeight = size;
            }
            start++;
        }
    }
    if (*width < widest) *width = widest;
    *height += (u32)lineHeight;
    *width *= D_800380A0;
    *height *= D_800380A4;
    *offset *= D_800380A0;
}

s32 func_15042C40(u8 character) {
    u8 original = character;
    u8 normalized;
    s32 index;
    u8 *cursor;

    /* Fold ASCII lowercase for lookup only. A miss returns the original byte. */
    normalized = character >= 'a' && character <= 'z' ? character - ('a' - 'A') : character;
    if (character == 0x20) {
        return 0x60;
    }
    if (D_80085930 == normalized) {
        return 0;
    }
    if (D_80085931 == normalized) {
        return 1;
    }
    if (D_80085932 == normalized) {
        return 2;
    }
    cursor = D_80085933;
    index = 3;
    do {
        if (normalized == cursor[0]) {
            return index;
        }
        if (normalized == cursor[1]) {
            return index + 1;
        }
        if (normalized == cursor[2]) {
            return index + 2;
        }
        if (normalized == cursor[3]) {
            return index + 3;
        }
        index += 4;
        cursor += 4;
    } while (index != 0x5F);
    return original;
}
