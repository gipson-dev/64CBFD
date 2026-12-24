#ifndef CONKER_GAME_EFFECT_PRESET_H
#define CONKER_GAME_EFFECT_PRESET_H

#include <ultra64.h>
#include "structs.h"

typedef struct Effect15164780 Effect15164780;

typedef struct {
    struct17 position;
    f32 inner, outer, scale;
} EffectRange;

/* Presets 0 through 7 return the allocated effect or NULL. Presets 5 and 6
 * require a range. Retail leaves the result unspecified for other IDs. */
Effect15164780 *func_15164F0C(u8 kind, u8 view, const EffectRange *range, u8 slot, s32 row);

#endif
