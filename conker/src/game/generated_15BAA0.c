#include <ultra64.h>

extern s32 D_800BE620;
extern s32 D_800BE9C4;
extern s16 D_80082FA6;
Gfx *func_1501A680(Gfx *);
s32 func_1501A490(Gfx *, s16, s32, s32, s32, s32);

/* Copy a single depth-buffer row to the actor's image and restore the view. */
Gfx *func_1512E5F0(Gfx *commands, u8 *actor) {
    gDPPipeSync(commands++);
    gDPSetOtherMode(commands++, 0x202CFF, 0);
    gDPLoadTextureBlock(commands++,
        (u32)D_800BE9C4 + *(u16 *)(actor + 0x8BA) * D_800BE620 * 2,
        G_IM_FMT_RGBA, G_IM_SIZ_16b, D_800BE620, 1, 0,
        G_TX_WRAP, G_TX_WRAP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
    gDPSetColorImage(commands++, G_IM_FMT_RGBA, G_IM_SIZ_16b, D_800BE620, *(u32 *)(actor + 0x8BC));
    gDPSetScissor(commands++, G_SC_NON_INTERLACE, 0, 0, D_800BE620, 1);
    gSPTextureRectangle(commands++, 0, 0, D_800BE620 << 2, 4, G_TX_RENDERTILE,
                        0, 0, 4 << 10, 1 << 10);
    gDPPipeSync(commands++);
    commands = func_1501A680(commands);
    commands = (Gfx *)func_1501A490(commands, D_80082FA6, 0, 0, 0, 0);
    gDPSetOtherMode(commands++, 0x082C3F, 0x552230);
    return commands;
}
