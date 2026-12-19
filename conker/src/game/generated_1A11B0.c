#include <ultra64.h>

typedef struct {
    u32 words[9];
} CapturePayload1A11B0;

typedef struct {
    f32 x, y, z;
    u8 state;
    u8 pad0D[3];
    CapturePayload1A11B0 payload;
    s8 callback;
    u8 pad35[3];
    s32 value;
} CaptureRequest1A11B0;

extern CaptureRequest1A11B0 D_800DD348[];
extern CaptureRequest1A11B0 D_800DD3FC[];

/* Non-matching placeholders for the text-only asm slice asm/1A11B0.s. */

s32 func_15173D00() {
    return 0;
}


typedef struct { u32 shift, bias; } CaptureScale;
typedef struct { u8 pad[0x24]; f32 top, bottom, left, right; u8 tail[0x14C]; } CaptureView;
extern const CaptureScale D_80089630[];
extern u8 D_800BE9C0;
extern u16 D_800DD310[][4], D_800DD328[][4];
extern s32 D_800DD300[];
extern u32 D_800DD340;
extern CaptureView *D_800BE628;
extern void (*D_8008A080[])(CaptureRequest1A11B0 *, s32, s32, s32);
void func_1501A764(s16, f32, f32, f32, f32 *, f32 *, f32 *);

/* Retire completed depth samples, then project and submit newly queued requests. */
Gfx *func_151742EC(Gfx *dl, volatile s32 view) {
    f32 x, y, z;
    s32 red, green, blue;
    s32 sx, sy, i, delta, color;
    u16 depth;
    const CaptureScale *scale;
    CaptureRequest1A11B0 *req;
    CaptureView *vp;
    s32 current;
    s32 callback;
    u8 pad[8];

    if (view != 0) return dl;
    req = D_800DD348;
    for (i = 0; i < 3; i++, req++) {
        if (req->state == D_800BE9C0 + 1) {
            depth = D_800DD310[i][0];
            scale = &D_80089630[depth >> 13];
            sx = (scale->bias + (((depth >> 2) & 0x7FF) << scale->shift)) >> 3;
            delta = sx - D_800DD300[i];
            if ((delta < 0 ? -delta : delta) < 300) {
                color = D_800DD328[i][0];
                D_800DD340 = color;
                callback = req->callback;
                red = (color >> 8) & 248;
                green = (color >> 3) & 248;
                blue = (color << 2) & 248;

                if (callback != -1) {
                    D_8008A080[callback](req, red, green, blue);
                }
            }
            req->state = 0;
        }
    }

    /* State 3 marks a new request. The frame tag identifies its return pass. */
    req = D_800DD348;
    for (i = 0; i != 3; i++, req++) {
        current = view;
        if (req->state == 3) {
            D_800DD310[i][0] = 0xFFFF;
            req->state = D_800BE9C0 + 1;
            func_1501A764((s16)current, req->x, req->y, req->z, &x, &y, &z);
            D_800DD300[i] = (s32)z;
            sx = (s32)x;
            sy = (s32)y;
            vp = &D_800BE628[current];
            if (sx >= (s32)vp->left && sx < (s32)vp->right &&
                sy >= (s32)vp->top && sy < (s32)vp->bottom) {
                dl = (Gfx *)func_15173D00(dl, sx, sy, 1, D_800DD310[i], D_800DD328[i], (s16)current);
            }
        }
    }
    return dl;
}

/* Queue a position and optional payload in the first unused capture record. */
s32 func_151745F0(f32 x, f32 y, f32 z, const CapturePayload1A11B0 *payload,
                 s8 callback, s32 value) {
    CaptureRequest1A11B0 *request = D_800DD348;

loop:
    {
        if (request->state == 0) {
            request->x = x;
            request->y = y;
            request->z = z;
            request->state = 3;
            request->callback = callback;
            request->value = value;
            if (payload != NULL) {
                request->payload = *payload;
            }
            return 0;
        }
        request++;
    }
    if (request == D_800DD3FC) {
        return 1;
    }
    goto loop;
}
