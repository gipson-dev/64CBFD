#include <ultra64.h>
#include "functions.h"
#include "variables.h"

typedef struct {
    s16 x, y, z;
    s16 radius, height, depth;
    u8 reserved[4];
    f32 heading;
    u8 unknown;
    u8 flags;
} SampleRegion;

/* IDO evaluates the count first. Sequence it explicitly on other hosts. */
#if defined(__GNUC__)
static u32 sampleRegionRandom(void) {
    u32 ticks = osGetCount();
    return (ticks * (u32)func_150ADA20()) & 0xFFFF;
}
#define REGION_RANDOM() sampleRegionRandom()
#else
#define REGION_RANDOM() ((osGetCount() * func_150ADA20()) & 0xFFFF)
#endif

/* Sample a horizontal position and return the upper and lower vertical limits. */
void func_15008340(SampleRegion *region, f32 *x, f32 *z, f32 *top, f32 *bottom) {
    switch (region->flags & 3) {
    default: /* Fixed horizontal position. */
        *x = region->x;
        *z = region->z;
        *top = (f32)region->y + (f32)region->height;
        *bottom = (f32)region->y - (f32)region->height;
        break;
    case 2: { /* Rotate a point sampled in the local rectangle. */
        f32 angle, sine, cosine, dx, dz;

        angle = region->heading * D_80095B10;
        sine = sinf(angle);
        cosine = cosf(angle);
        dx = REGION_RANDOM() * D_80095B14 * (2.0f * region->radius) + (f32)(-region->radius);
        dz = REGION_RANDOM() * D_80095B18 * (2.0f * region->depth) + (f32)(-region->depth);
        *x = region->x + (dx * cosine + dz * sine);
        *z = region->z + (dz * cosine - dx * sine);
        *top = (f32)region->y + (f32)region->height;
        *bottom = region->y;
        /* Keep the return-address reload in each sampled exit delay slot. */
        goto rectangleSampled;
rectangleSampled:
        return;
    }
    case 0: { /* Radial sample above the base. */
        f32 angle, sine, cosine, distance;

        angle = REGION_RANDOM() * D_80095B1C * 2.0f * D_80095B20;
        sine = sinf(angle);
        cosine = cosf(angle);
        distance = REGION_RANDOM() * D_80095B24 * region->radius;
        *x = region->x + distance * cosine;
        *z = region->z - distance * sine;
        *top = (f32)region->y + (f32)region->height;
        *bottom = region->y;
        goto diskSampled;
diskSampled:
        return;
    }
    case 1: { /* Radial sample with symmetric vertical bounds. */
        f32 angle, sine, cosine, distance;

        angle = REGION_RANDOM() * D_80095B28 * 2.0f * D_80095B2C;
        sine = sinf(angle);
        cosine = cosf(angle);
        distance = REGION_RANDOM() * D_80095B30 * region->radius;
        *x = region->x + distance * cosine;
        *z = region->z - distance * sine;
        *top = (f32)region->y + (f32)region->radius;
        *bottom = (f32)region->y - (f32)region->radius;
        break;
    }
    }
}

#undef REGION_RANDOM
