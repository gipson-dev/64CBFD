#include <ultra64.h>
#include "particle_update.h"
typedef struct {
    f32 base;
    f32 amplitude;
    f32 phase;
    f32 phaseRate;
    f32 velocityX;
    u8 reserved14[4];
    f32 velocityZ;
} CompactEmbeddedOscillatingMotion;

typedef struct {
    f32 x;
    u8 reserved04[4];
    f32 z;
    u8 reserved0C[4];
    f32 phase;
    f32 base;
    f32 phaseRate;
    f32 velocityX;
    u8 reserved20[4];
    f32 velocityZ;
    f32 amplitude;
} EmbeddedOscillatingMotion;

typedef struct {
    u8 header[0x20];
    f32 x;
    u8 reserved24[4];
    f32 z;
    u8 reserved2C[0x10];
    f32 oscillation;
    u8 reserved40[4];
    f32 phase;
    f32 base;
    f32 phaseRate;
    f32 velocityX;
    u8 reserved54[4];
    f32 velocityZ;
    f32 amplitude;
} OscillatingMotionRecord;


extern f32 D_800BE9A4;
f32 func_15144B68(f32 arg0);

/* Oscillating motion callbacks. */

/* Advance the oscillating field, phase and planar coordinates. */
s32 func_151B8B40(OscillatingMotionRecord *record) {
    record->oscillation = sinf(record->phase) * record->amplitude + record->base;
    record->phase += record->phaseRate * D_800BE9A4;
    record->phase = func_15144B68(record->phase);
    record->x += record->velocityX * D_800BE9A4;
    record->z += record->velocityZ * D_800BE9A4;
    return 1;
}

struct PulseOwner151D9450;
s32 func_151D9450(struct PulseOwner151D9450 *, void *);

/* The particle callback uses velocity as phase, base and rate, and gravity as amplitude.
 * The dispatcher keeps the particle alive when the scale update returns nonzero. */
s32 func_151B8BE0(Particle151303EC *particle, Vec151303EC *previous) {
    particle->pos.y = particle->velocity.y + particle->gravity * sinf(particle->velocity.x);
    particle->velocity.x += particle->velocity.z * D_800BE9A4;
    particle->velocity.x = func_15144B68(particle->velocity.x);
    return func_151D9450((struct PulseOwner151D9450 *)particle, previous);
}

/* Advance the embedded oscillation, phase and planar coordinates. */
s32 func_151B8C54(u8 *actor) {
    EmbeddedOscillatingMotion *motion = (EmbeddedOscillatingMotion *)(actor + 0x120);

    *(f32 *)(actor + 0x58) = sinf(motion->phase) * motion->amplitude + motion->base;
    motion->phase += motion->phaseRate * D_800BE9A4;
    motion->phase = func_15144B68(motion->phase);
    motion->x += motion->velocityX * D_800BE9A4;
    motion->z += motion->velocityZ * D_800BE9A4;
    return 1;
}

/* Advance the compact oscillation, phase and planar coordinates. */
s32 func_151B8CFC(u8 *actor) {
    CompactEmbeddedOscillatingMotion *motion = (CompactEmbeddedOscillatingMotion *)(actor + 0x110);
    *(f32 *)(actor + 0x38) = sinf(motion->phase) * motion->amplitude + motion->base;
    motion->phase += motion->phaseRate * D_800BE9A4;
    motion->phase = func_15144B68(motion->phase);
    *(f32 *)(actor + 0x40) += motion->velocityX * D_800BE9A4;
    *(f32 *)(actor + 0x48) += motion->velocityZ * D_800BE9A4;
    return 1;
}
