#ifndef GAME_TIMED_OSCILLATION_H
#define GAME_TIMED_OSCILLATION_H

#include <ultra64.h>

typedef struct {
    f32 oscillation;
    f32 amplitude;
    f32 phase;
    f32 phaseRate;
    f32 targetAmplitude;
    f32 targetPhaseRate;
    f32 transitionTime;
    f32 amplitudeVelocity;
    f32 phaseRateVelocity;
} TimedOscillationTransition151B9214;

#endif
