#include <ultra64.h>

#include "functions.h"
#include "variables.h"

void func_10003ACC(s32 red, s32 green, s32 blue);

void func_100039C0(void) {
    OSViMode *mode;

    D_800BE620 = 292; // screen width px
    D_800BE624 = 216; // screen height px
    D_800380A0 = (f32) D_800BE620 / 292.0f;
    D_800380A4 = (f32) D_800BE624 / 216.0f;
    D_800BE9C4 = allocate_memory(D_800BE620 * D_800BE624 * 2, 255, 3, 0);
    func_10003ACC(0, 0, 0);
    func_15015FBC(D_800BE620, D_800BE624);
    if (D_80000300 == 2) {
        mode = &D_8002ABE0;
    } else {
        mode = &D_8002AB90;
    }
    osViSetMode(mode);
    osViSwapBuffer((void *)D_8002AAE8[D_800BE9C0 ^ 1]);
}

/* Clear both video buffers to an opaque RGBA5551 color. */
void func_10003ACC(s32 red, s32 green, s32 blue) {
    s16 *firstBuffer;
    s16 *cursor;
    s32 pixelCount, byteCount, i;

    byteCount = (s32)((u32)D_800BE620 * (u32)D_800BE624 * 2u);
    firstBuffer = (s16 *)D_8002AAE8[0];
    pixelCount = byteCount >> 1;
    cursor = firstBuffer;
    i = 0;
    if (cursor != NULL) {
        for (; i < pixelCount; i++) {
            *cursor++ = (((u32)red << 8) & 0xF800) |
                         (((u32)green << 3) & 0x07C0) |
                         ((blue >> 2) & 0x003E) | 1;
        }

        /* Snapshot the second buffer after filling the first. */
        cursor = (s16 *)D_8002AAE8[1];
        for (i = 0; i < pixelCount; i++) {
            cursor[i] = (((u32)red << 8) & 0xF800) |
                         (((u32)green << 3) & 0x07C0) |
                         ((blue >> 2) & 0x003E) | 1;
        }
    }
}
