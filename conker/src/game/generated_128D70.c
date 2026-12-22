#include <ultra64.h>
#include "structs.h"

/* Non-matching placeholders for the text-only asm slice asm/128D70.s. */

#pragma GLOBAL_ASM("asm/nonmatchings/generated_128D70/func_150FB8C0.s")

void func_151C3B0C(void *, f32, f32, f32, f32, s32, s32, s32);

/* Exclude the linked actor's camera only while its identity is still valid. */
void func_150FC368(u8 *effect) {
    struct127 *actor = *(struct127 **)(effect + 0x1A0);
    u8 mask;

    /* Read the unique ID as a byte to preserve the comparison load order. */
    if (!actor || !actor->interaction_state || actor->id == 0xFF ||
        effect[0x1A4] != ((u8 *)actor)[0x3B] || !actor->unk31C ||
        actor->unk31C->unk84 || actor->unk127 == 0xFF || !actor->camera) {
        mask = 0xFF;
    } else {
        mask = 0xFF & ~(1U << actor->camera->unk23D);
    }
    func_151C3B0C(effect, 1.0f, 1.0f, 0.6f, 0.0f, 0xFF, 0xFF, mask);
}

#pragma GLOBAL_ASM("asm/nonmatchings/generated_128D70/func_150FC438.s")

#pragma GLOBAL_ASM("asm/nonmatchings/generated_128D70/func_150FC614.s")

#pragma GLOBAL_ASM("asm/nonmatchings/generated_128D70/func_150FC818.s")

s32 func_150FC930(u8 *arg0, u8 arg1, u8 arg2) {
    u8 temp_v0 = *(arg0 + 4);

    if ((temp_v0 == 0x12) || (temp_v0 == 0x23) || (temp_v0 == 0x73) || (temp_v0 == 0x8A)) {
        return 0;
    }
    return 1;
}

s32 func_150FC974(u8 *arg0) {
    u8 *temp_a1 = arg0;

    if (*(s32 volatile *)(temp_a1 + 0x38) != 0) {
        func_1516972C(*(s32 volatile *)(temp_a1 + 0x38));
    }
}

s32 func_150FC9A4(s32 arg0) {
    func_150FC974(arg0);
    func_1514933C(arg0);
}

s32 func_150FC9D0(s32 arg0) {
    func_150FC974(arg0);
    func_15149368(arg0);
}
