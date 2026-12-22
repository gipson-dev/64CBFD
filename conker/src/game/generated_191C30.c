#include <ultra64.h>
f32 func_15165BB0(u8 *, f32 *, f32, f32, f32);

/* Non-matching placeholders for the text-only asm slice asm/191C30.s. */

extern u8 D_800DCDE0[];

#pragma GLOBAL_ASM("asm/nonmatchings/generated_191C30/func_15164780.s")

void func_15164888(u8 *arg0) {
    arg0[0x10] |= 2;
}

#pragma GLOBAL_ASM("asm/nonmatchings/generated_191C30/func_1516489C.s")

void func_15164EE4(void) {
    bzero(D_800DCDE0, 0x60);
}

#pragma GLOBAL_ASM("asm/nonmatchings/generated_191C30/func_15164F0C.s")

#pragma GLOBAL_ASM("asm/nonmatchings/generated_191C30/func_15165628.s")

#pragma GLOBAL_ASM("asm/nonmatchings/generated_191C30/func_151658DC.s")

/* Forward the stored position, range and falloff to the distance evaluator. */
f32 func_15165B80(u8 *record) {
    return func_15165BB0(record, (f32 *)(record + 0x108), *(f32 *)(record + 0x114),
                         *(f32 *)(record + 0x118), *(f32 *)(record + 0x11C));
}

f32 *func_15144B34(s32);
f32 func_15143E64(f32 *);

/* Fade linearly outside the inner radius, clamping only beyond the range. */
f32 func_15165BB0(u8 *record, f32 *position, f32 radius, f32 range, f32 falloff) {
    f32 *origin;
    f32 delta[3];
    f32 distance;
    f32 result;

    origin = func_15144B34(record[0x16]);
    delta[0] = position[0] - origin[0];
    delta[1] = position[1] - origin[1];
    delta[2] = position[2] - origin[2];
    distance = func_15143E64(delta);
    if (distance < radius) {
        result = 1.0f;
    } else if (distance > radius + range) {
        result = 0.0f;
    } else {
        result = 1.0f - (distance - radius) * falloff;
    }
    return result;
}
