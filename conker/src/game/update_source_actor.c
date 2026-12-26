#include <ultra64.h>

/* Refresh dimensions, vector and position from the linked source. */
s32 func_1519ED24(u8 *actor) {
    f32 scale = 0.1f;
    u8 *source = *(u8 **)(actor + 0x170);

    *(f32 *)(actor + 0x18) = *(f32 *)(source + 0x18) * scale;
    *(f32 *)(actor + 0x1C) = *(f32 *)(source + 0x1C) * scale;
    *(f32 *)(actor + 0x20) = *(f32 *)(source + 0x0C);
    *(f32 *)(actor + 0x24) = *(f32 *)(source + 0x10);
    *(f32 *)(actor + 0x28) = *(f32 *)(source + 0x14);
    *(f32 *)(actor + 0x38) = *(f32 *)(source + 0x00);
    *(f32 *)(actor + 0x3C) = *(f32 *)(source + 0x04);
    *(f32 *)(actor + 0x40) = *(f32 *)(source + 0x08);
    return 1;
}
