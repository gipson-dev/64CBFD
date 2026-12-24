#include <ultra64.h>
#include "structs.h"

f32 func_151CC1D4(u8 *resource);
extern f32 D_800BE9A4;
typedef struct {
    u8 reserved00[0xC];
    u8 flags, reserved0D[0xB];
    f32 lower, upper, scale, reserved24, previous;
    f32 start[4], target[4];
    f32 height, remaining;
} MarkerTint151CBC60;

/* Update slot 8 scales the marker height and fades its color over 35 ticks. */
s32 func_151CBC60(u8 *resource) {
    MarkerTint151CBC60 *state = (MarkerTint151CBC60 *)(resource + 0x70);
    f32 sample = func_151CC1D4(resource);

    if (sample != state->previous) {
        state->previous = sample;
        *(f32 *)(resource + 0x1C) = state->height - (sample - state->lower) * state->scale * state->height + 1.0f;
    }
    if (state->flags & 2) {
        state->remaining -= D_800BE9A4;
        if (state->remaining <= 0.0f) {
            resource[0x2B] = state->target[0];
            resource[0x2C] = state->target[1];
            resource[0x2D] = state->target[2];
            resource[0x2E] = state->target[3];
            state->flags &= ~2;
        } else {
            resource[0x2B] = (state->start[0] - state->target[0]) *
                             (state->remaining * (1.0f / 35.0f)) + state->target[0];
            resource[0x2C] = (state->start[1] - state->target[1]) *
                             (state->remaining * (1.0f / 35.0f)) + state->target[1];
            resource[0x2D] = (state->start[2] - state->target[2]) *
                             (state->remaining * (1.0f / 35.0f)) + state->target[2];
            resource[0x2E] = (state->start[3] - state->target[3]) *
                             (state->remaining * (1.0f / 35.0f)) + state->target[3];
        }
    }
    return 1;
}
