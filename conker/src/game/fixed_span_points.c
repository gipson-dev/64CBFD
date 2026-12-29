#include "owner_points.h"

/* Ten points span nine intervals. Accumulate each rounded step and keep velocities. */
s32 func_151B4B78(OwnerPoints3A7C *owner) {
    f32 x, step;
    s32 i;

    x = -1000.0f;
    step = 2000.0f / 9.0f;
    for (i = 0; i < 10; i++) {
        OwnerPointRecord3A7C *point = &owner->points[i];

        point->position.x = x;
        point->position.y = 0.0f;
        point->position.z = 0.0f;
        x += step;
    }
    owner->flags &= ~2;
    return 1;
}
