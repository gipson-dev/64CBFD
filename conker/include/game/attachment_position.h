#ifndef GAME_ATTACHMENT_POSITION_H
#define GAME_ATTACHMENT_POSITION_H

#include <ultra64.h>

typedef struct {
    f32 x, y, z;
} EffectRayVector;

typedef EffectRayVector CompositeEffectPosition;
/* Array transforms and the composite packet share this actual position object. */
typedef union {
    CompositeEffectPosition vector;
    f32 array[3];
} CompositePositionStorage150F0A24;

#endif
