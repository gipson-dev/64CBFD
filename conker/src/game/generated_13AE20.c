#include <ultra64.h>

/* Recovered functions and remaining placeholders for asm/13AE20.s. */

void *func_15167A68(s32, s32, s32, s32, u8, u8);
/* Allocate two quad-coordinate banks and optional signed-halfword state. */
void *func_1510D970(s32 kind, void *owner, s32 mode, s32 flags, s32 variant) {
    u8 *record;
    s32 bytes = 0x128;
    s32 i;

    if (flags & 1) {
        bytes = 0x13A;
    }
    record = func_15167A68(0x4B, 0, bytes, 1, 0xFF, 1);
    if (record != NULL) {
        /* Each bank contains four vertex flags and texture-coordinate pairs. */
        for (i = 0; i < 2; i++) {
            ((Vtx *)(record + i * 0x40 + 0x90))[0].v.flag = 0;
            ((Vtx *)(record + i * 0x40 + 0x90))[0].v.tc[0] = 0x800;
            ((Vtx *)(record + i * 0x40 + 0x90))[0].v.tc[1] = 0;
            ((Vtx *)(record + i * 0x40 + 0x90))[1].v.flag = 0;
            ((Vtx *)(record + i * 0x40 + 0x90))[1].v.tc[0] = 0;
            ((Vtx *)(record + i * 0x40 + 0x90))[1].v.tc[1] = 0;
            ((Vtx *)(record + i * 0x40 + 0x90))[2].v.flag = 0;
            ((Vtx *)(record + i * 0x40 + 0x90))[2].v.tc[0] = 0;
            ((Vtx *)(record + i * 0x40 + 0x90))[2].v.tc[1] = 0x800;
            ((Vtx *)(record + i * 0x40 + 0x90))[3].v.flag = 0;
            ((Vtx *)(record + i * 0x40 + 0x90))[3].v.tc[0] = 0x800;
            ((Vtx *)(record + i * 0x40 + 0x90))[3].v.tc[1] = 0x800;
        }
        record[0x120] = kind;
        *(void **)(record + 0x110) = owner;
        record[0x121] = mode;
        record[0x124] = variant;
        if (flags & 1) {
            for (i = 0; i < 9; i++) {
                ((s16 *)(record + 0x128))[i] = 0x7FFF;
            }
        }
    }
    return record;
}

s32 func_1510DA84() {
    return 0;
}

extern u8 D_800BE9C0;
extern s32 D_800DD1B4;
extern s16 D_800DD1C6;
extern s32 D_80091770[];
void func_150A7D00(volatile s16 *, f32, f32, f32);
u32 func_1510D0EC(s32, s32 *, s32, s32);
s32 func_1506196C(u8 *, s32);

/* Draw a double-buffered quad using its resource and cached primitive alpha.
 * Active factory records use kind 0 (actor) or kind 1 (record). */
Gfx *func_1510E120(Gfx *g, void *record, s16 index) {
    s32 opacity;
    s32 alpha;
    if (((u8 *)record)[0x123] != 0) {
        func_150A7D00((volatile s16 *)(((u8 *)record) + (D_800BE9C0 << 6) + 0x10),
                     *(f32 *)(((u8 *)record) + 0x114), *(f32 *)(((u8 *)record) + 0x11C),
                     *(f32 *)(((u8 *)record) + 0x118));
        gSPMatrix(g++, (Mtx *)(((u8 *)record) + (D_800BE9C0 << 6) + 0x10),
                  G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
        if (D_800DD1B4 != ((u8 *)record)[0x121]) {
            u32 texture;
            D_800DD1B4 = ((u8 *)record)[0x121];
            texture = func_1510D0EC(D_80091770[((u8 *)record)[0x121]], 0, 0x3E, 0);
            gDPPipeSync(g++);
            gDPSetTextureImage(g++, G_IM_FMT_I, G_IM_SIZ_16b, 1, texture);
            gDPLoadBlock(g++, G_TX_LOADTILE, 0, 0, 2047, 0);
        }
        gDPPipeSync(g++);
        gSPClearGeometryMode(g++, G_CULL_BOTH);
        opacity = ((u8 *)record)[0x122];
        switch (((u8 *)record)[0x120]) {
        case 0:
            alpha = func_1506196C(*(u8 **)(((u8 *)record) + 0x110), index);
            break;
        case 1: {
            u8 *owner = *(u8 **)(((u8 *)record) + 0x110);
            alpha = (owner[index + 0x8B] * owner[0x8A] + 255) >> 8;
            break;
        }
        }
        alpha = (s32)((u32)opacity * (u32)alpha + 255) >> 8;
        if (alpha != D_800DD1C6) {
            D_800DD1C6 = alpha;
            gDPPipeSync(g++);
            gDPSetPrimColor(g++, 1, 0, 0, 0, 0, alpha);
        }
        gSPVertex(g++, (Vtx *)(((u8 *)record) + (D_800BE9C0 << 6) + 0x90), 4, 0);
        gSP1Triangle(g++, 0, 1, 2, 0);
        gSP1Triangle(g++, 0, 2, 3, 0);
        gDPPipeSync(g++);
    }
    return g;
}


s32 func_1510E388() {
    return 0;
}

/* Note 317: guarded expansion preserves the retail display-list cursor lifetime. */
Gfx *func_1510E634(Gfx *arg0, s32 arg1, s32 arg2) {
    extern u8 D_80089470[];
    Gfx *g = arg0++;

    g->words.w0 = 0xDA380003;
    g->words.w1 = (u32) D_80089470;
    return arg0;
}
