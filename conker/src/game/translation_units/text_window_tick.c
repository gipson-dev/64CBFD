#include <ultra64.h>
#include "structs.h"

typedef struct TextSegmentSource TextSegmentSource;
typedef struct TextClampRecord TextClampRecord;
extern struct108 *D_800DBFF0;
extern u8 D_800CC4B3[];
void func_150428D4(u8 *, s32 *, s32 *, s32 *);
void func_1516972C(struct102 *);
u8 *func_1516C878(TextSegmentSource *, s32, s16);
void func_1516CC58(TextClampRecord *);

/* Kind 0x51 text window. The request can notify the caller when a
 * segment changes, the window appears or the window closes. */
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
            goto finishAdvance;
        if (advance) {
            w->timer = 10;
            w->state = 64;
        }
finishAdvance:
        break;
    /* Finish the close animation and release the player's window. */
    case 128:
        if (w->request->flags & 2) {
            w->fade -= D_800BE9A0;
            w->fade = w->fade < 0 ? 0 : w->fade;
            w->parts[0] = (u32)((w->fade / 5.0f) * 85.0f);
            w->parts[1] = w->parts[0];
            w->parts[2] = w->parts[0];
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
