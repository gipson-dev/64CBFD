#ifndef CBFD_LINKED_MOTION_H
#define CBFD_LINKED_MOTION_H

#include <ultra64.h>

typedef struct {
    f32 timer;
    struct17 start;
    f32 angle, rate, cosine, sine, radius;
    u8 flags; /* The three trailing bytes are copied unchanged. */
} LinkedMotion4570;

void func_150F4570(f32 *firstPosition, f32 *secondPosition, u8 resource,
                  f32 duration, f32 reciprocalDuration, f32 scale,
                  u8 enabled, s32 lifetime, u8 slot, s32 context);

#endif
