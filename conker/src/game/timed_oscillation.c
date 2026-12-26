#include "game/timed_oscillation.h"

extern f32 D_800BE9A4;
f32 func_15144B68(f32);
f32 sinf(f32);

/* Advance the oscillation and transition its amplitude and phase rate. */
s32 func_151B9214(u8 *owner) {
    TimedOscillationTransition151B9214 *state =
        (TimedOscillationTransition151B9214 *)(owner + 0x170);

    state->phase += state->phaseRate * D_800BE9A4;
    state->phase = func_15144B68(state->phase);
    state->oscillation = sinf(state->phase) * state->amplitude;
    if (0.0f < state->transitionTime) {
        state->transitionTime -= D_800BE9A4;
        state->phaseRate += state->phaseRateVelocity * D_800BE9A4;
        state->amplitude += state->amplitudeVelocity * D_800BE9A4;
    } else {
        /* Once the timer expires, ease both values toward their targets. */
        state->phaseRate +=
            (state->targetPhaseRate - state->phaseRate) * 0.0234f;
        state->amplitude +=
            (state->targetAmplitude - state->amplitude) * 0.0234f;
    }
    return 1;
}
