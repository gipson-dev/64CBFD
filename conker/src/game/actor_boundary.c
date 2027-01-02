#include <ultra64.h>
#include "functions.h"
#include "game/actor_boundary.h"

extern f32 D_80099438;
f32 sqrtf(f32);

/* Keep the actor inside at least one allowed cylinder. Exclusions always apply. */
void func_15055E50(struct127 *actor, s32 groupId) {
    s32 i;
    s32 count;
    ActorBoundary *entries;
    s32 outside = 1;
    s32 hasBoundary = 0;
    f32 bestX, bestZ;
    f32 closest;

    if (actor->id == 58) {
        if (actor->x_position > 1200.0f) actor->x_position = 1200.0f;
        if (actor->x_position < -1200.0f) actor->x_position = -1200.0f;
        if (actor->z_position > 1200.0f) actor->z_position = 1200.0f;
        if (actor->z_position < -1200.0f) actor->z_position = -1200.0f;
    }
    if (!groupId || !D_800D18B0 || actor->unk13D >= 100) return;
    /* Retail assumes a finite candidate nearer than the sentinel. */
#if !defined(__sgi) || defined(__GNUC__)
    bestX = actor->x_position;
    bestZ = actor->z_position;
#endif
    closest = D_80099438;
    for (i = 0; D_800D18B0[i].id != groupId; i++) {
        if (!D_800D18B0[i].entries) return;
    }
    entries = D_800D18B0[i].entries;
    count = D_800D18B0[i].count;
    for (i = 0; i < count; i++) {
        if ((outside || (entries[i].radiusFlags & 0x8000)) &&
            entries[i].bottom <= actor->y_position && actor->y_position <= entries[i].bottom + entries[i].height) {
            f32 radius = entries[i].radiusFlags & 0x7FFF;
            f32 x = entries[i].x;
            f32 dx = actor->x_position - x;
            f32 z = entries[i].z;
            f32 dz = actor->z_position - z;
            f32 squared, inverse;

            if (entries[i].radiusFlags & 0x8000) {
                squared = dx * dx + dz * dz + 0.1f;
                if (squared < radius * radius) {
                    inverse = 1.0f / sqrtf(squared);
                    actor->x_position = entries[i].x + dx * inverse * radius;
                    actor->z_position = entries[i].z + dz * inverse * radius;
                    actor->unkF4 |= 0x2000;
                }
            } else {
                hasBoundary = 1;
                squared = dx * dx + dz * dz + 0.1f;
                if (squared < radius * radius) {
                    outside = 0;
                } else if (sqrtf(squared) - radius < closest) {
                    inverse = 1.0f / sqrtf(squared);
                    bestX = entries[i].x + dx * inverse * radius;
                    bestZ = entries[i].z + dz * inverse * radius;
                    closest = sqrtf(squared) - radius;
                }
            }
        }
    }
    if (outside && hasBoundary) {
        actor->x_position = bestX;
        actor->z_position = bestZ;
        actor->unkF4 |= 0x2000;
    }
}
