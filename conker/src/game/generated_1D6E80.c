#include "game/angular_trail.h"
#include <ultra64.h>
#include "game/actor_sound.h"
#include "structs.h"
#include "game/emitter.h"
extern f32 D_800A8FEC;
void func_151AA264(u8 *, f32 *);
void func_151ABE00(u8 *);
extern f32 D_800A8F78, D_800A8F84, D_800A8F88;
extern f32 D_800A8F7C;
extern f32 D_800A8F90;

extern f32 D_800A8F8C;

extern f32 D_800A8F74;
s32 func_15045800(f32 *, u16, f32, void *);
void func_151ABE40(f32 *, void *, s32, u8, s32);

void func_1516972C(struct102 *);

typedef struct { u8 *owner; u8 identity; u8 opaque5[3]; } PayloadOwnerLink;
typedef struct { u8 *before; u8 *after; u8 before_identity; u8 after_identity; u8 opaqueA[2]; } PayloadOwnerLinkEvent;

s32 func_1519F400();

/* Probe below the attached actor and submit a height-aligned effect on a hit. */
void func_151A99D0(u8 *owner) {
    u8 *actor;

    actor = *(u8 **)(owner + 0x18);
    {
        f32 position[3];
        position[0] = *(f32 *)(actor + 0x14);
        if (D_800A8F74 < *(f32 *)(actor + 0x118)) {
            position[1] = *(f32 *)(actor + 0x118) + 100.0f;
        } else {
            position[1] = *(f32 *)(actor + 0x18) + 150.0f;
        }
        position[2] = *(f32 *)(actor + 0x1C);
        if (func_15045800(position, 0, position[1] - 300.0f, owner + 0x34)) {
            position[1] = *(f32 *)(owner + 0x34);
            func_151ABE40(position, owner + 0x34, 3, owner[0xC], owner[1]);
        }
    }
}

/* Submit a kind-three effect on contact, then send the actor event even on a miss. */
void func_151A9AA4(u8 *owner) {
    u8 *actor;

    actor = *(u8 **)(owner + 0x18);
    {
        f32 position[3];
        f32 height;
        position[0] = *(f32 *)(actor + 0x14);
        height = *(f32 *)(actor + 0x118);
        if (D_800A8F78 < height) {
            position[1] = height + 100.0f;
        } else {
            position[1] = *(f32 *)(actor + 0x18) + 150.0f;
        }
        position[2] = *(f32 *)(actor + 0x1C);
        if (func_15045800(position, 0, position[1] - 300.0f, owner + 0x34)) {
            position[1] = *(f32 *)(owner + 0x34);
            func_151ABE40(position, owner + 0x34, 3, owner[0xC], owner[1]);
            func_10010FFC(0, 0x11, 0x5208, 0, 0, actor);
        }
        func_151ABE00(actor);
    }
}

/* Probe below the attached actor, submit an effect, and start its hit sound. */
void func_151A9BA0(u8 *input) {
    u8 *actor;
    f32 position[3];
    u8 *owner = input;

    actor = *(u8 **)(owner + 0x18);
    {
        enum { PROBE_DEPTH = 300 };

        position[0] = *(f32 *)(actor + 0x14);
        if (D_800A8F7C < *(f32 *)(actor + 0x118)) {
            position[1] = *(f32 *)(actor + 0x118) + 100.0f;
        } else {
            position[1] = *(f32 *)(actor + 0x18) + 150.0f;
        }
        position[2] = *(f32 *)(actor + 0x1C);
        if (func_15045800(position, 0, position[1] - (f32)PROBE_DEPTH, owner + 0x34)) {
            position[1] = *(f32 *)(owner + 0x34);
            func_151ABE40(position, owner + 0x34, 1, owner[0xC], owner[1]);
            func_10010FFC(0, 0x11, 0x5208, 0, 0, actor);
        }
    }
}

extern f32 D_800A8F80;

/* Align the effect with the ground probe and play its sound on a hit. */
void func_151A9CA0(u8 *owner) {
    u8 *actor;
    f32 position[3];

    actor = *(u8 **)(owner + 0x18);
    if (*(u8 **)(actor + 0x31C) != NULL && (*(u8 **)(actor + 0x31C))[0x95]) {
        return;
    }
    position[0] = *(f32 *)(actor + 0x14);
    if (D_800A8F80 < *(f32 *)(actor + 0x118)) {
        position[1] = *(f32 *)(actor + 0x118) + 100.0f;
    } else {
        position[1] = *(f32 *)(actor + 0x18) + 150.0f;
    }
    position[2] = *(f32 *)(actor + 0x1C);
    if (func_15045800(position, 0, position[1] - 300.0f, owner + 0x34)) {
        position[1] = *(f32 *)(owner + 0x34);
        func_151ABE40(position, owner + 0x34, 1, owner[0xC], owner[1]);
        func_10010FFC(0, 8, 0x6978, 0, 0, actor);
    }
    func_151AA264(actor, (f32 *)(owner + 0x34));
    func_151ABE00(actor);
}

/* Submit a kind-two effect and its sound only on contact. */
void func_151A9DC0(u8 *owner) {
    u8 *actor;

    actor = *(u8 **)(owner + 0x18);
    {
        f32 position[3];
        f32 height;
        position[0] = *(f32 *)(actor + 0x14);
        height = *(f32 *)(actor + 0x118);
        if (D_800A8F84 < height) {
            position[1] = height + 100.0f;
        } else {
            position[1] = *(f32 *)(actor + 0x18) + 150.0f;
        }
        position[2] = *(f32 *)(actor + 0x1C);
        if (func_15045800(position, 0, position[1] - 300.0f, owner + 0x34)) {
            position[1] = *(f32 *)(owner + 0x34);
            func_151ABE40(position, owner + 0x34, 2, owner[0xC], owner[1]);
            func_10010FFC(0, 0x11, 0x5208, 0, 0, actor);
        }
    }
}

/* Use the alternate hit sound and check the probe for an attached effect on either path. */
void func_151A9EC0(u8 *owner) {
    u8 *actor;

    actor = *(u8 **)(owner + 0x18);
    {
        f32 position[3];
        f32 height;
        position[0] = *(f32 *)(actor + 0x14);
        height = *(f32 *)(actor + 0x118);
        if (D_800A8F88 < height) {
            position[1] = height + 100.0f;
        } else {
            position[1] = *(f32 *)(actor + 0x18) + 150.0f;
        }
        position[2] = *(f32 *)(actor + 0x1C);
        if (func_15045800(position, 0, position[1] - 300.0f, owner + 0x34)) {
            position[1] = *(f32 *)(owner + 0x34);
            func_151ABE40(position, owner + 0x34, 2, owner[0xC], owner[1]);
            func_10010FFC(0, 8, 0x6978, 0, 0, actor);
        }
        func_151AA264(actor, (f32 *)(owner + 0x34));
        func_151ABE00(actor);
    }
}

/* Probe below the attached actor and submit a height-aligned kind-four effect on a hit. */
void func_151A9FC8(u8 *owner) {
    u8 *actor;

    actor = *(u8 **)(owner + 0x18);
    {
        f32 position[3];
        position[0] = *(f32 *)(actor + 0x14);
        if (D_800A8F8C < *(f32 *)(actor + 0x118)) {
            position[1] = *(f32 *)(actor + 0x118) + 100.0f;
        } else {
            position[1] = *(f32 *)(actor + 0x18) + 150.0f;
        }
        position[2] = *(f32 *)(actor + 0x1C);
        if (func_15045800(position, 0, position[1] - 300.0f, owner + 0x34)) {
            position[1] = *(f32 *)(owner + 0x34);
            func_151ABE40(position, owner + 0x34, 4, owner[0xC], owner[1]);
        }
    }
}

/* Probe below the attached actor and submit a height-aligned kind-four effect on a hit. */
void func_151AA09C(u8 *owner) {
    u8 *actor;

    actor = *(u8 **)(owner + 0x18);
    {
        f32 position[3];
        position[0] = *(f32 *)(actor + 0x14);
        if (D_800A8F90 < *(f32 *)(actor + 0x118)) {
            position[1] = *(f32 *)(actor + 0x118) + 100.0f;
        } else {
            position[1] = *(f32 *)(actor + 0x18) + 150.0f;
        }
        position[2] = *(f32 *)(actor + 0x1C);
        if (func_15045800(position, 0, position[1] - 300.0f, owner + 0x34)) {
            position[1] = *(f32 *)(owner + 0x34);
            func_151ABE40(position, owner + 0x34, 4, owner[0xC], owner[1]);
        }
    }
}

void func_151AA170(s32 arg0) {
}

void func_15147D64(s32, u8);
void func_151494E0(s32, u8);
void func_1519F3B8(u8 *);

typedef struct {
    u8 *target;
    u8 code;
} TargetEvent;

/* Both dispatchers take a 32-bit address and operate on the same event. */
void func_151AA17C(u8 *arg0) {
    u8 *target;
    TargetEvent rec;

    target = *(u8 **) (arg0 + 0x18);
    rec.target = target;
    rec.code = arg0[0x1C];
    func_15147D64((s32)&rec, 0xA);
    func_151494E0((s32)&rec, 0xA);
    func_1519F3B8(arg0);
}

void func_151AA1D0(u8 *arg0) {
    func_1519F400(arg0);
}

void func_151AA1F0(u8 *arg0) {
    func_1519F400(arg0);
}

void func_151AA210(u8 *arg0) {
    u8 *target;
    TargetEvent rec;

    target = *(u8 **) (arg0 + 0x18);
    rec.target = target;
    rec.code = arg0[0x1C];
    func_15147D64((s32)&rec, 0xA);
    func_151494E0((s32)&rec, 0xA);
    func_1519F3B8(arg0);
}

extern f32 D_800A8F94;
extern f32 D_800A8FF0;
void *func_1513418C(void *, s32, u8, s32);

typedef struct {
    u32 zero0, zero4;
    u8 ownerIdentity;
    u8 pad09[3];
    u8 *owner;
    u8 attachment;
    u8 pad11[3];
    f32 x, y, z;
    f32 value20, value24;
    s16 duration;
    u8 flags, kind;
    s8 callback;
    u8 mode;
} OwnerEffectDescriptor;

/* Submit the short attached effect only when the hit flag is set. */
void func_151AA264(u8 *actor, f32 *hit) {
    OwnerEffectDescriptor effect;

    if (((u8 *)hit)[0x1C] & 1) {
        effect.zero0 = 0;
        effect.zero4 = 0;
        effect.ownerIdentity = actor[0x3B];
        effect.owner = actor;
        effect.attachment = 1;
        effect.x = 0.0f;
        effect.y = 0.0f;
        effect.z = 0.0f;
        effect.value20 = 25.0f;
        effect.value24 = D_800A8F94;
        effect.duration = 30;
        effect.flags = 14;
        effect.kind = 2;
        effect.callback = -1;
        effect.mode = 0;
        func_1513418C(&effect, 0, 0xFF, 0);
    }
}

typedef struct {
    f32 x, y, z;
} OscillationVector15159890;

struct HeightResult71820;
extern f32 D_800A8F98, D_800A8F9C, D_800A8FA0;
s32 func_150ADA20(void);
f32 func_150ADA68(void);
s32 func_1515A920(u8 *, u8 **);
u8 *func_1515A238(OscillationVector15159890 *, OscillationVector15159890 *,
                  f32, f32, struct HeightResult71820 *, f32, s16, u8, u8, u8, s32);

/* Emit a falling particle only at or below the owner's height threshold. */
void func_151AA30C(f32 x, f32 y, f32 z, f32 deltaX, f32 deltaY, f32 deltaZ, u8 *emitter) {
    OscillationVector15159890 position, velocity;
    u8 *owner = *(u8 **)(emitter + 0x1C);
    u8 *surface;
    u32 intensity, lifetime;
    f32 size, gravity;

    if (y > *(f32 *)(owner + 0x118)) {
        return;
    }
    if (!func_1515A920(owner, &surface)) {
        surface = NULL;
    }
    velocity.x = 0.0f;
    velocity.y = -((func_150ADA68() * 196.0f + 199.0f) * D_800A8F98 * deltaY);
    velocity.z = 0.0f;
    position.x = x;
    position.y = y;
    position.z = z;
    gravity = func_150ADA68();
    size = func_150ADA68();
    lifetime = (u32)func_150ADA20();
    intensity = (u32)func_150ADA20();
    func_1515A238(&position, &velocity, (gravity * D_800A8F9C + 454.0f) * D_800A8FA0,
                  0.972683f, (struct HeightResult71820 *)surface, size * 101.0f + 101.0f,
                  lifetime % 31U + 50, intensity % 101U + 100, 1, emitter[0xC], emitter[1]);
}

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

typedef struct {
    u8 *owner;
    u8 notification;
    u8 pad05[3];
    u32 phase;
    u32 rate;
    f32 base;
    f32 amplitude;
} TrailOscillator;

extern f32 D_800A8FA4, D_800A8FA8;
void *func_15134DAC(s32, s32);
void *memcpy(void *, const void *, u32);

/* Attach a trail between two local points and seed its slot-one sampler. */
u8 *func_151AA48C(u8 *actor, u8 *owner) {
    AttachedTrailDescriptor trail;
    u8 *created;
    TrailOscillator osc;

    osc.owner = owner;
    osc.notification = 1;
    trail.ownerTag = actor[0x3B];
    trail.owner = actor;
    trail.joint = 15;
    trail.start[0] = -11.0f;
    trail.start[1] = -2.0f;
    trail.start[2] = 8.0f;
    trail.end[0] = -11.0f;
    trail.end[1] = -2.0f;
    trail.end[2] = 20.0f;
    trail.kind = 0;
    trail.duration = 60;
    trail.delay = 60;
    trail.lifetime = 300;
    trail.begin = 1;
    trail.emit = 0;
    trail.sample = 1;
    trail.field38 = 1;
    trail.update = 0;
    trail.rate = 0.5f;
    osc.phase = 0;
    osc.rate = 0x11111;
    osc.base = D_800A8FA4;
    osc.amplitude = D_800A8FA8;
    created = func_15134DAC((s32)&trail, sizeof(osc));
    if (created != NULL) {
        memcpy(created + 0x80, &osc, sizeof(osc));
    }
    return created;
}

s32 func_150ADA20(void);
s32 func_151EF610(void);
u16 func_10010F88(s32, u16, s16, u8, s32, s16, s16, s16, s16, s16);

/* Reset the trail phase and play one of two positional sounds with varied pitch. */
s32 func_151AA5A4(u8 *trail) {
    *(u32 *)(trail + 0x88) = 0;
    if (func_150ADA20() & 1) {
        func_10010F88(10, 22000, func_151EF610() % 1200 - 600, 0, 0,
                      *(f32 *)(trail + 0x58), *(f32 *)(trail + 0x5C),
                      *(f32 *)(trail + 0x60), 500, 2500);
    } else {
        func_10010F88(11, 22000, func_151EF610() % 1200 - 600, 0, 0,
                      *(f32 *)(trail + 0x58), *(f32 *)(trail + 0x5C),
                      *(f32 *)(trail + 0x60), 500, 2500);
    }
    return 1;
}

extern f32 D_800A8FAC, D_800A8FB0, D_800A8FB4, D_800A8FB8;
extern f32 D_800A8FBC, D_800A8FC0, D_800A8FC4, D_800A8FC8;
#define EMIT_TRAIL func_151AA6D8
#define TRAIL_FIRST_RATE D_800A8FAC
#define TRAIL_FIRST_X D_800A8FB0
#define TRAIL_FIRST_Y D_800A8FB4
#define TRAIL_SECOND_X_RANGE D_800A8FB8
#define TRAIL_SECOND_X_BASE D_800A8FBC
#define TRAIL_SECOND_Y_RANGE D_800A8FC0
#define TRAIL_SECOND_Y_BASE D_800A8FC4
#define TRAIL_ANGLE_SCALE D_800A8FC8
#include "game/trail_particle.inc"

extern s32 D_800BE9E4;
f32 func_151423D8(u8);

/* Sample a quarter cycle behind the current phase, then advance by elapsed ticks. */
f32 func_151AAA4C(u8 *trail) {
    TrailOscillator *osc = (TrailOscillator *)(trail + 0x80);
    f32 value;

    value = func_151423D8((u8)((osc->phase >> 16) - 64)) * osc->amplitude + osc->base;
    osc->phase += osc->rate * D_800BE9E4;
    return value;
}

u8 *func_151AB2C4(u8 *, u8 *);

typedef struct {
    u8 pad00[0x14];
    u8 *trail;
    u8 pad18[4];
    u8 *sound;
} LinkedActorEffects;

/* Notify existing effects or create each missing one independently. */
void func_151AAABC(u8 *owner) {
    u8 *actor = *(u8 **)(owner + 0x18);
    LinkedActorEffects *effects = (LinkedActorEffects *)(owner + 0x58);

    if (effects->trail) {
        u8 *payload = effects->trail + 0x80;
        payload[4] = 1;
    } else {
        effects->trail = func_151AA48C(actor, owner);
    }
    if (effects->sound) {
        u8 *payload = effects->sound + 0x58;
        payload[4] = 1;
    } else {
        effects->sound = func_151AB2C4(actor, owner);
    }
}

s32 func_151AAB50(u8 *arg0) {
    u8 *temp_v0 = *(u8 **)(arg0 + 0x80) + 0x58;

    *(s32 *)(temp_v0 + 0x14) = 0;
    func_151352EC(arg0);
}

s32 func_151AAB78(u8 *arg0) {
    u8 *temp_v0 = *(u8 **)(arg0 + 0x80) + 0x58;

    *(s32 *)(temp_v0 + 0x14) = 0;
    func_1513530C(arg0);
}

s32 func_151AABA0(u8 *arg0) {
    s32 result = 1;

    if (*(u8 *)(arg0 + 0x84) == 0) {
        result = 0;
    }
    *(u8 *)(arg0 + 0x84) = 0;
    return result;
}

typedef struct { f32 xyz[3]; } BoneHitPosition151AABC4;
typedef struct HeightResult71820 {
    f32 height;
    s16 vertices[9];
    s16 pad16;
    u32 metadata;
    u8 flags;
    u8 state;
    u16 pad1E;
    s32 value;
} HeightResult71820;
typedef struct HeightActor71820 HeightActor71820;
typedef struct {
    BoneHitPosition151AABC4 position;
    f32 timeBase;
    f32 timeRange;
    f32 scaleBase;
    f32 scaleRange;
    f32 radiusBase;
    f32 radiusRange;
    s16 countBase;
    s16 countRange;
    s16 requestSelectorBase;
    s16 requestSelectorRange;
    s16 durationBase;
    s16 durationRange;
    s16 modeBase;
    s16 modeRange;
    u8 selector;
    u8 private35[3];
    f32 opaqueChance;
    s16 firstValue;
    s16 secondValue;
    s32 requestValue;
} BoneHitTrail151AABC4;
typedef struct { s16 firstAngleBase, firstAngleRange, secondAngleBase, secondAngleRange; } BoneHitAngles151AABC4;
extern u8 D_800A8F70[];
extern f32 D_800A8FCC, D_800A8FD0, D_800A8FD4, D_800A8FD8, D_800A8FDC;
u8 func_151D8E20(void);
void func_15142314(u8 *, s32, f32 *);
void func_1504715C(HeightResult71820 *, HeightActor71820 *);
s32 func_1504697C(f32 *, u16, f32, HeightResult71820 *);
void func_151DBCBC(u8, f32, s16, s32, void *, u8, s32);

/* Query the selected actor bone, then emit the hit and its angular trails. */
void func_151AABC4(u8 *actor, u8 bone) {
    BoneHitPosition151AABC4 bonePosition;
    HeightResult71820 surface;
    f32 upper;
    BoneHitPosition151AABC4 query;
    u8 selector;
    BoneHitPosition151AABC4 position;
    BoneHitTrail151AABC4 trail;
    BoneHitAngles151AABC4 angles;

    if (actor != NULL && *(u8 **)(actor + 0x1D4) != NULL) {
        selector = func_151D8E20();
        func_15142314(*(u8 **)(actor + 0x1D4), D_800A8F70[bone], bonePosition.xyz);
        func_1504715C(&surface, (HeightActor71820 *)actor);
        query.xyz[0] = bonePosition.xyz[0];
        upper = bonePosition.xyz[1] + 50.0f;
        query.xyz[1] = upper;
        query.xyz[2] = bonePosition.xyz[2];
        if (func_1504697C(query.xyz, 0, upper - 100.0f, &surface)) {
            position.xyz[0] = bonePosition.xyz[0];
            position.xyz[1] = surface.height;
            position.xyz[2] = bonePosition.xyz[2];
            func_151DBCBC(selector, 40.0f, 150, (s32)surface.vertices, &position, 255, 1);
            /* The first emitter may update the exposed hit position. */
            angles.firstAngleBase = 0;
            trail.position = position;
            trail.countBase = 3;
            trail.countRange = 3;
            angles.firstAngleRange = 255;
            angles.secondAngleBase = -64;
            angles.secondAngleRange = 26;
            trail.requestSelectorBase = 3;
            trail.timeBase = 2.5f;
            trail.timeRange = D_800A8FCC;
            trail.scaleBase = D_800A8FD0;
            trail.scaleRange = D_800A8FD4;
            trail.radiusBase = D_800A8FD8;
            trail.radiusRange = D_800A8FDC;
            trail.requestSelectorRange = 1;
            trail.durationBase = 30; trail.durationRange = 20;
            trail.modeBase = 155; trail.modeRange = 100;
            trail.selector = selector;
            trail.opaqueChance = 0.0f;
            trail.firstValue = 16; trail.secondValue = 15;
            trail.requestValue = 0;
            func_15153F18(&angles, &trail, (s32)&surface, 255, 1);
        }
    }
}

s32 func_151AADBC(u8 *arg0) {
    u8 *temp_v0 = *(u8 **) (arg0 + 0x98);
    s32 temp_v1 = *(s16 *) (arg0 + 0x1C) << 4;

    if (temp_v1 >= 0x100) {
        temp_v1 = 0xFF;
    }
    if (temp_v1 < *(temp_v0 + 0x1B)) {
        *(temp_v0 + 0x1B) = temp_v1;
    }
    return 1;
}

typedef struct {
    u8 *owner;
    u8 enabled, pad05[3];
    f32 base, range, zero;
    s16 zero14, count0, count1;
    u8 pad1a[2];
    f32 rate;
} GroundLinkPayload151AADF8;
typedef struct {
    u32 flags;
    s16 duration;
    u8 kind, pad07;
    u32 zero08;
    s32 angle;
    u8 opacity, alpha, red, green, blue, alpha2, zero16, mode;
    u32 flags18;
    u8 untouched1c[12];
} GroundLinkDescriptor151AADF8;
extern f32 D_800A8FE0, D_800A8FE4, D_800A8FE8;
extern u8 D_800AB414[];
f32 func_150ADA68(void);
s32 func_150ADA20(void);
u8 *func_1513C73C(s32, u8, u8, s32, f32, f32, f32, f32, f32, u8, u8, s32, u8, s32);
typedef struct { u8 opaque0[0x18]; u8 *effect; } GroundLinkSlot151AADF8;

/* Notify the existing ground effect, or create it and attach its oscillator. */
void func_151AADF8(u8 *owner) {
    u8 *actor;
    GroundLinkSlot151AADF8 *links;
    u8 *oscillator;
    f32 position[3];
    GroundLinkDescriptor151AADF8 descriptor;
    GroundLinkPayload151AADF8 payload;
    f32 scale;
    u8 selector;
    u32 third;
    u32 second;
    u32 first;

    actor = *(u8 **)(owner + 0x18);
    if (*(u32 *)(owner + 0x70) != 0) {
        oscillator = *(u8 **)(owner + 0x70) + 0xB0;
        oscillator[4] = 1;
        /* IDO reloads ra in the notification branch delay slot. */
        goto notified;
notified:
        return;
    } else {
        position[0] = *(f32 *)(actor + 0x14);
        if (D_800A8FE0 < *(f32 *)(actor + 0x118)) {
            position[1] = *(f32 *)(actor + 0x118) + 100.0f;
        } else {
            position[1] = *(f32 *)(actor + 0x18) + 150.0f;
        }
        position[2] = *(f32 *)(actor + 0x1C);
        if (func_15045800(position, 0, position[1] - 300.0f, owner + 0x34)) {
            selector = func_151D8E20();
            position[1] = *(f32 *)(owner + 0x34);
            scale = func_150ADA68();
            payload.owner = owner;
            payload.enabled = 1;
            payload.base = D_800A8FE4;
            payload.range = 32768.0f;
            scale = scale * 30.0f + 50.0f;
            payload.zero = 0.0f;
            payload.zero14 = 0;
            payload.count0 = 10;
            payload.count1 = 10;
            payload.rate = D_800A8FE8;
            descriptor.angle = (s32)(payload.range * 0.5f + payload.base);
            descriptor.kind = 0x38;
            descriptor.flags = 0x60300;
            descriptor.duration = 300;
            descriptor.zero08 = 0;
            descriptor.opacity = 150;
            descriptor.alpha = 255;
            actor = D_800AB414 + selector * 3;
            descriptor.red = actor[0];
            descriptor.green = actor[1];
            descriptor.blue = actor[2];
            descriptor.alpha2 = 255;
            descriptor.flags18 = 0x440001;
            descriptor.zero16 = 0;
            descriptor.mode = 6;
            first = (u32)func_150ADA20();
            second = (u32)func_150ADA20();
            third = (u32)func_150ADA20();
            links = (GroundLinkSlot151AADF8 *)(owner + 0x58);
            links->effect = func_1513C73C((s32)&descriptor, 7, 1, (s32)(owner + 0x38),
                position[0], position[1], position[2], scale, scale,
                first & 255, ((third & 1) << 1) + (second & 1),
                32, 255, 1);
            if (links->effect != NULL) memcpy(links->effect + 0xB0, &payload, 32);
        }
    }
}

typedef struct {
    u32 opaque0;
    u8 notification;
    u8 opaque5[3];
    f32 base;
    f32 amplitude;
    f32 target;
    s16 remaining;
    s16 minimum;
    s16 range;
    u16 opaque1A;
    f32 gain;
} EmbeddedIntegerOscillator;
s32 func_150ADA20(void);
f32 func_150ADA68(void);
/* Capture and clear notification, renew expired timing, then blend the signed rate. */
s32 func_151AB090(u8 *input) {
    s8 notified;
    EmbeddedIntegerOscillator *oscillator;
    oscillator = (EmbeddedIntegerOscillator *)(input + 0xB0);
    notified = 1;
    if (oscillator->notification == 0) notified = 0;
    oscillator->notification = 0;
    oscillator->remaining -= (u32)D_800BE9E4;
    if (oscillator->remaining < 0) {
        /* IDO draws before reading the live range and minimum. Enforce that
         * order explicitly on compilers with different operand evaluation. */
#if defined(__sgi) && !defined(__GNUC__)
        oscillator->remaining = (u32)func_150ADA20() % (oscillator->range + 1) + oscillator->minimum;
#else
        u32 randomValue;
        randomValue = (u32)func_150ADA20();
        oscillator->remaining = randomValue % (oscillator->range + 1) + oscillator->minimum;
#endif
        oscillator->target = func_150ADA68();
        oscillator->target = oscillator->target * oscillator->amplitude + oscillator->base;
    }
    *(s32 *)(input + 0x24) = (u32)(s32)((oscillator->target - (f32)*(s32 *)(input + 0x24)) * oscillator->gain) + (u32)*(s32 *)(input + 0x24);
    return notified;
}

void func_1513F6C0(struct210 *, u8, u8);

typedef struct {
    u8 pad00[0x18];
    u8 *link;
} DetachedPayload;

/* Release both links before resetting the callback on this record. */
s32 func_151AB180(u8 *record) {
    DetachedPayload *payload = (DetachedPayload *)(*(u8 **)(record + 0xB0) + 0x58);

    payload->link = NULL;
    *(u8 **)(record + 0xB0) = NULL;
    *(u32 *)(record + 0x18) |= 2;
    func_1513F6C0((struct210 *)record, 0, 0);
    return 0;
}

/* Probe below the attached actor, submit the hit effect and sound, then finalize it. */
void func_151AB1C4(u8 *owner) {
    u8 *actor = *(u8 **)(owner + 0x18);

    {
        f32 position[3];
        s32 hit;

        position[0] = *(f32 *)(actor + 0x14);
        if (D_800A8FEC < *(f32 *)(actor + 0x118)) {
            position[1] = *(f32 *)(actor + 0x118) + 100.0f;
        } else {
            position[1] = *(f32 *)(actor + 0x18) + 150.0f;
        }
        position[2] = *(f32 *)(actor + 0x1C);
        hit = func_15045800(position, 0, position[1] - 300.0f, owner + 0x34);
        if (hit) {
            position[1] = *(f32 *)(owner + 0x34);
            func_151ABE40(position, owner + 0x34, 3, owner[0xC], owner[1]);
            func_10010FFC(0, 0x11, 0x5208, 0, 0, actor);
        }
    }
    func_151AA264(actor, (f32 *)(owner + 0x34));
}

typedef struct {
    u8 *owner;
    u8 notification;
    u8 pad05;
    u16 handle;
    f32 initialValue;
} SoundEffectPayload;

/* Initialize the sound payload only after the effect has been allocated. */
u8 *func_151AB2C4(u8 *actor, u8 *owner) {
    OwnerEffectDescriptor effect;
    SoundEffectPayload sound;
    u8 *created;

    sound.owner = owner;
    sound.handle = 0;
    sound.notification = 1;
    sound.initialValue = *(f32 *)(actor + 0x118);
    effect.zero0 = 0;
    effect.zero4 = 0;
    effect.ownerIdentity = actor[0x3B];
    effect.owner = actor;
    effect.attachment = 1;
    effect.x = 0.0f;
    effect.y = 0.0f;
    effect.z = 0.0f;
    effect.value20 = 25.0f;
    effect.value24 = D_800A8FF0;
    effect.duration = 300;
    effect.flags = 10;
    effect.kind = 3;
    effect.callback = 0;
    effect.mode = 1;
    created = func_1513418C(&effect, 12, 0xFF, 0);
    if (created != NULL) {
        memcpy(created + 0x58, &sound, sizeof(sound));
    }
    return created;
}

extern f32 D_800A8FF8, D_800A8FFC, D_800A9000;
extern f32 D_800A9004, D_800A9008, D_800A900C, D_800A9010;

/* Emit from the current sample using the height in the emitter extension. */
#define EMIT_MOVING_PARTICLE func_151AB3A4
#define PARTICLE_HEIGHT (*(f32 *)((u8 *)emitter + 0x60))
#define PARTICLE_FIRST_X D_800A8FF8
#define PARTICLE_FIRST_Y D_800A8FFC
#define PARTICLE_SECOND_X_RANGE D_800A9000
#define PARTICLE_SECOND_X_BASE D_800A9004
#define PARTICLE_SECOND_Y_RANGE D_800A9008
#define PARTICLE_SECOND_Y_BASE D_800A900C
#define PARTICLE_ANGLE_SCALE D_800A9010
#include "game/moving_particle.inc"

void func_100111C8(u16 handle);
void func_151346EC(struct102 *);
void func_1513470C(struct102 *);

typedef struct {
    u8 pad00[0x1C];
    struct102 *link;
} SoundOwnerPayload;

typedef struct {
    u8 *owner;
    u8 notification;
    u8 pad05;
    u16 handle;
} ActorSoundPayload;

extern u8 *D_800DBFF0;
u16 func_10010F30(s32, u16, u8, s16, u8);

/* Follow flag 0 and consume the owner's one-shot notification. */
s32 func_151AB6B8(u8 *actor) {
    u8 active = 1;
    ActorSoundPayload *sound = (ActorSoundPayload *)(actor + 0x58);

    if (sound->handle && !(*(u32 *)(D_800DBFF0 + 0x5F0) & 1)) {
        func_100111C8(sound->handle);
        sound->handle = 0;
    } else if (!sound->handle && (*(u32 *)(D_800DBFF0 + 0x5F0) & 1)) {
        sound->handle = func_10010F30(0x355, 32000, 64, 0, 0);
    }
    if (!sound->notification) {
        active = 0;
    }
    sound->notification = 0;
    return active;
}

/* Keep the original owner payload across the optional sound stop. */
void func_151AB788(struct102 *actor) {
    ActorSoundPayload *sound = (ActorSoundPayload *)((u8 *)actor + 0x58);
    SoundOwnerPayload *owner = (SoundOwnerPayload *)(sound->owner + 0x58);

    if (sound->handle) {
        func_100111C8(sound->handle);
    }
    owner->link = NULL;
    func_151346EC(actor);
}

void func_151AB7D8(struct102 *actor) {
    ActorSoundPayload *sound = (ActorSoundPayload *)((u8 *)actor + 0x58);
    SoundOwnerPayload *owner = (SoundOwnerPayload *)(sound->owner + 0x58);

    if (sound->handle) {
        func_100111C8(sound->handle);
    }
    owner->link = NULL;
    func_1513470C(actor);
}

void func_151AB828(u8 *arg0) {
    func_15141DA4(*(s32 *) (arg0 + 0x18), 0, 4);
}

void *func_15190770(struct185 *, s32, u8, s32);

/* Submit an effect for supported actor types and reset the attached timer. */
void func_151AB854(u8 *record) {
    u8 *actor = *(u8 **)(record + 0x18);
    struct185 packet;

    if (actor[4] == 0 || actor[4] == 1 || actor[4] == 2 || actor[4] == 3 || actor[4] == 4 || actor[4] == 150) {
        packet.unk0 = (struct127 *)actor;
        packet.unk4 = actor[0x3B];
        packet.unk6 = 300;
        packet.unk8 = 0;
        packet.unk9 = 0;
        if (actor[4] == 150) {
            packet.unkA = 3;
        } else {
            packet.unkA = 0;
        }
        if (actor[0x127] != 255) {
            *(s16 *)(*(u8 **)(actor + 0x31C) + 0x66) = 500;
        }
        func_15190770(&packet, 0, record[0xC], record[1]);
    }
}

void func_151AB920(s32 arg0, s32 arg1) {
}

/* Snapshot actor fields, then copy the packet if allocation succeeds. */
void func_151AB930(u8 *actor) {
    extern f32 D_800A9014;
    extern u8 func_151D8E20(void);
    extern void *func_151491F4(s16, s8, s8, u8, u8, s32, u8, s32);
    extern void *memcpy(void *, const void *, u32);
    u8 *created;
    struct {
        u8 *actor;
        u8 slot;
        u32 value;
        f32 time, scale, lifetime;
        u8 selector;
    } packet;

    packet.actor = actor;
    packet.slot = actor[0x3B];
    packet.value = *(u16 *)(actor + 0x84);
    packet.time = 0.0f;
    packet.scale = D_800A9014;
    packet.lifetime = 3.0f;
    packet.selector = func_151D8E20();
    created = func_151491F4(0x3C, -1, 0xE, 1, 9, 0x1C, 0xFF, 0);
    if (created != NULL) {
        memcpy(created + 0x28, &packet, 0x1C);
    }
}

typedef struct {
    u8 *actor;
    u8 identity;
    u8 padding5[3];
    u32 value;
    f32 time, rateBase, rateRange;
    u8 selector;
    u8 padding19[3];
} ActorAccumulator151AB9C8;
extern f32 D_800BE9A4, D_800A9018, D_800A901C;
void *func_151D9014(void *, f32 *, u8, f32, s16, u8, f32, u8,
                  f32, f32, u8, s32, u8, u8, u8, s32);

/* Emit accumulated actor particles while the captured actor snapshot is valid. */
void func_151AB9C8(u8 *record) {
    s8 invalid;
    HeightResult71820 surface;
    f32 position[3];
    f32 velocity[3];
    ActorAccumulator151AB9C8 *state;
    s16 yaw;
    s16 pitch;
    f32 pitchValue;
    f32 pitchQuarter;
    f32 yawValue;
    f32 yawQuarter;
    f32 speed;
    f32 sample;
    f32 bias;
    u32 lifetime;
    u32 opacity;

    invalid = 0;
    state = (ActorAccumulator151AB9C8 *)(record + 0x28);
    if (*(u32 *)state->actor == 0) {
        invalid = 1;
    } else if (state->identity != state->actor[0x3B]) {
        invalid = 1;
    } else if (state->value != *(u16 *)(state->actor + 0x84)) {
        invalid = 1;
    }
    if (invalid == 0) {
        state = (ActorAccumulator151AB9C8 *)(record + 0x28);
        sample = func_150ADA68();
        state->time = state->time + (state->rateBase + sample * state->rateRange) * D_800BE9A4;
        if (state->time > 1.0f) {
            func_1504715C(&surface, (HeightActor71820 *)state->actor);
            do {
                yaw = (u32)func_150ADA20() & 255;
                pitch = (u32)func_150ADA20() % 46u - 63;
                pitchValue = func_151423D8((u8)pitch);
                pitchQuarter = func_151423D8((u8)(pitch - 64));
                yawValue = func_151423D8((u8)yaw);
                yawQuarter = func_151423D8((u8)(yaw - 64));
                sample = func_150ADA68();
                position[0] = *(f32 *)(state->actor + 0x14) + (30.0f * pitchValue) * yawQuarter;
                position[1] = *(f32 *)(state->actor + 0x18) - 75.0f * pitchQuarter;
                position[2] = *(f32 *)(state->actor + 0x1C) + (30.0f * pitchValue) * yawValue;
                speed = (sample * D_800A9018 + 500.0f) * D_800A901C;
                velocity[0] = (speed * pitchValue) * yawQuarter;
                velocity[1] = -speed * pitchQuarter;
                velocity[2] = (speed * pitchValue) * yawValue;
                bias = func_150ADA68();
                lifetime = (u32)func_150ADA20();
                opacity = (u32)func_150ADA20();
                sample = func_150ADA68();
                lifetime = lifetime % 26u + 32;
                opacity = opacity % 101u + 100;
                func_151D9014(position, velocity, state->selector,
                              bias * 0.5f + -1.0f, lifetime,
                              opacity, sample * 34.0f + 52.0f,
                              1, 1.0f, 1.0f, 1, (s32)&surface, 1, 0,
                              record[0x0C], record[1]);
                state->time -= 1.0f;
            } while (state->time > 1.0f);
        }
    }
    if (invalid != 0) {
        *(s16 *)(record + 0x0E) = -1;
    }
}

/* Retarget the payload owner link or release its matching actor. */
void func_151ABD54(struct260 *owner, s32 eventAddress, u8 command) {
    PayloadOwnerLink *link = (PayloadOwnerLink *)((u8 *)owner + 0x28);
    PayloadOwnerLinkEvent *event = (PayloadOwnerLinkEvent *)eventAddress;

    if (command == 0) {
        if (event->before == link->owner || link->identity == ((u8 *)event)[4]) {
            func_1516972C((struct102 *)owner);
        }
    } else if (command == 0x2D) {
        if (link->owner == event->before) {
            link->owner = event->after;
            link->identity = event->after_identity;
        } else if (link->owner == event->after) {
            link->owner = event->before;
            link->identity = event->before_identity;
        }
    }
}

void func_151ABE00(u8 *arg0) {
    struct {
        u8 *target;
        u8 code;
    } rec;

    rec.target = arg0;
    rec.code = *(arg0 + 0x3B);
    func_1516944C(0x20, &rec, 0xC);
}
