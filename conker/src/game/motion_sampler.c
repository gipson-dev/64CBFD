#include "game/motion_sampler.h"

extern f32 D_800BE9A4;
f32 sinf(f32);
f32 func_15144B68(f32);
f32 func_150ADA68(void);

/* Selector 9 interpolates new samples for the ring advanced by func_151CD674.
 * Leave one slot open and carry the fractional interval into the next update. */
s32 func_151CD7BC(u8 *actor) {
    MotionOwner151CD7BC *owner = (MotionOwner151CD7BC *)actor;
    MotionState151CD7BC *state = owner->state;
    MotionSample151CD7BC *samples = owner->samples;
    f32 elapsed, dt, dz, dx;
    MotionPoint151CD7BC point;
    f32 width, fraction, dw, cycle, pending, dc;
    MotionSample151CD7BC *sample;
    f32 step, velocity;

    state->phaseX += state->rateX * D_800BE9A4;
    state->phaseZ += state->rateZ * D_800BE9A4;
    state->phaseX = func_15144B68(state->phaseX);
    state->phaseZ = func_15144B68(state->phaseZ);
    state->phase += state->rate * D_800BE9A4;
    state->phase = func_15144B68(state->phase);
    state->pending += 0.273013f * D_800BE9A4;
    state->cycle += (10220.0f + func_150ADA68() * 9434.0f) * 0.01f * D_800BE9A4;
    while (state->cycle >= 16384.0f) {
        state->cycle -= 16384.0f;
    }
    pending = state->pending;
    if (pending > 1.0f) {
        fraction = 1.0f / pending;
        elapsed = state->elapsed + D_800BE9A4;
        dt = -(elapsed * fraction);
        point = state->position;
        dx = sinf(state->phaseX) * state->radiusX + owner->x - state->position.x;
        dz = sinf(state->phaseZ) * state->radiusZ + owner->z - state->position.z;
        dw = sinf(state->phase) * state->amplitude + state->baseWidth - state->width;
        width = state->width;
        dc = state->cycle - state->previous;
        /* Start from the wrapped cycle, then advance by its difference from the last sample. */
        cycle = state->cycle;
        while (state->pending > 1.0f) {
            sample = &samples[owner->end];
            sample->x = point.x;
            sample->y = owner->y;
            sample->z = point.z;
            velocity = -3.772f;
            sample->velocity = velocity;
            sample->width = width;
            sample->alpha = 255;
            sample->cycle = cycle;
            step = D_800BE9A4;
            sample->y += velocity * step + (-0.1275000125f) * (step * step);
            sample->velocity += (-0.255000025f) * D_800BE9A4;
            owner->end++;
            if (owner->end == owner->capacity) {
                owner->end = 0;
            }
            owner->count++;
            if (owner->end == owner->first) {
                owner->first++;
                if (owner->first == owner->capacity) {
                    owner->first = 0;
                }
                owner->count--;
            }
            point.x += dx * fraction;
            point.z += dz * fraction;
            width += dw * fraction;
            cycle += dc * fraction;
            elapsed += dt;
            state->pending -= 1.0f;
        }
        state->position = point;
        state->width = width;
        state->previous = cycle;
        state->elapsed = elapsed;
    }
    return 1;
}
