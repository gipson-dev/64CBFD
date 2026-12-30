#include <ultra64.h>

extern u8 D_80038080;
extern s32 D_800BE570;
extern u8 D_800BE574;
extern u8 D_800BE575;
extern s32 D_800BE9F0;

void func_100043B4(s32 *, u32);

extern s32 D_800BE620;
extern s32 D_800BE624;

/* Retail C recoveries for asm/203340.s. */

/* Copy the RGBA5551 framebuffer in clipped 128-by-16 texture tiles.
 * Keep the source as an encoded address and return the advanced cursor.
 * The two legacy argument words are homed but unused by the retail body. */
Gfx *func_151D5E90(Gfx *gfx, u32 texture_address, u32 unused0, u32 unused1) {
    u32 row_end;
    u32 width = (u32)D_800BE620;
    u32 height = (u32)D_800BE624;
    u32 y;
    u32 rows;
    u32 x;
    u32 columns;

    gDPPipeSync(gfx++);
    /* IDO folds this jump and preserves the retail instruction order. */
    goto configureTileBlit;
configureTileBlit:
    gDPSetCombineMode(gfx++, G_CC_DECALRGBA, G_CC_DECALRGBA);
    gDPSetOtherMode(gfx++, G_PM_NPRIMITIVE | G_CYC_1CYCLE | G_TP_NONE |
        G_TD_CLAMP | G_TL_TILE | G_TT_NONE | G_TF_POINT | G_TC_FILT |
        G_CK_NONE | G_CD_DISABLE | G_AD_DISABLE | (15u << G_MDSFT_BLENDMASK),
        G_RM_PASS | GBL_c2(G_BL_CLR_IN, G_BL_0, G_BL_CLR_IN, G_BL_1) | FORCE_BL);
    gSPClearGeometryMode(gfx++, 0xFFFFFFFF);
    gSPTexture(gfx++, 0xFFFF, 0xFFFF, 0, G_TX_RENDERTILE, G_ON);
    rows = 16;
    for (y = 0; y < height; y += rows) {
        row_end = y + rows;
        if (row_end > height) {
            rows = height - y;
        }
        x = 0;
        columns = 128;
        for (; x < width; x += columns) {
            if (x + columns > width) {
                columns = width - x;
            }
            gDPLoadTextureTile(gfx++, texture_address,
                G_IM_FMT_RGBA, G_IM_SIZ_16b, width, height,
                x, y, x + columns - 1, y + rows - 1, 0,
                G_TX_WRAP, G_TX_WRAP, G_TX_NOMASK, G_TX_NOMASK,
                G_TX_NOLOD, G_TX_NOLOD);
            gSPTextureRectangle(gfx++, x << 2, y << 2,
                (x + columns) << 2, (y + rows) << 2,
                G_TX_RENDERTILE, x << 5, y << 5, 1 << 10, 1 << 10);
            gDPPipeSync(gfx++);
        }
    }
    gDPSetOtherMode(gfx++, G_PM_NPRIMITIVE | G_CYC_1CYCLE | G_TP_PERSP |
        G_TD_CLAMP | G_TL_TILE | G_TT_NONE | G_TF_POINT | G_TC_FILT |
        G_CK_NONE | G_CD_MAGICSQ | G_AD_DISABLE | (15u << G_MDSFT_BLENDMASK),
        G_RM_PASS | GBL_c2(G_BL_CLR_IN, G_BL_0, G_BL_CLR_IN, G_BL_1) | FORCE_BL);
    return gfx;
}


/* Soften the captured RGBA5551 framebuffer using cached original neighbors.
 * Retail keeps the two leading pixels and reads one backed trailing pixel.
 * Preserve the existing o32 integer-address ABI and observed width return. */
s32 func_151D61B0(s32 framebuffer_address) {
    s32 height = D_800BE624;
    s32 width = D_800BE620;
    u16 *row = (u16 *)framebuffer_address;
    u16 *current;
    u16 left;
    u16 center;
    u16 right;
    s32 y;
    s32 x;
    s32 red;
    u16 green;
    s32 blue;

    for (y = 0; y < height; y++) {
        current = row + 1;
        center = row[1];
        right = row[2];
        for (x = 1; x < width - 1; x++) {
            left = center;
            center = right;
            right = current[2];
            red = ((center >> 11) & 31) + ((left >> 12) & 15) + ((right >> 12) & 15);
            /* Preserve the halfword channel accumulation before packing. */
            green = (u16)(((center >> 6) & 31) + ((left >> 7) & 15)) + ((right >> 7) & 15);
            blue = (u16)(((center >> 1) & 31) + ((left >> 2) & 15)) + ((right >> 2) & 15);
            current[1] = ((red & 62) << 10) | ((green & 62) << 5) | (blue & 62) | 1;
            current++;
        }
        row += width;
    }
    return width;
}

/* Blend the captured RGBA5551 framebuffer in four-row texture strips.
 * Keep texture arithmetic in 32-bit encoded-address space and return the
 * advanced display-list cursor. The primitive alpha uses its low byte. */
Gfx *func_151D6418(Gfx *gfx, u32 texture_address, u32 crop, u32 alpha) {
    u32 y;
    u32 width = (u32)D_800BE620;
    u32 height = (u32)D_800BE624;
    u32 texture_stride = width << 3;
    u32 texture_cursor = texture_address;

    gDPSetPrimColor(gfx++, 0, 0, 255, 255, 255, alpha);
    gDPSetCombineMode(gfx++, G_CC_MODULATEI_PRIM, G_CC_MODULATEI_PRIM);
    /* Preserve all four low legacy blend-mask bits from the retail mode. */
    gDPSetOtherMode(gfx++, G_PM_NPRIMITIVE | G_CYC_1CYCLE | G_TP_NONE |
        G_TD_CLAMP | G_TL_TILE | G_TT_NONE | G_TF_POINT | G_TC_FILT |
        G_CK_NONE | G_CD_DISABLE | G_AD_DISABLE | (15u << G_MDSFT_BLENDMASK),
        G_AC_NONE | G_ZS_PIXEL | G_RM_XLU_SURF | G_RM_XLU_SURF2 | CVG_DST_SAVE);
    gSPClearGeometryMode(gfx++, 0xFFFFFFFF);
    gSPTexture(gfx++, 0xFFFF, 0xFFFF, 0, G_TX_RENDERTILE, G_ON);
    for (y = 0; y < height; y += 4) {
        gDPLoadTextureBlock(gfx++, texture_cursor + 0x80000000u,
            G_IM_FMT_RGBA, G_IM_SIZ_16b, width, 4, 0,
            G_TX_WRAP, G_TX_WRAP, G_TX_NOMASK, G_TX_NOMASK,
            G_TX_NOLOD, G_TX_NOLOD);
        gSPTextureRectangle(gfx++, 0, y << 2, (width - crop) << 2,
            (y + 4) << 2, G_TX_RENDERTILE, 0, 0, 1 << 10, 1 << 10);
        gDPPipeSync(gfx++);
        texture_cursor += texture_stride;
    }
    return gfx;
}

void func_151D66F0(s32 arg0, s32 arg1) {
    if ((D_800BE9F0 == 6) && (D_80038080 == 0)) {
        return;
    }

    if (arg1 == 0) {
        arg0 = 0;
    }

    D_800BE574 = arg0;
    if (arg0 != 0) {
        D_800BE575 = arg1;
    } else {
        D_800BE575 = 0;
    }

    if ((arg0 == 0) && (D_800BE570 != 0)) {
        func_100043B4((s32 *)D_800BE570, 3);
        D_800BE570 = 0;
    }
}

extern u8 D_800BEAC0;
extern u8 D_800BE9C0;
extern u32 D_8002AAE8[];
s32 allocate_memory(s32, s32, s32, s32);
Gfx *func_1501A680(Gfx *);

/* Capture or blend the RGBA5551 framebuffer, then restore render state.
 * Snapshot alpha after the gate and the encoded capture address after sync.
 * Helpers may change the dimensions or capture state; preserve the reloads. */
Gfx *func_151D6778(Gfx *gfx) {
    u32 alpha;

    if ((D_800BE574 == 0 && D_800BE9F0 != 50 && D_800BE9F0 != 51) || D_800BEAC0 != 0) {
        return gfx;
    }
    alpha = D_800BE574;
    if (alpha != 0) {
        u32 capture;
        gDPPipeSync(gfx++);
        capture = (u32)D_800BE570;
        if (capture != 0) {
            gfx = func_151D6418(gfx, capture, 0, alpha);
        } else {
            D_800BE570 = allocate_memory((u32)D_800BE620 * (u32)D_800BE624 * 2u, 1, 3, 1);
            if (D_800BE570 == 0) {
                return gfx;
            }
        }
        gDPSetColorImage(gfx++, G_IM_FMT_RGBA, G_IM_SIZ_16b, D_800BE620, D_800BE570);
        gDPSetScissor(gfx++, G_SC_NON_INTERLACE, 0, 0, D_800BE620, D_800BE624);
        gfx = func_151D5E90(gfx, D_8002AAE8[D_800BE9C0], 0, 4);
        gDPSetOtherMode(gfx++, G_PM_NPRIMITIVE | G_CYC_1CYCLE | G_TP_PERSP |
            G_TD_CLAMP | G_TL_TILE | G_TT_NONE | G_TF_BILERP | G_TC_FILT |
            G_CK_NONE | G_CD_MAGICSQ | G_AD_DISABLE | (15u << G_MDSFT_BLENDMASK),
            GBL_c1(G_BL_CLR_IN, G_BL_A_IN, G_BL_CLR_MEM, G_BL_A_MEM) |
            GBL_c2(G_BL_CLR_IN, G_BL_A_IN, G_BL_CLR_MEM, G_BL_A_MEM) |
            Z_CMP | Z_UPD | CVG_DST_FULL | ALPHA_CVG_SEL);
        gSPSetGeometryMode(gfx++, G_ZBUFFER | G_SHADE | G_CULL_BACK | G_LIGHTING | G_SHADING_SMOOTH);
        gfx = func_1501A680(gfx);
    }
    return gfx;
}
