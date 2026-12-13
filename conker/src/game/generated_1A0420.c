#include <ultra64.h>

/* Current-view white overlay from asm/1A0420.s. */

typedef struct {
    u8 retained00[0x24];
    f32 top;
    f32 bottom;
    f32 left;
    f32 right;
} OverlayRectangle15172F70;
extern s32 D_800BE628;
extern u8 D_800DD2D0;

/* Append the white alpha overlay using the current view's rectangle.
 * Capture alpha once and reload the view pointer between rectangle words. */
Gfx *func_15172F70(Gfx *commands) {
    u8 alpha = D_800DD2D0;

    if (alpha != 0) {
        gSPClearGeometryMode(commands++, G_ZBUFFER | G_FOG | G_LIGHTING |
                            G_TEXTURE_GEN | G_TEXTURE_GEN_LINEAR | G_LOD);
        gSPSetGeometryMode(commands++, G_SHADE | G_SHADING_SMOOTH);
        gDPPipeSync(commands++);
        gDPSetCycleType(commands++, G_CYC_1CYCLE);
        gDPSetPrimColor(commands++, 0, 0, 255, 255, 255, alpha);
        gDPSetRenderMode(commands++, G_RM_CLD_SURF, G_RM_CLD_SURF2);
        gDPSetTexturePersp(commands++, G_TP_NONE);
        gDPSetTextureLOD(commands++, G_TL_TILE);
        gDPSetCombineMode(commands++, G_CC_PRIMITIVE, G_CC_PRIMITIVE);
        /* Preserve the original Y-before-X conversions in each command word. */
        {
            Gfx *rectangle = commands++;
            rectangle->words.w0 = _SHIFTL(G_FILLRECT, 24, 8) |
                _SHIFTL((u32)((OverlayRectangle15172F70 *)(u32)D_800BE628)->bottom, 2, 10) |
                _SHIFTL((u32)((OverlayRectangle15172F70 *)(u32)D_800BE628)->right, 14, 10);
            rectangle->words.w1 =
                _SHIFTL((u32)((OverlayRectangle15172F70 *)(u32)D_800BE628)->top, 2, 10) |
                _SHIFTL((u32)((OverlayRectangle15172F70 *)(u32)D_800BE628)->left, 14, 10);
        }
    }
    return commands;
}
