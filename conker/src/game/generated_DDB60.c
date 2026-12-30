#include <ultra64.h>
#include "structs.h"

/* Impact effects and edge sampling from asm/DDB60.s. */

void func_150B0C58(u8 *arg0, u8 arg1, s32 arg2);
void *func_15149130(s16 arg0, s8 arg1, s8 arg2, s8 arg3, u8 arg4,
                    u8 arg5, s32 arg6, u8 arg7, s32 arg8);

typedef struct {
    u8 *owner;
    u8 owner_id;
    u8 pad5[3];
    f32 value;
} OwnerPayload;

typedef struct {
    struct17 point;
    f32 timeBase, timeRange, scaleBase, scaleRange, radiusBase, radiusRange;
    s16 countBase, countRange, requestSelectorBase, requestSelectorRange, durationBase, durationRange, modeBase, modeRange;
    u8 selector, pad[3];
    f32 chance;
    s16 first, second;
    s32 request;
} ImpactTrail;
typedef struct {
    s32 count, countRange;
    struct17 position;
    s16 angle, angleRange, pitch, pitchRange;
    f32 speed, speedRange, vertical, verticalRange;
    s16 lifetime, lifetimeRange;
    f32 scale, scaleRange, spread, alternateChance;
    u8 identity;
} ExtendedPointConfiguration161520;
typedef struct {
    s32 count, countRange;
    struct17 position;
    s16 angle, angleRange, pitch, pitchRange;
    f32 speed, speedRange, vertical, verticalRange;
    s16 lifetime, lifetimeRange;
    f32 scale, scaleRange, spread;
} BurstConfiguration15152190;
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
void func_1504715C(HeightResult71820 *, HeightActor71820 *);
/* The retail call passes the surface in a2 and a byte in a3. Other
 * callers declare the same two arguments as full 32-bit words. */
#if defined(__sgi) && !defined(__GNUC__)
void func_15153F18(void *, void *, HeightResult71820 *, u8, s32);
#define TRAIL_SURFACE_150B06B0(p) (p)
#else
#include "game/angular_trail.h"
#define TRAIL_SURFACE_150B06B0(p) ((s32)(p))
#endif
s16 func_15143E24(struct127 *);
void func_151C329C(struct17 *, u8, s32);
void func_15152190(BurstConfiguration15152190 *, s32 *, f32 *, s32, f32, u8, u8, s32);
extern s32 D_8009F810[], D_8009F818[];
extern f32 D_8009F814[], D_8009F81C[];
extern const f32 D_8009F820, D_8009F824, D_8009F828, D_8009F82C;
extern const f32 D_8009F830, D_8009F834, D_8009F838, D_8009F83C;
extern const f32 D_8009F840, D_8009F844, D_8009F848, D_8009F84C;
extern const f32 D_8009F850, D_8009F854, D_8009F858, D_8009F85C;

/* Emit an impact burst. The alternate actor type uses a raised point instead of trails. */
void func_150B06B0(u8 *actor, struct127 *direction, u8 channel, s32 context) {
    struct17 origin;
    s8 angle;
    HeightResult71820 surface;
    struct17 point;
    BurstConfiguration15152190 raised;
    BurstConfiguration15152190 normal;

    origin.unk0 = *(f32 *)(actor + 0x14);
    origin.unk4 = *(f32 *)(actor + 0x18);
    origin.unk8 = *(f32 *)(actor + 0x1C);
    angle = func_15143E24(direction) + 64;
    func_1504715C(&surface, (HeightActor71820 *)actor);
    if (actor[4] == 0xA6) {
        point.unk0 = origin.unk0;
        point.unk4 = origin.unk4 + 50.0f;
        point.unk8 = origin.unk8;
        func_151C329C(&point, channel, context);
        raised.count = 10;
        raised.countRange = 10;
        raised.position = origin;
        raised.angle = angle - 40;
        raised.angleRange = 80;
        raised.pitch = -45;
        raised.pitchRange = 26;
        raised.speed = 7.0f;
        raised.speedRange = 17.0f;
        raised.vertical = D_8009F820;
        raised.verticalRange = D_8009F824;
        raised.lifetime = 25;
        raised.lifetimeRange = 25;
        raised.scale = D_8009F828;
        raised.scaleRange = D_8009F82C;
        raised.spread = D_8009F830;
        func_15152190(&raised, D_8009F810, D_8009F814, 1, 0.0f, 0, channel, context);
    } else {
        normal.count = 10;
        normal.countRange = 10;
        normal.position = origin;
        normal.angle = angle - 40;
        normal.angleRange = 80;
        normal.pitch = -21;
        normal.pitchRange = 13;
        normal.speed = 7.0f;
        normal.speedRange = 17.0f;
        normal.vertical = D_8009F834;
        normal.verticalRange = D_8009F838;
        normal.lifetime = 25;
        normal.lifetimeRange = 25;
        normal.scale = D_8009F83C;
        normal.scaleRange = D_8009F840;
        normal.spread = D_8009F844;
        func_15152190(&normal, D_8009F818, D_8009F81C, 1, 0.0f, 0, channel, context);

        /* Reuse the surface and position for both trail selectors. */
        {
            ImpactTrail trail;
            s16 angles[4];

            trail.point = origin;
            trail.timeBase = D_8009F848;
            trail.timeRange = D_8009F84C;
            trail.scaleBase = D_8009F850;
            trail.scaleRange = D_8009F854;
            trail.radiusBase = D_8009F858;
            trail.radiusRange = D_8009F85C;
            trail.countBase = 7;
            trail.countRange = 3;
            angles[0] = angle - 60;
            angles[1] = 120;
            angles[2] = -30;
            angles[3] = 16;
            trail.requestSelectorBase = 3;
            trail.requestSelectorRange = 2;
            trail.durationBase = 20;
            trail.durationRange = 20;
            trail.modeBase = 155;
            trail.modeRange = 100;
            trail.first = 16;
            trail.second = 15;
            trail.request = 0;
            trail.chance = 0.5f;
            trail.selector = 0;
            func_15153F18(angles, &trail, TRAIL_SURFACE_150B06B0(&surface), channel, context);
            trail.selector = 1;
            func_15153F18(angles, &trail, TRAIL_SURFACE_150B06B0(&surface), channel, context);
        }
    }
}

f32 func_150ADA68(void);
extern f32 D_8009F870;

/* Sample an oriented edge position and its heading around an owner. */
void func_150B0A60(u8 *owner, u8 *context, f32 *forward, f32 *side,
                   f32 *position, s16 *heading) {
    f32 edge;
    f32 fraction;
    f32 offset;

    *heading = (s32)(*(f32 *)(owner + 0x40) * D_8009F870 - 128.0f);
    edge = func_150ADA68() * 248.0f;
    fraction = func_150ADA68() + -0.5f;
    if (edge < 122.0f) {
        offset = -31.5f;
        position[0] = forward[0] * offset + (side[0] * fraction) * 122.0f;
        position[1] = 0.0f;
        position[2] = forward[1] * offset + (side[1] * fraction) * 122.0f;
    } else {
        edge -= 122.0f;
        {
            f32 sideOffset = 61.0f;

            if (edge < 63.0f) {
                sideOffset = -sideOffset;
                *heading += 64;
            } else {
                *heading -= 64;
            }
            position[0] = (forward[0] * 63.0f) * fraction + side[0] * sideOffset;
            position[1] = 0.0f;
            position[2] = (forward[1] * 63.0f) * fraction + side[1] * sideOffset;
        }
    }
    position[0] += *(f32 *)(owner + 0x14);
    position[1] += *(f32 *)(context + 0x118);
    position[2] += *(f32 *)(owner + 0x1C);
}

void func_150B0C34(s32 arg0) {
    func_150B0C58((u8 *)arg0, 0xFF, 1);
}

void func_150B0C58(u8 *arg0, u8 arg1, s32 arg2) {
    OwnerPayload payload;
    u8 *object;

    payload.owner = arg0;
    payload.owner_id = arg0[0x3B];
    payload.value = 0.0f;

    object = func_15149130(0x12C, -1, 0x58, -1, 0, 0x43,
                           sizeof(payload), arg1, arg2);
    if (object != NULL) {
        memcpy(object + 0x28, &payload, sizeof(payload));
    }
}

void func_150B0CE0(u8 *arg0, s32 arg1, u8 arg2) {
    func_15169850(arg1, arg2, (s32) (arg0 + 0x28), (s32) (arg0 + 0x2C), (s32) arg0);
}

typedef struct { u8 bytes[0x32C]; } EdgePlayer;
extern EdgePlayer D_800CC2D0[];
extern f32 D_8009F860[], D_8009F868[], D_800BE9A4, D_800A5480[];
s32 func_150ADA20(void);
s32 func_1515C0F8(void *, f32 **);
void func_1514373C(f32, f32, f32 *, f32 *);
void func_15143794(s16, s16, f32, f32 *);
void *func_151D9014(void *, f32 *, u8, f32, s16, u8, f32, u8,
                  f32, f32, u8, s32, u8, u8, u8, s32);

/* Emit along the owner's oriented edges above the speed threshold. */
void func_150B0D20(u8 *record) {
    OwnerPayload *state;
    u8 *owner;
    s32 active;
    s16 index;
    f32 bound;
    f32 speed;
    f32 forward[2];
    f32 side[2];
    f32 *motion;
    f32 position[3];
    f32 velocity[3];
    s16 heading;
    s32 angleOrAlpha, life;
    f32 draw, size;
    u8 *context;

    state = (OwnerPayload *)(record + 0x28);
    owner = state->owner;
    if (*(s32 *)owner == 0 || state->owner_id != owner[0x3B]) {
        *(s16 *)(record + 0xE) = -1;
        return;
    }
    index = owner[0x124];
    context = D_800CC2D0[index].bytes;
    active = 0;
    if ((*(u8 **)(context + 0x31C))[0x4F] == 2) {
        bound = *(f32 *)(context + 0x44) * 1.35f;
        speed = *(f32 *)(owner + 0x3C);
        if (speed < bound) {
            speed = bound;
        }
        if (speed > 26.0f) active = 1;
    }
    if (active) {
        draw = func_150ADA68();
        /* IDO folds the jump and keeps the payload base in s4. */
        goto updateAccumulator;
updateAccumulator:
        state->value += (D_8009F860[active] + draw * D_8009F868[active]) * D_800BE9A4;
        /* Retail reloads the accumulator before the first emission. */
        if (state->value > 1.0f) {
            if (!func_1515C0F8(owner, &motion)) motion = D_800A5480;
            func_1514373C(*(f32 *)(owner + 0x40) * 0.01745329238f, 1.0f, &forward[0], &forward[1]);
            side[0] = forward[1];
            side[1] = -forward[0];
            do {
                func_150B0A60(owner, context, forward, side, position, &heading);
                angleOrAlpha = func_150ADA20();
                draw = func_150ADA68();
                func_15143794(heading, angleOrAlpha % 26U - 41, draw * 3.77f + 4.06f, velocity);
                velocity[0] -= motion[0] * 0.9250000715f;
                velocity[2] -= motion[2] * 0.9250000715f;
                draw = func_150ADA68();
                life = func_150ADA20();
                angleOrAlpha = func_150ADA20();
                size = func_150ADA68();
                bound = func_150ADA68();
                func_151D9014(position, velocity, 5, draw * 0.178f + -0.4420000315f,
                              life % 21U + 20, angleOrAlpha % 101U + 155, size * 50.0f + 80.0f,
                              bound < 0.04400000349f, 1.4f, 1.4f, 1, 0, 1, 0, record[12], record[1]);
                state->value -= 1.0f;
            } while (state->value > 1.0f);
        }
    }
}
