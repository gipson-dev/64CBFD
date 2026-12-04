#include <ultra64.h>

/* Non-matching placeholders for the text-only asm slice asm/1EF500.s. */

#pragma GLOBAL_ASM("asm/nonmatchings/generated_1EF500/func_151C2050.s")

#pragma GLOBAL_ASM("asm/nonmatchings/generated_1EF500/func_151C229C.s")

#pragma GLOBAL_ASM("asm/nonmatchings/generated_1EF500/func_151C2734.s")

#pragma GLOBAL_ASM("asm/nonmatchings/generated_1EF500/func_151C2AD0.s")

s32 func_151C2E4C(u8 *arg0, u8 *arg1) {
    if (arg0 == arg1) {
        return 0;
    }
    if (*(s32 *) arg0 == 0) {
        return 0;
    }
    if (*(arg0 + 4) == 0xFF) {
        return 0;
    }
    return 1;
}

s32 func_151C2E94(u8 *arg0, u8 *arg1) {
    if (arg0 == arg1) {
        return 0;
    }
    if (*(s32 *)arg0 == 0) {
        return 0;
    }
    if (arg0[4] == 0xFF) {
        return 0;
    }
    if (arg0[0x127] == 0xFF) {
        return 0;
    }
    return 1;
}

#pragma GLOBAL_ASM("asm/nonmatchings/generated_1EF500/func_151C2EF0.s")

/* Note 364: original projectile impact callback. */
#pragma GLOBAL_ASM("asm/nonmatchings/generated_1EF500/func_151C2F48.s")

/* Note 362: original ROM hit effect dispatch. */
#pragma GLOBAL_ASM("asm/nonmatchings/generated_1EF500/func_151C329C.s")


#pragma GLOBAL_ASM("asm/nonmatchings/generated_1EF500/func_151C36D8.s")

#pragma GLOBAL_ASM("asm/nonmatchings/generated_1EF500/func_151C3B0C.s")

#pragma GLOBAL_ASM("asm/nonmatchings/generated_1EF500/func_151C436C.s")

#pragma GLOBAL_ASM("asm/nonmatchings/generated_1EF500/func_151C43E0.s")

void func_151C4510(u8 *arg0, f32 *arg1, f32 arg2) {
    f32 x;
    f32 y;
    f32 z;

    x = *(f32 *) (arg0 + 0x34);
    y = *(f32 *) (arg0 + 0x38);
    *(f32 *) (arg0 + 0x34) = x + arg1[1] * arg2;
    z = *(f32 *) (arg0 + 0x3C);
    *(f32 *) (arg0 + 0x38) = y + arg1[2] * arg2;
    *(f32 *) (arg0 + 0x3C) = z + arg1[3] * arg2;
}

#pragma GLOBAL_ASM("asm/nonmatchings/generated_1EF500/func_151C455C.s")

#include "structs.h"
extern s32 D_800BE9E4;
extern f32 D_800AAA80, D_800AAA84;
f32 func_150ADA68(void);
s32 func_150ADA20(void);
struct260 *func_15149130(s16, s8, s8, s8, u8, u8, struct37 *, u8, s32);
void *memcpy(void *, const void *, u32);

/* Emit a complete particle packet when the timer expires, then rearm it.
 * The legacy factory carries its payload size in a pointer-sized address word. */
void func_151C4644(struct260 *record) {
    struct260 *created;
    f32 packet[17];
    u8 *data = (u8 *)record + 0x28;
    u32 randomValue;

    *(u32 *)(data + 4) -= (u32)D_800BE9E4;
    if (*(s32 *)(data + 4) < 0) {
        packet[0] = *(f32 *)(data + 0x1C);
        packet[1] = *(f32 *)(data + 0x20);
        packet[2] = *(f32 *)(data + 0x24) * func_150ADA68();
        packet[3] = *(f32 *)(data + 0x24) * func_150ADA68();
        packet[4] = func_150ADA68() * D_800AAA80;
        packet[5] = func_150ADA68() * D_800AAA84;
        packet[6] = *(f32 *)(data + 0x28);
        packet[7] = *(f32 *)(data + 0x28);
        packet[8] = 0.0f;
        packet[9] = *(f32 *)(data + 0x14) +
                    *(f32 *)(data + 0x18) * func_150ADA68();
        packet[10] = 0.0f;
        packet[11] = (*(s16 **)data)[0];
        packet[12] = (*(s16 **)data)[1];
        packet[13] = (*(s16 **)data)[2];
        packet[14] = *(f32 *)(data + 0x2C);
        packet[15] = *(f32 *)(data + 0x30);
        packet[16] = *(f32 *)(data + 0x34);
        randomValue = (u32)func_150ADA20();
        created = func_15149130(
            (s16)((u32)*(s16 *)(data + 0x10) +
                  randomValue % (u32)(*(s16 *)(data + 0x12) + 1)),
            -1, 0x2B, -1, 1, 0, (struct37 *)sizeof(packet),
            ((u8 *)record)[0xC], ((u8 *)record)[1]);
        if (created != NULL) {
            memcpy((u8 *)created + 0x28, packet, sizeof(packet));
        }
        randomValue = (u32)func_150ADA20();
        *(u32 *)(data + 4) = *(u32 *)(data + 8) +
                            randomValue % (*(u32 *)(data + 0xC) + 1U);
    }
}

s32 func_151C4820() {
    return 0;
}

#pragma GLOBAL_ASM("asm/nonmatchings/generated_1EF500/func_151C4AB0.s")

#pragma GLOBAL_ASM("asm/nonmatchings/generated_1EF500/func_151C4B0C.s")
