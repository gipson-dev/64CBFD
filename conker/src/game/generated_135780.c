#include <ultra64.h>
#include "structs.h"

/* Recovered callbacks from asm/135780.s. */

typedef struct {
    s32 unk0;
    s32 unk4;
    u8 flags;
} EventFlags;

typedef struct {
    f32 x, y, z;
} RegionVector;

typedef struct {
    u32 flags;
    s32 field04;
    s16 mode08, lifetime;
    s32 field0C, field10;
    u8 color14, color15, color16, color17, color18;
    u8 color19, color1A, color1B, color1C, mode1D;
    s16 enabled1E, opacity20, enabled22;
    f32 scale, width, height;
    RegionVector position, velocity, acceleration;
    f32 field54;
    u32 renderFlags;
    s32 field5C;
    s8 startCallback, transformCallback, updateCallback, callback63;
    s8 callback64, callback65;
    u8 retained[10];
} RegionParticle;

typedef struct {
    f32 width, height, rise, fall, offset;
} RegionExtra;

typedef struct {
    f32 value;
    s16 *region;
    u8 flags;
} RegionEmitter;

extern f32 D_800BE9A4;
f32 func_150ADA68(void);
s32 func_150ADA20(void);
void func_1514373C(f32, f32, f32 *, f32 *);
void *func_15130280(void *, u8, void *, s32, u8, s32);
void *memcpy(void *, const void *, u32);

/* Consume whole emission units even when the event flag disables particles. */
void func_151082D0(struct260 *record) {
    RegionEmitter *state;
    RegionParticle particle;
    RegionExtra extra;
    u8 *created;

    state = (RegionEmitter *)((u8 *)record + 0x28);
    state->value += (0.0300000012f + func_150ADA68() * 0.0100000007f) * D_800BE9A4;
    if (state->value > 1.0f) {
        if (state->flags & 1) {
            f32 zero = 0.0f;
            particle.mode1D = 0x74;
            particle.mode08 = 0x5310;
            particle.flags = 0x200005;
            particle.field04 = 0x9F0600;
            particle.color14 = 255;
            particle.color15 = 255;
            particle.color16 = 255;
            particle.color17 = 255;
            particle.field0C = 0;
            particle.field10 = 0;
            particle.color1C = 255;
            particle.enabled1E = 1;
            particle.velocity.x = zero;
            particle.velocity.y = zero;
            particle.velocity.z = zero;
            particle.acceleration.x = zero;
            particle.acceleration.y = zero;
            particle.acceleration.z = zero;
            particle.field54 = zero;
            particle.opacity20 = 255;
            particle.enabled22 = 1;
            particle.scale = 1.0f;
            particle.startCallback = 6;
            particle.transformCallback = 6;
            particle.updateCallback = 24;
            particle.callback63 = -1;
            particle.callback64 = -1;
            particle.callback65 = 0;
            particle.field5C = 0;
            particle.lifetime = 300;
            particle.color18 = 255;
            particle.color19 = 255;
            particle.color1A = 255;
            extra.offset = zero;
            do {
                extra.height = func_150ADA68() * 20.0f + 30.0f;
                extra.width = extra.height;
                extra.rise = extra.width * 0.15f;
                extra.fall = extra.rise * 0.5f;
                particle.width = func_150ADA68() * 500.0f + 600.0f;
                particle.height = particle.width * 0.5f;
                func_1514373C(func_150ADA68() * 3.14159274f * 2.0f, state->region[3], &particle.position.x, &particle.position.z);
                particle.position.x += state->region[0];
                particle.position.z += state->region[2];
                particle.position.y = state->region[1] + state->region[4] * func_150ADA68();
                /* Keep the filter and callback flags separate for IDO's register allocation. */
                particle.renderFlags = ((func_150ADA20() & 1) ? 0x40 : 0) | 0x8000 | 0x4000;
                particle.color1B = (func_150ADA20() & 127) + 128;
                created = func_15130280(&particle, 2, NULL, sizeof(extra), record->pad0[12], record->pad0[1]);
                if (created != NULL) {
                    memcpy(created + 0xA8, &extra, sizeof(extra));
                }
                state->value -= 1.0f;
            } while (state->value > 1.0f);
        } else {
            do {
                state->value -= 1.0f;
            } while (state->value > 1.0f);
        }
    }
}

/* Measured phase fields within a typed record prefix; the original full object
 * extent and effective type remain unknown. */
typedef struct {
    f32 remaining;
    f32 total;
    f32 transitionWidth;
    f32 edgeWidth;
    f32 cooldown;
} PhaseParameters15108658;

typedef struct {
    u8 retained00[0x1C];
    u32 phaseFlags;
    u8 retained20[0x54];
    s8 displayState;
    u8 retained75[0x33];
    PhaseParameters15108658 phase;
} PhaseState15108658;
extern f32 D_800A2460, D_800A2464;
/* Classify the timed phase, advance its cooldown, and report whether it remains active.
 * The shared callback interface supplies a scratch pointer unused by this routine.
 * Keep the cooldown edge-distance subtraction unconditional: retail executes it
 * even when the opening cooldown comparison succeeds. */
s32 func_15108658(PhaseState15108658 *record, void *scratch) {
    PhaseParameters15108658 *phase = &record->phase;
    f32 current = phase->remaining;
    f32 left = phase->total - current;

    if (current < phase->edgeWidth || left < phase->edgeWidth) {
        record->phaseFlags = 0;
    } else if (phase->remaining < phase->transitionWidth || left < phase->transitionWidth) {
        record->phaseFlags = 0x10000;
    } else {
        record->phaseFlags = 0x20000;
    }
    if (phase->cooldown != 0.0f) {
        left = 11.0f - phase->cooldown;
        if (phase->cooldown < D_800A2460 || left < D_800A2460) {
            record->phaseFlags = 0;
            record->displayState = -1;
        } else {
            record->displayState = 3;
        }
        phase->cooldown -= D_800BE9A4;
        if (phase->cooldown < 0.0f) {
            phase->cooldown = 0.0f;
            record->displayState = -1;
        }
        return 1;
    } else {
        phase->remaining -= D_800BE9A4;
        if (phase->remaining < 0.0f) {
            return 0;
        }
        if (record->phaseFlags == 0x20000 && func_150ADA68() < D_800A2464) {
            phase->cooldown = 11.0f;
        }
    }
    return 1;
}


void func_151087FC(struct126 *arg0, s32 arg1, u8 arg2) {
    EventFlags *value = (EventFlags *)((s32)arg0 + 0x28);

    if (arg2 == 0x2B) {
        value->flags |= 1;
    } else if (arg2 == 0x2C) {
        value->flags &= ~1;
    }
}
