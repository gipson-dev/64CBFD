#ifndef CONKER_GAME_EFFECT_MOTION_H
#define CONKER_GAME_EFFECT_MOTION_H

#include <ultra64.h>

/* Common prefix of the motion records used by D_800898B0 slots 2, 4 and 7. */
typedef struct {
    u8 pad00[0x20];
    f32 angles[3];
    u8 pad2C[0xC];
    f32 position[3];
    f32 velocity[3];
    f32 spin[3];
    f32 gravity;
} EffectMotion;

/* Use only a stable record pointer. IDO must see the typed fields directly.
 * Reload the frame interval after each store and keep the multiply order. */
#define ADVANCE_EFFECT_MOTION(motion) { \
    (motion)->position[0] += (motion)->velocity[0] * D_800BE9A4; \
    (motion)->position[1] += (motion)->velocity[1] * D_800BE9A4 + \
                           (motion)->gravity * D_800BE9A4 * D_800BE9A4 * 0.5f; \
    (motion)->position[2] += (motion)->velocity[2] * D_800BE9A4; \
    (motion)->velocity[1] += (motion)->gravity * D_800BE9A4; \
    (motion)->angles[0] += (motion)->spin[0] * D_800BE9A4; \
    (motion)->angles[1] += (motion)->spin[1] * D_800BE9A4; \
    (motion)->angles[2] += (motion)->spin[2] * D_800BE9A4; \
}

#endif
