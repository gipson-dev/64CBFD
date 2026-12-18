#include <ultra64.h>
#include "structs.h"

typedef struct {
    f32 frequency[4];
    f32 duration[4];
    f32 peak;
    f32 sustain;
    f32 elapsed;
    f32 amplitude;
    f32 phaseEnd[4];
    f32 riseRate;
    f32 decayRate;
    f32 current;
    f32 releaseRate;
    s32 phase;
    f32 sample0;
    f32 sample1;
    f32 sample2;
    f32 sample3;
    s32 mode;
} D_800DC2C0Record;

extern D_800DC2C0Record D_800DC2C0[];
extern const u8 D_800895D0[][10];

/* Oscillation state and envelope initialization from asm/15ABA0.s. */

void func_1512D6F0(u8 *arg0) {
    D_800DC2C0Record *temp_v0 = &D_800DC2C0[arg0[0x23D]];

    temp_v0->phase = 5;
    temp_v0->sample0 = 0.0f;
    temp_v0->sample1 = 0.0f;
    temp_v0->sample2 = 0.0f;
    temp_v0->sample3 = 0.0f;
    temp_v0->amplitude = 0.0f;
    temp_v0->elapsed = -1.0f;
}

/* Start the indexed oscillation envelope unless the actor gate is set. */
void func_1512D748(struct108 *actor, s32 presetIndex, s32 mode) {
    D_800DC2C0Record *record = &D_800DC2C0[actor->unk23D];
    const u8 *preset;
    f32 sustain[1]; /* Keep the initialized level addressable for both slopes. */
    f32 attack;
    f32 decayEnd;
    f32 holdEnd;
    f32 release;
    f32 peak;
    f32 decay;

    if (actor->unk3D4->unk120 == 0) {
        preset = D_800895D0[presetIndex];
        record->frequency[0] = (f32)(u32)preset[0];
        record->frequency[1] = (f32)(u32)preset[1];
        record->frequency[2] = (f32)(u32)preset[2];
        record->frequency[3] = (f32)(u32)preset[3];
        record->duration[0] = (f32)(u32)preset[4];
        record->duration[1] = (f32)(u32)preset[5];
        record->duration[2] = (f32)(u32)preset[6];
        record->duration[3] = (f32)(u32)preset[7];
        record->peak = (f32)(u32)preset[8];
        record->sustain = (f32)(u32)preset[9];
        attack = record->duration[0];
        decay = record->duration[1];
        peak = record->peak;
        decayEnd = decay + attack;
        release = record->duration[3];
        holdEnd = record->duration[2] + decayEnd;
        record->elapsed = 0.0f;
        record->amplitude = 0.0f;
        record->phaseEnd[1] = decayEnd;
        record->phaseEnd[2] = holdEnd;
        record->phaseEnd[0] = attack;
        record->phaseEnd[3] = release + holdEnd;
        record->riseRate = peak / attack;
        sustain[0] = record->sustain;
        record->current = 0.0f;
        record->decayRate = (peak - sustain[0]) / decay;
        record->phase = 0;
        record->mode = mode;
        record->releaseRate = sustain[0] / release;
    }
}

extern f32 D_800A36F0, D_800A36F4, D_800A36F8, D_800A36FC;
extern f32 D_800A3700, D_800A3704, D_800A3708, D_800A370C;
extern f32 D_800BE9A4;
extern u8 D_800BE9A0;
s32 func_150ADA20(void);
f32 sinf(f32);

/* Sample four oscillators before advancing the attack, decay, hold and release. */
void func_1512D980(struct108 *camera) {
    D_800DC2C0Record *r = &D_800DC2C0[camera->unk23D];
    /* The random draw also occurs on disabled and completed envelopes. */
    f32 sign = (func_150ADA20() & 1) ? 1.0f : -1.0f;

    if (r->elapsed != -1.0f && r->phase != 5 && !(camera->unk84 & 0x80000)) {
        /* The paired constants convert frames to seconds and degrees to radians. */
        r->sample0 = sinf(r->elapsed * D_800A36F0 * r->frequency[0] * 360.0f * D_800A36F4) * (sign * r->amplitude);
        sign = 1.0f;
        r->sample1 = sinf(r->elapsed * D_800A36F8 * r->frequency[1] * 360.0f * D_800A36FC) * (sign * r->amplitude);
        r->sample2 = sinf(r->elapsed * D_800A3700 * r->frequency[2] * 360.0f * D_800A3704) * (-1.0f * r->amplitude);
        r->sample3 = sinf(r->elapsed * D_800A3708 * r->frequency[3] * 360.0f * D_800A370C) * (-1.0f * r->amplitude);
        if (r->elapsed <= r->phaseEnd[3] && r->amplitude >= 0.0f) {
            if (r->elapsed <= r->phaseEnd[0]) {
                if (r->phase == 0 && r->mode) r->phase = 1;
                r->amplitude += r->riseRate * D_800BE9A4;
            } else if (r->elapsed <= r->phaseEnd[1]) {
                if (r->phase == 1 && r->mode) r->phase = 2;
                r->amplitude -= r->decayRate * D_800BE9A4;
            } else if (r->elapsed <= r->phaseEnd[2]) {
                if (r->phase == 2 && r->mode) r->phase = 3;
            } else if (r->elapsed < r->phaseEnd[3]) {
                if (r->phase == 3 && r->mode) r->phase = 4;
                r->amplitude -= r->releaseRate * D_800BE9A4;
            } else {
                /* Equality at the release endpoint resets elapsed before the tick. */
                func_1512D6F0((u8 *)camera);
            }
            r->elapsed += (f32)(u32)D_800BE9A0;
        } else {
            r->phase = 5;
        }
    }
}
