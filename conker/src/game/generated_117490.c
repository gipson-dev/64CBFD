#include <ultra64.h>
#include <string.h>
#include "structs.h"
#include "game/emitter.h"

extern f32 D_800BE9A4, D_800A1460;
typedef struct { f32 height; s16 vertices[9]; s16 pad16; u32 metadata; u8 flags; u8 state; u16 pad1e; s32 value; } HeightResult71820;
s32 func_15046C80(f32 *, u16, f32, HeightResult71820 *);
typedef struct { f32 x, z, dx, dz, height, queryHeight, remaining; HeightResult71820 result; } EffectMotion;

extern u8 *D_800DBEF4;

/* Effects and callbacks from asm/117490.s. */

void func_150E5AE0(void);

typedef struct {
    u32 phase, step;
    f32 base, amplitude;
} TrailWave;

typedef struct {
    u8 ownerTag;
    u8 pad01[3];
    u8 *owner;
    u8 joint;
    u8 pad09[3];
    f32 start[3], end[3];
    u8 kind;
    u8 pad25;
    s16 duration, delay, lifetime;
    u8 pad2C[2];
    u8 begin, emit;
    s8 sample;
    u8 pad31[3];
    f32 rate;
    u8 field38;
    s8 update;
} AttachedTrailDescriptor;

extern f32 D_800A1410, D_800A1414;
void *func_15134DAC(s32, s32);

/* Attach a trail to joint 8 and initialize the wave sampled by func_150EA490. */
u8 *func_150E9FE0(u8 *actor, s16 lifetime, u8 flags, s32 mode) {
    AttachedTrailDescriptor trail;
    u8 *created;
    TrailWave wave;

    trail.ownerTag = actor[0x3B];
    trail.owner = actor;
    trail.joint = 8;
    trail.start[0] = -9.0f;
    trail.start[1] = -14.0f;
    trail.start[2] = 27.0f;
    trail.end[0] = -21.0f;
    trail.end[1] = -14.0f;
    trail.end[2] = 41.0f;
    trail.kind = 2;
    trail.duration = 60;
    trail.delay = 60;
    trail.lifetime = lifetime;
    trail.begin = 2;
    trail.emit = 2;
    trail.sample = 2;
    trail.field38 = 3;
    trail.update = -1;
    trail.rate = 0.5f;
    wave.phase = 0;
    wave.step = 0x11111;
    wave.base = D_800A1410;
    wave.amplitude = D_800A1414;
    created = func_15134DAC((s32)&trail, sizeof(wave));
    if (created != NULL) {
        memcpy(created + 0x80, &wave, sizeof(wave));
    }
    return created;
}

s32 func_150EA10C(u8 *arg0) {
    *(s32 *)(arg0 + 0x80) = 0;
    return 1;
}

extern f32 D_800A1418, D_800A141C, D_800A1420, D_800A1424;
extern f32 D_800A1428, D_800A142C, D_800A1430, D_800A1434;
#define EMIT_TRAIL func_150EA11C
#define TRAIL_FIRST_RATE D_800A1418
#define TRAIL_FIRST_X D_800A141C
#define TRAIL_FIRST_Y D_800A1420
#define TRAIL_SECOND_X_RANGE D_800A1424
#define TRAIL_SECOND_X_BASE D_800A1428
#define TRAIL_SECOND_Y_RANGE D_800A142C
#define TRAIL_SECOND_Y_BASE D_800A1430
#define TRAIL_ANGLE_SCALE D_800A1434
#include "game/trail_particle.inc"

extern s32 D_800BE9E4;
f32 func_151423D8(u8 angle);
/* Sample the current phase before advancing the fixed-point accumulator. */
f32 func_150EA490(u8 *trail) {
    TrailWave *wave = (TrailWave *)(trail + 0x80);
    f32 value = func_151423D8((wave->phase >> 16) - 64) * wave->amplitude + wave->base;

    wave->phase += wave->step * D_800BE9E4;
    return value;
}

extern f32 D_800A1438;
void *func_1513418C(void *, s32, u8, s32);

typedef struct {
    s32 field0, field4;
    u8 identity;
    u8 *owner;
    u8 joint;
    f32 x, y, z, width, scale;
    s16 duration;
    u8 flags, kind;
    s8 index;
    u8 mode;
} TrailDescriptor117490;

/* Bind a trail to this actor and enable its timer only for explicit durations. */
void func_150EA500(u8 *actor, s16 duration, u8 unusedSlot, s32 unusedContext) {
    TrailDescriptor117490 trail;

    trail.field0 = 0;
    trail.field4 = 0;
    trail.identity = actor[0x3B];
    trail.owner = actor;
    trail.joint = 1;
    trail.x = 0.0f;
    trail.y = 0.0f;
    trail.z = 0.0f;
    trail.width = 25.0f;
    trail.scale = D_800A1438;
    trail.duration = duration == -1 ? 300 : duration;
    trail.flags = (duration == -1 ? 0 : 4) | 10;
    trail.kind = 7;
    trail.index = -1;
    trail.mode = 6;
    func_1513418C(&trail, 0, 255, 0);
}

extern f32 D_800A1440, D_800A1444, D_800A1448;
extern f32 D_800A144C, D_800A1450, D_800A1454, D_800A1458;

/* Emit from the current sample using a fixed height. */
#define EMIT_MOVING_PARTICLE func_150EA5CC
#define PARTICLE_HEIGHT 1000.0f
#define PARTICLE_FIRST_X D_800A1440
#define PARTICLE_FIRST_Y D_800A1444
#define PARTICLE_SECOND_X_RANGE D_800A1448
#define PARTICLE_SECOND_X_BASE D_800A144C
#define PARTICLE_SECOND_Y_RANGE D_800A1450
#define PARTICLE_SECOND_Y_BASE D_800A1454
#define PARTICLE_ANGLE_SCALE D_800A1458
#include "game/moving_particle.inc"

void func_150EA8E0(s32 arg0) {
    func_150E5AE0();
}

/* The expiry callback enables both update bits on linked type 0xE0 effects. */
void func_150EA904(void *position, s32 index) {
    typedef struct {
        u8 pad00[0x72];
        u8 kind;
        u8 flags;
        u8 pad74[0x2C];
    } LinkedEffect;
    LinkedEffect *effect = (LinkedEffect *)D_800DBEF4 + index;

    if (effect->kind == 0xE0) {
        effect->flags = (effect->flags & ~3) | 3;
    }
}

extern s32 D_800BE9E4;

/* Integrate the enabled effect's angles, fixed-point motion and life byte. */
void func_150EA944(u8 *effect) {
    f32 ticks;
    s32 remaining;

    if ((effect[0x73] & 3) == 3) {
        ticks = (f32)D_800BE9E4;
        *(f32 *)(effect + 0) += *(f32 *)(effect + 0x60) * ticks;
        if (*(f32 *)(effect + 0) < 0.0f) {
            *(f32 *)(effect + 0) += 360.0f;
        } else if (*(f32 *)(effect + 0) >= 360.0f) {
            *(f32 *)(effect + 0) -= 360.0f;
        }
        *(f32 *)(effect + 4) += *(f32 *)(effect + 0x64) * ticks;
        if (*(f32 *)(effect + 4) < 0.0f) {
            *(f32 *)(effect + 4) += 360.0f;
        } else if (*(f32 *)(effect + 4) >= 360.0f) {
            *(f32 *)(effect + 4) -= 360.0f;
        }
        *(f32 *)(effect + 8) += *(f32 *)(effect + 0x68) * ticks;
        if (*(f32 *)(effect + 8) < 0.0f) {
            *(f32 *)(effect + 8) += 360.0f;
        } else if (*(f32 *)(effect + 8) >= 360.0f) {
            *(f32 *)(effect + 8) -= 360.0f;
        }
        remaining = effect[0x8A];
        *(s16 *)(effect + 0x5C) = (u32)*(s16 *)(effect + 0x5C) -
            (u32)*(s32 *)(effect + 0x3C) * (u32)D_800BE9E4;
        *(s16 *)(effect + 0x10) = (u32)*(s16 *)(effect + 0x5A) * (u32)D_800BE9E4 +
            (u32)*(s16 *)(effect + 0x10);
        *(u32 *)(effect + 0x7C) += (u32)*(s16 *)(effect + 0x5C) * (u32)D_800BE9E4;
        *(s16 *)(effect + 0x12) = (s32)*(u32 *)(effect + 0x7C) >> 3;
        *(s16 *)(effect + 0x14) = (u32)*(s16 *)(effect + 0x5E) * (u32)D_800BE9E4 +
            (u32)*(s16 *)(effect + 0x14);
        remaining = (s32)((u32)remaining - ((u32)D_800BE9E4 << 2));
        if (remaining > 0) {
            effect[0x8A] = remaining;
        } else {
            effect[0x6E] = 1;
        }
    }
}


typedef struct { f32 x, z; } EffectPoint117490;
typedef struct {
    EffectPoint117490 start, end, startRange, endRange;
    f32 height, queryHeight, rate, rateRange, accumulator, speed, speedRange;
    u8 red, green, blue, alpha;
} SegmentEmitter117490;
typedef struct {
    EffectPoint117490 origin, velocity;
    f32 height, queryHeight, remaining;
    HeightResult71820 result;
} SegmentMotion117490;

s32 func_150ADA20(void);
f32 func_150ADA68(void);
f32 sqrtf(f32);
struct225 *func_151602C0(Header *, Header2 *, s32, s32, s32, s32, u8, u8, s32, u8, s32);

/* Emit moving effects along a randomized segment, starting at either endpoint. */
void func_150EAB10(struct260 *record) {
    SegmentEmitter117490 *state;
    SegmentMotion117490 motion;
    Header header;
    f32 inverseDistance;
    EffectPoint117490 end;
    EffectPoint117490 start;
    f32 speed;
    f32 distance;
    f32 draw;
    Header2 position;
    struct225 *created;

    state = (SegmentEmitter117490 *)((u8 *)record + 0x28);
    state->accumulator += (state->rate + func_150ADA68() * state->rateRange) * D_800BE9A4;
    if (state->accumulator > 1.0f) {
        motion.result.metadata = 0;
        motion.result.flags = 0;
        motion.result.state = 0;
        motion.result.value = 0;
        motion.result.height = D_800A1460;
        motion.height = state->height;
        motion.queryHeight = state->queryHeight;
        header.unk0 = 2;
        header.unk1 = 19;
        header.unk2 = 300;
        header.unk4 = 0;
        do {
            speed = func_150ADA68() * state->speedRange + state->speed;
            if (speed != 0.0f) {
                draw = func_150ADA68();
                start.x = state->startRange.x * draw + state->start.x;
                start.z = state->startRange.z * draw + state->start.z;
                draw = func_150ADA68();
                end.x = state->endRange.x * draw + state->end.x;
                end.z = state->endRange.z * draw + state->end.z;
                motion.velocity.x = end.x - start.x;
                motion.velocity.z = end.z - start.z;
                distance = sqrtf(motion.velocity.x * motion.velocity.x + motion.velocity.z * motion.velocity.z);
                if (distance != 0.0f) {
                    inverseDistance = 1.0f / distance;
                    motion.velocity.x *= inverseDistance;
                    motion.velocity.z *= inverseDistance;
                    if (func_150ADA20() & 1) {
                        motion.origin = start;
                    } else {
                        motion.origin = end;
                        motion.velocity.x = -motion.velocity.x;
                        motion.velocity.z = -motion.velocity.z;
                    }
                    motion.velocity.x *= speed;
                    motion.velocity.z *= speed;
                    motion.remaining = distance / speed;
                    position.unk0 = (s32)motion.origin.x;
                    position.unk4 = (s32)state->height;
                    position.unk8 = (s32)motion.origin.z;
                    created = func_151602C0(&header, &position, state->alpha, state->red,
                                             state->green, state->blue, 255, 0, sizeof(motion),
                                             record->pad0[12], record->pad0[1]);
                    if (created != NULL) {
                        memcpy((u8 *)created + 0x18, &motion, sizeof(motion));
                    }
                }
            }
            state->accumulator -= 1.0f;
        } while (state->accumulator > 1.0f);
    }
}

/* Advance a moving effect, update its position and query ground height. */
s32 func_150EAE24(struct225 *record) {
    u8 *actor = (u8 *)record;
    f32 position[3];
    EffectMotion *motion = (EffectMotion *)(actor + 0x18);
    motion->x += motion->dx * D_800BE9A4;
    motion->z += motion->dz * D_800BE9A4;
    position[0] = motion->x;
    position[1] = motion->height;
    position[2] = motion->z;
    record->unk14->unkE = (s32)motion->x;
    record->unk14->unk12 = (s32)motion->z;
    if (func_15046C80(position, 0, motion->queryHeight, &motion->result)) {
        record->unk14->unk10 = (s32)motion->result.height;
    } else {
        record->unk14->unk10 = (s32)motion->height;
    }
    motion->remaining -= D_800BE9A4;
    if (motion->remaining <= 0.0f) return 0;
    return 1;
}
