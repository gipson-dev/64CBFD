#ifndef CONKER_GAME_PROJECTILE_IMPACT_H
#define CONKER_GAME_PROJECTILE_IMPACT_H

#include <ultra64.h>
#include "structs.h"

/* Contact returned by func_15081690 and forwarded to the impact handler. */
typedef struct {
    struct127 *target;
    f32 distance;
    struct17 point;
    u8 pad14[12];
    struct17 normal;
    u8 pad2C[44];
    u8 priority, kind;
    u8 tail[22];
} ProjectileContact;

void func_151D4DAC(struct127 *target, struct127 *owner, struct17 *point, struct17 *normal,
                   ProjectileContact *hit, s32 damage, struct17 *direction, u8 view, s32 detail);

#endif
