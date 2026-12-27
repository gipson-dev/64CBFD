#include <ultra64.h>
#include "structs.h"
struct260 *func_15149130(s16, s8, s8, s8, u8, u8, struct37 *, u8, s32);
void *memcpy(void *, const void *, u32);
typedef struct {
    u8 *owner;
    f32 phase;
    f32 rate;
    s8 updateCallback, emitCallback;
} OwnerMatrixEmissionState1368C0;


/* Non-matching placeholders for the text-only asm slice asm/1368C0.s. */

typedef struct {
    u8 *owner;
    u8 ownerId;
    f32 phase;
    f32 rate;
    s8 updateCallback;
    s8 emitCallback;
} OwnerEmissionState1368C0;
/* Create a value payload with the owner's captured identity and signed settings. */
void *func_15109410(u8 *owner, s16 lifetime, s8 first, s8 second, f32 value,
                   u32 extraBytes, u8 selector, s32 category) {
    u8 *created;
    OwnerEmissionState1368C0 payload;
    s16 duration;
    u8 flags;

    if (owner == NULL) {
        return NULL;
    }
    flags = 0;
    if (lifetime < 0) {
        duration = 300;
    } else {
        flags = 1;
        duration = lifetime;
    }
    payload.phase = 0.0f;
    payload.rate = value;
    payload.updateCallback = first;
    payload.emitCallback = second;
    payload.owner = owner;
    payload.ownerId = owner[0x3B];
    created = (u8 *)func_15149130(duration, -1, 0x1A, -1, flags, 0x1A,
                                 (struct37 *)(extraBytes + sizeof(payload)), selector, category);
    if (created != NULL) {
        memcpy(created + 0x28, &payload, sizeof(payload));
    }
    return created;
}


typedef struct {
    f32 x, y, z;
} CompositeEffectPosition;

/* Transform arrays and typed descriptor copies share these actual vector objects. */
typedef union {
    CompositeEffectPosition composite;
    struct17 vector;
    f32 xyz[3];
} OwnerEffectVector1368C0;

extern f32 D_800A24B0[][3];
extern f32 D_800A2504[];
extern f32 D_800A251C;
extern f32 D_800A2520[][3];
extern f32 D_800BE9A4;
extern void (*D_80088C60[])(u8 *);
extern void (*D_80088C64[])(u8 *, OwnerEffectVector1368C0 *, OwnerEffectVector1368C0 *, OwnerEffectVector1368C0 *, OwnerEffectVector1368C0 *, OwnerEffectVector1368C0 *);
f32 func_150ADA68(void);
void func_15143134(f32 *, f32 *, u8 *);
s32 func_15145128(struct17 *, struct17 *, f32 *, f32 *);

/* Emit weighted samples along the owner's transformed segment chain. */
void func_151094FC(u8 *effect) {
    f32 remaining;
    u8 *owner;
    OwnerEffectVector1368C0 position;
    OwnerEffectVector1368C0 start;
    OwnerEffectVector1368C0 end;
    OwnerEffectVector1368C0 reference;
    OwnerEffectVector1368C0 direction;
    f32 local[3];
    OwnerEmissionState1368C0 *state;
    s32 segment;
    f32 sample;
    f32 (*point)[3];
    u8 *matrix;

    state = (OwnerEmissionState1368C0 *)(effect + 0x28);
    owner = state->owner;
    if (*(s32 *)owner == 0 || state->ownerId != owner[0x3B]) {
        *(s16 *)(effect + 0x0E) = -1;
        return;
    }
    state->phase += state->rate * D_800A251C * D_800BE9A4;
    if (state->emitCallback != -1 && *(u8 **)(owner + 0x1D4) != NULL) {
        while (state->phase > 1.0f) {
            remaining = func_150ADA68() * D_800A251C;
            segment = 0;
            while (D_800A2504[segment] < remaining) {
                remaining -= D_800A2504[segment];
                segment++;
            }
            sample = func_150ADA68();
            point = &D_800A24B0[segment];
            local[0] = point[0][0] + (point[1][0] - point[0][0]) * sample;
            local[1] = point[0][1] + (point[1][1] - point[0][1]) * sample;
            local[2] = point[0][2] + (point[1][2] - point[0][2]) * sample;
            matrix = *(u8 **)(owner + 0x1D4) + 0x240;
            func_15143134(local, position.xyz, matrix);
            func_15143134(point[0], start.xyz, matrix);
            func_15143134(point[1], end.xyz, matrix);
            func_15143134(D_800A2520[segment], reference.xyz, matrix);
            sample = func_150ADA68();
            direction.xyz[0] = (reference.xyz[0] - end.xyz[0]) * sample + end.xyz[0] - start.xyz[0];
            direction.xyz[1] = (reference.xyz[1] - end.xyz[1]) * sample + end.xyz[1] - start.xyz[1];
            direction.xyz[2] = (reference.xyz[2] - end.xyz[2]) * sample + end.xyz[2] - start.xyz[2];
            func_15145128(&direction.vector, &direction.vector, NULL, NULL);
            D_80088C64[state->emitCallback](effect, &position, &start, &end, &reference, &direction);
            state->phase -= 1.0f;
        }
    } else {
        while (state->phase > 1.0f) {
            state->phase -= 1.0f;
        }
    }
    if (state->updateCallback != -1) {
        D_80088C60[state->updateCallback](effect);
    }
}



typedef struct {
    s32 baseCount;
    s32 countRange;
    CompositeEffectPosition position;
    f32 field14Base;
    f32 field18Range;
    f32 field1CBase;
    f32 field20Range;
    f32 radiusBase;
    f32 radiusRange;
    s16 firstBase;
    s16 firstRange;
    s16 secondBase;
    s16 secondRange;
    s32 headerByteBase;
    s32 headerByteRange;
    s16 headerShortBase;
    s16 headerShortRange;
    u16 field40;
    u8 fixed42;
    u8 fixed43;
    u8 fixed44;
    u8 byteBase45;
    u8 byteBase46;
    u8 byteBase47;
    u8 byteBase48;
    u8 byteRange49;
    u8 byteRange4A;
    u8 byteRange4B;
    u8 byteRange4C;
    u8 byteBase4D;
    u8 byteBase4E;
    u8 byteBase4F;
    u8 byteBase50;
    u8 byteRange51;
    u8 byteRange52;
    u8 byteRange53;
    u8 byteRange54;
    u8 byteBase55;
    u8 byteRange56;
    u8 fixed57;
    u8 fixed58;
    u8 padding59[3];
    s32 field5C;
    s32 field60;
    s16 field64;
    s16 field66;
    s16 field68;
    u8 field6A;
    u8 padding6B;
    f32 field6C;
    s8 field70;
    s8 field71;
    u8 privateTail72[2];
} CompositeEffectInput;

extern f32 D_800A2634, D_800A2638, D_800A263C;
extern f32 D_800A2640, D_800A2644, D_800A2648, D_800A264C;
s32 func_150ADA20(void);
void *func_15130374(void *, u8, s32, u8, s32);
void func_15152B38(CompositeEffectInput *, u8, s32);

typedef struct {
    u32 flags00, flags04;
    s16 code08, lifetime;
    u32 zero0C, zero10;
    u8 rgba14[4], rgba18[4];
    u8 value1C, paletteIndex;
    s16 value1E, value20, value22;
    f32 scale, extentX, extentY;
    CompositeEffectPosition position, velocity, acceleration;
    f32 parameter;
    u32 flags58, reserved5C;
    u8 value60, value61;
    s8 value62, value63, value64, value65;
    u8 reserved66[2];
    s16 reserved68;
    u8 reserved6A[2];
    f32 reserved6C;
} SampledParticleDescriptor1368C0;

/* Submit a particle and a composite burst at the sampled position. */
void func_15109848(u8 *effect, OwnerEffectVector1368C0 *position,
                   OwnerEffectVector1368C0 *start, OwnerEffectVector1368C0 *end,
                   OwnerEffectVector1368C0 *reference, OwnerEffectVector1368C0 *direction) {
    SampledParticleDescriptor1368C0 particle;
    f32 speed;
    CompositeEffectInput burst;
    s32 secondFlag, firstFlag;

    speed = (func_150ADA68() * D_800A2634 + D_800A2638) * D_800A263C;
    particle.paletteIndex = 0x2B;
    particle.code08 = 0x4401;
    particle.flags00 = 0x200005;
    particle.flags04 = 0x20000;
    particle.lifetime = (func_150ADA20() & 15) + 10;
    particle.zero0C = 0;
    particle.zero10 = 0;
    particle.rgba14[0] = 255;
    particle.rgba14[1] = 255;
    particle.rgba14[2] = 255;
    particle.rgba14[3] = 255;
    particle.rgba18[0] = 255;
    particle.rgba18[1] = 255;
    particle.rgba18[2] = 255;
    particle.rgba18[3] = 255;
    particle.value1C = 255;
    particle.extentX = particle.extentY = func_150ADA68() * 25.0f + 35.0f;
    particle.position = position->composite;
    particle.velocity.x = 0.0f;
    particle.velocity.y = 0.0f;
    particle.velocity.z = 0.0f;
    particle.acceleration.x = direction->xyz[0] * speed;
    particle.acceleration.y = direction->xyz[1] * speed;
    particle.acceleration.z = direction->xyz[2] * speed;
    particle.value1E = 5;
    particle.value20 = 51;
    particle.value22 = 1;
    particle.parameter = 0.0f;
    particle.scale = 1.0f;
    firstFlag = (func_150ADA20() & 1) ? 0x40 : 0;
    secondFlag = (func_150ADA20() & 1) ? 0x80 : 0;
    /* Separate the fixed render bits to retain the retail IDO schedule. */
    particle.flags58 = secondFlag | 5 | firstFlag | 0x200 | 0x4000 | 0x8000;
    particle.value60 = 6;
    particle.value61 = 6;
    particle.value62 = -1;
    particle.value63 = -1;
    particle.value64 = -1;
    particle.value65 = 4;
    func_15130374(&particle, 1, 0, effect[0xC], effect[1]);

    burst.baseCount = 1;
    burst.countRange = 4;
    burst.position = position->composite;
    burst.field14Base = D_800A2640;
    burst.field18Range = D_800A2644;
    burst.field1CBase = D_800A2648;
    burst.field20Range = D_800A264C;
    burst.radiusBase = 2.0f;
    burst.radiusRange = 6.0f;
    burst.firstBase = 0;
    burst.firstRange = 255;
    burst.secondBase = -64;
    burst.secondRange = 46;
    burst.headerByteBase = 4;
    burst.headerByteRange = 3;
    burst.headerShortBase = 20;
    burst.headerShortRange = 15;
    burst.field40 = 1;
    burst.fixed42 = 12;
    burst.fixed43 = 2;
    burst.fixed44 = 3;
    burst.byteBase45 = 255;
    burst.byteBase46 = 255;
    burst.byteBase47 = 255;
    burst.byteBase48 = 255;
    burst.byteRange49 = 0;
    burst.byteRange4A = 0;
    burst.byteRange4B = 0;
    burst.byteRange4C = 0;
    burst.byteBase4D = 255;
    burst.byteBase4E = 255;
    burst.byteBase4F = 255;
    burst.byteBase50 = 255;
    burst.byteRange51 = 0;
    burst.byteRange52 = 0;
    burst.byteRange53 = 0;
    burst.byteRange54 = 0;
    burst.byteBase55 = 255;
    burst.byteRange56 = 0;
    burst.fixed57 = 3;
    burst.fixed58 = 36;
    burst.field5C = 0x200005;
    burst.field60 = 0x60600;
    burst.field64 = 10;
    burst.field66 = 25;
    burst.field68 = 1;
    burst.field6A = 0;
    burst.field6C = 1.0f;
    burst.field70 = -1;
    burst.field71 = 0;
    ((s8 *)burst.privateTail72)[0] = -1;
    ((s8 *)burst.privateTail72)[1] = -1;
    func_15152B38(&burst, effect[0xC], effect[1]);
}


typedef struct {
    f32 field00, field04, sizeStart, sizeEnd;
    CompositeEffectPosition rotation, scale, position, direction;
    f32 field40, field44, field48, field4C;
    u32 flags50;
    s16 lifetime, style;
    u8 field58, padding59[3];
    u32 field5C;
    u8 rgba60[4], rgba64[4], field68, padding69, kind, padding6B;
    u8 *owner;
    u8 ownerId, padding71;
    s16 field72, field74;
    u8 padding76[6];
} SampledSpriteDescriptor1368C0;

extern f32 D_800A2650, D_800A2654, D_800A2658;
extern f32 D_800A265C, D_800A2660, D_800A2664;
extern f32 D_800A2668, D_800A266C, D_800A2670;
extern f32 D_800A2674, D_800A2678, D_800A267C, D_800A2680;
void *func_15132A4C(void *, s32, s32, s32, u8, s32);

/* Emit a randomized sprite from the sampled position and direction. */
void func_15109C20(u8 *effect, OwnerEffectVector1368C0 *position,
                   OwnerEffectVector1368C0 *start, OwnerEffectVector1368C0 *end,
                   OwnerEffectVector1368C0 *reference, OwnerEffectVector1368C0 *direction) {
    OwnerEmissionState1368C0 *state;
    u8 *owner;
    f32 speed;
    SampledSpriteDescriptor1368C0 sprite;

    state = (OwnerEmissionState1368C0 *)(effect + 0x28);
    owner = state->owner;
    speed = (func_150ADA68() * D_800A2650 + D_800A2654) * D_800A2658;
    sprite.field00 = 1.0f;
    sprite.field04 = 1.0f;
    sprite.sizeStart = sprite.sizeEnd =
        (func_150ADA68() * D_800A265C + D_800A2660) * D_800A2664;
    sprite.rotation.x = func_150ADA68() * 360.0f;
    sprite.rotation.y = func_150ADA68() * 360.0f;
    sprite.rotation.z = func_150ADA68() * 360.0f;
    sprite.scale.x = 1.0f;
    sprite.scale.y = 1.0f;
    sprite.scale.z = 1.0f;
    sprite.position = position->composite;
    sprite.direction.x = direction->xyz[0] * speed;
    sprite.direction.y = direction->xyz[1] * speed;
    sprite.direction.z = direction->xyz[2] * speed;
    sprite.field40 = (func_150ADA68() * D_800A2668 + D_800A266C) * D_800A2670;
    sprite.field44 = 0.0f;
    sprite.field48 = (func_150ADA68() * D_800A2674 + D_800A2678) * D_800A267C;
    sprite.field4C = (func_150ADA68() * 124.0f + -231.0f) * D_800A2680;
    sprite.flags50 = 0x29E8;
    sprite.lifetime = (u32)func_150ADA20() % 15U + 20;
    sprite.style = (func_150ADA20() & 1) ? 35 : 36;
    sprite.field58 = 0;
    sprite.field5C = 0;
    sprite.rgba60[0] = 255;
    sprite.rgba60[1] = 8;
    sprite.rgba60[2] = 0;
    sprite.rgba60[3] = 0;
    sprite.rgba64[0] = 0;
    sprite.rgba64[1] = 0;
    sprite.rgba64[2] = 0;
    sprite.rgba64[3] = 0;
    sprite.field68 = 2;
    sprite.kind = effect[0x13] == 0x1A ? 1 : 2;
    sprite.owner = owner;
    sprite.ownerId = owner[0x3B];
    sprite.field72 = 10;
    sprite.field74 = 25;
    func_15132A4C(&sprite, 3, 255, 0, effect[0xC], effect[1]);
}


/* Create a matrix-emission payload with its rate and signed callbacks. */
void *func_15109ED4(u8 *owner, s16 lifetime, s8 updateCallback, s8 emitCallback, f32 rate,
                   u32 extraBytes, u8 selector, s32 category) {
    u8 *created;
    OwnerMatrixEmissionState1368C0 payload;
    s16 duration;
    u8 flags;

    if (owner == NULL) {
        return NULL;
    }
    flags = 0;
    if (lifetime < 0) {
        duration = 300;
    } else {
        flags = 1;
        duration = lifetime;
    }
    payload.phase = 0.0f;
    payload.rate = rate;
    payload.updateCallback = updateCallback;
    payload.emitCallback = emitCallback;
    payload.owner = owner;
    created = (u8 *)func_15149130(duration, -1, 0x1B, -1, flags, 0x1B,
                                 (struct37 *)(extraBytes + sizeof(payload)), selector, category);
    if (created != NULL) {
        memcpy(created + 0x28, &payload, sizeof(payload));
    }
    return created;
}

extern f32 D_800A2568[][3];
extern f32 D_800A25BC[][3];
void func_1511490C(f32 matrix[4][4], u8 *owner);
void func_150A7960(f32 matrix[4][4], f32 x, f32 y, f32 z,
                   f32 *outX, f32 *outY, f32 *outZ);

/* Emit weighted samples through the owner's rebuilt floating-point transform. */
void func_15109FB8(u8 *effect) {
    f32 remaining;
    f32 matrix[4][4];
    OwnerEffectVector1368C0 position;
    OwnerEffectVector1368C0 start;
    OwnerEffectVector1368C0 end;
    OwnerEffectVector1368C0 reference;
    OwnerEffectVector1368C0 direction;
    f32 x, y, z;
    f32 sample;
    OwnerMatrixEmissionState1368C0 *state;
    s32 segment;
    f32 (*point)[3];

    state = (OwnerMatrixEmissionState1368C0 *)(effect + 0x28);
    state->phase += state->rate * D_800A251C * D_800BE9A4;
    if (state->emitCallback != -1) {
        while (state->phase > 1.0f) {
            func_1511490C(matrix, state->owner);
            remaining = func_150ADA68();
            remaining = D_800A251C * remaining;
            segment = 0;
            while (D_800A2504[segment] < remaining) {
                remaining -= D_800A2504[segment];
                segment++;
            }
            sample = func_150ADA68();
            point = &D_800A2568[segment];
            x = point[0][0] + (point[1][0] - point[0][0]) * sample;
            y = point[0][1] + (point[1][1] - point[0][1]) * sample;
            z = point[0][2] + (point[1][2] - point[0][2]) * sample;
            func_150A7960(matrix, x, y, z,
                &position.xyz[0], &position.xyz[1], &position.xyz[2]);
            func_150A7960(matrix, point[0][0], point[0][1], point[0][2],
                &start.xyz[0], &start.xyz[1], &start.xyz[2]);
            func_150A7960(matrix, point[1][0], point[1][1], point[1][2],
                &end.xyz[0], &end.xyz[1], &end.xyz[2]);
            func_150A7960(matrix, D_800A25BC[segment][0], D_800A25BC[segment][1], D_800A25BC[segment][2],
                &reference.xyz[0], &reference.xyz[1], &reference.xyz[2]);
            sample = func_150ADA68();
            direction.xyz[0] = (reference.xyz[0] - end.xyz[0]) * sample + end.xyz[0] - start.xyz[0];
            direction.xyz[1] = (reference.xyz[1] - end.xyz[1]) * sample + end.xyz[1] - start.xyz[1];
            direction.xyz[2] = (reference.xyz[2] - end.xyz[2]) * sample + end.xyz[2] - start.xyz[2];
            func_15145128(&direction.vector, &direction.vector, NULL, NULL);
            D_80088C64[state->emitCallback](effect, &position, &start, &end, &reference, &direction);
            state->phase -= 1.0f;
        }
    } else {
        while (state->phase > 1.0f) {
            state->phase -= 1.0f;
        }
    }
    if (state->updateCallback != -1) {
        D_80088C60[state->updateCallback](effect);
    }
}


typedef struct {
    u8 *owner;
    u8 ownerId;
    f32 phase;
    f32 baseRate;
    f32 rateRange;
} OwnerParticleEmissionState1368C0;
extern f32 D_800A2684;
extern f32 D_800A2688;
void *memcpy(void *, const void *, u32);

/* Create a random-rate particle emitter with the owner's captured identity. */
void *func_1510A344(u8 *owner, s16 lifetime, u8 priority, s32 category) {
    u8 *created;
    OwnerParticleEmissionState1368C0 payload;

    if (owner == NULL) {
        return NULL;
    }
    payload.owner = owner;
    payload.ownerId = owner[0x3B];
    payload.phase = 0.0f;
    payload.baseRate = D_800A2684;
    payload.rateRange = D_800A2688;
    created = (u8 *)func_15149130(lifetime, -1, 0x1C, -1, 1, 0x1C,
                           (struct37 *)sizeof(payload), priority, category);
    if (created != NULL) {
        memcpy(created + 0x28, &payload, sizeof(payload));
    }
    return created;
}

extern f32 D_800A2604[3], D_800A2610[3];
extern f32 D_800A261C[3], D_800A2628[3];
extern f32 D_800A268C, D_800A2690, D_800A2694;

/* Emit particles from two cached transforms while consuming the owner's phase. */
void func_1510A40C(u8 *effect) {
    f32 speedScale;
    f32 sample;
    OwnerEffectVector1368C0 origins[2];
    OwnerEffectVector1368C0 directions[2];
    f32 speed;
    SampledParticleDescriptor1368C0 particle;
    f32 extra;
    OwnerParticleEmissionState1368C0 *state;
    u8 *owner;
    u8 *matrix;
    u8 *created;
    u32 selected;

    state = (OwnerParticleEmissionState1368C0 *)(effect + 0x28);
    owner = state->owner;
    if (*(s32 *)owner == 0 || state->ownerId != owner[0x3B]) {
        *(s16 *)(effect + 0x0E) = -1;
        return;
    }
    sample = func_150ADA68();
    state->phase += (state->baseRate + sample * state->rateRange) * D_800BE9A4;
    if (state->phase > 1.0f && (matrix = *(u8 **)(owner + 0x1D4)) != NULL) {
        owner = matrix + 0x240;
        func_15143134(D_800A2604, origins[0].xyz, owner);
        func_15143134(D_800A2610, origins[1].xyz, owner);
        func_15143134(D_800A261C, directions[0].xyz, owner);
        func_15143134(D_800A2628, directions[1].xyz, owner);
        directions[0].xyz[0] -= origins[0].xyz[0];
        directions[0].xyz[1] -= origins[0].xyz[1];
        directions[0].xyz[2] -= origins[0].xyz[2];
        directions[1].xyz[0] -= origins[1].xyz[0];
        directions[1].xyz[1] -= origins[1].xyz[1];
        directions[1].xyz[2] -= origins[1].xyz[2];
        extra = D_800A268C;
        particle.paletteIndex = 0x29;
        particle.code08 = 0xE03;
        particle.flags00 = 0x200005;
        particle.value1E = 25;
        particle.value20 = 10;
        particle.flags58 = 0xCE05;
        particle.value60 = 3;
        particle.value61 = 3;
        particle.value62 = 16;
        particle.value63 = -1;
        particle.value64 = -1;
        particle.flags04 = 0;
        particle.zero0C = 0;
        particle.zero10 = 0;
        particle.value65 = 0;
        particle.value22 = 25;
        particle.rgba14[0] = 221;
        particle.rgba14[1] = 211;
        particle.rgba14[2] = 205;
        particle.rgba14[3] = 255;
        particle.rgba18[0] = 87;
        particle.rgba18[1] = 85;
        particle.rgba18[2] = 90;
        particle.rgba18[3] = 255;
        particle.value1C = 255;
        particle.scale = D_800A2690;
        speedScale = D_800A2694;
        particle.velocity.x = 0.0f;
        particle.velocity.y = 0.0f;
        particle.velocity.z = 0.0f;
        particle.parameter = 0.0f;
        do {
            if (func_150ADA20() & 1) {
                particle.flags58 |= 0x40;
            } else {
                particle.flags58 &= ~0x40;
            }
            if (func_150ADA20() & 1) {
                particle.flags58 |= 0x80;
            } else {
                particle.flags58 &= ~0x80;
            }
            selected = (func_150ADA20() & 1) != 0;
            speed = (func_150ADA68() * 203.0f + 96.0f) * speedScale;
            particle.lifetime = (func_150ADA20() & 15) + 20;
            particle.extentX = particle.extentY = func_150ADA68() * 60.0f + 60.0f;
            particle.position = origins[selected].composite;
            particle.acceleration.x = directions[selected].xyz[0] * speed;
            particle.acceleration.y = directions[selected].xyz[1] * speed;
            particle.acceleration.z = directions[selected].xyz[2] * speed;
            created = (u8 *)func_15130374(&particle, 1, 4, effect[0xC], effect[1]);
            if (created != NULL) {
                memcpy(created + 0xA8, &extra, sizeof(extra));
            }
            state->phase -= 1.0f;
        } while (state->phase > 1.0f);
    } else {
        while (state->phase > 1.0f) {
            state->phase -= 1.0f;
        }
    }
}

typedef struct
#ifdef __GNUC__
__attribute__((__may_alias__))
#endif
{ s32 first, second; u8 firstId, secondId; } OwnerSwapEvent;

typedef struct
#ifdef __GNUC__
__attribute__((__may_alias__))
#endif
{ s32 current; u8 identity; } OwnerSwapLink;

/* Event 0x2D swaps the linked owner and its identity byte. */
void func_1510A870(u8 *record, u8 *payload, u8 event) {
    OwnerSwapLink *link = (OwnerSwapLink *)(record + 0x28);

    if (event == 0x2D) {
        const OwnerSwapEvent *swap = (const OwnerSwapEvent *)payload;
        s32 first = swap->first;

        if (first == link->current) {
            link->current = swap->second;
            link->identity = swap->secondId;
        } else if (link->current == swap->second) {
            link->current = first;
            link->identity = swap->firstId;
        }
    }
}

/* Event 0x2D swaps the linked owner and its identity byte. */
void func_1510A8CC(u8 *record, u8 *payload, u8 event) {
    OwnerSwapLink *link = (OwnerSwapLink *)(record + 0x28);

    if (event == 0x2D) {
        const OwnerSwapEvent *swap = (const OwnerSwapEvent *)payload;
        s32 first = swap->first;

        if (first == link->current) {
            link->current = swap->second;
            link->identity = swap->secondId;
        } else if (link->current == swap->second) {
            link->current = first;
            link->identity = swap->firstId;
        }
    }
}
