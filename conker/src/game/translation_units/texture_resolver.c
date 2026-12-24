#include "game/texture_source.h"

extern s32 D_800915B0, D_80091514;
extern s32 D_80091564[];
extern GameTextureSource D_80090B60[];

/* Resolve an image from the selector, source record or indexed texture table. */
s32 func_1514306C(GameTextureSource *source, s32 index, s32 subindex, u8 kind) {
    s32 result;
    switch (kind) {
        case 4:
            result = D_800915B0;
            break;
        case 3:
            result = D_80091514;
            break;
        case 1:
            result = 0;
            break;
        case 2:
            result = D_80091564[index];
            break;
        case 5:
            result = index;
            break;
        case 6:
            index = source->unk0;
            if ((u32)index >= 0x10000000U) {
                result = ((s32 *)source->unk0)[subindex];
            } else {
                result = index;
            }
            break;
        default:
            result = ((s32 *)D_80090B60[index].unk0)[subindex];
            break;
    }
    return result;
}
