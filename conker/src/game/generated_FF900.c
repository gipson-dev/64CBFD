#include <ultra64.h>

extern f32 D_800BE9A4;
f32 sinf(f32);
f32 func_15144B68(f32);
void func_1515D4D4(s32, s32, s32, u8);

typedef struct {
    f32 base[3];
    f32 scale[3];
    f32 angle[3];
    f32 speed[3];
} ColorCycle;

/* Use a sine wave per color channel and advance the three phases. */
void func_150D2450(u8 *actor) {
    ColorCycle *cycle = (ColorCycle *)(actor + 0x28);

    func_1515D4D4((u8)(cycle->base[0] + cycle->scale[0] * sinf(cycle->angle[0])),
                  (u8)(cycle->base[1] + cycle->scale[1] * sinf(cycle->angle[1])),
                  (u8)(cycle->base[2] + cycle->scale[2] * sinf(cycle->angle[2])), 0);
    cycle->angle[0] = func_15144B68(cycle->speed[0] * D_800BE9A4 + cycle->angle[0]);
    cycle->angle[1] = func_15144B68(cycle->speed[1] * D_800BE9A4 + cycle->angle[1]);
    cycle->angle[2] = func_15144B68(cycle->speed[2] * D_800BE9A4 + cycle->angle[2]);
}
