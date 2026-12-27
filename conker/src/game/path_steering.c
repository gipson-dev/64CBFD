#include <ultra64.h>
#include "functions.h"
#include "variables.h"

extern f32 D_8009968C;
typedef struct {
    s16 x, y, z;
    u16 speed;
} PathPoint611E8;

/* Find the closest path point in the XZ plane. At a distant interior
 * point, use the closer neighbor to choose the segment to follow. */
void func_150611E8(struct127 *actor, s32 path) {
    s32 i;
    s32 nearest;
    s32 best;
    s32 nextDistanceSquared;
    s16 x, z;
    s32 count;
    f32 speed;
    f32 factor;
    f32 rate;
    u16 angle;

    count = D_800D2108[path];
    if (count >= 3) {
        x = actor->x_position;
        z = actor->z_position;
        best = 0x7FFFFFFF;
        for (i = 0; i < count; i++) {
            s32 dx, dz;
            dx = x - ((PathPoint611E8 **)D_800D2104)[path][i].x;
            dz = z - ((PathPoint611E8 **)D_800D2104)[path][i].z;
            /* Strict comparison preserves the first point on ties. */
            if (dx * dx + dz * dz < best) {
                nearest = i;
                best = dx * dx + dz * dz;
            }
        }
        if (nearest != 0 && nearest != count - 1) {
            PathPoint611E8 *points = (PathPoint611E8 *)D_800D2104[path];
            if (best > 28000) {
                s32 dx, dz;
                dx = x - points[nearest + 1].x;
                dz = z - points[nearest + 1].z;
                nextDistanceSquared = dx * dx + dz * dz;
                dx = x - points[nearest - 1].x;
                dz = z - points[nearest - 1].z;
                /* Keep the forward segment when both neighbors are equally close. */
                if (dx * dx + dz * dz < nextDistanceSquared) {
                    nearest--;
                }
            }
            speed = points[nearest + 1].speed == 0 ? 8.0f : (f32)points[nearest + 1].speed;
#ifdef __sgi
            rate = 0.0025f;
#else
            rate = D_8009968C;
#endif
            factor = speed * rate;
            if (factor > 1.0f) {
                factor = 1.0f;
            }
            angle = func_1505A630(points[nearest + 1].x - points[nearest].x,
                                  points[nearest].z - points[nearest + 1].z, 0);
            if (actor->unk31C != NULL && speed > 20.0f) {
                *(s16 *)((u8 *)actor->unk31C + 0x68) = angle | 1;
            }
            func_150593C4(actor, angle, speed, factor);
        }
    }
}
