#include <ultra64.h>
void func_151D3E04(u8 *, f32 *, f32 *, u8, f32);
extern u8 D_80088B80;
extern u8 D_800A1F70[];

/* Player effect handlers from asm/12B250.s. */

#pragma GLOBAL_ASM("asm/nonmatchings/generated_12B250/func_150FDDA0.s")

#pragma GLOBAL_ASM("asm/nonmatchings/generated_12B250/func_150FDF38.s")

#pragma GLOBAL_ASM("asm/nonmatchings/generated_12B250/func_150FE0B8.s")

void func_150FE248(s32 arg0, s32 arg1, s32 arg2) {
    func_151D3E04((u8 *)arg0, (f32 *)arg2, (f32 *)D_800A1F70, D_80088B80, 0.0f);
}

s32 func_150ADA20(void);
u8 *func_151D8868(u8 *, s32, u8, s32);

/* Submit a timed request for the attached player. */
void func_150FE288(u8 *actor) {
    struct {
        u8 kind;
        u8 pad1;
        u16 duration;
        u8 strength;
        u8 playerMask;
        s8 index;
        u8 pad7;
    } request;

    if (*(u8 **)(actor + 0x318) != NULL) {
        request.kind = 1;
        request.duration = (u32)func_150ADA20() % 9 + 15;
        request.playerMask = 1U << (*(u8 **)(actor + 0x318))[0x23D];
        request.strength = (func_150ADA20() & 3) + 3;
        request.index = -1;
        func_151D8868((u8 *)&request, 0, 255, 1);
    }
}
