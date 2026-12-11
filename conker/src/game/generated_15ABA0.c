#include <ultra64.h>
#include "structs.h"

typedef struct {
    f32 frequency[4];
    f32 duration[4];
    f32 peak;
    f32 sustain;
    f32 unk28;
    f32 unk2C;
    f32 phaseEnd[4];
    f32 riseRate;
    f32 decayRate;
    f32 current;
    f32 releaseRate;
    s32 unk50;
    f32 unk54;
    f32 unk58;
    f32 unk5C;
    f32 unk60;
    s32 mode;
} D_800DC2C0Record;

extern D_800DC2C0Record D_800DC2C0[];
extern const u8 D_800895D0[][10];

/* Oscillation state and envelope initialization from asm/15ABA0.s. */

void func_1512D6F0(u8 *arg0) {
    D_800DC2C0Record *temp_v0 = &D_800DC2C0[arg0[0x23D]];

    temp_v0->unk50 = 5;
    temp_v0->unk54 = 0.0f;
    temp_v0->unk58 = 0.0f;
    temp_v0->unk5C = 0.0f;
    temp_v0->unk60 = 0.0f;
    temp_v0->unk2C = 0.0f;
    temp_v0->unk28 = -1.0f;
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
        record->unk28 = 0.0f;
        record->unk2C = 0.0f;
        record->phaseEnd[1] = decayEnd;
        record->phaseEnd[2] = holdEnd;
        record->phaseEnd[0] = attack;
        record->phaseEnd[3] = release + holdEnd;
        record->riseRate = peak / attack;
        sustain[0] = record->sustain;
        record->current = 0.0f;
        record->decayRate = (peak - sustain[0]) / decay;
        record->unk50 = 0;
        record->mode = mode;
        record->releaseRate = sustain[0] / release;
    }
}

s32 func_1512D980() {
    return 0;
}
