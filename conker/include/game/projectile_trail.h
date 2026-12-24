#ifndef CONKER_GAME_PROJECTILE_TRAIL_H
#define CONKER_GAME_PROJECTILE_TRAIL_H

#include <ultra64.h>
#include "structs.h"

/* Pass a prepared trace or supply an axis or endpoint/normal pair for a fresh trace. */
void func_150F7470(struct17 *origin, struct17 *axis, struct17 *end, struct17 *normal,
                   u8 unitNormal, void *prepared, f32 speed, f32 scale, f32 fallback,
                   struct127 *owner, u8 trace, u8 notify, u8 collide, u8 ignore,
                   s32 type, s8 filter, s32 sound, u8 refresh, u8 slot, s32 context);

#endif
