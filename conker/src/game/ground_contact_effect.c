#include "game/ground_contact_effect.h"

s32 func_150ADA20(void);
f32 func_150ADA68(void);
extern f32 D_800A80FC, D_800A8100, D_800A8104, D_800A8108;
extern f32 D_800A810C, D_800A8110, D_800A8114, D_800A8118;
void func_151436B4(f32, f32, f32, vertex *);
void func_151D9B8C(u8, f32, u8, s32, struct17 *, s16, u8, u8, u8, u8, s32);
u8 *func_151DA6F8(void *, void *, f32, s16, u8, f32, s32, u8,
    f32, f32, u8, u8, s32, s16, s16, s32, u8, s32);

#if defined(__sgi) && !defined(__GNUC__)
#define CONTACT_BURST_SCALE 0.08308f
#else
#define CONTACT_BURST_SCALE D_800A80FC
#endif

/* End the effect at ground contact and publish its burst and randomized trail. */
s32 func_15192358(GroundContactEffect1BF090 *effect, s32 context) {
    u8 keep;
    GroundContactMotion1BF090 *motion;
    struct17 position;
    vertex velocity;
#if !defined(__sgi) || defined(__GNUC__)
    f32 first;
    f32 second;
    f32 third;
    f32 scale;
    u32 durationSample;
    u32 selectorSample;
#endif

    keep = 1;
    motion = &effect->motion;
    if (effect->position.y < motion->groundHeight) {
        keep = 0;
        position.unk0 = effect->position.x;
        position.unk4 = motion->groundHeight + 2.0f;
        position.unk8 = effect->position.z;
        func_151D9B8C(motion->preset, motion->scale * CONTACT_BURST_SCALE,
            effect->mode, (s32)motion->burstInput, &position,
            100, 0, 1, 0, effect->channel, effect->context);
        /* IDO evaluates these arguments in retail draw order. Sequence the
         * draws explicitly on hosts where argument order may differ. */
#if defined(__sgi) && !defined(__GNUC__)
        func_151436B4(func_150ADA68() * 6.2831855f,
            (func_150ADA68() * 1000.0f + (-1207.0f)) * 0.001f,
            (func_150ADA68() * 3557.0f + 5336.0f) * 0.001f, &velocity);
        func_151DA6F8(&position, &velocity, func_150ADA68() * 0.206000015f + 0.206000015f,
            (s16)((u32)func_150ADA20() % 21U + 35U), effect->mode,
            motion->scale * 0.02495f, (u32)func_150ADA20() % 7U + 5U,
#else
        first = func_150ADA68();
        second = func_150ADA68();
        third = func_150ADA68();
        func_151436B4(first * D_800A8104,
            (second * 1000.0f + D_800A8108) * D_800A8100,
            (third * D_800A810C + D_800A8110) * D_800A8100, &velocity);
        scale = func_150ADA68();
        durationSample = (u32)func_150ADA20();
        selectorSample = (u32)func_150ADA20();
        func_151DA6F8(&position, &velocity, scale * D_800A8114 + D_800A8114,
            (s16)(durationSample % 21U + 35U), effect->mode,
            motion->scale * D_800A8118, selectorSample % 7U + 5U,
#endif
            0, 1.0f, 1.0f, 1, motion->preset, 0, 16, 15, 0,
            effect->channel, effect->context);
    }
    return keep;
}
