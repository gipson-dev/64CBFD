#include <ultra64.h>
#include "functions.h"
#include "variables.h"

typedef struct { f32 x, y, z; } Position161520;
typedef struct {
    s32 count;
    s32 countRange;
    Position161520 position;
    s16 angle;
    s16 angleRange;
    s16 pitch;
    s16 pitchRange;
    f32 speed;
    f32 speedRange;
    f32 vertical;
    f32 verticalRange;
    s16 lifetime;
    s16 lifetimeRange;
    f32 scale;
    f32 scaleRange;
    f32 spread;
} Configuration161520;
extern f32 D_800A4950, D_800A4954, D_800A4958, D_800A495C;
extern s32 D_800A4260;
extern f32 D_800A4264;
void func_15152190(Configuration161520 *, s32 *, f32 *, s32, f32, u8, u8, s32);


typedef struct {
    u8 kind, identity, reserved02[10], priority, reserved0D[3];
    f32 extent, damping, firstExtent, secondExtent;
    u8 reserved20[12];
    f32 timer, mode;
    u8 reserved34[4];
    f32 position[3];
    f32 velocity[3];
    f32 rotationVelocity[3];
    f32 friction;
    u32 flags;
} ReboundEffect161520;
extern f32 D_800A486C, D_800A4870;

/* Generated placeholder declarations. */
s32 func_15134070(u8 *actor);
void func_151347CC(struct102 *record, s32 *request, u8 command);
void func_151349D0(struct102 *);
s32 func_15134CEC();
s32 func_15135BF8(u8 *);
void func_15136404(u8 *, f32, u8, s32);
void *func_15136698(f32, f32, u8, u8, s16, s16 *, Position161520 *, s32, s32, u8, s32);
struct210 *func_15136918(f32, u8, u8, s16, s16, s32, Position161520 *, u8, s32);
void func_15136C3C(u8 *actor, u8 particles, u8 plume, u8 burst, u8 extra, u8 reduced, u8 channel, s32 context);
void func_15136F50(f32 *, f32 *, f32 *, u8, u8, s32);
void func_15137F30(f32 *, f32 *, f32 *, f32 *, f32, void *,
    f32 *, f32 *, f32 *, f32 *, s16 *, u8 *, f32 *);
void func_15138120(struct102 *, s32, u8);
struct ActorEffectSurface;
void func_151382E0(Position161520 *, s32, struct ActorEffectSurface *, u8, s32);
s32 func_151389A8(ReboundEffect161520 *, f32, f32, f32, f32, s32);
void func_15138BC0(struct102 *actor, u8 group, s32 context);
void func_15138C80(u8 *, u8, s32);
void func_1513A24C(Position161520 *, s32 *, f32 *, s32, f32, u8, u8, u8 *, void *, u8, s32);
void func_1513A48C(Position161520 *position, u8 channel, s32 context);
void func_1513A5E0(Position161520 *, u8, s32);

void *func_15134908(void *arg0, s32 arg1, u8 arg2, s32 arg3);
void *func_15134DAC(s32 arg0, s32 arg1);
void func_15135480(struct102 *arg0, s32 *arg1, u8 arg2);
void func_1513555C(struct102 *arg0, s32 *arg1, u8 arg2);
void func_151355B8(struct102 *arg0, s32 *arg1, u8 arg2);
void func_15136A50(s32 arg0, s32 arg1, s32 arg2, s16 arg3, u8 arg4, s32 arg5);
void *func_15167A68(s32 arg0, s32 arg1, s32 arg2, s32 arg3, u8 arg4, u8 arg5);
f32 func_150ADA68(void);
void func_15143134(f32 *, f32 *, u8 *);
void func_100111C8(u16 arg0);
void func_15145EA4(s32 *arg0, s32 *arg1, s32 arg2, s32 arg3);
/* End generated placeholder declarations. */

void func_151BC5A4(struct102 *arg0, s32 arg1, u8 arg2);
// requires jump table
/* Map an actor identity to its point/effect descriptor type. */
s32 func_15134070(u8 *actor) {
    s32 identity = actor[4];

    switch (identity) {
        case 0x87:
        case 0xB0:
            return 14;
        case 0xB1:
            return 15;
        case 0xB4:
            return 16;
        case 0x70:
        case 0xB2:
            return 17;
        case 0xAB:
            return 18;
        case 0x10:
        case 0x38:
        case 0x91:
            return 13;
        case 0x98:
            return 12;
        case 0x34:
            return 11;
        case 0x47:
            return 10;
        case 0x11:
        case 0x14:
        case 0x3B:
            return 1;
        case 0x5A:
        case 0x5F:
        case 0x74:
        case 0x75:
        case 0x7A:
            return 2;
        case 0x58:
        case 0x5B:
        case 0x80:
            return 3;
        case 0x16:
        case 0x88:
        case 0x90:
            return 4;
        case 0x9C:
            return 5;
        case 0x9D:
            return 6;
        case 0x96:
            return 7;
        case 0xA0:
            return 8;
        case 0x9F:
            return 9;
        case 0x9A:
            return 19;
        case 0:
        case 1:
        case 2:
        case 3:
        case 4:
            return 0;
    }
    return 99;
}
s32 func_1513416C(struct102 *arg0) {
    s16 temp_v0 = arg0->unk1C;
    if (temp_v0 < 32) {
        arg0->unk28 = temp_v0 * 8;
    }
    return 1;
}
typedef struct {
    u8 header[0x10];
    u8 *matrices[2];
    u8 ownerId, reserved19[3];
    u8 *owner;
    u8 matrixIndex, reserved21[3];
    f32 offset[3], radius;
    f32 rate;
    s16 lifetime;
    u8 flags, kind;
    s8 predicate;
    u8 reserved3D[3];
    Position161520 position;
    f32 inverseDiameter, elapsed;
} Emitter1513418C;

/* Copy the emitter descriptor and resolve its optional owner-relative origin. */
void *func_1513418C(void *descriptor, s32 extraBytes, u8 slot, s32 context) {
    Emitter1513418C *emitter;
    u8 *owner;
    u8 *matrices;

    emitter = func_15167A68(0x28, context, extraBytes + 0x58, 1, slot, 1);
    if (!emitter) {
        return NULL;
    }
    memcpy((u8 *)emitter + 0x10, descriptor, 0x30);
    if (emitter->flags & 2) {
        owner = emitter->owner;
        if (!*(s32 *)owner || emitter->ownerId != owner[0x3B]) {
            func_1516972C((struct102 *)emitter);
            return NULL;
        }
        matrices = *(u8 **)(owner + 0x1D4);
        if (matrices && (owner[0x74] & 0xF) != 0xF) {
            func_15143134(emitter->offset, &emitter->position.x,
                          (u8 *)((u32)matrices + (emitter->matrixIndex << 6)));
        } else {
            emitter->flags |= 8;
        }
    } else {
        emitter->flags |= 0x18;
    }
    emitter->inverseDiameter = 1.0f / (emitter->radius + emitter->radius);
    emitter->elapsed = 0.0f;
    return emitter;
}

extern void (*D_80089A70[])(f32, f32, f32, f32, f32, f32, Emitter1513418C *);
extern s32 (*D_80089AA0[])(Emitter1513418C *);

/* Sample a moving emitter along its last segment, or restart at the current origin. */
void func_151342BC(Emitter1513418C *emitter) {
    u8 *matrices;
    u8 expired = 0;
    Position161520 current;
    Position161520 *previous;
    u8 *matrix;
    f32 dz, dy, dx;
    u8 *owner;
    f32 distance, scale;

    if (emitter->flags & 4) {
        emitter->lifetime -= (u32)D_800BE9E4;
        if (emitter->lifetime < 0) expired = 1;
    }
    if (emitter->flags & 8) previous = &current;
    else previous = &emitter->position;

    if (emitter->flags & 1) {
        current.x = *(f32 *)(emitter->owner + 0x14);
        current.y = *(f32 *)(emitter->owner + 0x18);
        current.z = *(f32 *)(emitter->owner + 0x1C);
    } else {
        if (emitter->flags & 2) {
            owner = emitter->owner;
            if (!*(s32 *)owner || *(s32 *)owner == 8 || emitter->ownerId != owner[0x3B]) {
                func_1516972C((struct102 *)emitter);
                return;
            }
            matrices = *(u8 **)(owner + 0x1D4);
            if (!matrices || (owner[0x74] & 15) == 15) {
                emitter->flags |= 8;
                return;
            }
            matrix = matrices + ( emitter->matrixIndex << 6);
        } else {
            if (emitter->flags & 0x10) return;
            matrix = emitter->matrices[D_800BE9C0 ? 0 : 1];
        }
        func_15143134(emitter->offset, &current.x, matrix);
    }

    dx = previous->x - current.x;
    dy = previous->y - current.y;
    dz = previous->z - current.z;
    distance = sqrtf(dx * dx + dy * dy + dz * dz);
    scale = emitter->inverseDiameter * distance + 1.0f;
    emitter->elapsed += scale * D_800BE9A4 * emitter->rate;
    if (emitter->elapsed > 7.0f) emitter->elapsed = 7.0f;
    if ((emitter->flags & 0x20) && D_800C35EA == 1) {
        while (emitter->elapsed > 1.0f) emitter->elapsed -= 1.0f;
    } else {
        while (emitter->elapsed > 1.0f) {
            f32 width, fraction;
            width = emitter->radius + emitter->radius;
            fraction = func_150ADA68();
            if (D_80089A70[emitter->kind]) {
#if defined(__sgi) && !defined(__GNUC__)
                D_80089A70[emitter->kind](
                    current.x + dx * fraction + emitter->radius - func_150ADA68() * width,
                    current.y + dy * fraction + emitter->radius - func_150ADA68() * width,
                    current.z + dz * fraction + emitter->radius - func_150ADA68() * width,
                    dx, dy, dz, emitter);
#else
                f32 rx = func_150ADA68();
                f32 ry = func_150ADA68();
                f32 rz = func_150ADA68();
                D_80089A70[emitter->kind](
                    current.x + dx * fraction + emitter->radius - rx * width,
                    current.y + dy * fraction + emitter->radius - ry * width,
                    current.z + dz * fraction + emitter->radius - rz * width,
                    dx, dy, dz, emitter);
#endif
            }
            emitter->elapsed -= 1.0f;
        }
    }
    emitter->position = current;
    emitter->flags &= ~8;
    if (!expired && emitter->predicate != -1 && !D_80089AA0[emitter->predicate](emitter)) {
        expired = 1;
    }
    if (expired) func_1516972C((struct102 *)emitter);
}

s32 func_151346D0(s32 arg0, struct102 *arg1, s32 arg2) {
    arg1->unk3A &= 0xFFEF;
    return arg0;
}

void func_151346EC(struct102 *arg0) {
    func_15169804(arg0);
}

void func_1513470C(struct102 *arg0) {
    func_15169824(arg0);
}

void func_1513472C(struct102 *arg0) {
    s32 idx = arg0->unk3D;
    if (idx < 0) {
        idx = 0;
    }
    if (idx >= 10) {
        idx = 0;
    }
    D_80089AAC[idx]();
}

void func_1513477C(struct102 *arg0) {
  s32 idx = arg0->unk3D;
  if (idx < 0) {
      idx = 0;
  }
  if (idx >= 10) {
      idx = 0;
  }
    D_80089AD4[idx]();
}
/* Handle owner cleanup requests and exchange the live owner reference. */
void func_151347CC(struct102 *record, s32 *request, u8 command) {
    s32 first;
    s32 current;
    if (command == 0 || command == 3) {
        if (*(s32 *)((u8 *)record + 0x1C) == request[0] ||
            *((u8 *)record + 0x18) == *((u8 *)request + 4)) {
            func_1516972C(record);
        }
    } else if (command == 0x11) {
        if (*((u8 *)record + 0x3D) == 5) {
            if (*(s32 *)((u8 *)record + 0x1C) == request[0] ||
                *((u8 *)record + 0x18) == *((u8 *)request + 4)) {
                func_1516972C(record);
            }
        }
    } else if (command == 0x16) {
        if ((s32)request == *(s32 *)((u8 *)record + 0x1C)) {
            func_1516972C(record);
        }
    } else if (command == 0x2D) {
        first = request[0];
        current = *(s32 *)((u8 *)record + 0x1C);
        if (first == current) {
            *(s32 *)((u8 *)record + 0x1C) = request[1];
            *((u8 *)record + 0x18) = *((u8 *)request + 9);
        } else {
            if (current == request[1]) {
                *(s32 *)((u8 *)record + 0x1C) = first;
                *((u8 *)record + 0x18) = *((u8 *)request + 8);
            }
        }
    }
}
void func_151348F0(f32 arg0, f32 arg1, s32 arg2, s32 arg3) {

}
/* Non-matching C placeholders for asm/nonmatchings/game_161520/func_15134908.s. */
void *func_15134908(void *arg0, s32 arg1, u8 arg2, s32 arg3) {
    void *temp;
    temp = func_15167A68(0x2A, arg3, arg1 + 0x40, 1, arg2, 1);
    if (temp == NULL) {
        return NULL;
    }
    *(u8*)((u8*)arg0 + 0x16) |= 2;
    memcpy((u8*)temp + 0x10, arg0, 0x1C);
    *(f32*)((u8*)temp + 0x2C) = *(f32*)(*(s32*)((u8*)temp + 0x10));
    *(f32*)((u8*)temp + 0x30) = *(f32*)(*(s32*)((u8*)temp + 0x14));
    *(f32*)((u8*)temp + 0x34) = *(f32*)(*(s32*)((u8*)temp + 0x18));
    *(f32*)((u8*)temp + 0x38) = 1.0f / (2.0f * *(f32*)((u8*)temp + 0x1C));
    *(f32*)((u8*)temp + 0x3C) = 0.0f;
    return temp;
}

typedef struct Scatter161520 {
    u8 reserved[0x10];
    f32 *x, *y, *z;
    f32 spread, rate;
    s16 lifetime;
    u8 flags, kind, reserved28;
    s8 predicate;
    Position161520 previous;
    f32 density, count;
} Scatter161520;

extern void (*D_80089AFC[])(f32, f32, f32, f32, f32, f32, u8 *);
extern s32 (*D_80089B18[])(u8 *);

/* Sample the segment from the current position back to the previous update. */
void func_151349D0(struct102 *owner) {
    Scatter161520 *emitter = (Scatter161520 *)owner;
    Position161520 current;

    current.x = *emitter->x;
    current.y = *emitter->y;
    current.z = *emitter->z;
    if ((emitter->flags & 4) && emitter->predicate != -1 &&
        !D_80089B18[emitter->predicate]((u8 *)owner)) {
        func_1516972C(owner);
        return;
    }
    if (emitter->flags & 2) {
        emitter->flags &= ~2;
    } else {
        f32 dz, dy, dx;
        f32 distance, scale;

        dx = emitter->previous.x - current.x;
        dy = emitter->previous.y - current.y;
        dz = emitter->previous.z - current.z;
        distance = sqrtf(dx * dx + dy * dy + dz * dz);
        scale = emitter->density * distance + 1.0f;
        emitter->count += scale * D_800BE9A4 * emitter->rate;
        if (emitter->count > 7.0f) emitter->count = 7.0f;
        while (emitter->count > 1.0f) {
            f32 width, fraction;
            width = emitter->spread + emitter->spread;
            fraction = func_150ADA68();
            if (D_80089AFC[emitter->kind]) {
                /* IDO evaluates the three draws from X to Z. */
#if defined(__sgi) && !defined(__GNUC__)
                D_80089AFC[emitter->kind](
                    current.x + dx * fraction + emitter->spread - func_150ADA68() * width,
                    current.y + dy * fraction + emitter->spread - func_150ADA68() * width,
                    current.z + dz * fraction + emitter->spread - func_150ADA68() * width,
                    dx, dy, dz, (u8 *)owner);
#else
                f32 rx = func_150ADA68();
                f32 ry = func_150ADA68();
                f32 rz = func_150ADA68();
                D_80089AFC[emitter->kind](
                    current.x + dx * fraction + emitter->spread - rx * width,
                    current.y + dy * fraction + emitter->spread - ry * width,
                    current.z + dz * fraction + emitter->spread - rz * width,
                    dx, dy, dz, (u8 *)owner);
#endif
            }
            emitter->count -= 1.0f;
        }
    }
    emitter->previous = current;
    if (emitter->flags & 1) {
        emitter->lifetime -= (u32)D_800BE9E4;
        if (emitter->lifetime < 0) func_1516972C(owner);
    }
}

void func_15134C98(struct102 *arg0, s32 arg1, u8 arg2) {
    if (arg0->unk28 == 1) {
        func_151BC5A4(arg0, arg1, arg2);
    }
}

void func_15134CD4(f32 arg0, f32 arg1, s32 arg2, s32 arg3) {

}
/* Non-matching C placeholders for asm/nonmatchings/game_161520/func_15134CEC.s. */
s32 func_15134CEC(struct102 *arg0) {
    f32 *sptr = &D_800BE9A4;
    s32 alpha = *(u8*)((u8*)arg0 + 0x2E);

    *(f32*)((u8*)arg0 + 0x70) += 0.125f * *sptr;
    arg0->unk74 += D_800A45B0 * *sptr;
    *(f32*)((u8*)arg0 + 0x14) += *(f32*)((u8*)arg0 + 0x70) * *sptr;
    *(f32*)((u8*)arg0 + 0x1C) += arg0->unk74 * *sptr;

    if (*(f32*)((u8*)arg0 + 0x14) > 130.0f) {
        return 0;
    }

    alpha -= D_800BE9E4 * 2;
    if (alpha < 0) {
        return 0;
    }
    *(u8*)((u8*)arg0 + 0x2E) = alpha;
    return 1;
}
/* Non-matching C placeholders for asm/nonmatchings/game_161520/func_15134DAC.s. */
void *func_15134DAC(s32 arg0, s32 arg1) {
    void *temp = func_15167A68(0x29, 0, arg1 + 0x80, 1, 0xFF, 1);
    if (temp == NULL) {
        return NULL;
    }
    memcpy((u8*)temp + 0x18, (void*)arg0, 0x3C); *(s16*)((u8*)temp + 0x54) = -*(s16*)(arg0 + 0x28);
    *(s32*)((u8*)temp + 0x10) = 1;
    *(s32*)((u8*)temp + 0x14) = 0;
    *(f32*)((u8*)temp + 0x70) = 0.0f;
    *(f32*)((u8*)temp + 0x74) = 0.0f;
    *(f32*)((u8*)temp + 0x78) = 0.0f;
    return temp;
}
typedef struct {
    u8 header[0x10];
    u32 flags;
    u8 reserved14[4], identity, reserved19[3];
    u8 *actor;
    u8 joint, reserved21[3];
    Position161520 localA, localB;
    u8 options, reserved3D;
    s16 duration, delay, lifetime;
    u8 reserved44[2];
    s8 begin, emit, sample;
    u8 reserved49[3];
    f32 rate;
    u8 reserved50;
    s8 update;
    u8 reserved52[2];
    s16 timer;
    u8 reserved56[2];
    Position161520 previousA, previousB;
    f32 amount, value, elapsed;
} Trail161520;

extern s32 (*D_80089B1C[])(Trail161520 *);
extern void (*D_80089B38[])(Position161520 *, Position161520 *, Position161520 *,
                            Position161520 *, f32, Trail161520 *);
extern f32 (*D_80089B5C[])(Trail161520 *);
extern s32 (*D_80089B6C[])(Trail161520 *);
void func_15135424(s32, s32, s32, s32, s32);

/* Sample two joint-relative points and emit along their motion since the previous sample. */
void func_15134E48(Trail161520 *trail) {
    u8 *actor;
    u8 expired = 0;
    u8 *matrix;
    Position161520 a, b, velocityA, velocityB;
    f32 fraction, elapsed, timeStep;
    Position161520 pointA, pointB, diffA, diffB, stepA, stepB;

    actor = trail->actor;
    if (!*(s32 *)actor || trail->identity != actor[0x3B]) {
        expired = 1;
    }
    if (trail->flags & 1) {
        if (!expired && *(u8 **)(actor + 0x1D4) && (actor[0x74] & 15) != 15) {
            matrix = *(u8 **)(actor + 0x1D4) + trail->joint * 64;
            trail->timer -= D_800BE9E4;
            if (trail->timer < -trail->delay) {
                trail->timer = trail->duration;
                func_15135424((s32)matrix, (s32)&trail->localA, (s32)&trail->localB,
                              (s32)&trail->previousA, (s32)&trail->previousB);
                if (trail->begin != -1 && !D_80089B1C[trail->begin](trail)) {
                    expired = 1;
                    trail->timer = -1;
                }
            }
            if (trail->timer > 0) {
                if (trail->sample != -1) {
                    trail->value = D_80089B5C[trail->sample](trail);
                }
                trail->amount += trail->rate * D_800BE9A4;
                if (trail->amount > 1.0f) {
                    fraction = 1.0f / trail->amount;
                    elapsed = trail->elapsed + D_800BE9A4;
                    timeStep = elapsed * fraction;
                    pointA = trail->previousA;
                    pointB = trail->previousB;
                    func_15135424((s32)matrix, (s32)&trail->localA, (s32)&trail->localB,
                                  (s32)&a, (s32)&b);
                    diffA.x = a.x - trail->previousA.x;
                    diffA.y = a.y - trail->previousA.y;
                    diffA.z = a.z - trail->previousA.z;
                    diffB.x = b.x - trail->previousB.x;
                    diffB.y = b.y - trail->previousB.y;
                    diffB.z = b.z - trail->previousB.z;
                    stepA.x = diffA.x * fraction;
                    stepA.y = diffA.y * fraction;
                    stepA.z = diffA.z * fraction;
                    stepB.x = diffB.x * fraction;
                    stepB.y = diffB.y * fraction;
                    stepB.z = diffB.z * fraction;
                    velocityA.x = diffA.x * D_800BE9A8;
                    velocityA.y = diffA.y * D_800BE9A8;
                    velocityA.z = diffA.z * D_800BE9A8;
                    velocityB.x = diffB.x * D_800BE9A8;
                    velocityB.y = diffB.y * D_800BE9A8;
                    velocityB.z = diffB.z * D_800BE9A8;
                    do {
                        if (trail->emit != -1) {
                            D_80089B38[trail->emit](&pointA, &pointB, &velocityA, &velocityB, elapsed, trail);
                        }
                        pointA.x += stepA.x;
                        pointA.y += stepA.y;
                        pointA.z += stepA.z;
                        pointB.x += stepB.x;
                        pointB.y += stepB.y;
                        pointB.z += stepB.z;
                        elapsed -= timeStep;
                        trail->amount -= 1.0f;
                    } while (trail->amount > 1.0f);
                    trail->previousA = pointA;
                    trail->previousB = pointB;
                    trail->elapsed = elapsed;
                }
            }
        }
        if (trail->update != -1 && !D_80089B6C[trail->update](trail)) {
            expired = 1;
        }
        if (trail->options & 2) {
            trail->lifetime -= D_800BE9E4;
            if (trail->lifetime < 0) {
                expired = 1;
            }
        }
    }
    if (expired) {
        func_1516972C((struct102 *)trail);
    }
}
// NON-MATCHING: only differs from us by the jal target address of the still-unmatched
// func_15169804 - this function's own code is verified byte-identical otherwise.
void func_151352EC(struct102 *arg0) {
    func_15169804(arg0);
}

// NON-MATCHING: only differs from us by the jal target address of the still-unmatched
// func_15169824 - this function's own code is verified byte-identical otherwise.
void func_1513530C(struct102 *arg0) {
    func_15169824(arg0);
}

void func_1513532C(struct102 *arg0) {
    s32 pad;
    s32 idx = arg0->unk50;
    if (idx < 0) {
        idx = 0;
    } else if (idx >= 6) {
        idx = 0;
    }
    if (arg0->unk44 != 0) {
        func_100111C8(arg0->unk44);
        arg0->unk44 = 0;
    }
    D_80089B70[idx](arg0);
}

void func_151353A8(struct102 *arg0) {
    s32 pad;
    s32 idx = arg0->unk50;
    if (idx < 0) {
        idx = 0;
    } else if (idx >= 6) {
        idx = 0;
    }
    if (arg0->unk44 != 0) {
        func_100111C8(arg0->unk44);
        arg0->unk44 = 0;
    }
    D_80089B88[idx](arg0);
}

void func_15135424(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    s32 sp20[2];
    s32 sp18[2];
    sp20[0] = arg1;
    sp20[1] = arg2;
    sp18[0] = arg3;
    sp18[1] = arg4;
    func_15145EA4(sp20, sp18, arg0, 2);
}
// Matched with guarded branch-operand normalization.
void func_15135480(struct102 *arg0, s32 *arg1, u8 arg2) {
    s32 v1;
    s32 v0;
    if (arg2 == 0x2D) {
        v1 = arg1[0];
        v0 = *(s32*)((u8*)arg0 + 0x1C);
        if (v1 == v0) {
            *(s32*)((u8*)arg0 + 0x1C) = arg1[1];
            *(u8*)((u8*)arg0 + 0x18) = *(u8*)((u8*)arg1 + 9);
        } else {
            if (arg1[1] == v0) {
                *(s32*)((u8*)arg0 + 0x1C) = v1;
                *(u8*)((u8*)arg0 + 0x18) = *(u8*)((u8*)arg1 + 8);
            }
        }
    }
    v0 = *(u8*)((u8*)arg0 + 0x50);
    switch (v0) {
        case 1:
            func_151355B8(arg0, arg1, arg2);
            break;
        case 2:
            func_1513555C(arg0, arg1, arg2);
            break;
        default:
            if (arg2 != 0) {
                break;
            }
            v0 = *(s32*)((u8*)arg0 + 0x1C);
            if (arg1[0] != v0) {
                if (*(u8*)((u8*)arg1 + 4) != *(u8*)((u8*)arg0 + 0x18)) {
                    break;
                }
            }
            func_1516972C(arg0);
            break;
    }
}
void func_1513555C(struct102 *arg0, s32 *arg1, u8 arg2) {
    if (arg2 == 0 || arg2 == 0x12) {
        if (arg1[0] == *(s32*)((u8*)arg0 + 0x1C) || *(u8*)((u8*)arg1 + 4) == *(u8*)((u8*)arg0 + 0x18)) {
            func_1516972C(arg0);
        }
    }
}

void func_151355B8(struct102 *arg0, s32 *arg1, u8 arg2) {
    switch (arg2) {
        case 0:
            if (arg1[0] == *(s32*)((u8*)arg0 + 0x1C) || *(u8*)((u8*)arg1 + 4) == *(u8*)((u8*)arg0 + 0x18)) {
                func_1516972C(arg0);
            }
            break;
        case 3:
            if (arg1[0] == *(s32*)((u8*)arg0 + 0x1C) || *(u8*)((u8*)arg1 + 4) == *(u8*)((u8*)arg0 + 0x18)) {
                s32 val = *(volatile s32*)((u8*)arg0 + 0x10) & ~1;
                *(volatile s32*)((u8*)arg0 + 0x10) = val;
                *(volatile s32*)((u8*)arg0 + 0x10) = val;
            }
            break;
    }
}

s32 func_15135658(s32 *arg0) {
    *(f32*)((u8*)arg0 + 0x74) = 1.0f;
    return 1;
}

f32 func_15135670(s32 arg0) {
    // "power", "../Effects/Blood/blood.c"
    return func_151422DC(0, &D_800A3FB4, 0, 2000, 1000, &D_800A3FBC, 2938) * D_800A45B4;
}
typedef struct {
    f32 x, y;
} Velocity161520;

typedef struct {
    s16 timer;
    f32 growth;
    Velocity161520 velocity;
    f32 acceleration, stretch;
} Motion161520;

typedef struct {
    u8 kinds[2];
} BloodKinds161520;

typedef struct {
    Velocity161520 position;
    f32 width, height;
    u8 kind, reserved11;
    s16 duration;
    u16 flags;
    s16 first, second;
    u8 layer, red, green, blue, alpha;
    u8 endRed, endGreen, endBlue, endAlpha, endOpacity;
    s32 values[3];
    s32 mode, lifetime, intensity, fade;
    u8 state, style, reserved42[0x16];
} BloodSprite161520;

extern BloodKinds161520 D_80089BA0, D_80089BA8;
extern s32 D_80089BA4;
extern f32 D_800A45B8, D_800A45BC, D_800A45C0, D_800A45C8, D_800A45CC;
void *func_1515548C(u8 *, s32, s32 *, s32, s32, u8, s32);

/* Attach motion to the main blood sprite and scatter smaller drops around it. */
u8 *func_151356D4(Velocity161520 *origin, f32 size, f32 acceleration, f32 stretch,
                 u8 alpha, u8 opacity, s16 timer, s16 duration, s16 first, s16 second,
                 u8 slot, s32 context) {
    u8 *created;
    BloodSprite161520 sprite;
    Motion161520 motion;
    BloodKinds161520 mainKinds = D_80089BA0;
    s32 tag = D_80089BA4;

    motion.timer = timer;
    motion.growth = (func_150ADA68() * 100.0f + 100.0f) * size * D_800A45B8;
    motion.velocity.x = func_150ADA68() * 6.0f * origin->x * D_800A45BC;
    motion.velocity.y = func_150ADA68() * 6.0f * origin->y * D_800A45C0;
    motion.acceleration = acceleration;
    motion.stretch = stretch;
    sprite.position = *origin;
    sprite.width = size;
    sprite.height = size;
    sprite.kind = mainKinds.kinds[func_150ADA20() & 1];
    sprite.duration = duration;
    /* Keep the unconditional flip draw before the kind-specific draw. */
#if defined(__sgi) && !defined(__GNUC__)
    sprite.flags = 9 | ((func_150ADA20() & 1) ? 2 : 0) |
                   (sprite.kind == 0x3A ? ((func_150ADA20() & 1) ? 4 : 0) : 0);
#else
    {
        s32 flip = (func_150ADA20() & 1) ? 2 : 0;
        sprite.flags = 9 | flip | (sprite.kind == 0x3A ? ((func_150ADA20() & 1) ? 4 : 0) : 0);
    }
#endif
    sprite.first = first;
    sprite.second = second;
    sprite.layer = 2;
    sprite.red = 255;
    sprite.green = 255;
    sprite.blue = 255;
    sprite.alpha = alpha;
    sprite.endRed = 255;
    sprite.endGreen = 255;
    sprite.endBlue = 255;
    sprite.endAlpha = 255;
    sprite.endOpacity = opacity;
    sprite.values[0] = 0;
    sprite.values[1] = 0;
    sprite.values[2] = 0;
    sprite.state = 0;
    sprite.style = 9;
    sprite.mode = 7;
    sprite.lifetime = 60;
    sprite.intensity = 128;
    sprite.fade = 32;
    created = func_1515548C((u8 *)&sprite, 3, &tag, 1, sizeof(motion), slot, context);
    if (created) {
        f32 average;
        f32 count;
        BloodSprite161520 drop;

        memcpy(created + 0x70, &motion, sizeof(motion));
        average = (sprite.width + sprite.height) * 0.5f;
        count = (func_150ADA68() * 300.0f + 100.0f) * size * 0.001f;
        drop.duration = 50;
        drop.flags = 9;
        drop.first = 16;
        drop.second = 15;
        drop.layer = 3;
        drop.red = 255;
        drop.green = 255;
        drop.blue = 255;
        drop.alpha = alpha;
        drop.endRed = 255;
        drop.endGreen = 255;
        drop.endBlue = 255;
        drop.endAlpha = 255;
        drop.endOpacity = opacity;
        drop.values[0] = 0;
        drop.values[1] = 0;
        drop.values[2] = 0;
        drop.state = 0;
        drop.style = 9;
        drop.mode = 7;
        drop.lifetime = 60;
        drop.intensity = 64;
        drop.fade = 0;
        drop.width = (func_150ADA68() * 120.0f + 80.0f) * (size * average) * D_800A45C8;
        drop.height = (func_150ADA68() * 120.0f + 80.0f) * (size * average) * D_800A45CC;
        while (count > 1.0f) {
            BloodKinds161520 kinds = D_80089BA8;
            s16 angle;
            f32 y, x, distance;

            angle = func_150ADA20() & 255;
            y = func_151423D8(angle - 64);
            x = func_151423D8(angle);
            distance = (func_150ADA68() * 300.0f + 1300.0f) * average * 0.001f;
            drop.position.x = origin->x + distance * x;
            drop.position.y = origin->y + distance * y;
            drop.kind = kinds.kinds[func_150ADA20() & 1];
            drop.flags &= ~6;
            if (func_150ADA20() & 1) drop.flags |= 2;
            if (func_150ADA20() & 1) drop.flags |= 4;
            func_1515548C((u8 *)&drop, 0, NULL, 0, 0, slot, context);
            count -= 1.0f;
        }
    }
    return created;
}

/* Method 3 in D_8008ACC8. A zero return asks func_15154C90 to expire the effect. */
s32 func_15135BF8(u8 *owner) {
    Motion161520 *motion;
    s32 alive = 1;

    motion = (Motion161520 *)(owner + 0x70);
    if (motion->timer > 0) {
        motion->timer -= (u32)D_800BE9E4;
        *(f32 *)(owner + 0x10) += motion->velocity.x * D_800BE9A4;
        *(f32 *)(owner + 0x14) += motion->velocity.y * D_800BE9A4;
        *(f32 *)(owner + 0x18) += motion->growth * D_800BE9A4;
        *(f32 *)(owner + 0x1C) += motion->growth * D_800BE9A4;
    } else {
        Velocity161520 average = motion->velocity;
        *(f32 *)(owner + 0x14) += motion->velocity.y * D_800BE9A4 +
            motion->acceleration * D_800BE9A4 * D_800BE9A4 * 0.5f;
        motion->velocity.y += motion->acceleration * D_800BE9A4;
        average.x += motion->velocity.x;
        average.y += motion->velocity.y;
        average.x *= 0.5f;
        average.y *= 0.5f;
        {
            f32 growth = fabsf(average.x) * motion->stretch;
            *(f32 *)(owner + 0x18) += growth * D_800BE9A4;
            *(f32 *)(owner + 0x1C) += growth * D_800BE9A4;
        }
    }
    if (*(f32 *)(owner + 0x10) > 200.0f || *(f32 *)(owner + 0x10) < -200.0f ||
        *(f32 *)(owner + 0x14) > 200.0f || *(f32 *)(owner + 0x14) < -200.0f) {
        alive = 0;
    }
    return alive;
}

typedef struct {
    f32 height;
    s16 vertices[9], pad16;
    u32 metadata;
    u8 flags, state;
    u16 pad1E;
    s32 value;
} Ground161520;
void func_15143794(s16, s16, f32, Position161520 *);
void *func_151D9014(void *, f32 *, u8, f32, s16, u8, f32, u8,
                    f32, f32, u8, s32, u8, u8, u8, s32);
extern f32 D_800A45D8, D_800A45DC, D_800A45F8,
           D_800A45FC, D_800A4604, D_800A4608;
s32 func_15046460(f32 *, u16, f32, Ground161520 *);
void *func_151DB5D0(u8, const struct17 *, const struct17 *, f32, f32, f32, f32,
                    s16, u8, s16, s16, u8, u8, s32);
u8 *func_151DA6F8(void *, void *, f32, s16, u8, f32, s32, u8,
                  f32, f32, u8, u8, s32, s16, s16, s32, u8, s32);

/* IDO evaluates the random arguments in source order. Keep that order on other compilers. */
/* Scatter particles along the joint segment, selecting the burst by surface state. */
void func_15135DD0(f32 *start, f32 *end, f32 speed, u8 channel, s32 context) {
    Position161520 delta;
    s32 count;
    Position161520 probe;
    Ground161520 ground;

    ground.height = D_800A45D8;
    ground.metadata = 0;
    ground.flags = 0;
    ground.state = 0;
    ground.value = 0;
    delta.x = end[0] - start[0];
    delta.y = end[1] - start[1];
    delta.z = end[2] - start[2];
    probe.x = start[0];
    probe.y = D_800A45DC;
    probe.z = start[2];
    if (func_15046460(&probe.x, 0, start[1], &ground) && ground.state == 3) {
        s16 lifetime;
        Position161520 velocity;
        f32 scale;
        s32 remaining;
#if defined(__sgi) && !defined(__GNUC__)
        s32 pad; /* Preserve the retail local vector slots. */
#endif

        remaining = (u32)func_150ADA20() % 11U + 10;
        while (remaining > 0) {
            scale = (func_150ADA68() * 67.0f + 86.0f) * 0.001f;
            velocity.x = delta.x * scale;
            velocity.y = delta.y * scale;
            velocity.z = delta.z * scale;
            lifetime = (u32)func_150ADA20() % 52U + 99;
#if defined(__sgi) && !defined(__GNUC__)
            func_151DB5D0(0, (struct17 *)start, (struct17 *)&velocity,
                          func_150ADA68() * 50.0f + 30.0f, func_150ADA68() * 0.0f + 1.01f,
                          1.0f, func_150ADA68() * 0.041f, lifetime,
                          (u32)func_150ADA20() % 156U + 100, lifetime, 255 / lifetime,
                          1, channel, context);
#else
            {
                f32 size = func_150ADA68();
                f32 stretch = func_150ADA68();
                f32 growth = func_150ADA68();
                u32 alpha = func_150ADA20();
                func_151DB5D0(0, (struct17 *)start, (struct17 *)&velocity,
                              size * 50.0f + 30.0f, stretch * 0.0f + 1.01f,
                              1.0f, growth * 0.041f, lifetime,
                              (u32)alpha % 156U + 100, lifetime, 255 / lifetime,
                              1, channel, context);
            }
#endif
            remaining--;
        }
    } else {
        Position161520 spray;
        f32 scale;
#if defined(__sgi) && !defined(__GNUC__)
        s32 pad1;
#endif
        Position161520 mist;
#if defined(__sgi) && !defined(__GNUC__)
        s32 pad2;
#endif

        count = (u32)func_150ADA20() % 5U + 3;
        while (count > 0) {
            scale = (func_150ADA68() * 618.0f + 201.0f) * 0.001f;
#if defined(__sgi) && !defined(__GNUC__)
            func_15143794(func_150ADA20() & 255, (func_150ADA20() & 127) - 63, speed, &spray);
#else
            {
                u32 yaw = func_150ADA20();
                u32 pitch = func_150ADA20();
                func_15143794(yaw & 255, (pitch & 127) - 63, speed, &spray);
            }
#endif
            spray.x += delta.x * scale;
            spray.y += delta.y * scale;
            spray.z += delta.z * scale;
#if defined(__sgi) && !defined(__GNUC__)
            func_151DA6F8(start, &spray, func_150ADA68() * 1.013f,
                          (u32)func_150ADA20() % 21U + 20, (u32)func_150ADA20() % 101U + 100,
                          func_150ADA68() * D_800A45F8 + D_800A45FC, (u32)func_150ADA20() % 3U + 3,
                          0, 1.0f, 1.0f, 0, 0, 0, 16, 15, 0, channel, context);
#else
            {
                f32 angle = func_150ADA68();
                u32 lifetime = func_150ADA20();
                u32 alpha = func_150ADA20();
                f32 scaleDraw = func_150ADA68();
                u32 variant = func_150ADA20();
                func_151DA6F8(start, &spray, angle * 1.013f,
                              (u32)lifetime % 21U + 20, (u32)alpha % 101U + 100,
                              scaleDraw * D_800A45F8 + D_800A45FC, (u32)variant % 3U + 3,
                              0, 1.0f, 1.0f, 0, 0, 0, 16, 15, 0, channel, context);
            }
#endif
            count--;
        }
        count = (u32)func_150ADA20() % 11U + 10;
        while (count > 0) {
            scale = func_150ADA68() * 200.0f * 0.001f;
#if defined(__sgi) && !defined(__GNUC__)
            func_15143794(func_150ADA20() & 255, (func_150ADA20() & 127) - 63, speed, &mist);
#else
            {
                u32 yaw = func_150ADA20();
                u32 pitch = func_150ADA20();
                func_15143794(yaw & 255, (pitch & 127) - 63, speed, &mist);
            }
#endif
            mist.x += delta.x * scale;
            mist.y += delta.y * scale;
            mist.z += delta.z * scale;
#if defined(__sgi) && !defined(__GNUC__)
            func_151D9014(start, &mist.x, 0, func_150ADA68() * D_800A4604 + D_800A4608,
                          (u32)func_150ADA20() % 52U + 31, (u32)func_150ADA20() % 101U + 155,
                          func_150ADA68() * 50.0f + 50.0f, 0, 1.0f, 1.0f,
                          0, 0, 1, 0, channel, context);
#else
            {
                f32 angle = func_150ADA68();
                u32 lifetime = func_150ADA20();
                u32 alpha = func_150ADA20();
                f32 size = func_150ADA68();
                func_151D9014(start, &mist.x, 0, angle * D_800A4604 + D_800A4608,
                              (u32)lifetime % 52U + 31, (u32)alpha % 101U + 155,
                              size * 50.0f + 50.0f, 0, 1.0f, 1.0f,
                              0, 0, 1, 0, channel, context);
            }
#endif
            count--;
        }
    }
}

void func_1504715C(Ground161520 *, u8 *);
s32 func_15046C80(Position161520 *, u16, f32, Ground161520 *);
void func_15143874(s16, f32, f32 *, f32 *);
extern f32 D_800A460C, D_800A4610, D_800A4614;

/* Scatter splashes over the ground around the actor, skipping surface state 3. */
void func_15136404(u8 *actor, f32 radius, u8 channel, s32 context) {
    f32 count;
    s16 *vertices;
    Ground161520 ground;
    Position161520 probe;
    struct17 point;

    if (actor == NULL) return;
    count = D_800A460C * radius * radius;
    count = (func_150ADA68() * D_800A4610 + 108.0f) * D_800A4614 * count;
    func_1504715C(&ground, actor);
    vertices = ground.vertices;
    while (count > 1.0f) {
        /* IDO evaluates these arguments left to right. Sequence native draws explicitly. */
#if defined(__sgi) && !defined(__GNUC__)
        func_15143874((s16)(func_150ADA20() & 255), func_150ADA68() * radius, &probe.x, &probe.z);
#else
        u32 angle = (u32)func_150ADA20();
        func_15143874((s16)(angle & 255), func_150ADA68() * radius, &probe.x, &probe.z);
#endif
        probe.x += *(f32 *)(actor + 0x14);
        probe.z += *(f32 *)(actor + 0x1C);
        probe.y = *(f32 *)(actor + 0x18) + 500.0f;
        if (func_15046C80(&probe, 0, *(f32 *)(actor + 0x18) - 5000.0f, &ground) &&
            ground.state != 3) {
            point.unk0 = probe.x;
            point.unk4 = ground.height;
            point.unk8 = probe.z;
#if defined(__sgi) && !defined(__GNUC__)
            func_151D9B8C(0, func_150ADA68() * 20.0f + 10.0f, (u32)func_150ADA20() % 101U + 100U,
                          (s32)vertices, &point, (u32)func_150ADA20() % 201U + 400U,
                          1, 1, 0, channel, context);
#else
            {
                f32 size = func_150ADA68();
                u32 alpha = (u32)func_150ADA20();
                u32 lifetime = (u32)func_150ADA20();
                func_151D9B8C(0, size * 20.0f + 10.0f, alpha % 101U + 100U,
                              (s32)vertices, &point, lifetime % 201U + 400U,
                              1, 1, 0, channel, context);
            }
#endif
        }
        count -= 1.0f;
    }
}


typedef struct {
    s32 kinds[4];
} DecalKinds161520;

extern DecalKinds161520 D_80089BAC;

typedef struct {
    u8 kind, mode;
    s16 type, lifetime;
    s32 user, phase;
    u8 rgba[4];
    f32 width, height;
    Position161520 position, velocity, scale;
    u32 flags;
    u8 shade[4];
    s32 extra;
    u8 alpha;
    s32 offset;
    s16 state, blend;
} Decal161520;

void *func_15136698(f32 size, f32 growth, u8 red, u8 green, s16 lifetime,
                     s16 *vertices, Position161520 *point, s32 alternate, s32 useResource,
                     u8 channel, s32 context) {
    u8 *effect;
    Decal161520 request;
    f32 rate;
    DecalKinds161520 table = D_80089BAC;
    s32 resource, extra;
    s32 third, second, first;

    rate = growth;
    request.kind = table.kinds[func_150ADA20() & 3];
    request.type = 0x300 + ((u8)alternate ? 2 : 1);
    request.user = 0;
    request.phase = 0;
    request.rgba[0] = 0;
    request.rgba[1] = 0;
    request.rgba[2] = 0;
    request.rgba[3] = 255;
    request.width = request.height = size;
    request.position = *point;
    request.flags = 0;
    request.velocity.x = 0.0f;
    request.velocity.y = 0.0f;
    request.velocity.z = 0.0f;
    request.scale.x = 1.0f;
    request.scale.y = 1.0f;
    request.scale.z = 1.0f;
    if (lifetime == -1) {
        request.lifetime = 300;
    } else {
        request.lifetime = lifetime + 32;
        request.flags = 1;
    }
    request.shade[0] = red;
    request.shade[1] = green;
    if ((u8)useResource) {
        resource = 3;
        extra = 255;
    } else {
        resource = 0;
        extra = 0;
    }
    /* Keep the random draws ordered across compilers. */
    first = func_150ADA20();
    second = func_150ADA20();
    third = func_150ADA20();
    effect = (u8 *)func_1513D594((s32)&request, 0, 0, 26, 0,
                                (second & 1) + (first & 1), third & 255,
                                500.0f, 500.0f, 0, (s32)vertices, resource, extra,
                                0, 4, channel, context);
    if (effect) {
        /* func_151368A8 applies this growth rate to both dimensions. */
        memcpy(effect + 0x128, &rate, sizeof(rate));
    }
    return effect;
}

s32 func_151368A8(struct102 *arg0) {
    f32 *vel = &arg0->unk128;
    s16 temp = arg0->unk1C;
    if (temp < 32) {
        s32 val = temp * 8;
        if (val < arg0->unk5C) {
            arg0->unk5C = (u8)val;
        }
    }
    *(f32*)&arg0->unk2C += *vel * D_800BE9A4;
    *(f32*)&arg0->unk30 += *vel * D_800BE9A4;
    return 1;
}

typedef struct {
    u32 flags;
    s16 lifetime;
    u8 kind, mode;
    s32 user, phase;
    u8 intensity, alpha, rgba[4], field16, field17;
    u32 options;
    s32 extra;
    u8 opacity;
    s16 state, blend;
} EffectRequest161520;

/* A lifetime of -1 selects the default duration and leaves flag bit zero clear. */
struct210 *func_15136918(f32 scale, u8 intensity, u8 alpha, s16 lifetime,
                         s16 value, s32 link, Position161520 *position, u8 channel, s32 context) {
    EffectRequest161520 request;
    u8 unused[8]; /* Preserve the retail gap before the stack descriptor. */

    (void)unused;
    request.kind = 0x55;
    request.flags = 0x300;
    request.user = 0;
    request.phase = 0;
    request.intensity = intensity;
    request.alpha = alpha;
    request.rgba[0] = 0;
    request.rgba[1] = 0;
    request.rgba[2] = 0;
    request.rgba[3] = 0;
    request.options = 0x280001;
    request.field16 = 1;
    request.field17 = 1;
    if (lifetime == -1) {
        request.lifetime = 300;
    } else {
        request.flags = 0x301;
        request.lifetime = lifetime + 32;
    }
    return func_1513C73C((s32)&request, 13, 0, link,
                         position->x, position->y, position->z, scale, scale,
                         value, 0, 0, channel, context);
}

s32 func_15136A1C(struct102 *arg0) {
    s16 temp_v0 = arg0->unk1C;
    if (temp_v0 < 32) {
        s32 temp_v1 = temp_v0 * 8;
        if (temp_v1 < arg0->unk28) {
            arg0->unk28 = temp_v1;
        }
    }
    return 1;
}
/* Non-matching C placeholders for asm/nonmatchings/game_161520/func_15136A50.s. */
void func_15136A50(s32 arg0, s32 arg1, s32 arg2, s16 arg3, u8 arg4, s32 arg5) {
    struct {
        s32 unk0;
        s32 unk4;
        s32 unk8;
        f32 unkC;
        f32 unk10;
        s16 unk14;
        u8 unk16;
        u8 unk17;
        u8 unk18;
        s8 unk19;
    } sp;

    sp.unkC = D_800A461C;
    sp.unk0 = arg0;
    sp.unk4 = arg1;
    sp.unk8 = arg2;
    sp.unk10 = D_800A4620;
    sp.unk14 = arg3;
    sp.unk16 = 5;
    sp.unk17 = 5;
    sp.unk18 = 2;
    sp.unk19 = -1;
    func_15134908(&sp, 0, arg4, arg5);
}

extern f32 D_800A4624, D_800A4628, D_800A462C;

/* Emit at the sampled point with velocity opposite the emitter's displacement. */
void func_15136AE4(f32 x, f32 y, f32 z, f32 dx, f32 dy, f32 dz, u8 *emitter) {
    Position161520 position;
    f32 velocity[3];
    f32 speed;
    f32 scale;
    u32 alpha, lifetime;
    f32 angle;

    position.x = x;
    position.y = y;
    position.z = z;
    speed = (func_150ADA68() * 112.0f + 247.0f) * D_800A4624;
    velocity[0] = -dx * speed;
    velocity[1] = -dy * speed;
    velocity[2] = -dz * speed;
    angle = func_150ADA68();
    lifetime = (u32)func_150ADA20();
    alpha = (u32)func_150ADA20();
    scale = func_150ADA68();
    func_151D9014(&position, velocity, 0, angle * D_800A4628 + D_800A462C,
                  lifetime % 16U + 25, alpha % 101U + 155, scale * 119.0f + 129.0f,
                  0, 1.0f, 1.0f, 1, 0, 1, 0, emitter[0xC], emitter[1]);
}

extern s32 *D_80089A20[];
extern s32 D_800A3F14[], D_800A3F64[], D_800A3FF8, D_800A40C8, D_800A40F8;
extern f32 D_800A3C30[], D_800A4630;
void func_1515C244(u8 *, Position161520 *, f32 *, f32 *);
void func_15150D1C(void *, u8, s32);
void func_151A9834(Position161520 *, f32, f32, void *, s32, s32, u8 *, u8, s32);
void func_151C61A0(Position161520 *, void *, u8, s32);
typedef struct {
    s32 count, range;
    Position161520 position;
    s16 angle, angleRange, pitch, pitchRange;
    f32 speed, speedRange, vertical;
    s16 lifetime, lifetimeRange;
    u8 special;
} Burst161520;

/* Each surface descriptor is 16 bytes. Compare addresses to select special effects. */
#define BURST_DESCRIPTOR(index) ((u8 *)&D_800A3FD8 + (index) * 16)
void func_15136C3C(u8 *actor, u8 particles, u8 plume, u8 burst, u8 extra, u8 reduced, u8 channel, s32 context) {
    Position161520 position;
    f32 width, height, scale;
    Ground161520 ground;
    s32 type;
    Burst161520 config;
    u8 special;

    if (actor == NULL) return;
    scale = (*(f32 *)(actor + 0x150) + *(f32 *)(actor + 0x14C)) * 0.5f;
    func_1515C244(actor, &position, &width, &height);
    type = func_15134070(actor);
    if (type == 99) return;
    func_1504715C(&ground, actor);
    if (burst) {
        func_1513A24C(&position, D_80089A20[type], D_800A3C30,
                      reduced || (type == 4 && actor[4] != 22) ? D_800A3F14[type] - 2 : D_800A3F14[type],
                      scale, type,
                      D_800A3F64[type], actor, &ground, channel, context);
    }
    if (BURST_DESCRIPTOR(type)[14] == 2) return;
    if (particles) {
        config.count = 12;
        config.range = 3;
        config.position = position;
        config.angle = 0;
        config.angleRange = 255;
        config.pitch = -64;
        config.pitchRange = 69;
        config.speed = D_800A4630;
        config.speedRange = 25.0f;
        config.vertical = 10.0f;
        config.lifetime = 150;
        config.lifetimeRange = 100;
        if ((u8 *)&D_800A3FF8 == BURST_DESCRIPTOR(type) ||
            (u8 *)&D_800A40C8 == BURST_DESCRIPTOR(type) ||
            (u8 *)&D_800A40F8 == BURST_DESCRIPTOR(type))
            config.special = 1;
        else
            config.special = 0;
        func_15150D1C(&config, channel, context);
    }
    if (plume) {
        if ((u8 *)&D_800A3FF8 == BURST_DESCRIPTOR(type) ||
            (u8 *)&D_800A40C8 == BURST_DESCRIPTOR(type) ||
            (u8 *)&D_800A40F8 == BURST_DESCRIPTOR(type))
            special = 1;
        else
            special = 0;
        func_151A9834(&position, position.y - 300.0f, 300.0f, &ground,
                      (u32)func_150ADA20() % 6 + 18, 0, &special, channel, context);
    }
    if (extra) {
        if ((u8 *)&D_800A3FF8 == BURST_DESCRIPTOR(type) ||
            (u8 *)&D_800A40C8 == BURST_DESCRIPTOR(type))
            func_151C61A0(&position, &ground, channel, context);
        else
            func_1513A48C(&position, channel, context);
    }
}
#undef BURST_DESCRIPTOR

extern f32 D_800A464C;
s32 func_15137C64(struct17 *, struct17 *, struct17 *, struct17 *, struct17 *,
                  struct17 *, struct17 *, struct17 *);
void func_151DC034(void *, f32, u8, s16, u8, u8, s32);
s32 func_150AC9C0(f32, f32, f32, f32, f32, f32, s32, void *,
                  f32 *, f32 *, f32 *, f32 *, s32 *, s32, f32);
u8 func_15145C90(s32);

/* A degenerate basis still produces the primary burst, but skips the two extras. */
void func_15136F50(f32 *from, f32 *to, f32 *overrideDirection, u8 kind, u8 slot, s32 context) {
    struct17 start, end, direction, first, second;
#if defined(__sgi) && !defined(__GNUC__)
    u8 reserved;
#endif
    u8 scatter = 1;
    u8 marks = 1;
    s32 result;

#if !defined(__sgi) || defined(__GNUC__)
    /* Retail reads the prior stack contents if a zero override leaves the axes unwritten. */
    first.unk0 = first.unk4 = first.unk8 = 0.0f;
    second = first;
#endif
    result = func_15137C64(&start, &end, &direction, &first, &second,
                           (struct17 *)from, (struct17 *)to, (struct17 *)overrideDirection);
    if (!result) return;
    if (result == 2) {
        scatter = 0;
        marks = 0;
    }
    /* Preserve IDO argument evaluation order on hosts that draw right to left. */
#if defined(__sgi) && !defined(__GNUC__)
    func_151DC034(&start, func_150ADA68() * 192.0f + 192.0f,
                   (u32)func_150ADA20() % 101U + 155, (func_150ADA20() & 7) + 15,
                   kind, slot, context);
#else
    {
        f32 size = func_150ADA68();
        u32 alpha = (u32)func_150ADA20();
        u32 life = func_150ADA20();
        func_151DC034(&start, size * 192.0f + 192.0f,
                       alpha % 101U + 155, (life & 7) + 15,
                       kind, slot, context);
    }
#endif
    {
        f32 y, x;
        struct17 velocity;
        s32 count;
        count = (func_150ADA20() & 3) + 4;
        while (count > 0) {
            f32 scale = func_150ADA68() * 0.0929f + 0.0643f;
#if defined(__sgi) && !defined(__GNUC__)
            func_15143874(func_150ADA20() & 255, func_150ADA68() * 50.0f, &x, &y);
#else
            {
                u32 angle = func_150ADA20();
                f32 radius = func_150ADA68();
                func_15143874(angle & 255, radius * 50.0f, &x, &y);
            }
#endif
            velocity.unk0 = (direction.unk0 * 100.0f + first.unk0 * x + second.unk0 * y) * scale;
            velocity.unk4 = (direction.unk4 * 100.0f + first.unk4 * x + second.unk4 * y) * scale;
            velocity.unk8 = (direction.unk8 * 100.0f + first.unk8 * x + second.unk8 * y) * scale;
            /* Keep the zero-width draw and the radius range below in endpoint form. */
#if defined(__sgi) && !defined(__GNUC__)
            func_151DB5D0(kind, &end, &velocity, func_150ADA68() * 80.0f + 120.0f,
                           1.033617973f, 0.959544003f, func_150ADA68() * (1.0f - 1.0f),
                           (u32)func_150ADA20() % 31U + 30, (u32)func_150ADA20() % 156U + 100,
                           46, 5, 0, slot, context);
#else
            {
                f32 size = func_150ADA68();
                f32 drift = func_150ADA68();
                u32 life = (u32)func_150ADA20();
                u32 alpha = (u32)func_150ADA20();
                func_151DB5D0(kind, &end, &velocity, size * 80.0f + 120.0f,
                               1.033617973f, 0.959544003f, drift * (1.0f - 1.0f),
                               life % 31U + 30, alpha % 156U + 100,
                               46, 5, 0, slot, context);
            }
#endif
            count--;
        }
    }
    if (scatter) {
        f32 y, x;
        struct17 offset;
        s16 count;
        count = (func_150ADA20() & 3) + 4;
        while (count) {
#if defined(__sgi) && !defined(__GNUC__)
            func_15143874(func_150ADA20() & 255, func_150ADA68() * (8.0f - 6.0f) + 6.0f, &x, &y);
#else
            {
                u32 angle = func_150ADA20();
                f32 radius = func_150ADA68();
                func_15143874(angle & 255, radius * (8.0f - 6.0f) + 6.0f, &x, &y);
            }
#endif
            offset.unk0 = first.unk0 * x + second.unk0 * y;
            offset.unk4 = first.unk4 * x + second.unk4 * y;
            offset.unk8 = first.unk8 * x + second.unk8 * y;
#if defined(__sgi) && !defined(__GNUC__)
            func_151DA6F8(&start, &offset, 0.0f, (u32)func_150ADA20() % 6U + 8, 255,
                           func_150ADA68() * 1.30000007f + 1.9f,
                           (u32)func_150ADA20() % 3U + 4, 0, 1.0f, 1.0f, 1, kind,
                           0, 16, 15, 0, slot, context);
#else
            {
                u32 life = (u32)func_150ADA20();
                f32 scale = func_150ADA68();
                u32 type = (u32)func_150ADA20();
                func_151DA6F8(&start, &offset, 0.0f, life % 6U + 8, 255,
                               scale * 1.30000007f + 1.9f,
                               type % 3U + 4, 0, 1.0f, 1.0f, 1, kind,
                               0, 16, 15, 0, slot, context);
            }
#endif
            count--;
        }
    }
    if (marks && D_800BE616) {
        s32 count;
#if defined(__sgi) && !defined(__GNUC__)
        u32 pad;
#endif
        s32 surfaceAddress;
        f32 y, x;
        u32 surface[5];
        struct17 point;
        f32 distance;
        s32 material;
        surfaceAddress = (s32)surface;
        count = (func_150ADA20() & 3) + 3;
        while (count) {
#if defined(__sgi) && !defined(__GNUC__)
            func_15143874(func_150ADA20() & 255, func_150ADA68() * 140.0f, &x, &y);
#else
            {
                u32 angle = func_150ADA20();
                f32 radius = func_150ADA68();
                func_15143874(angle & 255, radius * 140.0f, &x, &y);
            }
#endif
            if (func_150AC9C0(end.unk0, end.unk4, end.unk8,
                              direction.unk0 * 100.0f + first.unk0 * x + second.unk0 * y,
                              direction.unk4 * 100.0f + first.unk4 * x + second.unk4 * y,
                              direction.unk8 * 100.0f + first.unk8 * x + second.unk8 * y,
                              0, (void *)surfaceAddress, &point.unk0, &point.unk4, &point.unk8,
                              &distance, &material, 0, 0.0f) &&
                func_15145C90(material) && distance < D_800A464C) {
#if defined(__sgi) && !defined(__GNUC__)
                func_151D9B8C(kind, func_150ADA68() * 16.0f + 25.0f,
                               (u32)func_150ADA20() % 156U + 100, surfaceAddress, &point,
                               (u32)func_150ADA20() % 101U + 100, 1, 1, 1, slot, context);
#else
                {
                    f32 size = func_150ADA68();
                    u32 alpha = (u32)func_150ADA20();
                    u32 life = (u32)func_150ADA20();
                    func_151D9B8C(kind, size * 16.0f + 25.0f,
                                   alpha % 156U + 100, surfaceAddress, &point,
                                   life % 101U + 100, 1, 1, 1, slot, context);
                }
#endif
            }
            count--;
        }
    }
}

void func_151036B4(f32 *, u8, s32);
void func_151C577C(f32 *, f32 *, f32 *, s32, s32, s32, u8, s32);
void func_151C329C(f32 *, u8, s32);

/* Select the impact response. A world hit has no actor and uses the basic burst. */
void func_15137610(u8 *actor, f32 *start, f32 *end, f32 *direction, u8 slot, s32 context) {
    s32 effect;

    if (actor) {
        if (!*(void **)(actor + 0x1D4)) return;
        if ((actor[0x74] & 15) == 15) return;
        if (actor[0x1CA] <= 0) return;
        switch (actor[4]) {
            case 5: case 173: case 174: case 175:
                effect = 3;
                break;
            case 91: case 112: case 166: case 178: case 180:
                func_151036B4(start, slot, context);
                effect = 2;
                break;
            case 40: case 119: case 138: case 140:
                if (func_150ADA20() & 1) return;
                effect = 2;
                break;
            case 66:
                if (func_150ADA20() & 3) return;
                effect = 2;
                break;
            case 90: case 95: case 116: case 117: case 122: case 141: case 177:
                if (actor[0x125] == 255) {
                    if (func_150ADA20() & 31) return;
                    effect = 1;
                } else {
                    if (actor[0x125] || actor[0x104]) return;
                    effect = 1;
                }
                break;
            default:
                if (actor[0x125] || actor[0x104]) return;
                effect = 0;
                break;
        }
    } else {
        effect = 0;
    }

    switch (effect) {
        case 1:
            func_151C577C(start, end, direction, 1, 1, 1, slot, context);
            break;
        case 2:
            func_151C329C(start, slot, context);
            break;
        case 3:
            func_15136F50(start, end, direction, 1, slot, context);
            break;
        case 0:
        default:
            func_15136F50(start, end, direction, 0, slot, context);
            break;
    }
}
extern u8 D_800A3FE6[];
extern f32 D_800A481C, D_800A4820, D_800A4824;
s32 func_1514672C(Position161520 *);
typedef void *SurfaceModelFactory(const Position161520 *, const Position161520 *, f32,
                                  const Position161520 *, const Position161520 *, f32,
                                  s16, u8, u32, f32, u8, u8, u8, s32);
SurfaceModelFactory func_151B5BF0, func_151B6010;

/* Emit the actor burst and add surface effects when the sampled floor allows them. */
void func_1513783C(u8 *actor, u8 channel, s32 context) {
    Position161520 position;
    f32 width, height, scale;
    Position161520 point;
    Ground161520 ground;
    s32 type;
    u8 special;
    Position161520 origin, velocity, rotation, spin;
    SurfaceModelFactory *spawn;

    if (actor == NULL) return;
    type = func_15134070(actor);
    if (type == 99) return;
    scale = (*(f32 *)(actor + 0x150) + *(f32 *)(actor + 0x14C)) * 0.5f;
    func_1515C244(actor, &position, &width, &height);
    func_1504715C(&ground, actor);
    point.x = position.x;
    point.y = position.y + 100.0f;
    point.z = position.z;
    if (!func_1514672C(&point)) return;
    if (func_15046C80(&point, 0, point.y - 500.0f, &ground)) {
        special = (ground.flags & 1) ? 1 : 0;
        point.y = ground.height;
    } else {
        point = position;
        special = 0;
    }
    func_1513A24C(&position, D_80089A20[type] + 2, D_800A3C30, D_800A3F14[type] - 2,
                  scale, type, D_800A3F64[type], actor, &ground, channel, context);
    if (D_800A3FE6[type * 16] != 2) {
        func_1513A48C(&position, channel, context);
        if (special) {
            /* IDO draws arguments left to right. Keep that order on native compilers. */
#if defined(__sgi) && !defined(__GNUC__)
            func_15136698((func_150ADA68() * 25.0f + 75.0f) * D_800A481C,
                          (func_150ADA68() * 106.0f + 75.0f) * D_800A4820,
                          (u32)func_150ADA20() % 101U + 155,
                          (u32)func_150ADA20() % 101U + 100,
                          (u32)func_150ADA20() % 56U + 203,
                          ground.vertices, &point, 1, 1, channel, context);
#else
            {
                f32 first = func_150ADA68();
                f32 second = func_150ADA68();
                u32 red = (u32)func_150ADA20() % 101U + 155;
                u32 green = (u32)func_150ADA20() % 101U + 100;
                u32 duration = (u32)func_150ADA20() % 56U + 203;
                func_15136698((first * 25.0f + 75.0f) * D_800A481C,
                              (second * 106.0f + 75.0f) * D_800A4820,
                              red, green, duration, ground.vertices, &point, 1, 1, channel, context);
            }
#endif
            if (func_150ADA20() & 1) spawn = func_151B5BF0;
            else spawn = func_151B6010;
            origin.x = point.x;
            origin.y = point.y + 10.0f;
            origin.z = point.z;
            velocity.z = velocity.y = velocity.x = 0.0f;
            rotation.x = func_150ADA68() * 360.0f;
            rotation.y = func_150ADA68() * 360.0f;
            rotation.z = func_150ADA68() * 360.0f;
            spin.z = spin.y = spin.x = 0.0f;
            spawn(&origin, &velocity, (func_150ADA68() * 101.0f + 600.0f) * D_800A4824,
                  &rotation, &spin, 0.0f, 1000, 255, 255, 1.0f, 3, 0, channel, context);
        }
    }
    func_15145A50((struct127 *)actor);
}

s32 func_15145128(struct17 *, struct17 *, f32 *, f32 *);
s32 func_15146078(struct17 *, struct17 *, struct17 *);

/* A lone endpoint supplies both positions. Only a derived direction is normalized. */
s32 func_15137C64(struct17 *start, struct17 *end, struct17 *direction,
                  struct17 *first, struct17 *second, struct17 *from, struct17 *to,
                  struct17 *overrideDirection) {
    f32 length, reciprocal;

    if (from && to) {
        *start = *from;
        *end = *to;
    } else if (from) {
        *start = *from;
        *end = *from;
    } else if (to) {
        *start = *to;
        *end = *to;
    } else {
        return 0;
    }
    if (!overrideDirection) {
        direction->unk0 = end->unk0 - start->unk0;
        direction->unk4 = end->unk4 - start->unk4;
        direction->unk8 = end->unk8 - start->unk8;
        if (!func_15145128(direction, direction, &length, &reciprocal)) {
            return 0;
        }
    } else {
        *direction = *overrideDirection;
    }
    if (!func_15146078(direction, first, second)) {
        return 2;
    }
    return 1;
}

s32 func_15137E10(struct102 *arg0) {
    arg0->unk74 = (func_150ADA68() * 50.0f + 580.0f) * D_800A4828;
    return 1;
}
/* Interpolate the trail sample and submit the variant with mode 0. */
void func_15137E60(Position161520 *position, Position161520 *direction, Position161520 *positionStep,
                   Position161520 *directionStep, f32 time, Trail161520 *trail) {
    f32 sample[3], axis[3], velocity[3];
    f32 angle;
    s16 lifetime;
    u8 alpha;
    f32 scale;

    func_15137F30(&position->x, &direction->x, &positionStep->x, &directionStep->x, time,
                  trail, sample, axis, velocity, &angle, &lifetime, &alpha, &scale);
    func_151D9014(sample, velocity, 0, angle, lifetime, alpha, scale, 0,
                  1.0f, 1.0f, 1, 0, 1, 0, trail->header[0xC], trail->header[1]);
}

extern f32 D_800A482C;

/* Interpolate both trail endpoints and scale their separation into a velocity. */
void func_15137F30(f32 *position, f32 *direction, f32 *positionStep, f32 *directionStep,
                   f32 time, void *context, f32 *sample, f32 *axis, f32 *velocity,
                   f32 *angle, s16 *lifetime, u8 *alpha, f32 *scale) {
    sample[0] = positionStep[0] * time + position[0];
    sample[1] = positionStep[1] * time + position[1];
    sample[2] = positionStep[2] * time + position[2];
    axis[0] = directionStep[0] * time + direction[0];
    axis[1] = directionStep[1] * time + direction[1];
    axis[2] = directionStep[2] * time + direction[2];
    velocity[0] = (axis[0] - sample[0]) * ((Trail161520 *)context)->value;
    velocity[1] = (axis[1] - sample[1]) * ((Trail161520 *)context)->value;
    velocity[2] = (axis[2] - sample[2]) * ((Trail161520 *)context)->value;
    *angle = (func_150ADA68() * 217.0f + (-456.0f)) * D_800A482C;
    *lifetime = (u32)func_150ADA20() % 31U + 30;
    *alpha = (u32)func_150ADA20() % 156U + 100;
    *scale = func_150ADA68() * 35.0f + 40.0f;
}

s32 func_151380B4(struct102 *arg0, s32 arg1, s32 arg2) {
    s32 temp = arg0->unk1D4;
    if (temp == 0) {
        return 0;
    }
    if ((*(u8*)((u8*)arg0 + 0x74) & 0xF) == 0xF) {
        return 0;
    }
    func_15143134((f32 *)((arg1 << 4) + (s32)&D_800A3FD8), (f32 *)arg2, (u8 *)(temp + 0x300));
    return 1;
}
/* Actor-attached effect and positional sound packet. */
typedef struct {
    u8 ownerTag;
    u8 pad01[3];
    u8 *owner;
    u8 attachment;
    u8 pad09[3];
    f32 parameters[6];
    u8 mode;
    u8 pad25;
    s16 activeFrames;
    s16 restartDelay;
    s16 lifetime;
    s16 soundHandle;
    s8 startCallback;
    s8 transformCallback;
    s8 updateCallback;
    u8 pad31[3];
    f32 rate;
    u8 flags;
    s8 finishCallback;
} ActorSoundEffect161520;
extern u8 D_800A4058[], D_800A4068[];

/* Attach the selected actor effect and keep its positional sound handle.
 * Category 2 has no attached effect; special descriptors use actor lifetime flags.
 * Unassigned packet padding retains its original guest stack contents. */
void func_15138120(struct102 *actor, s32 type, u8 attached) {
    ActorSoundEffect161520 packet;
    u8 *descriptor = (u8 *)&D_800A3FD8 + type * 16;
    s32 category = descriptor[0xE];

    if (category == 2) {
        return;
    }
    packet.ownerTag = ((u8 *)actor)[0x3B];
    packet.owner = (u8 *)actor;
    if (attached != 0) {
        packet.attachment = 12;
    } else {
        packet.attachment = 1;
    }
    packet.parameters[0] = 0.0f;
    packet.parameters[1] = 0.0f;
    packet.parameters[2] = 0.0f;
    packet.parameters[3] = 0.0f;
    packet.parameters[5] = 0.0f;
    packet.parameters[4] = 20.0f;
    packet.mode = 2;
    packet.activeFrames = 40;
    packet.restartDelay = 16;
    if (descriptor == D_800A4058 || descriptor == D_800A4068) {
        if (*(u32 *)((u8 *)actor + 0x94) & 0xE) {
            packet.lifetime = 120;
        } else {
            packet.lifetime = 240;
        }
    } else {
        packet.lifetime = 600;
    }
    packet.startCallback = 5;
    if (category == 0) {
        packet.transformCallback = 5;
    } else {
        packet.transformCallback = 6;
    }
    packet.updateCallback = -1;
    packet.flags = 0;
    packet.finishCallback = -1;
    packet.rate = 1.0f;
    packet.soundHandle = func_1000FA64(0x4FE,
        (s16)(s32)*(f32 *)((u8 *)actor + 0x14),
        (s16)(s32)*(f32 *)((u8 *)actor + 0x18),
        (s16)(s32)*(f32 *)((u8 *)actor + 0x1C),
        24000, 600, 300, (s32)func_1000EBC4, (void *)120, 0, 0, 0);
    func_15134DAC((s32)&packet, 0);
}

/* Point effect descriptor passed to the trail factory. */
typedef struct {
    Position161520 position;
    f32 timeBase, timeRange, scaleBase, scaleRange, radiusBase, radiusRange;
    s16 countBase, countRange, requestSelectorBase, requestSelectorRange;
    s16 durationBase, durationRange, modeBase, modeRange;
    u8 selector, private35[3];
    f32 opaqueChance;
    s16 firstValue, secondValue;
    s32 requestValue;
} LocalizedTrailInput;
typedef struct { s16 firstAngleBase, firstAngleRange, secondAngleBase, secondAngleRange; } AngularTrailInput;
typedef struct { AngularTrailInput angular; LocalizedTrailInput localized; } PointEffectDescriptor161520;
extern u8 D_800A3FE6[];
extern f32 D_800A4830, D_800A4834, D_800A4838, D_800A483C, D_800A4840;
void func_15153F18(void *, void *, s32, s32, s32);

/* Submit the point descriptor unless the selected effect type is disabled. */
void func_151382E0(Position161520 *position, s32 type, struct ActorEffectSurface *surface, u8 group, s32 context) {
    u32 channel = group;
    u8 category = D_800A3FE6[type * 16];
    PointEffectDescriptor161520 descriptor;
    if (category != 2) {
        descriptor.localized.position = *position;
        descriptor.localized.timeBase = D_800A4830;
        descriptor.localized.timeRange = D_800A4834;
        descriptor.localized.scaleBase = D_800A4838;
        descriptor.localized.scaleRange = D_800A483C;
        descriptor.localized.radiusBase = 4.0f;
        descriptor.localized.radiusRange = 9.0f;
        descriptor.localized.countBase = 18;
        descriptor.localized.countRange = 7;
        descriptor.angular.firstAngleBase = 0;
        descriptor.angular.firstAngleRange = 255;
        descriptor.angular.secondAngleBase = -63;
        descriptor.angular.secondAngleRange = 78;
        descriptor.localized.requestSelectorBase = 3;
        descriptor.localized.requestSelectorRange = 3;
        descriptor.localized.durationBase = 20;
        descriptor.localized.durationRange = 30;
        descriptor.localized.modeBase = 155;
        descriptor.localized.modeRange = 100;
        descriptor.localized.firstValue = 16;
        descriptor.localized.secondValue = 15;
        descriptor.localized.requestValue = 0;
        descriptor.localized.opaqueChance = D_800A4840;
        descriptor.localized.selector = category == 1 ? 1 : 0;
        func_15153F18(&descriptor.angular, &descriptor.localized, (s32)surface, channel, context);
    }
}

typedef struct {
    int items[2];
} PartTable161520_2;
typedef struct {
    int items[3];
} PartTable161520_3;
typedef struct {
    int items[4];
} PartTable161520_4;
extern PartTable161520_3 D_800A4118;
extern PartTable161520_3 D_800A4124;
extern PartTable161520_4 D_800A4130;
extern PartTable161520_4 D_800A4140;
extern PartTable161520_2 D_800A4150;
extern PartTable161520_2 D_800A4158;

typedef struct {
    f32 size, drag, width, height;
    Position161520 axis, scale, position, velocity, spin;
    f32 angle;
    s32 value;
    s16 life, id;
    u8 flag;
    s32 data;
    u8 bytes[12];
    u8 *owner;
    u8 group;
    s16 first, last;

} PointSpawn161520;
typedef struct {
    u8 pad[12];
    u16 id;
    u8 mode, unused;
} SurfaceType161520;
extern s32 D_800A4018, D_800A4028, D_800A4038;
extern f32 D_800A4844, D_800A4848, D_800A484C, D_800A4850, D_800A4854, D_800A4858, D_800A485C, D_800A4860,
    D_800A4864, D_800A4868;
void func_1503F404(void *, f32 *, f32 *, f32 *, f32 *, f32 *, f32 *, f32 *, f32 *, f32 *);

void *func_1513264C(void *, s32, s32, void *, s32, u8, s32);
void *func_15132A4C(void *, s32, s32, s32, u8, s32);

/* Emit the point effect, then add the matching attachment or each unmasked part. */
void func_15138424(struct102 *source, Position161520 *position, s32 type, struct ActorEffectSurface *surface,
                   u8 group, s32 context) {
    Position161520 axis;
    SurfaceType161520 *desc;
    PointSpawn161520 e;
    Position161520 a, b;

    func_1503F404(*(u8 **)((u8 *)source + 468) + 768, &a.x, &a.y, &a.z, &axis.x, &axis.y, &axis.z, &b.x, &b.y,
                  &b.z);
    desc = (SurfaceType161520 *)((u8 *)&D_800A3FD8 + type * 16);
    e.scale.x = 1.0f;
    e.size = 20.0f;
    e.drag = D_800A4844;
    if (desc->mode == 1) {
        e.scale.y = 1.0f;
    } else {
        e.scale.y = 0.0f;
    }
    if (desc->mode == 2) {
        e.scale.y = 2.0f;
    }
    e.scale.z = 1.0f;
    e.value = 14825;
    e.spin.y = 0;
    e.life = (u32)func_150ADA20() % 51 + 250;
    e.id = desc->id;
    e.width = e.height = ((*(f32 *)((u8 *)source + 332) + *(f32 *)((u8 *)source + 336)) * 0.5f) *
                         ((void *)desc == &D_800A40C8 ? D_800A4848 : 1.0f);
    e.angle = (func_150ADA68() * 292.0f + D_800A484C) * D_800A4850;
    e.position = *position;
    {

        /* IDO evaluates the two angle draws before the speed draw. */
        func_15143794(func_150ADA20() & 255, (u32)func_150ADA20() % 21 - 83, func_150ADA68() * 8.0f + 9.0f,
                      &e.velocity);
    }
    e.axis = axis;
    e.spin.x = (func_150ADA68() * D_800A4854 + D_800A4858) * D_800A485C;
    e.spin.z = (func_150ADA68() * D_800A4860 + D_800A4864) * D_800A4868;
    e.flag = 0;
    e.data = 0;
    e.bytes[0] = 255;
    e.bytes[1] = 13;
    e.bytes[2] = 0;
    e.bytes[3] = 8;
    e.bytes[4] = 0;
    e.bytes[5] = 0;
    e.bytes[6] = 0;
    e.bytes[7] = 0;
    e.bytes[8] = 2;
    e.bytes[10] = 1;
    e.owner = (u8 *)source;
    e.group = ((u8 *)source)[59];
    e.first = 12;
    e.last = 21;
    func_1513264C(&e, 3, 255, surface, 0, group, context);
    if ((void *)desc == &D_800A4018) {
        /* Stop at the first attached part. */
        PartTable161520_3 keys = D_800A4118;
        u8 i = 0, found = 0;
        for (; i < 3 && !found;) {
            if (func_1503195C((struct127 *)source, keys.items[i], 0)) {
                found = 1;
            } else {
                i++;
            }
        }
        if (found) {
            PartTable161520_3 ids = D_800A4124;
            e.id = ids.items[i];
            func_15132A4C(&e, 3, 255, 0, group, context);
        }
    } else if ((void *)desc == &D_800A4028) {
        PartTable161520_4 masks = D_800A4130;
        u8 i;
        PartTable161520_4 ids = D_800A4140;
        for (i = 0; i < 4; i++) {
            if (!(*(s32 *)((u8 *)source + 148) & masks.items[i])) {
                e.id = ids.items[i];
                func_15132A4C(&e, 3, 255, 0, group, context);
            }
        }
    } else if ((void *)desc == &D_800A4038) {
        PartTable161520_2 masks = D_800A4150;
        u8 i;
        PartTable161520_2 ids = D_800A4158;
        for (i = 0; i < 2; i++) {
            if (!(*(s32 *)((u8 *)source + 148) & masks.items[i])) {
                e.id = ids.items[i];
                func_15132A4C(&e, 3, 255, 0, group, context);
            }
        }
    }
}


/* Damp a ground rebound, stop small motion and emit the contact effect. */
s32 func_151389A8(ReboundEffect161520 *state, f32 previousX, f32 previousY,
                 f32 previousZ, f32 groundHeight, s32 surfaceAddress) {
    struct17 point;
    u32 second;
    u32 first;
    f32 noise;
    s32 kind;

    state->position[1] = state->extent + groundHeight;
    state->velocity[0] *= state->damping;
    state->velocity[1] *= -state->damping;
    state->velocity[2] *= state->damping;
    state->rotationVelocity[0] *= state->damping;
    state->rotationVelocity[1] *= state->damping;
    state->rotationVelocity[2] *= state->damping;
    if (fabsf(state->velocity[1]) < 4.0f) {
        state->velocity[0] = 0.0f;
        state->flags &= 0xFFFFFF96U;
        state->velocity[1] = 0.0f;
        state->velocity[2] = 0.0f;
        state->rotationVelocity[0] = 0.0f;
        state->rotationVelocity[1] = 0.0f;
        state->rotationVelocity[2] = 0.0f;
        state->friction = 0.0f;
    }
    if (state->mode != 2.0f) {
        point.unk0 = state->position[0];
        point.unk4 = groundHeight;
        point.unk8 = state->position[2];
        if (state->mode != 0.0f) kind = 1;
        else kind = 0;
        noise = func_150ADA68();
        first = (u32)func_150ADA20();
        second = (u32)func_150ADA20();
        func_151D9B8C((u8)kind,
            (noise * D_800A486C + D_800A4870) *
                ((state->firstExtent + state->secondExtent) * 0.5f),
            (u8)(first % 101U + 100U), surfaceAddress, &point,
            (s16)(second % 101U + 80U), 1, 1, 0, state->priority, state->identity);
        state->timer = 0.0f;
    }
    return 1;
}


/* Actor point effects are compiled in game/translation_units/161520_actor_point_effects.c. */
extern f32 D_800A48C4, D_800A48D0, D_800A48D4, D_800A48D8, D_800A48DC,
           D_800A48E0, D_800A48E4, D_800A48F0, D_800A48F4;
extern u8 D_800A4160[];
extern s32 D_800A4168[], D_800A4178[];
extern Position161520 D_800A4188[];
extern f32 D_800A41B8[];

/* The mask selects attached parts. The remaining parts fly off independently. */
void func_15138E98(struct102 *source, vertex *point, u8 extra, struct ActorEffectSurface *surface,
                   u8 slot, s32 context) {
    /* Stack gaps keep the three independent spawn records at their retail offsets. */
#if defined(__sgi) && !defined(__GNUC__)
    s32 pad;
#endif
    Position161520 axis;
    u8 choice = (u32)func_150ADA20() % 6;

    {
        PointSpawn161520 e;
        u8 i, bit;
#if defined(__sgi) && !defined(__GNUC__)
        u8 pad;
#endif
        u8 tag = 12;
        u8 *created;

        /* Distinct spellings of unity prevent IDO from pooling the scale loads. */
        e.size = 1.f;
        e.drag = 1.0f;
        e.width = e.height = (*(f32 *)((u8 *)source + 0x150) + *(f32 *)((u8 *)source + 0x14C)) * 0.5f;
        e.axis.x = e.axis.y = e.axis.z = 0.0f;
        e.scale.x = 1.00f;
        e.scale.y = 1.000f;
        e.scale.z = 1.0000f;
        e.position.x = e.position.y = e.position.z = 0.0f;
        e.velocity.x = e.velocity.y = e.velocity.z = 0.0f;
        e.spin.x = e.spin.y = e.spin.z = 0.0f;
        e.angle = 0.0f;
        e.value = 0x101900;
        e.life = 100;
        e.flag = 5;
        e.data = 0;
        e.bytes[0] = 255;
        e.bytes[1] = 0;
        e.bytes[2] = 0;
        e.bytes[3] = 0;
        e.bytes[4] = 0;
        e.bytes[5] = 0;
        e.bytes[6] = 0;
        e.bytes[7] = 0;
        e.bytes[8] = 5;
        e.bytes[10] = 1;
        e.owner = (u8 *)source;
        e.group = ((u8 *)source)[0x3B];
        e.first = 12;
        e.last = 21;
        for (i = 0, bit = 1; i < 4; i++, bit <<= 1) {
            if (D_800A4160[choice] & bit) {
                e.id = D_800A4168[i];
                created = func_15132A4C(&e, 3, 255, 1, slot, context);
                if (created) memcpy(created + 0x170, &tag, 1);
            }
        }
    }
    if (!*(void **)((u8 *)source + 0x1D4) || (((u8 *)source)[0x74] & 15) == 15) return;
    func_1513A5E0((Position161520 *)point, slot, context);
    {
#if defined(__sgi) && !defined(__GNUC__)
        u32 pad;
#endif
        Position161520 a, b;
        u8 i, bit;
        PointSpawn161520 e;

        func_1503F404(*(u8 **)((u8 *)source + 0x1D4) + 0x300, &a.x, &a.y, &a.z, &axis.x, &axis.y,
                      &axis.z, &b.x, &b.y, &b.z);
        e.size = 1e0f;
        e.drag = D_800A48C4;
        e.width = e.height = (*(f32 *)((u8 *)source + 0x150) + *(f32 *)((u8 *)source + 0x14C)) * 0.5f;
        e.axis = axis;
        e.scale.x = 1.e0f;
        e.scale.y = 0.0f;
        e.scale.z = 1.0e0f;
        e.spin.y = 0.0f;
        e.flag = 0;
        e.data = 0;
        e.bytes[0] = 255;
        e.bytes[2] = 0;
        e.bytes[4] = 0;
        e.bytes[5] = 0;
        e.bytes[6] = 0;
        e.bytes[7] = 0;
        e.bytes[10] = 1;
        e.owner = (u8 *)source;
        e.group = ((u8 *)source)[0x3B];
        e.first = 12;
        e.last = 21;
        e.value = 0x1039E9;
        e.bytes[1] = 13;
        e.bytes[8] = 2;
        e.bytes[3] = 9;
        for (i = 0, bit = 1; i < 4; i++, bit <<= 1) {
            if (!(D_800A4160[choice] & bit)) {
                e.id = D_800A4178[i];
                func_15143134(&D_800A4188[i].x, &e.position.x, *(u8 **)((u8 *)source + 0x1D4) + 0x300);
#if defined(__sgi) && !defined(__GNUC__)
                func_15143794(func_150ADA20() & 255, (u32)func_150ADA20() % 35 - 84,
                              func_150ADA68() * D_800A48D0 + 3.0f, &e.velocity);
#else
                {
                    u32 yaw = func_150ADA20();
                    u32 pitch = func_150ADA20();
                    func_15143794(yaw & 255, pitch % 35 - 84,
                                  func_150ADA68() * D_800A48D0 + 3.0f, &e.velocity);
                }
#endif
                e.spin.x = func_150ADA68() * 30.7460022f + (-15.3730011f);
                e.spin.z = func_150ADA68() * 30.7460022f + (-15.3730011f);
                e.angle = func_150ADA68() * D_800A48D4 + D_800A48D8;
                e.life = (u32)func_150ADA20() % 101 + 60;
                func_1513264C(&e, 3, 255, surface, 0, slot, context);
            }
        }
    }
    if (extra) {
#if defined(__sgi) && !defined(__GNUC__)
        u8 pad[8];
#endif
        PointSpawn161520 e;

        e.size = 1.00e0f;
        e.drag = D_800A48DC;
        e.width = e.height = (*(f32 *)((u8 *)source + 0x150) + *(f32 *)((u8 *)source + 0x14C)) * 0.5f;
        e.axis = axis;
        e.scale.x = 1.000e0f;
        e.scale.y = 1.0000e0f;
        e.scale.z = 1e+0f;
        e.spin.y = 0.0f;
        e.flag = 0;
        e.data = 0;
        e.bytes[0] = 255;
        e.bytes[2] = 0;
        e.bytes[4] = 0;
        e.bytes[5] = 0;
        e.bytes[6] = 0;
        e.bytes[7] = 0;
        e.bytes[10] = 1;
        e.owner = (u8 *)source;
        e.group = ((u8 *)source)[0x3B];
        e.first = 12;
        e.last = 21;
        e.value = 0x1039E9;
        e.bytes[1] = 13;
        e.bytes[8] = 2;
        e.bytes[3] = 11;
        e.id = 72;
        func_15143134(D_800A41B8, &e.position.x, *(u8 **)((u8 *)source + 0x1D4) + 0x300);
#if defined(__sgi) && !defined(__GNUC__)
        func_15143794(func_150ADA20() & 255, (func_150ADA20() & 15) - 60,
                      func_150ADA68() * D_800A48E0 + D_800A48E4, &e.velocity);
#else
        {
            u32 yaw = func_150ADA20();
            u32 pitch = func_150ADA20();
            func_15143794(yaw & 255, (pitch & 15) - 60,
                          func_150ADA68() * D_800A48E0 + D_800A48E4, &e.velocity);
        }
#endif
        e.spin.x = func_150ADA68() * 48.158001f + (-24.079f);
        e.spin.z = func_150ADA68() * 48.158001f + (-24.079f);
        e.angle = func_150ADA68() * D_800A48F0 + D_800A48F4;
        e.life = (u32)func_150ADA20() % 61 + 100;
        func_1513264C(&e, 3, 255, surface, 0, slot, context);
    }
}

extern f32 D_800A48F8, D_800A48FC;

/* This rebound leaves the timer running and selects a duration of 80 through 223. */
s32 func_15139578(ReboundEffect161520 *state, f32 previousX, f32 previousY,
                 f32 previousZ, f32 groundHeight, s32 surfaceAddress) {
    struct17 point;
    u32 second;
    u32 first;
    f32 noise;
    s32 kind;

    state->position[1] = state->extent + groundHeight;
    state->velocity[0] *= state->damping;
    state->velocity[1] *= -state->damping;
    state->velocity[2] *= state->damping;
    state->rotationVelocity[0] *= state->damping;
    state->rotationVelocity[1] *= state->damping;
    state->rotationVelocity[2] *= state->damping;
    if (fabsf(state->velocity[1]) < 4.0f) {
        state->velocity[0] = 0.0f;
        state->flags &= 0xFFFFFF96U;
        state->velocity[1] = 0.0f;
        state->velocity[2] = 0.0f;
        state->rotationVelocity[0] = 0.0f;
        state->rotationVelocity[1] = 0.0f;
        state->rotationVelocity[2] = 0.0f;
        state->friction = 0.0f;
    }
    if (state->mode != 2.0f) {
        point.unk0 = state->position[0];
        point.unk4 = groundHeight;
        point.unk8 = state->position[2];
        if (state->mode != 0.0f) kind = 1;
        else kind = 0;
        noise = func_150ADA68();
        first = (u32)func_150ADA20();
        second = (u32)func_150ADA20();
        func_151D9B8C((u8)kind,
            (noise * D_800A48F8 + D_800A48FC) *
                ((state->firstExtent + state->secondExtent) * 0.5f),
            (u8)(first % 101U + 100U), surfaceAddress, &point,
            (s16)(second % 144U + 80U), 1, 1, 0, state->priority, state->identity);
    }
    return 1;
}

extern f32 D_800A4900, D_800A4904, D_800A4908, D_800A490C, D_800A4914, D_800A4918, D_800A491C;
extern u8 D_800A41C4[];
extern s32 D_800A41C8[], D_800A41D8[];
extern Position161520 D_800A41E8[];
void *func_151C5F44(void *, f32 *, f32, f32, u8, s16, f32, u8, void *, u8, s32);

/* Scale both sets of parts to the actor and scatter particles at the impact point. */
void func_15139768(struct102 *source, vertex *point, f32 scale, struct ActorEffectSurface *surface,
                   u8 slot, s32 context) {
    f32 minSpin;
    Position161520 axis;
    u8 choice = func_150ADA20() & 3;

    {
        PointSpawn161520 e;
        u8 i, bit;
#if defined(__sgi) && !defined(__GNUC__)
        u8 pad;
#endif
        u8 tag = 12;
        u8 *created;

        /* Distinct spellings of unity prevent IDO from pooling the scale loads. */
        e.size = 1.f;
        e.drag = 1.0f;
        e.width = e.height = (*(f32 *)((u8 *)source + 0x150) + *(f32 *)((u8 *)source + 0x14C)) * 0.5f * scale;
        e.axis.x = e.axis.y = e.axis.z = 0.0f;
        e.scale.x = 1.00f;
        e.scale.y = 1.000f;
        e.scale.z = 1.0000f;
        e.position.x = e.position.y = e.position.z = 0.0f;
        e.velocity.x = e.velocity.y = e.velocity.z = 0.0f;
        e.spin.x = e.spin.y = e.spin.z = 0.0f;
        e.angle = 0.0f;
        e.value = 0x101900;
        e.life = 100;
        e.flag = 5;
        e.data = 0;
        e.bytes[0] = 255;
        e.bytes[1] = 0;
        e.bytes[2] = 0;
        e.bytes[3] = 0;
        e.bytes[4] = 0;
        e.bytes[5] = 0;
        e.bytes[6] = 0;
        e.bytes[7] = 0;
        e.bytes[8] = 5;
        e.bytes[10] = 1;
        e.owner = (u8 *)source;
        e.group = ((u8 *)source)[0x3B];
        e.first = 12;
        e.last = 21;
        for (i = 0, bit = 1; i < 4; i++, bit <<= 1) {
            if (D_800A41C4[choice] & bit) {
                e.id = D_800A41C8[i];
                created = func_15132A4C(&e, 3, 255, 1, slot, context);
                if (created) memcpy(created + 0x170, &tag, 1);
            }
        }
    }
    if (!*(void **)((u8 *)source + 0x1D4) || (((u8 *)source)[0x74] & 15) == 15) return;
    {
        s32 count;
#if defined(__sgi) && !defined(__GNUC__)
        u32 pad;
#endif
        Position161520 velocity;

        count = (func_150ADA20() & 3) + 5;
        while (count > 0) {
#if defined(__sgi) && !defined(__GNUC__)
            func_15143794(func_150ADA20() & 255, (u32)func_150ADA20() % 71 - 60,
                          func_150ADA68() * 6.0f + 6.0f, &velocity);
            func_151C5F44(point, &velocity.x, func_150ADA68() * D_800A4900 + D_800A4904,
                          0.95086497f, (u32)func_150ADA20() % 66 + 190,
                          (u32)func_150ADA20() % 45 + 44, func_150ADA68() * 20.0f + 50.0f,
                          0, surface, slot, context);
#else
            /* Preserve the order of the seven random draws on other compilers. */
            u32 yaw = func_150ADA20();
            u32 pitch = func_150ADA20();
            f32 speed = func_150ADA68();
            f32 parameter;
            u32 alpha, life;

            func_15143794(yaw & 255, pitch % 71 - 60, speed * 6.0f + 6.0f, &velocity);
            parameter = func_150ADA68();
            alpha = func_150ADA20();
            life = func_150ADA20();
            func_151C5F44(point, &velocity.x, parameter * D_800A4900 + D_800A4904,
                          0.95086497f, alpha % 66 + 190, life % 45 + 44,
                          func_150ADA68() * 20.0f + 50.0f, 0, surface, slot, context);
#endif
            count--;
        }
    }
    {
        Position161520 a, b;
        u8 i, bit;
        PointSpawn161520 e;

        func_1503F404(*(u8 **)((u8 *)source + 0x1D4) + 0x300, &a.x, &a.y, &a.z, &axis.x, &axis.y,
                      &axis.z, &b.x, &b.y, &b.z);
        e.size = 1e0f;
        e.drag = D_800A4908;
        e.width = e.height = (*(f32 *)((u8 *)source + 0x150) + *(f32 *)((u8 *)source + 0x14C)) * 0.5f * scale;
        e.axis = axis;
        e.scale.x = 1.e0f;
        e.scale.y = 1.00e0f;
        e.scale.z = 1.0e0f;
        e.spin.y = 0.0f;
        e.flag = 0;
        e.data = 0;
        e.bytes[0] = 255;
        e.bytes[2] = 0;
        e.bytes[4] = 0;
        e.bytes[5] = 0;
        e.bytes[6] = 0;
        e.bytes[7] = 0;
        e.bytes[10] = 1;
        e.owner = (u8 *)source;
        e.group = ((u8 *)source)[0x3B];
        e.first = 12;
        e.last = 21;
        e.value = 0x1039E9;
        e.bytes[1] = 13;
        e.bytes[8] = 2;
        e.bytes[3] = 9;
        minSpin = D_800A490C;
        for (i = 0, bit = 1; i < 4; i++, bit <<= 1) {
            if (!(D_800A41C4[choice] & bit)) {
                e.id = D_800A41D8[i];
                func_15143134(&D_800A41E8[i].x, &e.position.x, *(u8 **)((u8 *)source + 0x1D4) + 0x300);
#if defined(__sgi) && !defined(__GNUC__)
                func_15143794(func_150ADA20() & 255, (u32)func_150ADA20() % 35 - 84,
                              func_150ADA68() * D_800A4914 + 3.0f, &e.velocity);
#else
                {
                    u32 yaw = func_150ADA20();
                    u32 pitch = func_150ADA20();
                    func_15143794(yaw & 255, pitch % 35 - 84,
                                  func_150ADA68() * D_800A4914 + 3.0f, &e.velocity);
                }
#endif
                e.spin.x = func_150ADA68() * 30.7460022f + minSpin;
                e.spin.z = func_150ADA68() * 30.7460022f + minSpin;
                e.angle = func_150ADA68() * D_800A4918 + D_800A491C;
                e.life = (u32)func_150ADA20() % 101 + 60;
                func_1513264C(&e, 3, 255, surface, 0, slot, context);
            }
        }
    }
}

extern f32 D_800A4920, D_800A4924;
extern u8 D_800A4218[];
extern s32 D_800A421C[], D_800A4228[];
extern Position161520 D_800A4234[];

/* Default actor effect. Only the middle mask keeps the third part attached. */
void func_15139D74(struct102 *source, vertex *point, struct ActorEffectSurface *surface,
                   u8 slot, s32 context) {
    /* Stack gaps keep the two independent spawn records at their retail offsets. */
#if defined(__sgi) && !defined(__GNUC__)
    s32 pad;
#endif
    Position161520 axis;
    u8 choice = (u32)func_150ADA20() % 3;

    {
        PointSpawn161520 e;
        u8 i, bit;
#if defined(__sgi) && !defined(__GNUC__)
        u8 pad;
#endif
        u8 tag = 12;
        u8 *created;

        e.size = 1.0f;
        e.drag = 1.0f;
        e.width = e.height = (*(f32 *)((u8 *)source + 0x150) + *(f32 *)((u8 *)source + 0x14C)) * 0.5f;
        e.axis.x = e.axis.y = e.axis.z = 0.0f;
        e.scale.x = 1.0f;
        e.scale.y = 1.0f;
        e.scale.z = 1.0f;
        e.position.x = e.position.y = e.position.z = 0.0f;
        e.velocity.x = e.velocity.y = e.velocity.z = 0.0f;
        e.spin.x = e.spin.y = e.spin.z = 0.0f;
        e.angle = 0.0f;
        e.value = 0x101900;
        e.life = 400;
        e.flag = 5;
        e.data = 0;
        e.bytes[0] = 255;
        e.bytes[1] = 0;
        e.bytes[2] = 0;
        e.bytes[3] = 0;
        e.bytes[4] = 0;
        e.bytes[5] = 0;
        e.bytes[6] = 0;
        e.bytes[7] = 0;
        e.bytes[8] = 5;
        e.bytes[10] = 1;
        e.owner = (u8 *)source;
        e.group = ((u8 *)source)[0x3B];
        e.first = 12;
        e.last = 21;
        for (i = 0, bit = 1; i < 3; i++, bit <<= 1) {
            if (D_800A4218[choice] & bit) {
                e.id = D_800A421C[i];
                created = func_15132A4C(&e, 3, 255, 1, slot, context);
                if (created) memcpy(created + 0x170, &tag, 1);
            }
        }
    }
    if (!*(void **)((u8 *)source + 0x1D4) || (((u8 *)source)[0x74] & 15) == 15) return;
    func_1513A5E0((Position161520 *)point, slot, context);
    {
#if defined(__sgi) && !defined(__GNUC__)
        u32 pad;
#endif
        Position161520 a, b;
        u8 i, bit;
        PointSpawn161520 e;
        f32 minAngle;
#if defined(__sgi) && !defined(__GNUC__)
        s32 tail;
#endif

        func_1503F404(*(u8 **)((u8 *)source + 0x1D4) + 0x300, &a.x, &a.y, &a.z, &axis.x, &axis.y,
                      &axis.z, &b.x, &b.y, &b.z);
        e.size = 1.0f;
        e.drag = D_800A4920;
        e.width = e.height = (*(f32 *)((u8 *)source + 0x150) + *(f32 *)((u8 *)source + 0x14C)) * 0.5f;
        e.axis = axis;
        e.scale.x = 1.0f;
        e.scale.y = 0.0f;
        e.scale.z = 1.0f;
        e.spin.y = 0.0f;
        e.flag = 0;
        e.data = 0;
        e.bytes[0] = 255;
        e.bytes[2] = 0;
        e.bytes[4] = 0;
        e.bytes[5] = 0;
        e.bytes[6] = 0;
        e.bytes[7] = 0;
        e.bytes[10] = 1;
        e.owner = (u8 *)source;
        e.group = ((u8 *)source)[0x3B];
        e.first = 12;
        e.last = 21;
        e.value = 0x1039E9;
        e.bytes[1] = 13;
        e.bytes[8] = 2;
        e.bytes[3] = 9;
        minAngle = D_800A4924;
        for (i = 0, bit = 1; i < 3; i++, bit <<= 1) {
            if (!(D_800A4218[choice] & bit)) {
                e.id = D_800A4228[i];
                func_15143134(&D_800A4234[i].x, &e.position.x, *(u8 **)((u8 *)source + 0x1D4) + 0x300);
#if defined(__sgi) && !defined(__GNUC__)
                func_15143794(func_150ADA20() & 255, (u32)func_150ADA20() % 35 - 84,
                              func_150ADA68() * 6.12f + 3.0f, &e.velocity);
#else
                {
                    u32 yaw = func_150ADA20();
                    u32 pitch = func_150ADA20();
                    func_15143794(yaw & 255, pitch % 35 - 84,
                                  func_150ADA68() * 6.12f + 3.0f, &e.velocity);
                }
#endif
                e.spin.x = func_150ADA68() * 30.7460022f + (-15.3730011f);
                e.spin.z = func_150ADA68() * 30.7460022f + (-15.3730011f);
                e.angle = func_150ADA68() * 0.208f + minAngle;
                e.life = (u32)func_150ADA20() % 101 + 60;
                func_1513264C(&e, 3, 255, surface, 0, slot, context);
            }
        }
    }
}

typedef struct {
    s32 count;
    s32 countRange;
    Position161520 position;
    s16 angle;
    s16 angleRange;
    s16 pitch;
    s16 pitchRange;
    f32 speed;
    f32 speedRange;
    f32 vertical;
    f32 verticalRange;
    s16 lifetime;
    s16 lifetimeRange;
    f32 scale;
    f32 scaleRange;
    f32 spread;
    f32 alternateChance;
    u8 identity;
} ExtendedPointConfiguration161520;

typedef struct {
    s32 kind;
    u16 value;
    u8 command;
    s32 count;
} PointModifier161520;

typedef struct { u16 values[4]; } PointChoiceTable161520;
extern PointChoiceTable161520 D_800A4258;
extern f32 D_800A4938, D_800A493C, D_800A4940;
extern f32 D_800A4944, D_800A4948, D_800A494C;
void func_1515080C(ExtendedPointConfiguration161520 *, s32 *, f32 *, s32,
    PointModifier161520 *, s32, u8, u8, s8, void *, f32, u8, u8, u8, s32);
void func_15133E3C(s32, u8);

/* Build the selected point effect and its optional actor-dependent modifier. */
void func_1513A24C(Position161520 *position, s32 *selectors, f32 *scales,
    s32 limit, f32 scale, u8 kind, u8 identity, u8 *actor,
    void *transform, u8 channel, s32 context) {
    ExtendedPointConfiguration161520 packet;
    PointModifier161520 modifier;
    s32 variant;

    packet.count = 40;
    packet.countRange = 0;
    packet.position = *position;
    packet.angle = 0;
    packet.angleRange = 255;
    packet.lifetime = 480;
    packet.lifetimeRange = 240;
    /* Keep these scalar updates: IDO retains both signed-zero products. */
    packet.scale = 1.0;
    packet.scaleRange = 0.0;
    packet.scale *= scale;
    packet.scaleRange *= scale;
    packet.alternateChance = 1.0f;
    packet.identity = identity;
    modifier.kind = 4;
    variant = -1;
    packet.pitch = -64;
    packet.pitchRange = 12;
    packet.speed = 13.0f;
    packet.speedRange = 5.0f;
    packet.vertical = D_800A4938;
    packet.verticalRange = D_800A493C;
    packet.spread = D_800A4940;

    switch (kind) {
        case 19:
            if (D_800BE9F0 == 60) {
                packet.alternateChance = 0.0f;
            }
            break;
        case 13:
            packet.pitch = -46;
            packet.pitchRange = 20;
            packet.speed = 15.0f;
            packet.speedRange = 8.0f;
            packet.vertical = D_800A4944;
            packet.verticalRange = D_800A4948;
            packet.spread = D_800A494C;
            break;
        case 1: {
            PointChoiceTable161520 choices = D_800A4258;
            s32 index;
            index = actor[0x128];
            if (index >= 4) {
                index = 3;
            }
            modifier.value = choices.values[index];
            modifier.command = 6;
            modifier.count = 3;
            variant = 1;
            break;
        }
    }
    /* The modifier's remaining object bytes are unset outside kind one. */
    func_1515080C(&packet, selectors, scales, limit, &modifier, 12,
        6, 1, variant, transform, 5.0f, 1,
        D_800BE616 ? 1 : 0, channel, context);
    func_15133E3C(0, 0x45);
}
/* Submit a copied position and fixed effect parameters for this channel. */
void func_1513A48C(Position161520 *position, u8 channel, s32 context) {
    Configuration161520 packet;
    f32 scale = D_800A4950;

    packet.count = 8;
    packet.countRange = 4;
    packet.position = *position;
    packet.angle = 0;
    packet.angleRange = 255;
    packet.pitch = -55;
    packet.pitchRange = 32;
    packet.speed = 10.0f;
    packet.speedRange = 9.0f;
    packet.vertical = D_800A4954;
    packet.verticalRange = D_800A4958;
    packet.lifetime = 40;
    packet.lifetimeRange = 20;
    packet.scale = scale;
    packet.scaleRange = scale;
    packet.spread = D_800A495C;
    func_15152190(&packet, &D_800A4260, &D_800A4264, 1, 0.0f, 1, channel, context);
}
void func_1513A594(struct127 *arg0, s32 arg1, s32 arg2, u8 arg3, s32 arg4) {
    func_1513A5E0((Position161520 *)arg1, arg3, arg4);
    (void) *(struct255 *volatile *) &arg0->unk1D4;
}

extern f32 D_800A4964, D_800A4968, D_800A496C;
extern s32 D_800A4268[];
extern f32 D_800A4270[];

/* Submit a two-resource burst at the supplied position. */
void func_1513A5E0(Position161520 *position, u8 channel, s32 context) {
    Configuration161520 packet;

    packet.count = 7;
    packet.countRange = 7;
    packet.position = *position;
    packet.angle = 0;
    packet.angleRange = 255;
    packet.pitch = -50;
    packet.pitchRange = 27;
    packet.speed = 4.0f;
    packet.speedRange = 4.0f;
    packet.vertical = D_800A4964;
    packet.verticalRange = D_800A4968;
    packet.lifetime = 25;
    packet.lifetimeRange = 40;
    packet.scale = 0.0201f;
    packet.scaleRange = 0.0201f;
    packet.spread = D_800A496C;
    func_15152190(&packet, D_800A4268, D_800A4270, 2, 0.0f, 1, channel, context);
}

extern f32 D_800A4970, D_800A4974;
extern u8 D_800A4278[];
extern s32 D_800A4280[], D_800A4290[];
extern Position161520 D_800A42A0[];

/* Actor types 0 and 7 share six masks for the four attached and detached parts. */
void func_1513A6E0(struct102 *source, vertex *point, struct ActorEffectSurface *surface,
                   u8 slot, s32 context) {
    /* Stack gaps keep the two independent spawn records at their retail offsets. */
#if defined(__sgi) && !defined(__GNUC__)
    s32 pad;
#endif
    Position161520 axis;
    u8 choice = (u32)func_150ADA20() % 6;

    {
        PointSpawn161520 e;
        u8 i, bit;
#if defined(__sgi) && !defined(__GNUC__)
        u8 pad;
#endif
        u8 tag = 12;
        u8 *created;

        e.size = 1.0f;
        e.drag = 1.0f;
        e.width = e.height = (*(f32 *)((u8 *)source + 0x150) + *(f32 *)((u8 *)source + 0x14C)) * 0.5f;
        e.axis.x = e.axis.y = e.axis.z = 0.0f;
        e.scale.x = 1.0f;
        e.scale.y = 1.0f;
        e.scale.z = 1.0f;
        e.position.x = e.position.y = e.position.z = 0.0f;
        e.velocity.x = e.velocity.y = e.velocity.z = 0.0f;
        e.spin.x = e.spin.y = e.spin.z = 0.0f;
        e.angle = 0.0f;
        e.value = 0x101900;
        e.life = 100;
        e.flag = 5;
        e.data = 0;
        e.bytes[0] = 255;
        e.bytes[1] = 0;
        e.bytes[2] = 0;
        e.bytes[3] = 0;
        e.bytes[4] = 0;
        e.bytes[5] = 0;
        e.bytes[6] = 0;
        e.bytes[7] = 0;
        e.bytes[8] = 5;
        e.bytes[10] = 1;
        e.owner = (u8 *)source;
        e.group = ((u8 *)source)[0x3B];
        e.first = 12;
        e.last = 21;
        for (i = 0, bit = 1; i < 4; i++, bit <<= 1) {
            if (D_800A4278[choice] & bit) {
                e.id = D_800A4280[i];
                created = func_15132A4C(&e, 3, 255, 1, slot, context);
                if (created) memcpy(created + 0x170, &tag, 1);
            }
        }
    }
    if (!*(void **)((u8 *)source + 0x1D4) || (((u8 *)source)[0x74] & 15) == 15) return;
    func_1513A5E0((Position161520 *)point, slot, context);
    {
#if defined(__sgi) && !defined(__GNUC__)
        u32 pad;
#endif
        Position161520 a, b;
        u8 i, bit;
        PointSpawn161520 e;
        f32 minAngle;
#if defined(__sgi) && !defined(__GNUC__)
        s32 tail;
#endif

        func_1503F404(*(u8 **)((u8 *)source + 0x1D4) + 0x300, &a.x, &a.y, &a.z, &axis.x, &axis.y,
                      &axis.z, &b.x, &b.y, &b.z);
        e.size = 1.0f;
        e.drag = D_800A4970;
        e.width = e.height = (*(f32 *)((u8 *)source + 0x150) + *(f32 *)((u8 *)source + 0x14C)) * 0.5f;
        e.axis = axis;
        e.scale.x = 1.0f;
        e.scale.y = 0.0f;
        e.scale.z = 1.0f;
        e.spin.y = 0.0f;
        e.flag = 0;
        e.data = 0;
        e.bytes[0] = 255;
        e.bytes[2] = 0;
        e.bytes[4] = 0;
        e.bytes[5] = 0;
        e.bytes[6] = 0;
        e.bytes[7] = 0;
        e.bytes[10] = 1;
        e.owner = (u8 *)source;
        e.group = ((u8 *)source)[0x3B];
        e.first = 12;
        e.last = 21;
        e.value = 0x1039E9;
        e.bytes[1] = 13;
        e.bytes[8] = 2;
        e.bytes[3] = 9;
        minAngle = D_800A4974;
        for (i = 0, bit = 1; i < 4; i++, bit <<= 1) {
            if (!(D_800A4278[choice] & bit)) {
                e.id = D_800A4290[i];
                func_15143134(&D_800A42A0[i].x, &e.position.x, *(u8 **)((u8 *)source + 0x1D4) + 0x300);
#if defined(__sgi) && !defined(__GNUC__)
                func_15143794(func_150ADA20() & 255, (u32)func_150ADA20() % 35 - 84,
                              func_150ADA68() * 6.12f + 3.0f, &e.velocity);
#else
                {
                    u32 yaw = func_150ADA20();
                    u32 pitch = func_150ADA20();
                    func_15143794(yaw & 255, pitch % 35 - 84,
                                  func_150ADA68() * 6.12f + 3.0f, &e.velocity);
                }
#endif
                e.spin.x = func_150ADA68() * 30.7460022f + (-15.3730011f);
                e.spin.z = func_150ADA68() * 30.7460022f + (-15.3730011f);
                e.angle = func_150ADA68() * 0.208f + minAngle;
                e.life = (u32)func_150ADA20() % 101 + 60;
                func_1513264C(&e, 3, 255, surface, 0, slot, context);
            }
        }
    }
}

extern f32 D_800A4988, D_800A498C;
extern u8 D_800A42D0[];
extern s32 D_800A42D4[][2], D_800A42E4[][2];
extern Position161520 D_800A42F4[][2];

/* Types 8 and 9 select separate pairs of part IDs and offsets.
 * Keep context on the stack for retail's repeated loads at each submission. */
void func_1513ABB8(struct102 *source, vertex *point, u8 variant, struct ActorEffectSurface *surface,
                   u8 slot, volatile s32 context) {
    /* Stack gaps keep the two independent spawn records at their retail offsets. */
#if defined(__sgi) && !defined(__GNUC__)
    s32 pad;
#endif
    Position161520 axis;
    u8 choice = (u32)func_150ADA20() % 3;

    {
        PointSpawn161520 e;
        u8 i, bit;
#if defined(__sgi) && !defined(__GNUC__)
        u8 pad;
#endif
        u8 tag = 12;
        u8 *created;

        e.size = 1.0f;
        e.drag = 1.0f;
        e.width = e.height = (*(f32 *)((u8 *)source + 0x150) + *(f32 *)((u8 *)source + 0x14C)) * 0.5f;
        e.axis.x = e.axis.y = e.axis.z = 0.0f;
        e.scale.x = 1.0f;
        e.scale.y = 1.0f;
        e.scale.z = 1.0f;
        e.position.x = e.position.y = e.position.z = 0.0f;
        e.velocity.x = e.velocity.y = e.velocity.z = 0.0f;
        e.spin.x = e.spin.y = e.spin.z = 0.0f;
        e.angle = 0.0f;
        e.value = 0x101900;
        e.life = 100;
        e.flag = 5;
        e.data = 0;
        e.bytes[0] = 255;
        e.bytes[1] = 0;
        e.bytes[2] = 0;
        e.bytes[3] = 0;
        e.bytes[4] = 0;
        e.bytes[5] = 0;
        e.bytes[6] = 0;
        e.bytes[7] = 0;
        e.bytes[8] = 5;
        e.bytes[10] = 1;
        e.owner = (u8 *)source;
        e.group = ((u8 *)source)[0x3B];
        e.first = 12;
        e.last = 21;
        for (i = 0, bit = 1; i < 2; i++, bit <<= 1) {
            if (D_800A42D0[choice] & bit) {
                e.id = D_800A42D4[variant][i];
                created = func_15132A4C(&e, 3, 255, 1, slot, context);
                if (created) memcpy(created + 0x170, &tag, 1);
            }
        }
    }
    if (!*(void **)((u8 *)source + 0x1D4) || (((u8 *)source)[0x74] & 15) == 15) return;
    func_1513A5E0((Position161520 *)point, slot, context);
    {
#if defined(__sgi) && !defined(__GNUC__)
        u32 pad;
#endif
        Position161520 a, b;
        u8 i, bit;
        PointSpawn161520 e;
        f32 minAngle;
#if defined(__sgi) && !defined(__GNUC__)
        s32 tail;
#endif

        func_1503F404(*(u8 **)((u8 *)source + 0x1D4) + 0x300, &a.x, &a.y, &a.z, &axis.x, &axis.y,
                      &axis.z, &b.x, &b.y, &b.z);
        e.size = 1.0f;
        e.drag = D_800A4988;
        e.width = e.height = (*(f32 *)((u8 *)source + 0x150) + *(f32 *)((u8 *)source + 0x14C)) * 0.5f;
        e.axis = axis;
        e.scale.x = 1.0f;
        e.scale.y = 0.0f;
        e.scale.z = 1.0f;
        e.spin.y = 0.0f;
        e.flag = 0;
        e.data = 0;
        e.bytes[0] = 255;
        e.bytes[2] = 0;
        e.bytes[4] = 0;
        e.bytes[5] = 0;
        e.bytes[6] = 0;
        e.bytes[7] = 0;
        e.bytes[10] = 1;
        e.owner = (u8 *)source;
        e.group = ((u8 *)source)[0x3B];
        e.first = 12;
        e.last = 21;
        e.value = 0x1039E9;
        e.bytes[1] = 13;
        e.bytes[8] = 2;
        e.bytes[3] = 9;
        minAngle = D_800A498C;
        for (i = 0, bit = 1; i < 2; i++, bit <<= 1) {
            if (!(D_800A42D0[choice] & bit)) {
                e.id = D_800A42E4[variant][i];
                func_15143134(&D_800A42F4[variant][i].x, &e.position.x, *(u8 **)((u8 *)source + 0x1D4) + 0x300);
#if defined(__sgi) && !defined(__GNUC__)
                func_15143794(func_150ADA20() & 255, (u32)func_150ADA20() % 35 - 84,
                              func_150ADA68() * 6.12f + 3.0f, &e.velocity);
#else
                {
                    u32 yaw = func_150ADA20();
                    u32 pitch = func_150ADA20();
                    func_15143794(yaw & 255, pitch % 35 - 84,
                                  func_150ADA68() * 6.12f + 3.0f, &e.velocity);
                }
#endif
                e.spin.x = func_150ADA68() * 30.7460022f + (-15.3730011f);
                e.spin.z = func_150ADA68() * 30.7460022f + (-15.3730011f);
                e.angle = func_150ADA68() * 0.208f + minAngle;
                e.life = (u32)func_150ADA20() % 101 + 60;
                func_1513264C(&e, 3, 255, surface, 0, slot, context);
            }
        }
    }
}

void func_1513B0B8(struct102 *arg0, s32 arg1, u8 arg2) {
    s32 *ptr = &arg0->unk170;
    if (arg2 == 0x45) {
        if (--*ptr < 0) {
            arg0->unk60 |= 0x80;
        }
    }
}
extern f32 D_800A49A0, D_800A49A4;
extern u8 D_800A4324[];
extern s32 D_800A4328[], D_800A4330[];
extern Position161520 D_800A4338[];

/* Type 16 emits its point effect before checking whether the actor has a transform. */
void func_1513B0F8(struct102 *source, vertex *point, struct ActorEffectSurface *surface,
                   u8 slot, s32 context) {
    /* Stack gaps keep the two independent spawn records at their retail offsets. */
#if defined(__sgi) && !defined(__GNUC__)
    s32 pad;
#endif
    Position161520 axis;
    u8 choice;

    func_151036B4(&point->x, slot, context);
    choice = (u32)func_150ADA20() % 3;

    {
        PointSpawn161520 e;
        u8 i, bit;
#if defined(__sgi) && !defined(__GNUC__)
        u8 pad;
#endif
        u8 tag = 12;
        u8 *created;

        e.size = 1.0f;
        e.drag = 1.0f;
        e.width = e.height = (*(f32 *)((u8 *)source + 0x150) + *(f32 *)((u8 *)source + 0x14C)) * 0.5f;
        e.axis.x = e.axis.y = e.axis.z = 0.0f;
        e.scale.x = 1.0f;
        e.scale.y = 1.0f;
        e.scale.z = 1.0f;
        e.position.x = e.position.y = e.position.z = 0.0f;
        e.velocity.x = e.velocity.y = e.velocity.z = 0.0f;
        e.spin.x = e.spin.y = e.spin.z = 0.0f;
        e.angle = 0.0f;
        e.value = 0x101900;
        e.life = 100;
        e.flag = 5;
        e.data = 0;
        e.bytes[0] = 255;
        e.bytes[1] = 0;
        e.bytes[2] = 0;
        e.bytes[3] = 0;
        e.bytes[4] = 0;
        e.bytes[5] = 0;
        e.bytes[6] = 0;
        e.bytes[7] = 0;
        e.bytes[8] = 5;
        e.bytes[10] = 1;
        e.owner = (u8 *)source;
        e.group = ((u8 *)source)[0x3B];
        e.first = 12;
        e.last = 21;
        for (i = 0, bit = 1; i < 2; i++, bit <<= 1) {
            if (D_800A4324[choice] & bit) {
                e.id = D_800A4328[i];
                created = func_15132A4C(&e, 3, 255, 1, slot, context);
                if (created) memcpy(created + 0x170, &tag, 1);
            }
        }
    }
    if (!*(void **)((u8 *)source + 0x1D4) || (((u8 *)source)[0x74] & 15) == 15) return;
    {
#if defined(__sgi) && !defined(__GNUC__)
        u32 pad;
#endif
        Position161520 a, b;
        u8 i, bit;
        PointSpawn161520 e;
        f32 minAngle;
#if defined(__sgi) && !defined(__GNUC__)
        s32 tail;
#endif

        func_1503F404(*(u8 **)((u8 *)source + 0x1D4) + 0x300, &a.x, &a.y, &a.z, &axis.x, &axis.y,
                      &axis.z, &b.x, &b.y, &b.z);
        e.size = 1.0f;
        e.drag = D_800A49A0;
        e.width = e.height = (*(f32 *)((u8 *)source + 0x150) + *(f32 *)((u8 *)source + 0x14C)) * 0.5f;
        e.axis = axis;
        e.scale.x = 1.0f;
        e.scale.y = 2.0f;
        e.scale.z = 1.0f;
        e.spin.y = 0.0f;
        e.flag = 0;
        e.data = 0;
        e.bytes[0] = 255;
        e.bytes[2] = 0;
        e.bytes[4] = 0;
        e.bytes[5] = 0;
        e.bytes[6] = 0;
        e.bytes[7] = 0;
        e.bytes[10] = 1;
        e.owner = (u8 *)source;
        e.group = ((u8 *)source)[0x3B];
        e.first = 12;
        e.last = 21;
        e.value = 0x1039E9;
        e.bytes[1] = 13;
        e.bytes[8] = 2;
        e.bytes[3] = 9;
        minAngle = D_800A49A4;
        for (i = 0, bit = 1; i < 2; i++, bit <<= 1) {
            if (!(D_800A4324[choice] & bit)) {
                e.id = D_800A4330[i];
                func_15143134(&D_800A4338[i].x, &e.position.x, *(u8 **)((u8 *)source + 0x1D4) + 0x300);
#if defined(__sgi) && !defined(__GNUC__)
                func_15143794(func_150ADA20() & 255, (u32)func_150ADA20() % 35 - 84,
                              func_150ADA68() * 6.12f + 3.0f, &e.velocity);
#else
                {
                    u32 yaw = func_150ADA20();
                    u32 pitch = func_150ADA20();
                    func_15143794(yaw & 255, pitch % 35 - 84,
                                  func_150ADA68() * 6.12f + 3.0f, &e.velocity);
                }
#endif
                e.spin.x = func_150ADA68() * 30.7460022f + (-15.3730011f);
                e.spin.z = func_150ADA68() * 30.7460022f + (-15.3730011f);
                e.angle = func_150ADA68() * 0.208f + minAngle;
                e.life = (u32)func_150ADA20() % 101 + 60;
                func_1513264C(&e, 3, 255, surface, 0, slot, context);
            }
        }
    }
}
