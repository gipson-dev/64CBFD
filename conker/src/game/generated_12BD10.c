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


#pragma GLOBAL_ASM("asm/nonmatchings/generated_12BD10/func_150FEC28.s")
