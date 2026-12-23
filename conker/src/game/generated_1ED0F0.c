#include <ultra64.h>
#include "structs.h"

void func_151D5334(u8 *arg0, f32 arg1, f32 arg2, f32 arg3, s32 arg4, s32 arg5, s32 arg6);
void func_151D5404(u8 *arg0, f32 arg1, f32 arg2, f32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7);

extern u8 D_800AA954[];
extern f32 D_800AA958[][3];

s32 func_150ADA20(void);
void func_150E83AC(u8 *position, s16 id, u8 slot, s32 context);

/* Same point-emitter layout used by func_150D728C. */
typedef struct {
    s32 kind, count;
    struct17 position;
    f32 f14, f18, f1C, f20, f24, f28;
    s32 f2C, f30;
    f32 f34, f38, f3C, f40;
    s16 f44, f46, f48, f4A, f4C, f4E;
    s8 f50;
    u8 retained51[3];
} EmitterBody151BFC40;
typedef struct {
    struct17 direction;
    f32 radius;
    EmitterBody151BFC40 body;
} PointEmitter151BFC40;

extern s32 D_80082FA0;
extern s8 D_8008FD8C;
extern f32 D_800AA97C, D_800AA980, D_800AA984, D_800AA988, D_800AA98C;

/* Initialize the emitter preset without overwriting the caller's position. */
void func_151BFC40(EmitterBody151BFC40 *body, f32 *radius) {
    body->kind = 3;
    body->count = 4 >> (D_80082FA0 >= 2 ? 1 : 0);
    *radius = 494.0f;
    body->f14 = D_800AA97C;
    body->f18 = D_800AA980;
    body->f1C = 45.0f;
    body->f20 = 53.0f;
    body->f24 = 203.0f;
    body->f28 = 414.0f;
    body->f2C = 7;
    body->f30 = 3 >> (D_80082FA0 >= 2 || D_8008FD8C >= 8 ? 1 : 0);
    body->f34 = 15.0f;
    body->f38 = D_800AA984;
    body->f3C = D_800AA988;
    body->f40 = D_800AA98C;
    body->f44 = 25;
    body->f46 = 15;
    body->f48 = 100;
    body->f4A = 100;
    body->f4C = 12;
    body->f4E = 20;
    if (D_80082FA0 >= 2 || D_8008FD8C >= 8) {
        body->f50 = -1;
    } else {
        body->f50 = 0;
    }
}

void func_1514FB98(PointEmitter151BFC40 *, u8, s32);
void func_151C0418(struct17 *, u8, s32);
void func_151C04F8(u8 *, u8, s32);
void func_151C05A4(u8 *, u8, s32);
void func_151C05F0(u8 *, u8, s32);

/* Submit the four point effects before building the optional reverse emitter. */
void func_151BFDA0(struct17 *point, struct17 *direction, u8 emit, u8 slot, s32 context) {
    PointEmitter151BFC40 emitter;

    func_151C0418(point, slot, context);
    func_151C04F8((u8 *)point, slot, context);
    func_151C05A4((u8 *)point, slot, context);
    func_151C05F0((u8 *)point, slot, context);
    if (emit) {
        emitter.direction.unk0 = -direction->unk0;
        emitter.direction.unk4 = -direction->unk4;
        emitter.direction.unk8 = -direction->unk8;
        func_151BFC40(&emitter.body, &emitter.radius);
        emitter.body.position = *point;
        func_1514FB98(&emitter, slot, context);
    }
}

typedef struct { s16 values[9]; } Triangle151BFE84;
typedef struct {
    struct17 direction;
    Triangle151BFE84 triangle;
    f32 radius;
    EmitterBody151BFC40 body;
} OrientedEmitter151BFE84;

s32 func_15144E80(s16 *, f32 *, f32 *, f32 *);
void func_1514FBFC(OrientedEmitter151BFE84 *, u8, s32);
void func_151C0644(u8 *, u8, s32);
void func_151C0360(s16 *, struct17 *, u8, s32);

/* A downward-facing surface gets an extra effect before the oriented emitter. */
void func_151BFE84(Triangle151BFE84 *triangle, struct17 *point, struct17 *direction,
                   u8 emit, u8 slot, s32 context) {
    struct17 right, up, normal;

    /* Take both addresses once so IDO reloads the trailing arguments from the stack. */
    func_151C0418(point, (&slot)[0], (&context)[0]);
    func_151C04F8((u8 *)point, slot, context);
    func_151C05A4((u8 *)point, slot, context);
    func_151C05F0((u8 *)point, slot, context);
    if (triangle != NULL && emit) {
        if (func_15144E80(triangle->values, &right.unk0, &up.unk0, &normal.unk0) && normal.unk4 < 0.0f) {
            func_151C0644((u8 *)point, slot, context);
        }
    }
    if (triangle != NULL && emit) {
        func_151C0360(triangle->values, point, slot, context);
    }
    if (emit) {
        if (triangle != NULL) {
            OrientedEmitter151BFE84 emitter;

            emitter.direction.unk0 = -direction->unk0;
            emitter.direction.unk4 = -direction->unk4;
            emitter.direction.unk8 = -direction->unk8;
            emitter.triangle = *triangle;
            emitter.body.position = *point;
            func_151BFC40(&emitter.body, &emitter.radius);
            func_1514FBFC(&emitter, slot, context);
        } else {
            PointEmitter151BFC40 emitter;

            emitter.direction.unk0 = -direction->unk0;
            emitter.direction.unk4 = -direction->unk4;
            emitter.direction.unk8 = -direction->unk8;
            func_151BFC40(&emitter.body, &emitter.radius);
            emitter.body.position = *point;
            func_1514FB98(&emitter, slot, context);
        }
    }
}

typedef struct {
    s16 f00, f02, f04, f06;
    EmitterBody151BFC40 body;
} WorldEmitter151C0098;

typedef struct HeightActor71820 HeightActor71820;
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

extern f32 D_800AA990, D_800AA994, D_800AA998;
void func_1514FCE8(WorldEmitter151C0098 *, u8, s32);
void func_1504715C(HeightResult71820 *, HeightActor71820 *);
s32 func_15046C80(f32 *, u16, f32, HeightResult71820 *);

/* Submit the world emitter and project its secondary impact onto the ground. */
void func_151C0098(struct17 *point, HeightActor71820 *actor, u8 emit, u8 slot, s32 context) {
    WorldEmitter151C0098 emitter;
    f32 probe[3];
    HeightResult71820 ground;
    struct17 hit;

    func_151C0418(point, slot, context);
    func_151C04F8((u8 *)point, slot, context);
    func_151C05A4((u8 *)point, slot, context);
    func_151C05F0((u8 *)point, slot, context);
    if (emit) {
        emitter.f00 = 0;
        emitter.f02 = 255;
        emitter.f04 = -64;
        emitter.f06 = 71;
        emitter.body.kind = 6;
        emitter.body.count = 4;
        emitter.body.position = *point;
        emitter.body.f14 = 23.0f;
        emitter.body.f18 = 30.0f;
        emitter.body.f1C = 45.0f;
        emitter.body.f20 = 53.0f;
        emitter.body.f24 = 203.0f;
        emitter.body.f28 = 414.0f;
        emitter.body.f2C = 7;
        emitter.body.f30 = 3;
        emitter.body.f34 = 15.0f;
        emitter.body.f38 = D_800AA990;
        emitter.body.f3C = D_800AA994;
        emitter.body.f40 = D_800AA998;
        emitter.body.f44 = 25;
        emitter.body.f46 = 15;
        emitter.body.f48 = 100;
        emitter.body.f4A = 100;
        emitter.body.f4C = 12;
        emitter.body.f4E = 20;
        emitter.body.f50 = 0;
        func_1514FCE8(&emitter, slot, context);
    }
    if (emit && actor != NULL) {
        probe[0] = point->unk0;
        probe[1] = point->unk4 + 100.0f;
        probe[2] = point->unk8;
        func_1504715C(&ground, actor);
        if (func_15046C80(probe, 0, point->unk4 - 1000.0f, &ground)) {
            hit.unk0 = probe[0];
            hit.unk4 = ground.height;
            hit.unk8 = probe[2];
            func_151C0360(ground.vertices, &hit, slot, context);
            func_151C0644((u8 *)point, slot, context);
        }
    }
}

s32 func_151C02E4(s32 arg0, s32 arg1, s32 arg2, s32 *arg3) {
    u8 i = 0;

    if (arg2 > 0) {
        do {
            if (arg0 == arg3[i]) {
                return 0;
            }
            i++;
        } while (i < arg2);
    }
    if (arg0 == arg1) {
        return 0;
    }
    if (*(s32 *) arg0 == 0) {
        return 0;
    }
    if (*(u8 *) (arg0 + 4) == 0xFF) {
        return 0;
    }
    return 1;
}

f32 func_150ADA68(void);
void func_150E7FEC(f32, u8, s16 *, void *, s16, u8, u8, u8, u8, u8, u8, s32);
struct225 *func_151602C0(Header *, Header2 *, s32, s32, s32, s32, u8, u8, s32, u8, s32);

/* Retail ignores the incoming context and submits zero for this effect. */
void func_151C0360(s16 *origin, struct17 *direction, u8 slot, s32 context) {
    u32 variation;
    u32 shade;
    f32 sample = func_150ADA68();

    shade = (u32)func_150ADA20();
    variation = (u32)func_150ADA20();
    func_150E7FEC(sample * 75.0f + 75.0f, shade % 56 + 200, origin, direction,
                  variation % 205 + 299, 1, 1, 0, 0, 0, slot, 0);
}

/* Truncate the point between the two random draws. */
void func_151C0418(struct17 *point, u8 slot, s32 context) {
    Header header;
    Header2 position;

    header.unk0 = 3;
    header.unk1 = -1;
    header.unk2 = (u32)func_150ADA20() % 11 + 20;
    header.unk4 = 0;
    position.unk0 = point->unk0;
    position.unk4 = point->unk4;
    position.unk8 = point->unk8;
    func_151602C0(&header, &position, (u32)func_150ADA20() % 121 + 60,
                  255, 255, 255, 255, 0, 0, slot, context);
}

void *func_151541B8(u8 *position, f32 size, f32 scale, f32 intensity, f32 offset, u8 slot, s32 context);

/* Keep the size draw ahead of the unsigned intensity draw. */
void func_151C04F8(u8 *position, u8 slot, s32 context) {
    u32 draw;
    f32 sample = func_150ADA68();

    draw = (u32)func_150ADA20();

    func_151541B8(position, sample * 4.0f + 14.0f, 1.182089925f,
                  (f32)(draw % 56 + 200), 0.0f, slot, context);
}

/* Submit the five-count point effect with the supplied slot and context. */
void func_151C05A4(u8 *position, u8 slot, s32 context) {
    func_151D5334(position, 800.0f, 2000.0f, 0.0005f, 5, slot, context);
}

/* Use the paired 15/20 preset with the same distance parameters. */
void func_151C05F0(u8 *position, u8 slot, s32 context) {
    func_151D5404(position, 800.0f, 2000.0f, 0.0005f, 15, 20, slot, context);
}

/* Use the unsigned draw to select an ID in the inclusive range 120..181. */
void func_151C0644(u8 *position, u8 slot, s32 context) {
    func_150E83AC(position, (s16)((u32)func_150ADA20() % 62 + 120), slot, context);
}

#pragma GLOBAL_ASM("asm/nonmatchings/generated_1ED0F0/func_151C0698.s")

/* Track the source coordinates while the positional sound is active. */
s32 func_151C110C(struct15 *record, s32 *value, s32 *volume, s32 *pan,
                 s32 *cents, s32 *fx, u16 *soundId) {
    u8 *source = (u8 *)record->unk18;

    if (source != NULL && *volume != 0) {
        *(s16 *)((u8 *)record + 2) = (s32)*(f32 *)(source + 0x38);
        *(s16 *)((u8 *)record + 4) = (s32)*(f32 *)(source + 0x3C);
        *(s16 *)((u8 *)record + 6) = (s32)*(f32 *)(source + 0x40);
        return 0;
    }
    *soundId = 0;
    return 0;
}

typedef struct {
    u8 pad[0x4F];
    u8 flags;
} TraceSurface151C1D5C;

typedef struct {
    s32 field0;
    f32 distance;
    struct17 hit;
    struct17 hit2, hit3;
    struct17 start;
    struct17 direction;
    Triangle151BFE84 triangle;
    s16 field56;
    u8 field58, collided, field5A, pad5B;
    TraceSurface151C1D5C *surface;
    u32 metadata;
} Trace151C1D5C;

typedef struct {
    f32 height;
    Triangle151BFE84 triangle;
    s16 pad16;
    u32 metadata;
    u8 flags, state;
    u16 pad1E;
    TraceSurface151C1D5C *surface;
} TraceCrossing151C1D5C;

void func_15081690(u8 *, f32, f32, f32, f32, f32, f32, Trace151C1D5C *, f32, s32, s32, s32, s32, s32, s32);

typedef struct {
    Trace151C1D5C trace;
    f32 remaining, speed;
    u8 *owner;
    u8 filter[0x10];
    u8 *attachment;
    u8 *follower;
    u8 pad88[0xA];
    u8 mode, pad93;
    f32 timer;
    struct17 effectPosition;
    u8 effectData[0x24];
    u8 flags, padC9[3];
    s32 context;
} Projectile151C1180;

extern f32 D_800BE9A4;
extern s32 (*D_800E0930)(f32 *, f32 *, f32 *);
void func_15055A2C(s32, f32, f32, f32, s32);
void func_151C1654(struct17 *, struct17 *, void *, u8, struct17 *);
void func_151ABE40(f32 *, void *, s32, u8, s32);

typedef struct {
    u8 pad[0x38];
    struct17 position;
    struct17 velocity;
} ProjectileMotion151C1180;

#define PROJECTILE_MOTION (*(ProjectileMotion151C1180 *)actor)

/* Test the swept segment before advancing the projectile and its attachments. */
s32 func_151C1180(u8 *actor) {
    Projectile151C1180 *state = (Projectile151C1180 *)(actor + 0x170);
    f32 length;
    struct17 delta;
    struct17 point;
    Trace151C1D5C result;
    u8 *attachment;

    if (state->remaining < D_800BE9A4) {
        length = state->speed * state->remaining;
    } else {
        length = state->speed * D_800BE9A4;
    }
    delta.unk0 = state->trace.direction.unk0 * length;
    delta.unk4 = state->trace.direction.unk4 * length;
    delta.unk8 = state->trace.direction.unk8 * length;
    if (D_800E0930 != NULL && D_800E0930(&PROJECTILE_MOTION.position.unk0, &delta.unk0, &point.unk0)) {
        func_15055A2C(0, point.unk0, point.unk4, point.unk8, 0);
        func_151C1654(&point, &state->trace.direction, state->owner, state->mode, NULL);
        func_151BFDA0(&point, &state->trace.direction, !(state->flags & 1), actor[0xC], actor[1]);
        return 0;
    }
    if (length) {
        func_15081690(state->owner, PROJECTILE_MOTION.position.unk0, PROJECTILE_MOTION.position.unk4,
                      PROJECTILE_MOTION.position.unk8,
                      delta.unk0, delta.unk4, delta.unk8, &result, length, 1, 0, 1, 3,
                      (s32)state->filter, state->context);
        if (result.collided >= 2) {
            func_15055A2C(1, result.hit.unk0, result.hit.unk4, result.hit.unk8, 0);
            func_151C1654(&result.hit, &state->trace.direction, state->owner, state->mode, NULL);
            func_151C0098(&result.hit, (HeightActor71820 *)result.field0, !(state->flags & 1), actor[0xC], actor[1]);
            return 0;
        }
    }
    PROJECTILE_MOTION.position.unk0 += PROJECTILE_MOTION.velocity.unk0 * D_800BE9A4;
    PROJECTILE_MOTION.position.unk4 += PROJECTILE_MOTION.velocity.unk4 * D_800BE9A4;
    PROJECTILE_MOTION.position.unk8 += PROJECTILE_MOTION.velocity.unk8 * D_800BE9A4;
    if ((state->flags & 1) && state->timer > 0.0f) {
        state->timer -= D_800BE9A4;
        if (state->timer <= 0.0f) {
            func_151ABE40(&state->effectPosition.unk0, state->effectData, 2, actor[0xC], actor[1]);
        }
    }
    state->remaining -= D_800BE9A4;
    if (state->remaining <= 0.0f) {
        if (state->trace.collided == 1) {
            func_15055A2C(0, state->trace.hit.unk0, state->trace.hit.unk4, state->trace.hit.unk8, 0);
            func_151C1654(&state->trace.hit, &state->trace.direction, state->owner, state->mode,
                          (struct17 *)&state->trace.triangle);
            func_151BFE84(&state->trace.triangle, &state->trace.hit, &PROJECTILE_MOTION.velocity,
                          !(state->flags & 1), actor[0xC], actor[1]);
        }
        return 0;
    }
    attachment = state->attachment;
    if (attachment != NULL) {
        *(s16 *)(*(u8 **)(attachment + 0x14) + 0xE) = (s32)PROJECTILE_MOTION.position.unk0;
        *(s16 *)(*(u8 **)(attachment + 0x14) + 0x10) = (s32)PROJECTILE_MOTION.position.unk4;
        *(s16 *)(*(u8 **)(attachment + 0x14) + 0x12) = (s32)PROJECTILE_MOTION.position.unk8;
    }
    if (state->follower != NULL) {
        *(struct17 *)(state->follower + 0x40) = PROJECTILE_MOTION.position;
    }
    return 1;
}

#undef PROJECTILE_MOTION

typedef struct {
    u8 pad0[0x80];
    struct102 *first;
    struct102 *second;
    u8 *link;
    struct102 *last;
} EffectLinks151C1570;

void func_1516972C(struct102 *);
void func_1000FD38(s32, s32, s32);

/* A cleanup call can change the next link. Read each just before use. */
void func_151C1570(u8 *actor) {
    EffectLinks151C1570 *links = (EffectLinks151C1570 *)(actor + 0x170);
    s32 *field;

    if (links->first != NULL) {
        func_1516972C(links->first);
    }
    if (links->second != NULL) {
        func_1516972C(links->second);
    }
    if (links->link != NULL) {
        field = (s32 *)(links->link + 0x110);
        *field = 0;
    }
    if (links->last != NULL) {
        func_1516972C(links->last);
    }
    func_1000FD38((s32)func_151C110C, (s32)actor, 0);
}

s32 func_151C15FC(s32 arg0) {
    func_151C1570((u8 *)arg0);
    func_15132570(arg0);
}

s32 func_151C1628(s32 arg0) {
    func_151C1570((u8 *)arg0);
    func_1513259C(arg0);
}

extern s32 D_800E0934;
void func_151D42E8(struct17 *, struct17 *, void *, struct17 *, s32);
void func_151D40D4(struct17 *, struct17 *, void *, void *, struct17 *, s32, s32, s32);

/* Notify the optional position callback before selecting the impact effect. */
void func_151C1654(struct17 *point, struct17 *direction, void *source, u8 mode, struct17 *extra) {
    void (*notify)(s32, s32, s32) = (void (*)(s32, s32, s32))D_800E0934;

    if (notify != NULL) {
        notify(point->unk0, point->unk4, point->unk8);
    }
    switch (mode) {
        case 1:
            func_151D42E8(point, direction, source, extra, 0x24);
            break;
        case 2:
            func_151D42E8(point, direction, source, extra, 0x25);
            break;
        case 3:
            func_151D40D4(point, direction, source, NULL, extra, 0x16, 0x26, 0);
            break;
        case 0:
        default:
            func_151D40D4(point, direction, source, NULL, extra, 0x16, 0x15, 0);
            break;
    }
}

void func_15143134(f32 *point, f32 *output, u8 *matrix);

/* Transform the local point with the matrix selected for this actor ID. */
void func_151C1798(struct127 *actor, f32 *output) {
    s32 index;

    switch (actor->id) {
        case 0x77:
            index = 1;
            break;
        case 0x28:
            index = 2;
            break;
        default:
            index = 0;
            break;
    }
    func_15143134(D_800AA958[index], output, (u8 *)actor->unk1D4 + D_800AA954[index] * 64);
}

void func_151C1814(u8 *arg0, s32 *arg1, u8 arg2) {
    u8 *temp_v0 = arg0 + 0x170;

    if (arg2 == 0x2D) {
        s32 temp_v1 = arg1[0];
        s32 temp_a2 = *(s32 *) (temp_v0 + 0x6C);

        if (temp_v1 == temp_a2) {
            *(s32 *) (temp_v0 + 0x6C) = arg1[1];
        } else if ((u32) arg1[1] - (u32) temp_a2 == 0) {
            *(s32 *) (temp_v0 + 0x6C) = temp_v1;
        }
    }
}

/* Shorter preset with independent header and submission draws. */
void func_151C1860(struct17 *point, u8 slot, s32 context) {
    Header header;
    Header2 position;

    header.unk0 = 3;
    header.unk1 = -1;
    header.unk2 = (u32)func_150ADA20() % 5 + 5;
    header.unk4 = 0;
    position.unk0 = point->unk0;
    position.unk4 = point->unk4;
    position.unk8 = point->unk8;
    func_151602C0(&header, &position, (u32)func_150ADA20() % 11 + 5,
                  255, 255, 255, 255, 0, 0, slot, context);
}

/* Filter 3 passes a count followed by excluded actor addresses. */
s32 func_151C1940(u8 *actor, s32 owner, s32 context) {
    s32 *excluded = (s32 *)context;

    return func_151C02E4((s32)actor, owner, excluded[0], &excluded[1]);
}

void func_151C1D5C(u8 *owner, struct17 *start, struct17 *direction, Trace151C1D5C *trace,
                   f32 radius, s32 arg5, s32 arg6, s32 arg7, s8 arg8, s32 arg9,
                   struct17 *crossing, f32 *distance, TraceCrossing151C1D5C *ground, s32 arg13);
s32 func_15145128(struct17 *, struct17 *, f32 *, f32 *);
extern f32 D_800AA9C0;

/* Retry from the requested origin, then extend a miss to the maximum distance. */
s32 func_151C196C(Trace151C1D5C *trace, struct17 *origin, struct17 *direction,
                   struct17 *altStart, struct17 *altDirection, u8 *owner, s32 arg6,
                   struct17 *crossing, f32 *distance, TraceCrossing151C1D5C *ground, s32 arg10) {
    u8 retry = 1;
    u8 found = 0;

    if (altStart != NULL && altDirection != NULL) {
        trace->start = *altStart;
        trace->direction = *altDirection;
        func_151C1D5C(owner, &trace->start, &trace->direction, trace, 0.0f, 0, 0, 1, 3, arg6,
                      crossing, distance, ground, arg10);
        if (!trace->collided) {
            if (origin->unk0 != trace->start.unk0 || origin->unk4 != trace->start.unk4 || origin->unk8 != trace->start.unk8) {
                trace->start = *origin;
                trace->direction = *altDirection;
            } else {
                retry = 0;
            }
        } else if (origin->unk0 != trace->start.unk0 || origin->unk4 != trace->start.unk4 || origin->unk8 != trace->start.unk8) {
            trace->start = *origin;
            trace->direction.unk0 = trace->hit.unk0 - origin->unk0;
            trace->direction.unk4 = trace->hit.unk4 - origin->unk4;
            trace->direction.unk8 = trace->hit.unk8 - origin->unk8;
            if (!func_15145128(&trace->direction, &trace->direction, &trace->distance, NULL)) {
                return 0;
            }
        }
    } else {
        trace->start = *origin;
        trace->direction = *direction;
    }
    if (retry) {
        func_151C1D5C(owner, &trace->start, &trace->direction, trace, 0.0f, 0, 1, 1, 3, arg6,
                      crossing, distance, ground, arg10);
        if (trace->collided) {
            found = 1;
        }
    }
    if (!found) {
        struct17 *dir;
        f32 limit = D_800AA9C0;

        trace->field0 = 0;
        trace->distance = limit;
        trace->start = *origin;
        dir = altDirection != NULL ? altDirection : direction;
        trace->direction = *dir;
        trace->hit.unk0 = trace->start.unk0 + trace->direction.unk0 * limit;
        trace->hit.unk4 = trace->start.unk4 + trace->direction.unk4 * limit;
        trace->hit.unk8 = trace->start.unk8 + trace->direction.unk8 * limit;
        trace->hit2 = trace->hit;
        trace->hit3 = trace->hit;
        trace->field56 = 0;
        trace->field58 = 0;
        trace->collided = 0;
        trace->field5A = 0;
        trace->surface = NULL;
        trace->metadata = 0;
    }
    return 1;
}

/* Continue the trace past flagged surfaces and retain the last crossing. */
void func_151C1D5C(u8 *owner, struct17 *start, struct17 *direction, Trace151C1D5C *trace,
                   f32 radius, s32 arg5, s32 arg6, s32 arg7, s8 arg8, s32 arg9,
                   struct17 *crossing, f32 *distance, TraceCrossing151C1D5C *ground, s32 arg13) {
    s32 again;
    struct17 current;
    f32 total = 0.0f;
    TraceSurface151C1D5C *surface;

    *distance = 0.0f;
    current = *start;
    do {
        func_15081690(owner, current.unk0, current.unk4, current.unk8,
                      direction->unk0, direction->unk4, direction->unk8, trace, radius, arg5, arg6, arg7, arg8, arg9, arg13);
        total += trace->distance;
        if (trace->surface != NULL) {
            surface = trace->surface;
            if ((surface->flags & 0x60) == 0x40) {
                again = 1;
                current.unk0 = trace->hit.unk0 + trace->direction.unk0 * 0.1f;
                current.unk4 = trace->hit.unk4 + trace->direction.unk4 * 0.1f;
                current.unk8 = trace->hit.unk8 + trace->direction.unk8 * 0.1f;
                *crossing = trace->hit;
                *distance = total;
                ground->height = trace->hit.unk4;
                ground->triangle = trace->triangle;
                ground->metadata = trace->metadata;
                ground->flags = 7;
                ground->state = 3;
                ground->surface = surface;
                total += 0.1f;
            } else {
                again = 0;
            }
        } else {
            again = 0;
        }
    } while (again);
    trace->start = *start;
    trace->distance = total;
}

typedef struct {
    u8 kind;
    u8 pad1;
    s16 duration;
    u8 count;
    u8 playerMask;
    s8 index;
    u8 pad7;
} CameraPacket151C1FB8;

u8 *func_151D8868(u8 *owner, s32 payloadBytes, u8 slot, s32 context);

/* Address the event to the player associated with the actor's camera. */
void func_151C1FB8(struct127 *actor) {
    CameraPacket151C1FB8 packet;

    if (actor->camera != NULL) {
        packet.kind = 1;
        packet.duration = (u32)func_150ADA20() % 8 + 13;
#if defined(__sgi) && !defined(__GNUC__)
        packet.playerMask = 1U << actor->camera->unk23D;
#else
        /* MIPS sllv masks the shift count. The receiver copies all eight bytes. */
        packet.playerMask = 1U << (actor->camera->unk23D & 31);
        packet.pad1 = packet.pad7 = 0;
#endif
        packet.count = (u32)func_150ADA20() % 3 + 6;
        packet.index = -1;
        func_151D8868((u8 *)&packet, 0, 255, 1);
    }
}
