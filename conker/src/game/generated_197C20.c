#include <ultra64.h>
#include "structs.h"

/* Partially recovered text-only slice asm/197C20.s. */

s32 func_1516A770(u8 *arg0) {
    s32 count = 1;

    while (*arg0 != 0) {
        if (*arg0 == 0xBD) {
            *arg0 = 0;
            count++;
        }
        arg0++;
    }

    return count;
}

typedef struct {
    u8 *text;
    u32 reserved;
} TextBankEntry;
typedef struct {
    u32 flags;
    union { u32 index; u8 *text; } value;
} TextSegmentSource;
extern TextBankEntry *D_800DD254;
extern TextBankEntry *D_800DD258;

typedef struct {
    TextSegmentSource source;
    u8 count, player, mode, pad0B[0x1B];
    u16 duration;
    u8 rgb[3], reserved2B;
    u32 value;
} TextRequest;
typedef struct {
    u8 pad00[0xD], bank, initialized, flags;
    TextRequest *request;
    u8 direct, state;
    u16 duration, elapsed;
    u8 textAlpha, panelAlpha, pointerAlpha, tipAlpha, reserved1E, step, done, pad2[3];
    u8 *text;
    f32 scale;
    u8 pad2C[0xC];
    f32 width, height;
    f32 originX, originY, panelX, panelY;
    f32 drawX, drawY, angle, x, y;
    f32 projectedX, projectedY, relativeAngle, pointerX;
} TextWindow;
extern void *func_15167A68(s32, s32, s32, s32, u8, u8);
extern void func_150428D4(u8 *, s32 *, s32 *, s32 *);
extern u8 D_800CC4B3[];
extern u8 *func_1516C878(TextSegmentSource *, s32, s16);
extern f32 D_800A6CD0, D_800A6CD4;

/* Select a bank or direct request, then size the window for the largest segment. */
TextWindow *func_1516A7B0(u32 id, s32 player, s32 mode, u32 value, TextRequest *direct, s32 owner) {
    TextWindow *w;
    TextRequest *r;
    s32 i;
    u8 *line;
    f32 margin;
    s32 width, height, extra;

    w = func_15167A68(0x51, 0, 0x74, 0, owner, 2);
    if (w != NULL) {
        if (!direct) {
            if (id >= 256) r = (TextRequest *)D_800DD258[id - 256].text;
            else {
                r = (TextRequest *)D_800DD254[id].text;
                goto selected;
            }
        } else r = direct;
selected:
        if (direct) w->bank = 2;
        else if (id >= 256) w->bank = 1;
        else w->bank = 0;
        r->player = player;
        r->mode = mode;
        r->value = value;
        w->flags = r->source.flags & 15;
        w->request = r;
        w->state = 1;
        w->step = 0;
        if (direct) {
            w->direct = 1;
            w->duration = direct->duration;
        } else {
            w->direct = 0;
            w->duration = r->duration >> 1;
        }
        w->elapsed = 0;
        w->textAlpha = 0;
        w->scale = 0;
        w->width = 0;
        w->height = 0;
        if (w->bank == 2) r->count = func_1516A770(r->source.value.text);
        for (i = 0; i < r->count; i++) {
            line = func_1516C878(&r->source, i, w->bank);
            func_150428D4(line, &width, &height, &extra);
            if (w->width < width) w->width = width;
            if (w->height < height) w->height = height;
        }
        margin = (r->source.flags & 2) ? 25.0f : 18.0f;
        w->width = (w->width + margin * 0.5f) * D_800A6CD0;
        w->height = (w->height + margin) * D_800A6CD4;
        w->text = func_1516C878(&r->source, 0, w->bank);
        w->done = 0;
        r->source.flags &= ~0x7000;
        D_800CC4B3[r->player * 0x32C] = 1;
        w->initialized = 0;
    }
    return w;
}

typedef struct {
    u8 pad00[0x10];
    TextRequest *request;
    u8 pad14[0x10];
    u8 *text;
    u8 pad28[8];
    f32 halfWidth, halfHeight;
    u8 pad38[0x18];
    f32 x, y;
} TextDrawWindow;

extern Gfx D_800859A0[];
extern Gfx *D_800BE9C8[];
extern u8 D_800BE9C0;
extern s32 D_800BEBA4;
typedef struct { u8 pad[6]; u16 width, height; } TextMetrics;
extern TextMetrics D_8009055C, D_8009057C;
extern u16 D_80090562, D_80090582;
typedef struct {
    s16 coordinates[3], extentX, extentY;
    u8 alpha, animationStep, animationFrame, flipFlags;
    u8 paddingE[2];
    void *descriptor;
} WindowSprite;
extern u8 D_800E0BDC, D_800D2DAA, D_800D2DA9, D_800D2DA8;
extern TextMetrics D_8009056C, D_8009058C, D_8009059C;
extern u32 D_800A4AC8[], D_800A4B90, D_800A4B94;
extern u16 D_80090564;
extern f32 D_800A6D5C, D_800A6D60, D_800A6D64, D_800A6D68, D_800A6D6C, D_800A6D70;
extern f32 D_800A6D74, D_800A6D78, D_800A6D7C, D_800A6D80, D_800A6D84, D_800A6D88;
extern f32 D_800A6D8C, D_800A6D90, D_800A6D94, D_800A6D98, D_800A6D9C, D_800A6DA0;
extern f32 D_800A6DA4, D_800A6DA8, D_800A6DAC, D_800A6DB0, D_800A6DB4, D_800A6DB8;
f32 sinf(f32);
f32 cosf(f32);
s32 func_15094F70(s32, void *, s32, u8 *, s32, s32, s32, s32, s32);
Gfx *func_15095A48(Gfx *, WindowSprite *, f32, f32);
Gfx *func_1516C934(Gfx *, TextDrawWindow *, u8, u8, u8, u8);
#define WINDOW_SETUP(icon) list = (Gfx *)func_15094F70((s32)list, &icon, 0, (u8 *)&sprite, 0, 0, 0, 2, 3)
#define WINDOW_DRAW(x, y) list = func_15095A48(list, &sprite, x, y)
#define WINDOW_FADE(a) (sprite.alpha = (a), sprite.alpha = (sprite.alpha * opacity) >> 8)
#define WINDOW_COMBINE PRIMITIVE, 0, TEXEL0, 0, PRIMITIVE, 0, TEXEL0, 0

/* Draw the shadow and foreground of the dialogue window before its lines.
 * Descriptor 0x51 passes the view through the shared draw ABI.
 * Capacity checks rewind the cursor without undoing the stores. */
Gfx *func_1516B6BC(Gfx *list, void *node, s16 view) {
    WindowSprite sprite;
    TextMetrics *panel;
    f32 dx, dy;
    s32 dark;
    s32 opacity;
    s32 overflow;
    Gfx *start = list;
    TextWindow *w = node;

    dark = (w->request->source.flags & 4) ? 1 : 0;
    if (!w->initialized) return list;
    if (!D_800E0BDC) return list;
    panel = &D_8009055C;
    D_800D2DA8 = D_800D2DA9 = D_800D2DAA = 0;
    opacity = D_800E0BDC + 1;
    sprite.flipFlags = 0;
    sprite.alpha = (opacity * 64) >> 8;
    sprite.extentX = (w->width + w->width + 1.0f) / panel->width * D_800A6D5C * w->scale;
    sprite.extentY = (w->height + 1.0f) / panel->height * D_800A6D60 * w->scale;
    dx = w->width / panel->width * D_8009057C.width * 0.25f * w->scale;
    dy = w->height / panel->height * D_8009057C.height * 0.5f * w->scale;
    w->panelX = cosf(w->angle + D_800A6D64) * (w->width * 0.5f) * D_800A6D68 * w->scale + w->originX - dx;
    w->panelY = sinf(w->angle + D_800A6D6C) * (w->height * 0.5f) * D_800A6D70 * w->scale + w->originY - dy;

    gDPPipeSync(list++);
    gDPSetCombineMode(list++, WINDOW_COMBINE, WINDOW_COMBINE);
    gDPSetOtherMode(list++, G_TF_BILERP | G_TC_FILT | 0xF, D_800A4AC8[51] | D_800A4AC8[50] | 4);
    if (w->request->source.flags & 2) {
        WINDOW_FADE(w->panelAlpha * 64.0f / 255.0f);
        WINDOW_SETUP(D_8009056C);
    } else {
        WINDOW_SETUP(D_8009055C);
    }
    if (!dark) {
        WINDOW_DRAW(w->panelX + 5.0f, w->panelY + -5.0f);
    }
    if (w->angle > 0.0f && w->angle < D_800A6D74) sprite.flipFlags &= ~2;
    else sprite.flipFlags |= 2;
    if (w->angle > D_800A6D78 && w->angle < D_800A6D7C) sprite.flipFlags |= 1;
    else sprite.flipFlags &= ~1;
    overflow = list - D_800BE9C8[D_800BE9C0] > D_800BEBA4 ? 1 : 0;
    if (overflow) return start;

    if (w->request->source.flags & 2) {
        if (w->state == 1) w->pointerX = w->x;
        WINDOW_SETUP(D_8009058C);
        WINDOW_FADE(w->pointerAlpha * 64.0f / 255.0f);
        if (w->angle > D_800A6D80) {
            w->pointerX += (w->originX + dx - w->pointerX) * D_800A6D84;
            WINDOW_DRAW(w->pointerX, w->originY - dy);
        } else {
            w->pointerX += (w->originX - dx - w->pointerX) * D_800A6D88;
            WINDOW_DRAW(w->pointerX, w->originY - dy);
        }
        sprite.extentX /= 2;
        sprite.extentY /= 2;
        WINDOW_FADE(w->tipAlpha * 64.0f / 255.0f);
        WINDOW_SETUP(D_8009058C);
        if (w->angle > D_800A6D8C) {
            WINDOW_DRAW(w->originX - 2.5f, w->originY + -2.5f);
        } else {
            WINDOW_DRAW(w->originX + 2.5f, w->originY + -2.5f);
        }
    } else {
        WINDOW_SETUP(D_8009057C);
        if (!dark) {
            if (w->angle > D_800A6D90) {
                WINDOW_DRAW(w->originX + dx - 2.5f, w->originY - dy + -2.5f);
            } else {
                WINDOW_DRAW(w->originX - dx + 2.5f, w->originY - dy + -2.5f);
            }
        }
    }
    overflow = list - D_800BE9C8[D_800BE9C0] > D_800BEBA4 ? 1 : 0;
    if (overflow) return start;

    /* The foreground uses the request tint unless the window is dark. */
    if (dark) {
        D_800D2DA8 = D_800D2DA9 = D_800D2DAA = 0;
    } else {
        D_800D2DA8 = w->request->rgb[0];
        D_800D2DA9 = w->request->rgb[1];
        D_800D2DAA = w->request->rgb[2];
    }
    sprite.flipFlags = 0;
    WINDOW_FADE(dark ? 85 : 255);

    gDPPipeSync(list++);
    gDPSetCombineMode(list++, WINDOW_COMBINE, WINDOW_COMBINE);
    gDPSetOtherMode(list++, G_TF_BILERP | G_TC_FILT | 0xF, D_800A4B94 | D_800A4B90 | 4);
    if (w->angle > 0.0f && w->angle < D_800A6D94) sprite.flipFlags &= ~2;
    else sprite.flipFlags |= 2;
    if (w->angle > D_800A6D98 && w->angle < D_800A6D9C) sprite.flipFlags |= 1;
    else sprite.flipFlags &= ~1;
    sprite.extentX = w->width / D_8009055C.width * D_800A6DA0 * w->scale;
    sprite.extentY = w->height / D_8009055C.height * D_800A6DA4 * w->scale;
    if (w->request->source.flags & 2) {
        WINDOW_SETUP(D_8009058C);
        WINDOW_FADE(w->pointerAlpha);
        WINDOW_DRAW(w->pointerX, w->originY - dy);
        sprite.extentX /= 2;
        sprite.extentY /= 2;
        WINDOW_SETUP(D_8009058C);
        WINDOW_FADE(w->tipAlpha);
        /* Retail keeps separate call sites for both pointer directions. */
        if (w->angle > D_800A6DA8) {
            WINDOW_DRAW(w->originX, w->originY);
        } else {
            WINDOW_DRAW(w->originX, w->originY);
        }
    } else if ((w->request->source.flags >> 3) & 1) {
        WINDOW_SETUP(D_8009059C);
        if (w->angle > D_800A6DAC) {
            WINDOW_DRAW(w->originX + dx, w->originY - dy);
        } else {
            WINDOW_DRAW(w->originX - dx, w->originY - dy);
        }
    } else {
        WINDOW_SETUP(D_8009057C);
        if (w->angle > D_800A6DB0) {
            WINDOW_DRAW(w->originX + dx, w->originY - dy);
        } else {
            WINDOW_DRAW(w->originX - dx, w->originY - dy);
        }
    }

    /* Snap only the foreground panel to whole pixels. */
    sprite.extentX = (w->width + w->width) / D_80090562 * D_800A6DB4 * w->scale;
    sprite.extentY = w->height / D_80090564 * D_800A6DB8 * w->scale;
    if (w->request->source.flags & 2) {
        WINDOW_FADE(w->panelAlpha);
        WINDOW_SETUP(D_8009056C);
    } else {
        WINDOW_SETUP(D_8009055C);
    }
    WINDOW_DRAW((s32)w->panelX, (s32)w->panelY);
    overflow = list - D_800BE9C8[D_800BE9C0] > D_800BEBA4 ? 1 : 0;
    if (overflow) return start;

    return func_1516C934(list, (TextDrawWindow *)w, 0, 0, 0, (w->textAlpha * opacity) >> 8);
}
#undef WINDOW_SETUP
#undef WINDOW_DRAW
#undef WINDOW_FADE
#undef WINDOW_COMBINE



/* Select bank 0/1 or direct text (2), then advance across zero-separated text runs. */
u8 *func_1516C878(TextSegmentSource *source, s32 segment, s16 bank) {
    s32 current;
    u8 *text;

    switch (bank) {
        case 0:
            text = D_800DD254[source->value.index].text;
            break;
        case 1:
            text = D_800DD258[source->value.index].text;
            break;
        case 2:
            text = source->value.text;
            break;
    }
    for (current = 0; current < segment; current++) {
        while (*text != 0) {
            text++;
        }
        while (*text == 0) {
            text++;
        }
    }
    return text;
}

extern Gfx *func_150417AC(Gfx *, f32, f32, u8 *, u8, u8, u8, u8, f32, f32, s32);

/* Skip leading newlines, then measure and draw each line, including empty ones.
 * The fixed buffer requires at most 79 bytes per line plus the terminator. */
Gfx *func_1516C934(Gfx *list, TextDrawWindow *window, u8 red, u8 green, u8 blue, u8 alpha) {
    Gfx *start = list;
    u8 *text;
    u8 line[80];
    TextDrawWindow *scanWindow = window;
    s32 i;
    s32 length;
    f32 x, y;
    s32 first;
    f32 offset;
    s32 overflow;
    s32 width, spacing, height;

    i = 0;
    length = 0;
    x = window->x - window->halfWidth;
    y = window->y - window->halfHeight;
    gSPDisplayList(list++, D_800859A0);
    while (scanWindow->text[i] == '\n') i++;
    text = window->text;
    first = 1;
    do {
        overflow = list - D_800BE9C8[D_800BE9C0] > D_800BEBA4 ? 1 : 0;
        /* Discard the new command range on overflow without undoing its stores. */
        if (overflow) return start;
        line[length] = text[i];
        if (line[length] == '\n') line[length] = 0;
        if (line[length] == 0) {
            func_150428D4(line, &width, &spacing, &height);
            if (!first) y += spacing;
            else first = 0;
            /* Center within the window before applying the style-specific inset. */
            offset = (window->request->source.flags & 0x20000) ? window->halfWidth - (width >> 1) - 1.0f : 0.0f;
            if (window->request->source.flags & 0x40000)
                list = func_150417AC(list, x + offset + 1.0f, y, line, 255, 255, 255, alpha, 4096.0f, 4096.0f, length);
            else if (!(window->request->source.flags & 4))
                list = func_150417AC(list, x + offset + 1.0f, y, line, 0, 0, 0, alpha, 4096.0f, 4096.0f, length);
            else
                list = func_150417AC(list, x + offset, y, line, red, green, blue, alpha, 4096.0f, 4096.0f, length);
            length = 0;
            y += height;
            text = window->text;
        } else {
            length++;
            text = window->text;
        }
    } while (text[i++] != 0);
    return list;
}

typedef struct {
    u32 flags;
    u8 reserved04[5];
    u8 slot;
    u8 reserved0A[2];
    f32 x, y, z;
    f32 *horizontal, *vertical, *rotation;
} TextAnchor;
typedef struct {
    u8 reserved00[0x10];
    TextAnchor *anchor;
    u8 reserved14[11];
    u8 initialized;
    u8 reserved20[8];
    f32 scale;
    u8 reserved2C[0x0C];
    f32 width, height;
    f32 originX, originY;
    u8 reserved48[8];
    f32 drawX, drawY;
    f32 angle, x, y;
    f32 projectedX, projectedY, relativeAngle;
} TextClampRecord;
typedef struct {
    u8 reserved00[0x24];
    f32 top, bottom, left, right;
} TextClampBounds;
extern f32 D_800A6DE4, D_800A6DE8;
/* The SDK stores the viewport base as a 32-bit address word. */
extern s32 D_800BE628;
#define TEXT_CLAMP_BOUNDS ((TextClampBounds *)(u32)D_800BE628)
f32 cosf(f32);

typedef struct { u8 pad[4]; f32 width, height; } TextViewport;
typedef struct { f32 angle; u8 pad[0x328]; } TextDirection;
extern TextDirection D_800CC310[];
extern struct108 *D_800DBFF0;
extern f32 D_800A6DC0, D_800A6DD0, D_800A6DD4, D_800A6DD8, D_800A6DDC, D_800A6DE0;
extern f64 D_800A6DC8;
f32 sinf(f32);
void func_1501A764(s16, f32, f32, f32, f32 *, f32 *, f32 *);
void func_1516D0CC(TextClampRecord *, f32 *, f32 *, f32 *);

/* Resolve the screen anchor, optionally clamp it, then apply rotated draw offsets. */
void func_1516CC58(TextClampRecord *record) {
    f32 x, y, z;
    TextAnchor *anchor;
    s32 marginX, marginY;
    f32 ratio;
    f32 angle;

    anchor = record->anchor;
    if (anchor->flags & 0x8000) {
        ratio = *anchor->horizontal * 0.01f;
        record->x = ((TextViewport *)D_800BE628)->width * ratio;
        ratio = *anchor->vertical * 0.01f;
        ratio = 1.0f - ratio;
        record->y = ((TextViewport *)D_800BE628)->height * ratio;
        angle = *anchor->rotation * 0.01f;
        angle = angle < 0.0f ? 0.0f : (angle > 1.0f ? 1.0f : angle);
        angle = 70.0f * angle + 55.0f;
        angle = angle * D_800A6DC0;
        record->angle = angle;
        if (anchor->flags & 0x10000) {
            func_1516D0CC(record, &record->x, &record->y, &record->angle);
        }
    } else {
        func_1501A764(0, anchor->x, anchor->y, anchor->z, &x, &y, &z);
        /* Project every frame but latch both coordinates and the angle together. */
        if (!record->initialized) {
            record->projectedX = x;
            record->projectedY = y;
            record->relativeAngle = D_800CC310[record->anchor->slot].angle - D_800DBFF0->unk37C - 180.0f;
            record->initialized = 1;
        }
        angle = record->relativeAngle;
        record->x = record->projectedX;
        record->y = record->projectedY;
        if (angle < 0.0f) angle += 360.0f;
        if (angle > 180.0f) angle -= 360.0f;
        if (angle > 90.0f) angle = 180.0f - angle;
        else if (angle < D_800A6DC8) angle = -180.0f - angle;
        angle = angle / -180.0f + 0.5f;
        angle = 70.0f * angle + 55.0f;
        angle = angle * D_800A6DD0;
        record->angle = angle;
        func_1516D0CC(record, &record->x, &record->y, &record->angle);
    }
    record->originX = record->x;
    record->originY = record->y;
    marginX = record->width / D_8009055C.width * D_8009057C.width * 0.25f;
    marginY = record->height / D_8009055C.height * D_8009057C.height * 0.5f;
    /* Retail snaps only the horizontal offset to whole pixels. */
    record->drawX = (s32)(cosf(record->angle + D_800A6DD4) * (record->width * 0.5f) * D_800A6DD8 + record->x - marginX);
    record->drawY = sinf(record->angle + D_800A6DDC) * (record->height * 0.5f) * D_800A6DE0 + record->y - marginY;
}

/* Keep the scaled, rotated text rectangle inside the current viewport. */
void func_1516D0CC(TextClampRecord *record, f32 *x, f32 *y, f32 *unusedAngle) {
    /* Retain all four rectangle edges while clipping each coordinate. */
    enum { EDGE_RIGHT, EDGE_LEFT, EDGE_BOTTOM, EDGE_TOP };
    f32 edges[4];
    f32 margin, cosine, halfWidth, center, height, originalX;

    margin = (((record->width / (f32)(u32)D_80090562) *
               (f32)(u32)D_80090582) * 0.25f) * record->scale;
    cosine = cosf(record->angle + D_800A6DE4);
    halfWidth = record->width * 0.5f;
    height = record->height;
    originalX = *x;
    edges[EDGE_BOTTOM] = *y;
    center = (((cosine * halfWidth) * D_800A6DE8) * record->scale + originalX) - margin;
    edges[EDGE_LEFT] = center - halfWidth;
    edges[EDGE_RIGHT] = halfWidth + center;
    edges[EDGE_TOP] = edges[EDGE_BOTTOM] - height;
    if (record != 0) {
        if (edges[EDGE_TOP] < TEXT_CLAMP_BOUNDS->top) {
            *y = TEXT_CLAMP_BOUNDS->top + height;
        } else if (TEXT_CLAMP_BOUNDS->bottom < edges[EDGE_BOTTOM]) {
            *y = TEXT_CLAMP_BOUNDS->bottom;
        }
        originalX = *x;
        if (edges[EDGE_LEFT] < TEXT_CLAMP_BOUNDS->left) {
            *x = originalX - (edges[EDGE_LEFT] - TEXT_CLAMP_BOUNDS->left);
        } else if (TEXT_CLAMP_BOUNDS->right < edges[EDGE_RIGHT]) {
            *x = originalX + (TEXT_CLAMP_BOUNDS->right - edges[EDGE_RIGHT]);
        }
        *x = (f32)(s32)*x;
        *y = (f32)(s32)*y;
    }
}

void func_1516972C(struct102 *);
void func_1516D2E0(u8 *arg0) {
    if (arg0 != 0) {
        if (*arg0 == 0x51) {
            *(*(u8 **) (arg0 + 0x10) + 8) = 0;
            func_1516972C((struct102 *)arg0);
            *(arg0 + 0x15) = 0;
        }
    }
}

void func_1516D328(u8 *arg0) {
    u8 *temp_v0;

    if (arg0 != 0) {
        if (*arg0 == 0x51) {
            temp_v0 = *(u8 **) (arg0 + 0x10);
            *(u32 *) temp_v0 |= 0x100;
            temp_v0 = *(u8 **) (arg0 + 0x10);
            *(u32 *) temp_v0 &= ~0x400;
            *(arg0 + 0x20) = *(*(u8 **) (arg0 + 0x10) + 8);
        }
    }
}

u8 *func_1516D378(u8 *arg0) {
    u8 *temp_v1;

    if ((arg0 != 0) && (*arg0 == 0x51)) {
        temp_v1 = *(u8 **) (arg0 + 0x10);
        *(u32 *) temp_v1 |= 0x100;
        temp_v1 = *(u8 **) (arg0 + 0x10);
        *(u32 *) temp_v1 &= ~0x400;
        return arg0;
    }
    return 0;
}

u8 *func_1516D3C4(u8 *arg0) {
    u8 *temp_v1;

    if ((arg0 != 0) && (*arg0 == 0x51)) {
        temp_v1 = *(u8 **) (arg0 + 0x10);
        *(u32 *) temp_v1 |= 0x500;
        return arg0;
    }
    return 0;
}

/* Kind 0x51 text window. Keep the state dispatch table after the clamp
 * scale in the compact literal pool. The request's last word is an optional
 * notification callback for segment, display and close events. */
s32 func_151F2CDC(void);
extern u8 D_800C35EA, D_800BE9A0, D_800D1994;
extern u16 D_800BE710;
extern f32 D_800BE9A4, D_800A6D58;
typedef struct WindowScript {
    u32 flags;
    u32 value;
    u8 count, player, pad0A[28];
    u16 duration;
    u8 pad28[3], restricted;
    void (*notify)(struct WindowScript *, s32, s32);
} WindowScript;
typedef struct {
    u8 pad00[13], bank, initialized, flags;
    WindowScript *request;
    u8 direct, state;
    s16 timer, fade;
    u8 alpha, parts[3], part, anchored;
    s8 segment;
    u8 pad21[3], *text;
    f32 scale, rate, halfWidth, halfHeight;
    u8 pad38[8];
    f32 originX, originY;
    u8 pad48[20];
    f32 x, y;
    u8 pad64[12];
    f32 startX;
} WindowTick;
void func_1516AA70(WindowTick *w) {
    u32 control;
    struct108 *player = D_800DBFF0;
    s32 width, height, extra;
    s32 instant = w->request->flags & 0x400;
    s32 advance;

    if (w->request->restricted && D_800C35EA != 1) {
        w->request->count = 0;
        func_1516972C((struct102 *)w);
        return;
    }
    w->originX = w->x;
    w->originY = w->y;
    switch (w->state) {
    case 1:
        w->timer = 0;
        w->fade = 0;
        if (instant)
            w->rate = 1.0f;
        else
            w->rate = D_800A6D58;
        if (w->request->flags & 2) {
            w->parts[0] = w->parts[1] = w->parts[2] = 0;
            w->part = 2;
            w->timer = 4;
            w->fade = 10;
            w->state = 8;
            w->scale = 1.0f;
            func_1516CC58((TextClampRecord *)w);
            w->initialized = 1;
            w->startX = w->x;
        } else
            w->state = 2;
        w->halfWidth = 1.0f;
        w->halfHeight = 1.0f;
        w->alpha = 0;
        break;
    case 2:
        func_150428D4(w->text, &width, &height, &extra);
        w->halfWidth = width >> 1;
        w->halfHeight = height >> 1;
        w->scale += w->rate * D_800BE9A4;
        if (instant)
            w->fade = 0;
        if (w->scale > 0.75f && !w->fade)
            w->fade = 10;
        if (w->fade) {
            w->fade -= D_800BE9A0;
            w->fade = w->fade < 0 ? 0 : w->fade;
            w->alpha = (u32)(((10.0f - w->fade) / 10.0f) * 255.0f);
        }
        if (w->scale > 1.0f) {
            w->scale = 1.0f;
            w->state = 4;
            w->timer = 180;
        }
        w->initialized = 1;
        break;
    case 4:
        if (instant)
            w->timer = 0;
        w->timer -= D_800BE9A0 * 45;
        w->timer = w->timer < 0 ? 0 : w->timer;
        w->fade -= D_800BE9A0;
        w->fade = w->fade < 0 ? 0 : w->fade;
        w->alpha = (u32)(((10.0f - w->fade) / 10.0f) * 255.0f);
        if (!w->timer)
            w->state = 16;
        break;
    case 8:
        w->timer -= D_800BE9A0;
        w->timer = w->timer < 0 ? 0 : w->timer;
        w->parts[w->part] = (u32)((((f32)4 - w->timer) / 4) * 170.0f);
        if (!w->timer) {
            if (--w->part > 100) {
                w->state = 16;
                w->fade = 10;
            } else
                w->timer = 4;
        }
        break;
    /* Fade the current segment out, then select the next one. */
    case 64:
        w->timer -= D_800BE9A0;
        w->timer = w->timer < 0 ? 0 : w->timer;
        if (instant)
            w->timer = 0;
        w->alpha = (u32)((w->timer / 10.0f) * 255.0f);
        if (!w->timer) {
            w->segment++;
            if (w->segment < w->request->count) {
                w->text = func_1516C878((TextSegmentSource *)w->request, w->segment, w->bank);
                w->fade = 10;
                w->state = 16;
                w->request->flags |= 0x2000;
                if (w->request->notify)
                    w->request->notify(w->request, w->segment - 1, w->state);
                w->request->flags &= ~0x2000;
            } else {
                w->fade = 5;
                w->state = 128;
                w->scale = 1.0f;
                w->rate = 0.25f;
            }
        }
        if (!instant)
            break;
    /* fall through */
    case 16:
        func_150428D4(w->text, &width, &height, &extra);
        w->halfWidth = width >> 1;
        w->halfHeight = height >> 1;
        w->fade -= D_800BE9A0;
        w->fade = w->fade < 0 ? 0 : w->fade;
        if (instant)
            w->fade = 0;
        w->alpha = (u32)(((10.0f - w->fade) / 10.0f) * 255.0f);
        if (!w->fade) {
            w->timer = w->request->duration;
            w->state = 32;
            w->request->flags |= 0x4000;
        }
        if (!instant)
            break;
    /* fall through */
    case 32:
        advance = 0;
        if ((w->request->flags & 0xf000) & 0x4000) {
            if (w->request->notify)
                w->request->notify(w->request, w->segment, w->state);
            w->request->flags &= ~0x4000;
        }
        w->timer -= D_800BE9A0;
        w->timer = w->timer < 0 ? 0 : w->timer;
        if (((w->request->flags & 0xf0) & 16) && !w->direct) {
            if (!(w->request->flags & 32) || !func_151F2CDC()) {
                if ((w->request->flags & 128) && w->segment + 1 == w->request->count) {
                    if (D_800BE710 & 0x4000) {
                        /* The advance state increments this before lookup. */
                        w->segment = -1;
                        advance = 1;
                        D_800D1994 = 0;
                    } else if (D_800BE710 & 0x8000)
                        advance = 1;
                } else if (D_800BE710 & 0x8000)
                    advance = 1;
                else if (!(w->request->flags & 64) && (D_800BE710 & 0x4000)) {
                    w->segment = w->request->count;
                    advance = 1;
                }
            }
        }
        control = w->request->flags & 0xf00;
        if (control & 0x100) {
            w->request->flags &= ~0x100;
            advance = 1;
            control = w->request->flags & 0xf00;
        }
        if (control & 0x200)
            break;
        if (advance) {
            w->timer = 10;
            w->state = 64;
        }
        break;
    /* Finish the close animation and release the player's window. */
    case 128:
        if (w->request->flags & 2) {
            w->fade -= D_800BE9A0;
            w->fade = w->fade < 0 ? 0 : w->fade;
            w->parts[2] = w->parts[1] = w->parts[0] = (u32)((w->fade / 5.0f) * 85.0f);
        } else
            w->scale -= w->rate * D_800BE9A4;
        if (w->scale < 0.0f || !w->fade) {
            w->scale = 0.0f;
            w->state = 0;
            w->segment = 0;
            w->request->flags |= 0x1000;
            if (w->request->notify)
                w->request->notify(w->request, w->segment, w->state);
            w->request->flags &= ~0x1000;
            D_800CC4B3[w->request->player * 0x32c] = 0;
            *(u16 *)((u8 *)player + 0x6cc) = 0;
            w->request->count = 0;
            func_1516972C((struct102 *)w);
        }
        break;
    }
    func_1516CC58((TextClampRecord *)w);
}
