#ifndef CONKER_GAME_ACTOR_LAUNCH_H
#define CONKER_GAME_ACTOR_LAUNCH_H

#include <ultra64.h>
#include "structs.h"

/* Returns the selected actor, including when reusing a type-4 slot.
 * A non-null origin supplies all three coordinates before launch adjustments.
 * Only the low byte of duration is stored in the actor. */
struct127 *func_1506C460(f32 yaw, f32 horizontal, f32 vertical, f32 offset,
                          s32 duration, s32 command, f32 height, f32 scale,
                          const struct17 *origin, s32 variant, s32 flags);

#endif
