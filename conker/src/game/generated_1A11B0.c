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

typedef struct { u32 shift, bias; } CaptureScale;
typedef struct { u8 pad[4]; f32 width; u8 pad08[0x1C]; f32 top, bottom, left, right; u8 tail[0x14C]; } CaptureView;
extern const CaptureScale D_80089630[];
extern u8 D_800BE9C0;
extern u16 D_800DD310[][4], D_800DD328[][4];
extern s32 D_800DD300[];
extern u32 D_800DD340;
extern CaptureView *D_800BE628;
extern void (*D_8008A080[])(CaptureRequest1A11B0 *, s32, s32, s32);
void func_1501A764(s16, f32, f32, f32, f32 *, f32 *, f32 *);

extern s32 D_800BE620, D_800BE9C4, D_8002AAE8[2];
extern s16 D_80082FA6;
Gfx *func_1501A680(Gfx *);
s32 func_1501A490(Gfx *, s16, s32, s32, s32, s32);

/* Copy four depth and color samples from the selected scanline. */
Gfx *func_15173D00(Gfx *dl, s32 x, s32 y, s32 unused, u16 *depth, u16 *color, s16 view) {
    gDPPipeSync(dl++);
    gDPSetRenderMode(dl++, G_RM_NOOP, G_RM_NOOP2);
    gDPSetTexturePersp(dl++, G_TP_NONE);
    gDPSetCycleType(dl++, G_CYC_COPY);
    gDPSetAlphaCompare(dl++, G_AC_NONE);
    gDPSetTextureLUT(dl++, G_TT_NONE);
    gDPSetColorDither(dl++, G_CD_DISABLE);
    gDPSetAlphaDither(dl++, G_AD_DISABLE);

    gDPLoadTextureBlock(dl++, y * D_800BE620 * 2 + (u32)D_800BE9C4,
        G_IM_FMT_RGBA, G_IM_SIZ_16b, (s32)D_800BE628[view].width, 1, 0,
        G_TX_WRAP, G_TX_WRAP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
    gDPSetColorImage(dl++, G_IM_FMT_RGBA, G_IM_SIZ_16b, 4, depth);
    gDPSetScissor(dl++, G_SC_NON_INTERLACE, 0, 0, (s32)D_800BE628[view].width, 1);
    gSPTextureRectangle(dl++, 0, 0, 3 << 2, 4, G_TX_RENDERTILE, x << 5, 0, 4 << 10, 1 << 10);

    gDPLoadTextureBlock(dl++, (u32)D_8002AAE8[D_800BE9C0] + y * D_800BE620 * 2,
        G_IM_FMT_RGBA, G_IM_SIZ_16b, (s32)D_800BE628[view].width, 1, 0,
        G_TX_WRAP, G_TX_WRAP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
    gDPSetColorImage(dl++, G_IM_FMT_RGBA, G_IM_SIZ_16b, 4, color);
    gSPTextureRectangle(dl++, 0, 0, 3 << 2, 4, G_TX_RENDERTILE, x << 5, 0, 4 << 10, 1 << 10);

    dl = func_1501A680(dl);
    dl = (Gfx *)func_1501A490(dl, D_80082FA6, 0, 0, 0, 0);
    gDPSetTexturePersp(dl++, G_TP_PERSP);
    return dl;
}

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
                dl = func_15173D00(dl, sx, sy, 1, D_800DD310[i], D_800DD328[i], (s16)current);
            }
        }
    }
    return dl;
}

/* Queue a position and optional payload in the first unused capture record. */
s32 func_151745F0(f32 x, f32 y, f32 z, const CapturePayload1A11B0 *payload,
                 s8 callback, s32 value) {
    s32 slot = 0;

    /* D_800DD3FC marks the end of the three 0x3C-byte requests. */
    do {
        if (D_800DD348[slot].state == 0) {
            D_800DD348[slot].x = x;
            D_800DD348[slot].y = y;
            D_800DD348[slot].z = z;
            D_800DD348[slot].state = 3;
            D_800DD348[slot].callback = callback;
            D_800DD348[slot].value = value;
            if (payload != NULL) {
                D_800DD348[slot].payload = *payload;
            }
            return 0;
        }
        slot++;
    } while (D_800DD3FC != &D_800DD348[slot]);
    return 1;
}
