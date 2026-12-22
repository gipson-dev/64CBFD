#include <ultra64.h>

#include "structs.h"

#pragma GLOBAL_ASM("asm/nonmatchings/generated_12BD10/func_150FE860.s")


extern u8 D_80088BA0;
extern struct17 D_800A2000;
void func_15145EA4(struct17 **, struct17 **, u8 *, s32);

/* Transform the fixed local point through the selected joint matrix. */
void func_150FEBC8(struct127 *owner, s16 unused, struct17 *point) {
    u8 *matrix = (u8 *)owner->unk1D4 + D_80088BA0 * 64;
    struct17 *input;
    struct17 *output;

    input = &D_800A2000;
    output = point;
    func_15145EA4(&input, &output, matrix, 1);
}


extern f32 D_800A203C, D_800A2040, D_800A2044, D_800A2048, D_800A204C;
f32 func_150ADA68(void);
s32 func_150ADA20(void);
void *func_15102B38(u8 *, u8, struct17 *, struct17 *, f32 *, s16, u8, f32, struct17 *, u8, s32, s16, u8, s32);

/* Preserve both integer draws so subsequent effects use the same random sequence. */
void func_150FEC28(u8 *owner, u8 joint, struct17 *first, struct17 *second,
                   struct17 *point, u8 selector, s32 context) {
    f32 scale[2];
    s32 random[3];

    scale[1] = func_150ADA68() * D_800A203C + D_800A2040;
    scale[0] = func_150ADA68() * D_800A2044 + D_800A2048;
    random[0] = func_150ADA20();
    random[1] = func_150ADA20();
    func_15102B38(owner, joint, first, second, scale, (random[0] & 3) + 6, 255,
                  func_150ADA68() * 270.0f + D_800A204C, point, 255, 0, -1, selector, context);
}
