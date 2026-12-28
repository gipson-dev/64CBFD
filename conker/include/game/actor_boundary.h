#ifndef CBFD_GAME_ACTOR_BOUNDARY_H
#define CBFD_GAME_ACTOR_BOUNDARY_H

#include <ultra64.h>

typedef struct {
    s16 x, z, bottom, height;
    u16 radiusFlags;
} ActorBoundary;

typedef struct {
    ActorBoundary *entries;
    u16 count, id;
} ActorBoundaryGroup;

extern ActorBoundaryGroup *D_800D18B0;

#endif
