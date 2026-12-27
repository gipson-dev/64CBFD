#include "game/angular_trail.h"
#include <ultra64.h>
#include "structs.h"
typedef struct {
    u8 flags;
    u8 reserved[3];
    struct17 direction;
    struct17 tangent;
    struct17 bitangent;
    f32 radius;
} CachedVectorBasis17CAF0;
s32 func_15145128(struct17 *, struct17 *, f32 *, f32 *);
s32 func_15146078(struct17 *, struct17 *, struct17 *);

extern s32 D_800BE9E4;
extern s32 (*D_8008ACC8[])(u8 *);
void func_1516972C(u8 *);

s32 func_15144E80(s16 *, f32 *, f32 *, f32 *);
f32 func_15144A74(f32 *, f32 *);

typedef struct { s32 a, b; } TwoWord17CAF0;

/* Vector basis, randomized effect emitters and remaining slices of asm/17CAF0.s. */

extern void (*D_8008AD04[])(u8 *, s32, u8);
extern u8 D_800A6038[];
extern u8 D_800A5FE0[][3];
void func_15169260(void *, s32, void *, u8);
s32 func_150ADA20(void);
typedef struct {
    f32 position[3];
    s16 countBase, countRange;
    f32 radiusBase, radiusRange;
    s16 durationBase, durationRange;
    f32 valueBase1C, valueRange20;
    u8 alphaBase, alphaRange, reserved26[2];
    f32 valueBase28, valueRange2C;
    u8 reserved30, selector, reserved32[2];
    f32 chance34;
    u8 mode38, reserved39[3];
    f32 chance3C;
} EffectEmitterSettings1514FF44;
void *func_151D9014(void *, f32 *, u8, f32, s16, u8, f32, u8,
                  f32, f32, u8, s32, u8, u8, u8, s32);
void func_1514FF44(CachedVectorBasis17CAF0 *, EffectEmitterSettings1514FF44 *,
                   s32, u8, s32);

/* Build triangle vectors and orient the normal toward the source vector. */
void func_1514F640(u8 *source, u8 *output) {
    output[0] = 2;
    *(f32 *)(output + 0x28) = *(f32 *)(source + 0x20);
    if (func_15144E80((s16 *)(source + 0xC), (f32 *)(output + 0x10),
                     (f32 *)(output + 0x1C), (f32 *)(output + 4))) {
        if (func_15144A74((f32 *)(output + 4), (f32 *)source) < 0.0f) {
            *(f32 *)(output + 4) = -*(f32 *)(output + 4);
            *(f32 *)(output + 8) = -*(f32 *)(output + 8);
            *(f32 *)(output + 0xC) = -*(f32 *)(output + 0xC);
        }
    }
}

/* Prepare and cache the scaled direction and its two basis vectors. */
s32 func_1514F6E8(void *input) {
    CachedVectorBasis17CAF0 *state = input;

    if (!(state->flags & 1)) {
        if (!func_15145128(&state->direction, &state->direction, NULL, NULL)) return 0;
        state->direction.unk0 *= 1000.0f;
        state->direction.unk4 *= 1000.0f;
        state->direction.unk8 *= 1000.0f;
        state->flags |= 1;
    }
    if (!(state->flags & 2)) {
        if (!func_15146078(&state->direction, &state->tangent, &state->bitangent)) return 0;
        state->flags |= 6;
    }
    if (!(state->flags & 4)) {
        if (!func_15145128(&state->tangent, &state->tangent, NULL, NULL)) return 0;
        if (!func_15145128(&state->bitangent, &state->bitangent, NULL, NULL)) return 0;
        state->flags |= 4;
    }
    return 1;
}

s32 func_150ADA20(void);
f32 func_150ADA68(void);
void func_15143874(s16,f32,f32*,f32*);
/* Sample a radial point and transform its three components through the live basis. */
void func_1514F808(f32 *basis, f32 scale, f32 *output) {
    f32 second;
    f32 first;
/* IDO evaluates these draws left to right. Keep that order on other compilers. */
#if defined(__sgi) && !defined(__GNUC__)
    func_15143874((s16)(func_150ADA20() & 255), basis[10] * func_150ADA68(), &first, &second);
#else
    f32 sample;
    s32 random;
    random = func_150ADA20();
    sample = func_150ADA68();
    func_15143874((s16)(random & 255), sample * basis[10], &first, &second);
#endif
    output[0] = (basis[1] + (basis[7] * second + first * basis[4])) * scale;
    output[1] = (basis[2] + (basis[8] * second + first * basis[5])) * scale;
    output[2] = (basis[3] + (basis[9] * second + first * basis[6])) * scale;
}

typedef struct {
    u32 countBase, countRange;
    struct17 origin;
    f32 speedBase, speedRange;
    f32 base, baseRange;
    f32 slope, slopeRange;
    u32 amount, amountRange;
    f32 spread, field24, field28Base, field28Range;
    s16 firstBase, firstRange, secondBase, secondRange, limitA, limitB;
    s8 mode;
} BurstSettings17CAF0;

void func_151A2AD4(void *, f32 *, f32, f32, s32, f32, f32, f32, f32,
                   s16, s16, s16, s16, s16, s16, s8, u8, s32);

/* Scale the supplied direction once, even when the burst count is zero. */
void func_1514F8F8(BurstSettings17CAF0 *settings, struct17 *direction, struct17 *tangent,
                   struct17 *bitangent, f32 radius, u8 slot, s32 context) {
    u32 remaining;
    f32 velocity[3];
    f32 second;
    f32 first;
    f32 speed;
#if !defined(__sgi) || defined(__GNUC__)
    s32 angle;
    f32 baseSample, slopeSample;
    u32 amountDraw;
#endif

    direction->unk0 *= 1000.0f;
    direction->unk4 *= 1000.0f;
    direction->unk8 *= 1000.0f;
    remaining = (u32)func_150ADA20() % (settings->countRange + 1) + settings->countBase;
    while (remaining != 0) {
        speed = func_150ADA68() * settings->speedRange + settings->speedBase;
        /* IDO evaluates the random arguments left to right. Keep that order on other compilers. */
#if defined(__sgi) && !defined(__GNUC__)
        func_15143874((s16)(func_150ADA20() & 255), func_150ADA68() * radius, &first, &second);
#else
        angle = func_150ADA20();
        func_15143874((s16)(angle & 255), func_150ADA68() * radius, &first, &second);
#endif
        velocity[0] = (tangent->unk0 * first + bitangent->unk0 * second + direction->unk0) * speed;
        velocity[1] = (tangent->unk4 * first + bitangent->unk4 * second + direction->unk4) * speed;
        velocity[2] = (tangent->unk8 * first + bitangent->unk8 * second + direction->unk8) * speed;
#if defined(__sgi) && !defined(__GNUC__)
        func_151A2AD4(&settings->origin, velocity,
                      func_150ADA68() * settings->baseRange + settings->base,
                      func_150ADA68() * settings->slopeRange + settings->slope,
                      (u32)func_150ADA20() % (settings->amountRange + 1) + settings->amount,
#else
        baseSample = func_150ADA68();
        slopeSample = func_150ADA68();
        amountDraw = (u32)func_150ADA20();
        func_151A2AD4(&settings->origin, velocity,
                      baseSample * settings->baseRange + settings->base,
                      slopeSample * settings->slopeRange + settings->slope,
                      amountDraw % (settings->amountRange + 1) + settings->amount,
#endif
                      settings->spread, settings->field24, settings->field28Base, settings->field28Range,
                      settings->firstBase, settings->firstRange, settings->secondBase, settings->secondRange,
                      settings->limitA, settings->limitB, settings->mode, slot, context);
        remaining--;
    }
}

typedef struct {
    struct17 direction;
    f32 radius;
    BurstSettings17CAF0 body;
} PointEmitter17CAF0;

/* Skip emission when the direction cannot supply a tangent basis. */
void func_1514FB98(PointEmitter17CAF0 *emitter, u8 slot, s32 context) {
    struct17 tangent;
    struct17 bitangent;

    if (func_15146078(&emitter->direction, &tangent, &bitangent)) {
        func_1514F8F8(&emitter->body, &emitter->direction, &tangent, &bitangent,
                      emitter->radius, slot, context);
    }
}

typedef struct {
    struct17 direction;
    s16 triangle[9];
    f32 radius;
    BurstSettings17CAF0 body;
} SurfaceEmitter17CAF0;

/* Orient the normalized face normal toward the supplied direction. */
void func_1514FBFC(SurfaceEmitter17CAF0 *emitter, u8 slot, s32 context) {
    struct17 first;
    f32 firstLength, firstReciprocal;
    struct17 second;
    f32 secondLength, secondReciprocal;
    struct17 normal;
    f32 normalLength, normalReciprocal;

    if (func_15144E80(emitter->triangle, (f32 *)&first, (f32 *)&second, (f32 *)&normal)) {
        func_15145128(&first, &first, &firstLength, &firstReciprocal);
        func_15145128(&second, &second, &secondLength, &secondReciprocal);
        func_15145128(&normal, &normal, &normalLength, &normalReciprocal);
        if (func_15144A74((f32 *)&normal, (f32 *)&emitter->direction) < 0.0f) {
            normal.unk0 = -normal.unk0;
            normal.unk4 = -normal.unk4;
            normal.unk8 = -normal.unk8;
        }
        func_1514F8F8(&emitter->body, &normal, &first, &second, emitter->radius, slot, context);
    }
}

typedef struct {
    s16 yaw, yawRange, pitch, pitchRange;
    s32 repetitions, repetitionRange;
    struct17 position;
    f32 length, lengthRange, base, baseRange, slope, slopeRange;
    s32 count, countRange;
    f32 spread, field24, field28Base, field28Range;
    s16 firstBase, firstRange, secondBase, secondRange, limitA, limitB;
    s8 mode;
} WorldEmitter17CAF0;

void func_151A2A14(void *, s16, s16, f32, f32, f32, s32, f32, f32, f32, f32,
                   s16, s16, s16, s16, s16, s16, s8, u8, s32);

/* Draw the repetition count once, then sample each burst in retail RNG order. */
void func_1514FCE8(WorldEmitter17CAF0 *emitter, u8 slot, s32 context) {
    s32 remaining;
    u32 yaw, pitch;
#if !defined(__sgi) || defined(__GNUC__)
    u32 count;
    f32 length, base, slope;
#endif

    remaining = (u32)func_150ADA20() % (emitter->repetitionRange + 1) + emitter->repetitions;
    while (remaining != 0) {
        yaw = func_150ADA20();
        pitch = func_150ADA20();
        /* IDO draws length, base, slope and count in argument order.
         * Sequence these draws on hosts before reading the live ranges. */
#if !defined(__sgi) || defined(__GNUC__)
        length = func_150ADA68();
        base = func_150ADA68();
        slope = func_150ADA68();
        count = func_150ADA20();
#endif
        func_151A2A14(&emitter->position,
                      yaw % (emitter->yawRange + 1) + emitter->yaw,
                      pitch % (emitter->pitchRange + 1) + emitter->pitch,
#if defined(__sgi) && !defined(__GNUC__)
                      func_150ADA68() * emitter->lengthRange + emitter->length,
                      func_150ADA68() * emitter->baseRange + emitter->base,
                      func_150ADA68() * emitter->slopeRange + emitter->slope,
                      (u32)func_150ADA20() % (emitter->countRange + 1) + emitter->count,
#else
                      length * emitter->lengthRange + emitter->length,
                      base * emitter->baseRange + emitter->base,
                      slope * emitter->slopeRange + emitter->slope,
                      count % (emitter->countRange + 1) + emitter->count,
#endif
                      emitter->spread, emitter->field24, emitter->field28Base, emitter->field28Range,
                      emitter->firstBase, emitter->firstRange, emitter->secondBase, emitter->secondRange,
                      emitter->limitA, emitter->limitB, emitter->mode, slot, context);
        remaining--;
    }
}

void func_1514FEFC(s32 arg0, s32 arg1, s32 arg2, u8 arg3, s32 arg4) {
    u8 temp[0x2C];

    func_1514F640((u8 *)arg0, temp);
    func_1514FF44((CachedVectorBasis17CAF0 *)temp,
                   (EffectEmitterSettings1514FF44 *)arg1, arg2, arg3, arg4);
}

/* IDO evaluates the draw arguments left to right. Sequence them explicitly
 * on other compilers so the same random samples reach the same fields. */
#if defined(__sgi) && !defined(__GNUC__)
#define TRAIL_INTEGER(name) ((u32)func_150ADA20())
#define TRAIL_REAL(name) func_150ADA68()
#define TRAIL_CHANNEL(word) (((u8 *)&(word))[3])
#else
#define TRAIL_INTEGER(name) (name)
#define TRAIL_REAL(name) (name)
#define TRAIL_CHANNEL(word) ((u8)(word))
#endif

/* Emit randomized requests through the cached local vector basis. */
void func_1514FF44(CachedVectorBasis17CAF0 *basis,
                   EffectEmitterSettings1514FF44 *settings,
                   s32 context, u8 channel, s32 extra) {
    u32 remaining;
    f32 velocity[3];

    if (func_1514F6E8(basis) != 0) {
        remaining = (u32)func_150ADA20() % ((u32)settings->countRange + 1U)
                    + settings->countBase;
        if (remaining != 0) {
            do {
                func_1514F808((f32 *)basis,
                    func_150ADA68() * settings->radiusRange + settings->radiusBase,
                    velocity);
#if !defined(__sgi) || defined(__GNUC__)
                f32 value1C = func_150ADA68();
                u32 duration = (u32)func_150ADA20();
                u32 alpha = (u32)func_150ADA20();
                f32 value28 = func_150ADA68();
                f32 chance34 = func_150ADA68();
                f32 chance3C = func_150ADA68();
#endif
                func_151D9014(settings, velocity, settings->selector,
                    TRAIL_REAL(value1C) * settings->valueRange20 + settings->valueBase1C,
                    TRAIL_INTEGER(duration) % ((u32)settings->durationRange + 1U)
                        + settings->durationBase,
                    TRAIL_INTEGER(alpha) % ((u32)settings->alphaRange + 1U)
                        + settings->alphaBase,
                    TRAIL_REAL(value28) * settings->valueRange2C + settings->valueBase28,
                    TRAIL_REAL(chance34) < settings->chance34,
                    1.4f, 1.4f, 1, context, settings->mode38,
                    TRAIL_REAL(chance3C) < settings->chance3C, channel, extra);
                remaining--;
            } while (remaining != 0);
        }
    }
}

typedef struct {
    s16 firstBase, firstRange, secondBase, secondRange;
} AngularEmitterDirection15150178;

void func_15143794(s16, s16, f32, f32 *);

/* Emit requests from live angular ranges and the shared randomized settings. */
#define BAND_SETTINGS ((EffectEmitterSettings1514FF44 *)payload)
#define BAND_ANGLES ((AngularEmitterDirection15150178 *)descriptor)
void func_15150178(void *descriptor, void *payload, s32 context, u8 channel, s32 extra) {
    u32 remaining;
    f32 velocity[3];

    remaining = (u32)func_150ADA20() % ((u32)BAND_SETTINGS->countRange + 1U) + BAND_SETTINGS->countBase;
    if (remaining != 0) {
        do {
#if !defined(__sgi) || defined(__GNUC__)
            u32 first = (u32)func_150ADA20();
            u32 second = (u32)func_150ADA20();
#endif
            func_15143794(
                (s16)(TRAIL_INTEGER(first) % ((u32)BAND_ANGLES->firstRange + 1U)
                      + BAND_ANGLES->firstBase),
                (s16)(TRAIL_INTEGER(second) % ((u32)BAND_ANGLES->secondRange + 1U)
                      + BAND_ANGLES->secondBase),
                func_150ADA68() * BAND_SETTINGS->radiusRange + BAND_SETTINGS->radiusBase,
                velocity);
#if !defined(__sgi) || defined(__GNUC__)
            f32 value1C = func_150ADA68();
            u32 duration = (u32)func_150ADA20();
            u32 alpha = (u32)func_150ADA20();
            f32 value28 = func_150ADA68();
            f32 chance34 = func_150ADA68();
            f32 chance3C = func_150ADA68();
#endif
            func_151D9014(payload, velocity, BAND_SETTINGS->selector,
                TRAIL_REAL(value1C) * BAND_SETTINGS->valueRange20 + BAND_SETTINGS->valueBase1C,
                TRAIL_INTEGER(duration) % ((u32)BAND_SETTINGS->durationRange + 1U)
                    + BAND_SETTINGS->durationBase,
                TRAIL_INTEGER(alpha) % ((u32)BAND_SETTINGS->alphaRange + 1U)
                    + BAND_SETTINGS->alphaBase,
                TRAIL_REAL(value28) * BAND_SETTINGS->valueRange2C + BAND_SETTINGS->valueBase28,
                TRAIL_REAL(chance34) < BAND_SETTINGS->chance34,
                1.4f, 1.4f, 1, context, BAND_SETTINGS->mode38,
                TRAIL_REAL(chance3C) < BAND_SETTINGS->chance3C, channel, extra);
            remaining--;
        } while (remaining != 0);
    }
}
#undef BAND_SETTINGS
#undef BAND_ANGLES


typedef struct { f32 x, y, z; } EffectPositionEC420;
struct ExtendedState15F680;
typedef struct EffectPresetEC420 {
    s32 countBase;
    s32 countRange;
    EffectPositionEC420 position;
    f32 speedBase;
    f32 speedRange;
    f32 verticalBase;
    f32 verticalRange;
    s16 lifetimeBase;
    s16 lifetimeRange;
    f32 sizeBase;
    f32 sizeRange;
    f32 jitter;
    struct ExtendedState15F680 *state;
    f32 chance;
    f32 offsetBase;
    f32 offsetRange;
    f32 aspect;
    s32 *resources;
    f32 *sizes;
    s32 resourceCount;
    f32 radius;
    u8 flags;
    u8 kind;
    u16 padding;
    s32 extraSize;
    void *extraData;
} EffectPresetEC420;
typedef struct { s16 first, firstRange, second, secondRange; } EffectAnglesEC420;
typedef struct {
    f32 field00, field04, field08, field0C;
    f32 rotation[3], scale[3], position[3], velocity[3], field40[3];
    f32 field4C;
    u32 flags;
    s16 duration, resource;
    u8 field58, retained59[3];
    void *spatialLeaf;
    u8 field60, field61, field62, field63, field64, field65, field66, field67, field68;
    signed char field69;
    u8 field6A, retained6B;
    u32 field6C;
    u8 field70, retained71;
    s16 field72, field74;
    u8 retained76[2];
    u32 field78;
} PresetRequest15150400;
void *func_1513264C(u8 *, s32, s32, struct ExtendedState15F680 *, s32, u8, s32);
void *memcpy(void *, const void *, u32);

/* Select a resource, orient the burst, then attach any caller payload. */
void func_15150400(EffectPresetEC420 *input, EffectAnglesEC420 *angles, u8 channel, s32 context) {
    u32 remaining;
    PresetRequest15150400 request;
    s16 first, second;
    u8 *created;

    request.scale[0] = 1.0f;
    request.scale[1] = 1.0f;
    request.scale[2] = 1.0f;
    request.field40[1] = 0.0f;
    /* Build the fixed flag bytes at word width. The preset supplies bit 11. */
    request.flags = ((input->flags & 1) ? 0x800 : 0) | 0xE9 | 0x2100 | 0x10000;
    request.field58 = 0;
    request.spatialLeaf = 0;
    request.field60 = 255;
    request.field62 = 0;
    request.field64 = 0;
    request.field65 = 0;
    request.field66 = 0;
    request.field67 = 0;
    request.field68 = 2;
    request.field69 = -1;
    request.field6A = 0;
    request.field6C = 0;
    request.field70 = 0;
    request.field72 = 12;
    request.field74 = 21;
    request.field78 = 0;
    remaining = (u32)func_150ADA20() % ((u32)input->countRange + 1U) + input->countBase;
    while (remaining != 0) {
        first = (s16)((u32)func_150ADA20() % ((u32)angles->firstRange + 1U) + angles->first);
        second = (s16)((u32)func_150ADA20() % ((u32)angles->secondRange + 1U) + angles->second);
        if (func_150ADA68() < input->chance) {
            request.field61 = 13;
            request.field63 = input->kind;
        } else {
            request.field61 = 8;
            request.field63 = 0;
        }
        request.field04 = func_150ADA68() * input->offsetRange + input->offsetBase;
        request.rotation[0] = func_150ADA68() * 360.0f;
        request.rotation[1] = func_150ADA68() * 360.0f;
        request.rotation[2] = func_150ADA68() * 360.0f;
        func_15143794(first, second, func_150ADA68() * input->speedRange + input->speedBase, request.velocity);
        request.field40[0] = func_150ADA68() * (input->jitter + input->jitter) - input->jitter;
        request.field40[2] = func_150ADA68() * (input->jitter + input->jitter) - input->jitter;
        request.field4C = func_150ADA68() * input->verticalRange + input->verticalBase;
        request.duration = (s16)((u32)func_150ADA20() % ((u32)input->lifetimeRange + 1U) + input->lifetimeBase);
        func_15143794(first, second, input->radius, request.position);
        request.position[0] += input->position.x;
        request.position[1] += input->position.y;
        request.position[2] += input->position.z;
        {
            u32 selected = (u32)func_150ADA20() % (u32)input->resourceCount;
            request.resource = (s16)input->resources[selected];
            request.field0C = (input->sizeBase + func_150ADA68() * input->sizeRange) * input->sizes[selected];
        }
        request.field08 = request.field0C;
        request.field00 = input->aspect * request.field0C;
        created = func_1513264C((u8 *)&request, (input->flags & 1) ? 3 : 0, 255, input->state,
                                input->extraSize, channel, context);
        /* Check the signed length again after the factory returns. */
        if ((s32)(u32)input->extraSize > 0 && created != 0) {
            memcpy(created + 0x170, input->extraData, input->extraSize);
        }
        remaining--;
    }
}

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
    f32 alternateChance;
    u8 identity;
} ExtendedPointConfiguration161520;

typedef struct {
    s32 kind;
    u16 value;
    u8 command;
    s32 count;
} PointModifier161520;

s32 allocate_memory(s32, s32, s32, s32);

/* Emit at most one point per selector. Each draw ranks the unused slots. */
void func_1515080C(ExtendedPointConfiguration161520 *input, s32 *selectors, f32 *scales, s32 limit,
    PointModifier161520 *modifier, s32 size, u8 kind, u8 flag80, s8 variant,
    void *transform, f32 radius, u8 flag4000, u8 flag100000, u8 channel, s32 context) {
    s32 remaining;
    PresetRequest15150400 request;
    s16 first, second;
    u8 *created;
    u8 *used;
    s32 index, found, available;

    used = (u8 *)allocate_memory(limit, 2, 2, 1);
    if (used == 0) {
        return;
    }
    {
        s32 i;
        for (i = 0; i < limit; i++) {
            used[i] = 0;
        }
    }
    available = limit;
    request.field00 = 1.0f;
    request.scale[0] = 1.0f;
    request.scale[1] = 1.0f;
    request.scale[2] = 1.0f;
    request.field04 = 0.56100005f;
    request.field40[1] = 0.0f;
    /* Keep the individual flag terms in the order used to assemble the mask. */
    request.flags = (flag4000 ? 0x4000 : 0)
        | (0x10000 | (0x100 | (0x800 | (0x1000 | (0x2000
        | ((flag80 ? 0x80 : 0) | (0x68 | (flag100000 ? 0x100000 : 0))))))));
    remaining = (u32)func_150ADA20() % ((u32)input->countRange + 1U) + input->count;
    if (limit < remaining) {
        remaining = limit;
    }
    request.field58 = kind;
    request.spatialLeaf = 0;
    request.field60 = 255;
    request.field62 = 0;
    request.field64 = 0;
    request.field65 = 0;
    request.field66 = 0;
    request.field67 = 0;
    request.field68 = 2;
    request.field6A = 0;
    request.field6C = 0;
    request.field70 = 0;
    request.field72 = 12;
    request.field74 = 21;
    request.field69 = variant;
    while (remaining != 0) {
        first = (s16)((u32)func_150ADA20() % ((u32)input->angleRange + 1U) + input->angle);
        second = (s16)((u32)func_150ADA20() % ((u32)input->pitchRange + 1U) + input->pitch);
        func_15143794(first, second, func_150ADA68() * input->speedRange + input->speed, request.velocity);
        func_15143794(first, second, radius, request.position);
        request.position[0] += input->position.x;
        request.position[1] += input->position.y;
        request.position[2] += input->position.z;
        request.rotation[0] = func_150ADA68() * 360.0f;
        request.rotation[1] = func_150ADA68() * 360.0f;
        request.rotation[2] = func_150ADA68() * 360.0f;
        request.field40[0] = func_150ADA68() * (input->spread + input->spread) - input->spread;
        request.field40[2] = func_150ADA68() * (input->spread + input->spread) - input->spread;
        request.field4C = func_150ADA68() * input->verticalRange + input->vertical;
        request.duration = (s16)((u32)func_150ADA20() % ((u32)input->lifetimeRange + 1U) + input->lifetime);
        {
            /* Skip occupied entries without consuming a rank. */
            u32 rank = (u32)func_150ADA20() % (u32)available;
            index = 0;
            found = 0;
            do {
                while (used[index]) {
                    index++;
                }
                if (rank != 0) {
                    rank--;
                    index++;
                    if (index >= limit) {
                        index = 0;
                    }
                } else {
                    found = 1;
                }
            } while (!found);
            request.resource = (s16)selectors[index];
            request.field0C = (input->scale + func_150ADA68() * input->scaleRange) * scales[index];
            request.field08 = request.field0C;
            used[index] = 1;
            available--;
        }
        if (func_150ADA68() < input->alternateChance) {
            request.flags |= 1;
            request.field63 = input->identity;
            request.field61 = 13;
        } else {
            request.flags &= ~1;
            request.field63 = 0;
            request.field61 = 8;
        }
        /* The slot stays used even if the factory returns null. */
        created = func_1513264C((u8 *)&request, 3, 255, transform, size, channel, context);
        if (modifier != 0 && created != 0) {
            memcpy(created + 0x170, modifier, size);
        }
        remaining--;
    }
}

typedef struct {
    s32 countBase, countRange;
    f32 origin[3];
    s16 firstBase, firstRange, secondBase, secondRange;
    f32 limit;
    f32 scaleBase, scaleRange;
    s16 durationBase, durationRange;
    u8 kind, reserved2D[3];
} SurfaceEffect15150D1C;

s32 func_150AC9C0(f32, f32, f32, f32, f32, f32, s32, void *,
                  f32 *, f32 *, f32 *, f32 *, s32 *, s32, f32);
u8 func_15145C90(s32);
void func_151D9B8C(u8, f32, u8, s16 *, f32 *, s16, u8, u8, u8, u8, s32);

/* Sample a direction and place an effect on qualifying nearby surfaces. */
void func_15150D1C(SurfaceEffect15150D1C *input, u8 channel, s32 parameter) {
    u32 remaining;
    f32 direction[3];
    s16 triangle[9];
    f32 hit[3];
    f32 distance;
    s32 zone;
    u32 first;

    /* The original IDO build draws scale, alpha and duration in that order.
     * Sequence the first two draws explicitly on other compilers. */
#if defined(__sgi) && !defined(__GNUC__)
#define SURFACE_SCALE_DRAW func_150ADA68()
#define SURFACE_ALPHA_DRAW ((u32)func_150ADA20())
#else
    f32 scale;
    u32 alpha;
#define SURFACE_SCALE_DRAW scale
#define SURFACE_ALPHA_DRAW alpha
#endif

    remaining = (u32)func_150ADA20() % ((u32)input->countRange + 1U) + input->countBase;
    if (remaining != 0) {
        do {
            first = (u32)func_150ADA20();
            func_15143794((s16)(first % ((u32)input->firstRange + 1U) + input->firstBase),
                          (s16)((u32)func_150ADA20() % ((u32)input->secondRange + 1U) + input->secondBase),
                          100.0f, direction);
            if (func_150AC9C0(input->origin[0], input->origin[1], input->origin[2],
                              direction[0], direction[1], direction[2], 0, triangle,
                              &hit[0], &hit[1], &hit[2], &distance, &zone, 0, 0.0f)
                    && func_15145C90(zone) && distance < input->limit) {
#if !defined(__sgi) || defined(__GNUC__)
                scale = func_150ADA68();
                alpha = (u32)func_150ADA20();
#endif
                func_151D9B8C(input->kind, SURFACE_SCALE_DRAW * input->scaleRange + input->scaleBase,
                              SURFACE_ALPHA_DRAW % 156U + 100, triangle, hit,
                              (u32)func_150ADA20() % ((u32)input->durationRange + 1U) + input->durationBase,
                              1, 1, 1, channel, parameter);
            }
            remaining--;
        } while (remaining != 0);
    }

#undef SURFACE_SCALE_DRAW
#undef SURFACE_ALPHA_DRAW
}

typedef struct { f32 x, y, z; } EffectPoint15150F90;
typedef struct {
    s32 countBase, countRange;
    EffectPoint15150F90 position;
    f32 scaleBase, scaleRange;
    s16 firstBase, firstRange, secondBase, secondRange;
    f32 speedBase, speedRange;
    f32 spread;
    f32 valueBase, valueRange, value38;
    u8 kind, reserved3D;
    s16 durationBase, durationRange;
    u8 reserved42[2];
} PointEffect15150F90;
void *func_1518A3C0(EffectPoint15150F90 *, EffectPoint15150F90 *, f32,
                    EffectPoint15150F90 *, EffectPoint15150F90 *, f32, f32,
                    u8, s16, u8, s32, u8, s32);

/* Emit point effects with random orientation, velocity and horizontal acceleration. */
void func_15150F90(PointEffect15150F90 *input, u8 alternate, u8 mode, s32 parameter) {
    EffectPoint15150F90 acceleration;
    f32 width;
    u32 remaining;
    EffectPoint15150F90 rotation;
    EffectPoint15150F90 velocity;

    /* The original IDO build evaluates arguments left to right. Sequence
     * draws explicitly elsewhere so both builds advance the same RNG. */
#if defined(__sgi) && !defined(__GNUC__)
#define POINT_RANDOM_U32(sample) ((u32)func_150ADA20())
#define POINT_RANDOM_F32(sample) func_150ADA68()
#else
    u32 firstAngle, secondAngle, duration;
    f32 speed, scale, value;
#define POINT_RANDOM_U32(sample) (sample)
#define POINT_RANDOM_F32(sample) (sample)
#endif

    width = input->spread * 2.0f;
    acceleration.y = 0.0f;
    remaining = (u32)func_150ADA20() % ((u32)input->countRange + 1U) + input->countBase;
    if (remaining != 0) {
        do {
            rotation.x = func_150ADA68() * 360.0f;
            rotation.y = func_150ADA68() * 360.0f;
            rotation.z = func_150ADA68() * 360.0f;
#if !defined(__sgi) || defined(__GNUC__)
            firstAngle = (u32)func_150ADA20();
            secondAngle = (u32)func_150ADA20();
            speed = func_150ADA68();
#endif
            func_15143794((s16)(POINT_RANDOM_U32(firstAngle) % ((u32)input->firstRange + 1U) + input->firstBase),
                          (s16)(POINT_RANDOM_U32(secondAngle) % ((u32)input->secondRange + 1U) + input->secondBase),
                          POINT_RANDOM_F32(speed) * input->speedRange + input->speedBase, &velocity.x);
            acceleration.x = func_150ADA68() * width - input->spread;
            acceleration.z = func_150ADA68() * width - input->spread;
#if !defined(__sgi) || defined(__GNUC__)
            scale = func_150ADA68();
            value = func_150ADA68();
            duration = (u32)func_150ADA20();
#endif
            func_1518A3C0(&input->position, &rotation,
                          POINT_RANDOM_F32(scale) * input->scaleRange + input->scaleBase,
                          &velocity, &acceleration,
                          POINT_RANDOM_F32(value) * input->valueRange + input->valueBase,
                          input->value38, input->kind,
                          POINT_RANDOM_U32(duration) % ((u32)input->durationRange + 1U) + input->durationBase,
                          alternate, 0, mode, parameter);
            remaining--;
        } while (remaining != 0);
    }

#undef POINT_RANDOM_U32
#undef POINT_RANDOM_F32
}

typedef struct { f32 x, y, z; } SurfacePoint151511FC;
typedef struct {
    s16 countBase, countRange;
    SurfacePoint151511FC position;
    f32 direction[3];
    s16 triangle[9];
    u8 reserved2E[2];
    f32 radius;
    u8 category, field35;
    u16 field36;
    s16 durationBase, durationRange;
    f32 sizeBase, sizeRange;
    u32 flags;
    u8 alphaBase, alphaRange, reserved4A[2];
    f32 gravityBase, gravityRange, speedBase, speedRange;
    u8 field5C, field5D, reserved5E[2];
    s32 resource, extra;
    s16 field68, field6A;
    f32 field6C, spread;
} SurfaceInput151511FC;

typedef struct {
    u8 category, field01;
    u16 field02;
    s16 duration;
    u8 retained06[2];
    s32 field08, field0C;
    u8 color[4];
    f32 width, height;
    SurfacePoint151511FC position, rotation, scale;
    u32 flags;
    u8 alpha, field45, field46, field47;
    u8 retained48[12];
    s16 field54, field56;
} SurfaceRequest151511FC;

typedef struct {
    f32 velocity[3], gravity, field10, drift[3];
} SurfaceMotion151511FC;

extern s32 D_800A4AA0;
void *func_1513D2F0(void *, s32, u8, u8, u8, u8, u8, s32, s32, s32, u8, s32);
void *memcpy(void *, const void *, u32);

/* Combine a random offset in the contact plane with the oriented normal. */
void func_151511FC(void *descriptor, u8 channel, s32 context) {
    u32 remaining;
    struct17 first;
    f32 firstLength, firstReciprocal;
    struct17 second;
    f32 secondLength, secondReciprocal;
    struct17 normal;
    f32 normalLength, normalReciprocal;
    SurfaceRequest151511FC request;
    SurfaceMotion151511FC motion;
    f32 speed;
    f32 y, x;
    s32 *table;
    s32 variantHigh;
    u8 *created;
#if !defined(__sgi) || defined(__GNUC__)
    s32 angle, variantLow;
#endif

#define SURFACE_INPUT ((SurfaceInput151511FC *)descriptor)

    request.field54 = SURFACE_INPUT->field68;
    request.field56 = SURFACE_INPUT->field6A;
    request.category = SURFACE_INPUT->category;
    request.field01 = SURFACE_INPUT->field35;
    request.field02 = SURFACE_INPUT->field36;
    request.field08 = 0;
    request.field0C = 0;
    request.color[0] = 255;
    request.color[1] = 255;
    request.color[2] = 255;
    request.color[3] = 255;
    request.position = SURFACE_INPUT->position;
    request.scale.x = 1.0f;
    request.scale.y = 1.0f;
    request.scale.z = 1.0f;
    request.flags = SURFACE_INPUT->flags | 0x08000000;
    request.field45 = 255;
    request.field46 = SURFACE_INPUT->field5C;
    request.field47 = SURFACE_INPUT->field5D;
    motion.field10 = SURFACE_INPUT->field6C;
    if (func_15144E80(SURFACE_INPUT->triangle, (f32 *)&first, (f32 *)&second, (f32 *)&normal)) {
        func_15145128(&first, &first, &firstLength, &firstReciprocal);
        func_15145128(&second, &second, &secondLength, &secondReciprocal);
        func_15145128(&normal, &normal, &normalLength, &normalReciprocal);
        if (func_15144A74((f32 *)&normal, SURFACE_INPUT->direction) < 0.0f) {
            normal.unk0 = -normal.unk0;
            normal.unk4 = -normal.unk4;
            normal.unk8 = -normal.unk8;
        }
        normal.unk0 *= 1000.0f;
        normal.unk4 *= 1000.0f;
        normal.unk8 *= 1000.0f;
        motion.drift[1] = 0.0f;
        remaining = (u32)func_150ADA20() % ((u32)SURFACE_INPUT->countRange + 1U) + SURFACE_INPUT->countBase;
        if (remaining != 0) {
            table = &D_800A4AA0;
            do {
                /* Keep the angle draw ahead of the radius draw on native compilers. */
#if defined(__sgi) && !defined(__GNUC__)
                func_15143874((s16)(func_150ADA20() & 255), func_150ADA68() * SURFACE_INPUT->radius, &x, &y);
#else
                angle = func_150ADA20();
                func_15143874((s16)(angle & 255), func_150ADA68() * SURFACE_INPUT->radius, &x, &y);
#endif
                speed = func_150ADA68() * SURFACE_INPUT->speedRange + SURFACE_INPUT->speedBase;
                request.duration = (s32)(func_150ADA68() * SURFACE_INPUT->durationRange + SURFACE_INPUT->durationBase);
                request.width = request.height = func_150ADA68() * SURFACE_INPUT->sizeRange + SURFACE_INPUT->sizeBase;
                request.rotation.x = func_150ADA68() * 360.0f;
                request.rotation.y = func_150ADA68() * 360.0f;
                request.rotation.z = func_150ADA68() * 360.0f;
                request.alpha = (u32)func_150ADA20() % ((u32)SURFACE_INPUT->alphaRange + 1U) + SURFACE_INPUT->alphaBase;
                motion.velocity[0] = (first.unk0 * x + second.unk0 * y + normal.unk0) * speed;
                motion.velocity[1] = (first.unk4 * x + second.unk4 * y + normal.unk4) * speed;
                motion.velocity[2] = (first.unk8 * x + second.unk8 * y + normal.unk8) * speed;
                motion.gravity = func_150ADA68() * SURFACE_INPUT->gravityRange + SURFACE_INPUT->gravityBase;
                motion.drift[0] = func_150ADA68() * (SURFACE_INPUT->spread + SURFACE_INPUT->spread) - SURFACE_INPUT->spread;
                motion.drift[2] = func_150ADA68() * (SURFACE_INPUT->spread + SURFACE_INPUT->spread) - SURFACE_INPUT->spread;
                variantHigh = func_150ADA20();
#if defined(__sgi) && !defined(__GNUC__)
                created = func_1513D2F0(&request, (s32)table, 0x19, 0, 0, 0x17,
                                      (func_150ADA20() & 1) + ((variantHigh & 1) << 1), SURFACE_INPUT->resource, SURFACE_INPUT->extra,
                                      sizeof(motion), channel, context);
#else
                variantLow = func_150ADA20();
                created = func_1513D2F0(&request, (s32)table, 0x19, 0, 0, 0x17,
                                      (variantLow & 1) + ((variantHigh & 1) << 1), SURFACE_INPUT->resource, SURFACE_INPUT->extra,
                                      sizeof(motion), channel, context);
#endif
                if (created != 0) {
                    memcpy(created + 0x110, &motion, sizeof(motion));
                }
                remaining--;
            } while (remaining != 0);
        }
    }
#undef SURFACE_INPUT
}

typedef struct { f32 x, y, z; } SprayPosition15151A38;
typedef struct {
    SprayPosition15151A38 position;
    f32 gravityBase, gravityRange, thresholdBase, thresholdRange;
    f32 speedBase, speedRange;
    s16 countBase, countRange, yawBase, yawRange, pitchBase, pitchRange;
    s16 entryBase, entryRange, durationBase, durationRange;
    u8 kind, mode, flags, reserved3B;
    s32 active, first, second, third, fourth, fifth;
    u8 layer, alphaBase, alphaRange, reserved57;
    s32 fadeFlag, fadeAlpha;
    s32 render[8];
    s16 field80, field82;
    u32 field84;
} SprayInput15151A38;
typedef struct {
    SprayPosition15151A38 position;
    s16 duration, mode;
    s32 active;
    u8 retained14, entryCount;
    u8 retained16[2];
    u32 field18;
} SprayRequest15151A38;
typedef struct {
    f32 gravity, velocity[3], threshold;
    u8 retained14[4], flags, kind, layer, alpha;
    s16 field1C, field1E;
} SprayMotion15151A38;

f32 func_151423D8(u8 angle);
u8 *func_15147DA0(void *, void *, s32, s32, s32, s32, s32, s32, s32,
                  s32, s32, void *, s32, u8, s32);

typedef struct {
    SprayPosition15151A38 position;
    f32 velocity[3];
    s16 triangle[9];
    u8 reserved2A[2];
    f32 radius, gravityBase, gravityRange, thresholdBase, thresholdRange;
    f32 speedBase, speedRange;
    s16 countBase, countRange, entryBase, entryRange, durationBase, durationRange;
    u8 kind, mode, flags, reserved57;
    s32 active, first, second, third, fourth, fifth;
    u8 layer, alphaBase, alphaRange, reserved73;
    s32 fadeFlag, fadeAlpha;
    s32 render[8];
    s16 field9C, field9E;
    u32 fieldA0;
} ImpactInput15151670;

/* Orient the spray along the face normal that points toward the supplied velocity. */
void func_15151670(void *descriptor, u8 channel, s32 context) {
    SprayRequest15151A38 request;
    SprayMotion15151A38 motion;
    u32 remaining;
    struct17 first;
    f32 firstLength, firstReciprocal;
    struct17 second;
    f32 secondLength, secondReciprocal;
    struct17 normal;
    f32 normalLength, normalReciprocal;
    f32 speed;
    f32 y, x;
    s32 angle;
    ImpactInput15151670 *input = descriptor;

    if (func_15144E80(input->triangle, (f32 *)&first, (f32 *)&second, (f32 *)&normal)) {
        func_15145128(&first, &first, &firstLength, &firstReciprocal);
        func_15145128(&second, &second, &secondLength, &secondReciprocal);
        func_15145128(&normal, &normal, &normalLength, &normalReciprocal);
        if (func_15144A74((f32 *)&normal, input->velocity) < 0.0f) {
            normal.unk0 = -normal.unk0;
            normal.unk4 = -normal.unk4;
            normal.unk8 = -normal.unk8;
        }
        normal.unk0 *= 1000.0f;
        normal.unk4 *= 1000.0f;
        normal.unk8 *= 1000.0f;
        request.active = 1;
        request.mode = input->mode;
        motion.kind = input->kind;
        motion.layer = input->layer;
        motion.flags = input->flags;
        motion.field1C = input->field9C;
        motion.field1E = input->field9E;
        request.position = input->position;
        request.field18 = input->fieldA0;
        remaining = (u32)func_150ADA20() % ((u32)input->countRange + 1U) + input->countBase;
        if (remaining != 0) {
            do {
                angle = func_150ADA20();
                func_15143874((s16)(angle & 255), func_150ADA68() * input->radius, &x, &y);
                speed = func_150ADA68() * input->speedRange + input->speedBase;
                motion.alpha = (u32)func_150ADA20() % ((u32)input->alphaRange + 1U) + input->alphaBase;
                request.entryCount = (u32)func_150ADA20() % ((u32)input->entryRange + 1U) + input->entryBase;
                request.duration = (u32)func_150ADA20() % ((u32)input->durationRange + 1U) + input->durationBase;
                motion.gravity = func_150ADA68() * input->gravityRange + input->gravityBase;
                motion.threshold = func_150ADA68() * input->thresholdRange + input->thresholdBase;
                motion.velocity[0] = (first.unk0 * x + second.unk0 * y + normal.unk0) * speed;
                motion.velocity[1] = (first.unk4 * x + second.unk4 * y + normal.unk4) * speed;
                motion.velocity[2] = (first.unk8 * x + second.unk8 * y + normal.unk8) * speed;
                func_15147DA0(&request, &motion, 0, input->active, input->first, input->second,
                              input->third, input->fourth, input->fifth, input->fadeFlag,
                              input->fadeAlpha, input->render, 0, channel, context);
                remaining--;
            } while (remaining != 0);
        }
    }
}

/* Cache the position and fixed spray fields, then sample each motion independently. */
void func_15151A38(void *descriptor, u8 channel, s32 context) {
    SprayRequest15151A38 request;
    SprayMotion15151A38 motion;
    f32 speed;
    f32 pitchPrimary;
    f32 pitchQuarter;
    f32 yawPrimary;
    f32 yawQuarter;
    s16 yaw;
    s16 pitch;
    u32 remaining;
    SprayInput15151A38 *input = descriptor;

    request.active = 1;
    request.mode = input->mode;
    motion.kind = input->kind;
    motion.layer = input->layer;
    motion.flags = input->flags;
    request.position = input->position;
    motion.field1C = input->field80;
    motion.field1E = input->field82;
    /* Some callers leave this last word in the input untouched. */
#if defined(__sgi) && !defined(__GNUC__)
    request.field18 = input->field84;
#else
    {
        u32 i;
        for (i = 0; i < sizeof(request.field18); i++) {
            ((u8 *)&request.field18)[i] = ((u8 *)&input->field84)[i];
        }
    }
#endif
    remaining = (u32)func_150ADA20() % ((u32)input->countRange + 1U) + input->countBase;
    if (remaining != 0) {
        do {
            yaw = (u32)func_150ADA20() % ((u32)input->yawRange + 1U) + input->yawBase;
            pitch = (u32)func_150ADA20() % ((u32)input->pitchRange + 1U) + input->pitchBase;
            pitchPrimary = func_151423D8((u8)pitch);
            pitchQuarter = func_151423D8((u8)(pitch - 0x40));
            yawPrimary = func_151423D8((u8)yaw);
            yawQuarter = func_151423D8((u8)(yaw - 0x40));
            speed = func_150ADA68() * input->speedRange + input->speedBase;
            motion.alpha = (u32)func_150ADA20() % ((u32)input->alphaRange + 1U) + input->alphaBase;
            request.entryCount = (u32)func_150ADA20() % ((u32)input->entryRange + 1U) + input->entryBase;
            request.duration = (u32)func_150ADA20() % ((u32)input->durationRange + 1U) + input->durationBase;
            motion.gravity = func_150ADA68() * input->gravityRange + input->gravityBase;
            motion.threshold = func_150ADA68() * input->thresholdRange + input->thresholdBase;
            motion.velocity[0] = (speed * pitchPrimary) * yawQuarter;
            motion.velocity[1] = -speed * pitchQuarter;
            motion.velocity[2] = (speed * pitchPrimary) * yawPrimary;
            func_15147DA0(&request, &motion, 0, input->active, input->first, input->second,
                          input->third, input->fourth, input->fifth, input->fadeFlag,
                          input->fadeAlpha, input->render, 0, channel, context);
            remaining--;
        } while (remaining != 0);
    }
}


typedef struct {
    f32 field00, field04, field08, field0C;
    f32 rotation[3], scale[3]; struct17 position; f32 velocity[3], field40[3];
    f32 field4C;
    u32 flags;
    s16 duration, resource;
    u8 field58, retained59[3];
    void *spatialLeaf;
    u8 field60, field61, field62, field63, field64, field65, field66, field67, field68;
    u8 retained69, field6A, retained6B;
    u32 field6C;
    u8 field70, retained71;
    s16 field72, field74;
    u8 retained76[2];
    u32 retained78;
} BurstModelDescriptor15152190;
typedef struct {
    u32 count, countRange;
    struct17 position;
    f32 direction[3];
    s16 triangle[9];
    f32 radius, speed, speedRange, gravity, gravityRange;
    s16 duration, durationRange;
    f32 scale, scaleRange, spread;
} ImpactModelBurst;

void *func_15132A4C(void *, s32, s32, s32, u8, s32);

/* Project radial motion onto the hit triangle and select a paired model and scale. */
void func_15151D6C(ImpactModelBurst *input, s32 *resources, f32 *scales, s32 variants, u8 slot, s32 context) {
    f32 sample;
    BurstModelDescriptor15152190 descriptor;
    struct17 first;
    f32 firstLength, firstReciprocal;
    struct17 second;
    f32 secondLength, secondReciprocal;
    struct17 normal;
    f32 normalLength, normalReciprocal;
    f32 y, x;
    f32 speed;
    u32 remaining;
    s32 angle;

    if (func_15144E80(input->triangle, (f32 *)&first, (f32 *)&second, (f32 *)&normal)) {
        func_15145128(&first, &first, &firstLength, &firstReciprocal);
        func_15145128(&second, &second, &secondLength, &secondReciprocal);
        func_15145128(&normal, &normal, &normalLength, &normalReciprocal);
        if (func_15144A74((f32 *)&normal, input->direction) < 0.0f) {
            normal.unk0 = -normal.unk0;
            normal.unk4 = -normal.unk4;
            normal.unk8 = -normal.unk8;
        }
        normal.unk0 *= 1000.0f;
        normal.unk4 *= 1000.0f;
        normal.unk8 *= 1000.0f;
        descriptor.field00 = 1.0f;
        descriptor.field04 = 1.0f;
        descriptor.scale[0] = 1.0f;
        descriptor.scale[1] = 1.0f;
        descriptor.scale[2] = 1.0f;
        descriptor.position = input->position;
        descriptor.field40[1] = 0.0f;
        descriptor.flags = 0x29E8;
        remaining = (u32)func_150ADA20() % (input->countRange + 1U) + input->count;
        descriptor.field58 = 0;
        descriptor.spatialLeaf = NULL;
        descriptor.field60 = 255;
        descriptor.field61 = 8;
        descriptor.field62 = 0;
        descriptor.field63 = 0;
        descriptor.field64 = 0;
        descriptor.field65 = 0;
        descriptor.field66 = 0;
        descriptor.field67 = 0;
        descriptor.field68 = 2;
        descriptor.field6A = 0;
        descriptor.field6C = 0;
        descriptor.field70 = 0;
        descriptor.field72 = 12;
        descriptor.field74 = 21;
        while (remaining != 0) {
            speed = func_150ADA68() * input->speedRange + input->speed;
            angle = func_150ADA20();
            func_15143874((s16)(angle & 255), func_150ADA68() * input->radius, &x, &y);
            descriptor.velocity[0] = (first.unk0 * x + second.unk0 * y + normal.unk0) * speed;
            descriptor.velocity[1] = (first.unk4 * x + second.unk4 * y + normal.unk4) * speed;
            descriptor.velocity[2] = (first.unk8 * x + second.unk8 * y + normal.unk8) * speed;
            descriptor.rotation[0] = func_150ADA68() * 360.0f;
            descriptor.rotation[1] = func_150ADA68() * 360.0f;
            descriptor.rotation[2] = func_150ADA68() * 360.0f;
            {
                u32 selected = (u32)func_150ADA20() % variants;
                descriptor.resource = resources[selected];
                sample = func_150ADA68();
                descriptor.field0C = scales[selected] * (input->scale + sample * input->scaleRange);
                descriptor.field08 = descriptor.field0C;
            }
            descriptor.field40[0] = func_150ADA68() * (input->spread + input->spread) - input->spread;
            descriptor.field40[2] = func_150ADA68() * (input->spread + input->spread) - input->spread;
            descriptor.field4C = func_150ADA68() * input->gravityRange + input->gravity;
            descriptor.duration = (u32)func_150ADA20() % (input->durationRange + 1) + input->duration;
            func_15132A4C(&descriptor, 3, 255, 0, slot, context);
            remaining--;
        }
    }
}

typedef struct {
    s32 count, countRange;
    f32 position[3];
    s16 angle, angleRange, pitch, pitchRange;
    f32 speed, speedRange, vertical, verticalRange;
    s16 lifetime, lifetimeRange;
    f32 scale, scaleRange, spread;
} BurstConfiguration15152190;
f32 func_150ADA68(void);
void func_15143794(s16, s16, f32, f32 *);
void *func_15132A4C(void *, s32, s32, s32, u8, s32);

/* Emit randomized models from live configuration fields and paired tables.
 * The factory copies the complete 0x7C-byte descriptor. Initialize its actual
 * defaults once; the other members remain unwritten unless a callback sets them. */
void func_15152190(BurstConfiguration15152190 *input, s32 *resources, f32 *scales,
    s32 variants, f32 radius, u8 mode, u8 priority, s32 context) {
    u32 remaining;
    BurstModelDescriptor15152190 descriptor;
    s16 angle;
    s16 pitch;
#if !defined(__sgi) || defined(__GNUC__)
    u32 random;
    f32 sample;
#endif

    descriptor.field00 = 1.0f;
    descriptor.field04 = 1.0f;
    descriptor.scale[0] = 1.0f;
    descriptor.scale[1] = 1.0f;
    descriptor.scale[2] = 1.0f;
    descriptor.field40[1] = 0.0f;
    descriptor.flags = (mode != 0 ? 0x100000U : 0U) | 0x29E8U;
    descriptor.field58 = 0;
    descriptor.spatialLeaf = NULL;
    descriptor.field60 = 255;
    descriptor.field61 = 8;
    descriptor.field62 = 0;
    descriptor.field63 = 0;
    descriptor.field64 = 0;
    descriptor.field65 = 0;
    descriptor.field66 = 0;
    descriptor.field67 = 0;
    descriptor.field68 = 2;
    descriptor.field6A = 0;
    descriptor.field6C = 0;
    descriptor.field70 = 0;
    descriptor.field72 = 12;
    descriptor.field74 = 21;
#if !defined(__sgi) || defined(__GNUC__)
    random = (u32)func_150ADA20();
#endif
    remaining = TRAIL_INTEGER(random) % ((u32)input->countRange + 1U) + (u32)input->count;
    while (remaining != 0) {
#if !defined(__sgi) || defined(__GNUC__)
        random = (u32)func_150ADA20();
#endif
        angle = (s16)(TRAIL_INTEGER(random) % (u32)(input->angleRange + 1) + input->angle);
#if !defined(__sgi) || defined(__GNUC__)
        random = (u32)func_150ADA20();
#endif
        pitch = (s16)(TRAIL_INTEGER(random) % (u32)(input->pitchRange + 1) + input->pitch);
        descriptor.rotation[0] = func_150ADA68() * 360.0f;
        descriptor.rotation[1] = func_150ADA68() * 360.0f;
        descriptor.rotation[2] = func_150ADA68() * 360.0f;
#if !defined(__sgi) || defined(__GNUC__)
        sample = func_150ADA68();
#endif
        func_15143794(angle, pitch, TRAIL_REAL(sample) * input->speedRange + input->speed, descriptor.velocity);
#if !defined(__sgi) || defined(__GNUC__)
        sample = func_150ADA68();
#endif
        descriptor.field40[0] = TRAIL_REAL(sample) * (input->spread + input->spread) - input->spread;
#if !defined(__sgi) || defined(__GNUC__)
        sample = func_150ADA68();
#endif
        descriptor.field40[2] = TRAIL_REAL(sample) * (input->spread + input->spread) - input->spread;
#if !defined(__sgi) || defined(__GNUC__)
        sample = func_150ADA68();
#endif
        descriptor.field4C = TRAIL_REAL(sample) * input->verticalRange + input->vertical;
#if !defined(__sgi) || defined(__GNUC__)
        random = (u32)func_150ADA20();
#endif
        descriptor.duration = (s16)(TRAIL_INTEGER(random) % (u32)(input->lifetimeRange + 1) + input->lifetime);
        func_15143794(angle, pitch, radius, (f32 *)&descriptor.position);
        descriptor.position.unk0 += input->position[0];
        descriptor.position.unk4 += input->position[1];
        descriptor.position.unk8 += input->position[2];
        /* Read the resource before the last draw, then read the live scale table. */
        {
            u32 selected;

            selected = (u32)func_150ADA20() % (u32)variants;
            descriptor.resource = (s16)resources[selected];
#if !defined(__sgi) || defined(__GNUC__)
            sample = func_150ADA68();
#endif
            descriptor.field0C = (input->scale + TRAIL_REAL(sample) * input->scaleRange) * scales[selected];
            descriptor.field08 = descriptor.field0C;
        }
        func_15132A4C(&descriptor, 3, 255, 0, priority, context);
        remaining--;
    }
}

typedef struct {
    s32 baseCount, countRange;
    f32 position[3];
    s16 field14, field16, field18, field1A;
    f32 parameters[5];
    s16 lifetimeBase, lifetimeRange;
    s32 field34, field38, field3C;
    f32 values[10];
    u8 colors[8];
    u8 field70, field71;
    s16 field72, field74;
    u8 padding76[2];
} ParticleFactoryInput;
typedef struct { u8 r, g, b, a; } ParticleColor;
typedef struct { f32 x, y, z; } ParticlePosition;
typedef struct {
    u8 flags, field1, field2;
    s8 field3, field4;
    u8 padding5;
    s16 lifetime;
    s32 field8, fieldC, field10;
    u32 field14, field18;
    s32 field1C, field20, field24, field28;
    u8 field2C, field2D, padding2E[2];
    ParticleColor colors[2];
    u8 field38, padding39[3];
    s32 field3C;
    u8 field40, field41, padding42[2];
    ParticlePosition position;
    u8 padding50[4];
    s16 field54, field56;
} ParticleSpawnDescriptor;
typedef struct {
    f32 rotation[3];
    f32 fieldC;
    f32 direction[3];
    f32 velocity[3];
    f32 field28, field2C;
    u8 property, padding31[3];
} ParticleSpawnState;
s32 func_150ADA20(void);
f32 func_150ADA68(void);
void func_15143794(s16, s16, f32, f32 *);
s32 func_15157898(s32, void *, s32, f32,
                  s32, s32, u8 *, u8, s32);

/* Spawn copies state plus the descriptor first word from this complete object. */
typedef struct { ParticleSpawnState state; ParticleSpawnDescriptor descriptor; } ParticleSpawnScratch;
/* Emit randomized particles from live input fields using one contiguous spawn scratch object. */
void func_15152520(ParticleFactoryInput *input, u8 mode, s32 extra) {
    ParticleSpawnDescriptor *descriptor;
    ParticleSpawnScratch scratch;
    u32 remaining;
    u32 first;
    u32 second;

    descriptor = &scratch.descriptor;
    descriptor->field38 = 0;
    descriptor->flags = input->field70 | 2;
    descriptor->field1 = 0;
    descriptor->field2 = 1;
    descriptor->field3 = -1;
    descriptor->field4 = -1;
    descriptor->field8 = input->field34;
    descriptor->fieldC = input->field38;
    descriptor->field24 = 128;
    descriptor->field28 = 32;
    descriptor->field10 = 0;
    descriptor->field14 = 0x220405;
    descriptor->field18 = 0x40200;
    descriptor->field2C = 0;
    descriptor->field2D = 8;
    descriptor->field1C = 1;
    descriptor->field20 = 0x38;
    descriptor->field3C = 0;
    descriptor->field40 = 0;
    descriptor->field41 = 2;
    descriptor->position = *(ParticlePosition *)input->position;
    scratch.state.field2C = input->parameters[2];
    descriptor->colors[0] = *(ParticleColor *)&input->colors[0];
    descriptor->colors[1] = *(ParticleColor *)&input->colors[4];
    descriptor->field54 = input->field72;
    descriptor->field56 = input->field74;
    scratch.state.property = input->field71;
    remaining = (u32)func_150ADA20();
    remaining = remaining % ((u32)input->countRange + 1U) + (u32)input->baseCount;
    while (remaining != 0) {
        first = (u32)func_150ADA20();
        descriptor->lifetime = (s16)(first % (u32)(input->lifetimeRange + 1) + input->lifetimeBase);
        scratch.state.rotation[0] = func_150ADA68() * 360.0f;
        scratch.state.rotation[1] = func_150ADA68() * 360.0f;
        scratch.state.rotation[2] = func_150ADA68() * 360.0f;
        scratch.state.fieldC = input->values[2] + input->values[3] * func_150ADA68();
        first = (u32)func_150ADA20();
        second = (u32)func_150ADA20();
        func_15143794((s16)(first % (u32)(input->field16 + 1) + input->field14),
                      (s16)(second % (u32)(input->field1A + 1) + input->field18),
                      input->parameters[0] + input->parameters[1] * func_150ADA68(), scratch.state.direction);
        scratch.state.velocity[0] = input->values[4] + input->values[7] * func_150ADA68();
        scratch.state.velocity[1] = input->values[5] + input->values[8] * func_150ADA68();
        scratch.state.velocity[2] = input->values[6] + input->values[9] * func_150ADA68();
        scratch.state.field28 = input->parameters[3] + input->parameters[4] * func_150ADA68();
        func_15157898((s32)descriptor, &scratch, input->field3C, input->values[0] + input->values[1] * func_150ADA68(), 0, 0, 0, (u8)mode, extra);
        remaining--;
    }
}

typedef struct { f32 x, y, z; } EffectPosition;
typedef struct {
    s32 baseCount, countRange;
    EffectPosition position;
    s16 firstBase, firstRange, secondBase, secondRange;
    f32 radiusBase, radiusRange, field24;
    f32 scaleBase, scaleRange;
    s8 colorSelector;
    u8 padding31;
    s16 lifetimeBase, lifetimeRange;
    u8 padding36[2];
    f32 field38, field3C, field40, field44, field48;
} ColorEffectInput;
typedef struct { f32 first, second; } EffectPair;
typedef struct { f32 v[3]; } EffectDirection;
typedef struct {
    EffectPosition position;
    EffectDirection direction;
    f32 field18, scale;
    u8 colors[4];
    s32 lifetime;
    EffectPair size;
    f32 field30;
    u8 privateTail34[4];
} ColorEffectPacket;
s32 func_150ADA20(void);
f32 func_150ADA68(void);
void func_15143794(s16, s16, f32, f32 *);
void *func_150CCEB0(ColorEffectPacket *, u8, u8);
extern void (*D_8008AC60[])(u8 *);
/* Emit randomized color-effect packets from live input fields using the complete private packet extent. */
void func_15152874(ColorEffectInput *input, u8 mode, s32 extra) {
    ColorEffectPacket packet;
    u32 remaining;
    u32 first, second;
    first = (u32)func_150ADA20();
    remaining = first % ((u32)input->countRange + 1U) + (u32)input->baseCount;
    packet.position = input->position;
    packet.field18 = input->field24;
    packet.field30 = input->field48;
    while (remaining != 0) {
        first = (u32)func_150ADA20();
        second = (u32)func_150ADA20();
        func_15143794((s16)(first % (u32)(input->firstRange + 1) + input->firstBase),
                      (s16)(second % (u32)(input->secondRange + 1) + input->secondBase),
                      func_150ADA68() * input->radiusRange + input->radiusBase, packet.direction.v);
        packet.scale = func_150ADA68() * input->scaleRange + input->scaleBase;
        first = (u32)func_150ADA20();
        packet.lifetime = first % (u32)(input->lifetimeRange + 1) + input->lifetimeBase;
        packet.size.first = func_150ADA68() * input->field40 + input->field38;
        packet.size.second = func_150ADA68() * input->field44 + input->field3C;
        if (input->colorSelector != -1) {
            D_8008AC60[input->colorSelector](packet.colors);
        } else {
            packet.colors[0] = 255;
            packet.colors[1] = 255;
            packet.colors[2] = 255;
            packet.colors[3] = 255;
        }
        func_150CCEB0(&packet, (u8)mode, (u8)extra);
        remaining--;
    }
}

/* Note 532: randomized RGBA color initialization. */
void func_15152ABC(u8 *arg0) {
    u8 index;
    u8 *color;

    index = func_150ADA20() % 5U;
    color = D_800A5FE0[index];
    arg0[3] = (func_150ADA20() % 101U) + 155;
    arg0[0] = color[0];
    arg0[1] = color[1];
    arg0[2] = color[2];
}


typedef struct {
    f32 x, y, z;
} CompositeEffectPosition;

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

typedef struct {
    f32 field0;
    f32 direction[3];
    f32 field10;
    u8 fixed14;
    u8 fixed15;
    u8 fixed16;
    s8 random17;
    s8 random18;
    s8 random19;
    s8 random1A;
    s8 random1B;
    s8 random1C;
    s8 random1D;
    s8 random1E;
    s8 random1F;
    u8 fixed20;
    u8 fixed21;
    u8 private22[2];
    s32 field24;
    s32 field28;
    s16 field2C;
    s16 field2E;
    s16 field30;
    u8 field32;
    u8 private33;
    f32 field34;
    s8 field38;
    s8 field39;
    u8 privateTail3A[2];
} CompositeEffectPacket;

typedef struct {
    CompositeEffectPosition position;
    s16 randomC;
    u16 fieldE;
    s32 constant10;
    u8 private14;
    s8 random15;
    u8 privateTail16[2];
} CompositeEffectHeader;

s32 func_150ADA20(void);
f32 func_150ADA68(void);
void func_15143794(s16, s16, f32, f32 *);
s32 func_1515C2F0(CompositeEffectHeader *, s32, CompositeEffectPacket *, s32, u8, s32);

typedef struct {
    CompositeEffectPacket packet;
    CompositeEffectHeader header;
    u8 privateTail54[4];
} CompositeEffectScratch;
/* Emit randomized composite-effect packets from live input fields using the complete private scratch extents. */
void func_15152B38(CompositeEffectInput *input, u8 mode, s32 extra) {
    CompositeEffectScratch scratch;
    u32 remaining;
    u32 first;
    u32 second;

    first = (u32)func_150ADA20();
    remaining = first % ((u32)input->countRange + 1U) + (u32)input->baseCount;
    scratch.header.position = input->position;
    scratch.header.fieldE = input->field40;
    scratch.header.constant10 = 10;
    scratch.packet.fixed14 = input->fixed42;
    scratch.packet.fixed15 = input->fixed43;
    scratch.packet.fixed16 = input->fixed44;
    scratch.packet.fixed20 = input->fixed57;
    scratch.packet.fixed21 = input->fixed58;
    scratch.packet.field24 = input->field5C;
    scratch.packet.field28 = input->field60;
    scratch.packet.field2C = input->field64;
    scratch.packet.field2E = input->field66;
    scratch.packet.field38 = input->field70;
    scratch.packet.field39 = input->field71;
    scratch.packet.field30 = input->field68;
    scratch.packet.field32 = input->field6A;
    scratch.packet.field34 = input->field6C;

    while (remaining != 0) {
        first = (u32)func_150ADA20();
        scratch.header.random15 = (s8)(first % ((u32)input->headerByteRange + 1U) +
                                  (u32)input->headerByteBase);
        first = (u32)func_150ADA20();
        scratch.header.randomC = (s16)(first % ((u32)(input->headerShortRange + 1)) +
                                   input->headerShortBase);
        scratch.packet.field0 = func_150ADA68() * input->field18Range + input->field14Base;
        scratch.packet.field10 = func_150ADA68() * input->field20Range + input->field1CBase;
        first = (u32)func_150ADA20();
        second = (u32)func_150ADA20();
        func_15143794((s16)(first % (u32)(input->firstRange + 1) + input->firstBase),
                      (s16)(second % (u32)(input->secondRange + 1) + input->secondBase),
                      func_150ADA68() * input->radiusRange + input->radiusBase,
                      scratch.packet.direction);
        first = (u32)func_150ADA20();
        scratch.packet.random17 = (s8)(first % ((u32)input->byteRange49 + 1U) + input->byteBase45);
        first = (u32)func_150ADA20();
        scratch.packet.random18 = (s8)(first % ((u32)input->byteRange4A + 1U) + input->byteBase46);
        first = (u32)func_150ADA20();
        scratch.packet.random19 = (s8)(first % ((u32)input->byteRange4B + 1U) + input->byteBase47);
        first = (u32)func_150ADA20();
        scratch.packet.random1A = (s8)(first % ((u32)input->byteRange4C + 1U) + input->byteBase48);
        first = (u32)func_150ADA20();
        scratch.packet.random1B = (s8)(first % ((u32)input->byteRange51 + 1U) + input->byteBase4D);
        first = (u32)func_150ADA20();
        scratch.packet.random1C = (s8)(first % ((u32)input->byteRange52 + 1U) + input->byteBase4E);
        first = (u32)func_150ADA20();
        scratch.packet.random1D = (s8)(first % ((u32)input->byteRange53 + 1U) + input->byteBase4F);
        first = (u32)func_150ADA20();
        scratch.packet.random1E = (s8)(first % ((u32)input->byteRange54 + 1U) + input->byteBase50);
        first = (u32)func_150ADA20();
        scratch.packet.random1F = (s8)(first % ((u32)input->byteRange56 + 1U) + input->byteBase55);
        func_1515C2F0(&scratch.header, 0, &scratch.packet, 0, (u8)mode, extra);
        remaining--;
    }
}


typedef struct {
    f32 x;
    f32 y;
    f32 z;
} OrientedEffectPosition;

typedef struct {
    OrientedEffectPosition position;
    f32 fieldCBase;
    f32 field10Range;
    f32 field14Base;
    f32 field18Range;
    f32 speedBase;
    f32 speedRange;
    s16 countBase;
    s16 countRange;
    s16 firstAngleBase;
    s16 firstAngleRange;
    s16 secondAngleBase;
    s16 secondAngleRange;
    s16 byteBase;
    s16 byteRange;
    s16 shortBase;
    s16 shortRange;
    u8 fixed38;
    u8 fixed39;
    u8 private3A[2];
    s32 argument3C;
    s32 argument40;
    s32 argument44;
    s32 argument48;
    s32 argument4C;
    s32 argument50;
    u8 fixed54;
    u8 fixed55;
    u8 privateTail56[2];
} OrientedEffectInput;

typedef struct {
    s32 field0;
    s32 field4;
    s32 field8;
    s32 fieldC;
    s32 field10;
    s32 field14;
    s32 field18;
    u8 field1C;
    u8 field1D;
    u8 privateTail1E[2];
} OrientedEffectDescriptor;

typedef struct {
    f32 field0;
    f32 direction[3];
    f32 field10;
    u8 private14[4];
    u8 fixed18;
    u8 fixed19;
    u8 fixed1A;
    u8 fixed1B;
    u8 privateTail1C[4];
} OrientedEffectMotion;

typedef struct {
    OrientedEffectPosition position;
    s16 randomC;
    s16 constantE;
    s32 constant10;
    u8 private14;
    s8 random15;
    u8 privateTail16[6];
} OrientedEffectHeader;

typedef struct {
    OrientedEffectDescriptor descriptor;
    OrientedEffectMotion motion;
    OrientedEffectHeader header;
} OrientedEffectScratch;

s32 func_150ADA20(void);
f32 func_150ADA68(void);
/* The factory copies 28 request bytes, 32 motion bytes and 32 render bytes. */
void func_15152F70(OrientedEffectInput *input, u8 mode) {
    OrientedEffectHeader header;
    OrientedEffectMotion motion;
    s32 remaining;
    OrientedEffectDescriptor descriptor;
    f32 speed;
    f32 secondPrimary;
    f32 secondQuarter;
    f32 firstPrimary;
    f32 firstQuarter;
    s16 firstAngle;
    s16 secondAngle;

    header.constant10 = 1;
    header.constantE = 1;
    motion.fixed19 = input->fixed38;
    motion.fixed1A = input->fixed54;
    motion.fixed18 = input->fixed39;
    motion.fixed1B = input->fixed55;
    header.position = input->position;
    descriptor.field0 = 0;
    descriptor.field4 = 1;
    descriptor.field8 = 0x160600;
    descriptor.fieldC = 3;
    descriptor.field10 = 0x10;
    descriptor.field14 = 0x80;
    descriptor.field18 = 0x20;
    descriptor.field1C = 0;
    descriptor.field1D = 9;
    remaining = (u32)func_150ADA20() % ((u32)input->countRange + 1U) + input->countBase;
    if (remaining != 0) {
        do {
            firstAngle = (u32)func_150ADA20() % ((u32)input->firstAngleRange + 1U) + input->firstAngleBase;
            secondAngle = (u32)func_150ADA20() % ((u32)input->secondAngleRange + 1U) + input->secondAngleBase;
            secondPrimary = func_151423D8((u8)secondAngle);
            secondQuarter = func_151423D8((u8)(secondAngle - 0x40));
            firstPrimary = func_151423D8((u8)firstAngle);
            firstQuarter = func_151423D8((u8)(firstAngle - 0x40));
            speed = func_150ADA68() * input->speedRange + input->speedBase;
            header.random15 = (u32)func_150ADA20() % ((u32)input->byteRange + 1U) + input->byteBase;
            header.randomC = (u32)func_150ADA20() % ((u32)input->shortRange + 1U) + input->shortBase;
            motion.field0 = func_150ADA68() * input->field10Range + input->fieldCBase;
            motion.field10 = func_150ADA68() * input->field18Range + input->field14Base;
            motion.direction[0] = (speed * secondPrimary) * firstQuarter;
            motion.direction[1] = -speed * secondQuarter;
            motion.direction[2] = (speed * secondPrimary) * firstPrimary;
            func_15147DA0(&header, &motion, 0,
                          input->argument3C, input->argument40, input->argument44,
                          input->argument48, input->argument4C, input->argument50,
                          0, 0, &descriptor, 0, mode, 1);
            remaining--;
        } while (remaining != 0);
    }
}


typedef struct {
    f32 x;
    f32 y;
    f32 z;
    s16 countBase;
    s16 countRange;
    s16 firstAngleBase;
    s16 firstAngleRange;
    s16 secondAngleBase;
    s16 secondAngleRange;
    f32 speedBase;
    f32 speedRange;
    s16 magnitudeBase;
    s16 magnitudeRange;
    s16 field22Base;
    s16 field22Range;
    s8 fixed1F;
    u8 fixed34;
    s16 field2ABase;
    s16 field2ARange;
    s16 fixed0E;
    s16 field24Base;
    s16 field24Range;
    s16 field26Base;
    s16 field26Range;
    s32 owner;
    u8 color;
    u8 alpha;
    u8 privateTail3E[2];
} ShortPacketInput;

typedef struct {
    s32 owner;
    u8 private04[8];
    s16 zero0C;
    s16 fixed0E;
    s16 positionX;
    s16 positionY;
    s16 positionZ;
    s16 directionX;
    s16 directionZ;
    u8 private1A[2];
    s8 scaledX;
    s8 scaledY;
    s8 scaledZ;
    s8 fixed1F;
    s16 directionY;
    s16 field22;
    s16 field24;
    s16 field26;
    s16 magnitude;
    s8 field2A;
    u8 private2B;
    u8 color0;
    u8 color1;
    u8 color2;
    u8 alpha;
    s8 zero30;
    s8 zero31;
    s8 zero32;
    u8 private33;
    u16 fixed34;
    u8 privateTail36[2];
} ShortPacket;

s32 func_150ADA20(void);
f32 func_150ADA68(void);
u8 *func_15167D84(void *packet, s32 kind, s32 offset, s8 marker, u8 mode, s32 owner);
/* Emit randomized short-form effect packets from a complete live input record. */
void func_15153298(ShortPacketInput *input, u8 mode, s32 owner) {
    ShortPacket packet;
    f32 speed;
    f32 secondPrimary;
    f32 secondQuarter;
    f32 firstPrimary;
    f32 firstQuarter;
    f32 product;
    s16 firstAngle;
    s16 secondAngle;
    s32 remaining;

    packet.positionX = (s16)input->x;
    packet.positionY = (s16)input->y;
    packet.positionZ = (s16)input->z;
    packet.scaledX = (s32)(input->x * 256.0f) & 0xFF;
    packet.scaledY = (s32)(input->y * 256.0f) & 0xFF;
    packet.scaledZ = (s32)(input->z * 256.0f) & 0xFF;
    packet.color0 = input->color;
    packet.color1 = input->color;
    packet.color2 = input->color;
    packet.zero30 = 0;
    packet.zero31 = 0;
    packet.zero32 = 0;
    packet.alpha = input->alpha;
    packet.fixed1F = input->fixed1F;
    packet.fixed34 = input->fixed34;
    packet.zero0C = 0;
    packet.fixed0E = input->fixed0E;
    packet.owner = input->owner;
    remaining = (u32)func_150ADA20() % ((u32)input->countRange + 1U) + input->countBase;
    if (remaining != 0) {
        do {
            firstAngle = (u32)func_150ADA20() % ((u32)input->firstAngleRange + 1U) + input->firstAngleBase;
            secondAngle = (u32)func_150ADA20() % ((u32)input->secondAngleRange + 1U) + input->secondAngleBase;
            secondPrimary = func_151423D8((u8)secondAngle);
            secondQuarter = func_151423D8((u8)(secondAngle - 0x40));
            firstPrimary = func_151423D8((u8)firstAngle);
            firstQuarter = func_151423D8((u8)(firstAngle - 0x40));
            speed = func_150ADA68() * input->speedRange + input->speedBase;
            product = speed * secondPrimary;
            packet.magnitude = (u32)func_150ADA20() % ((u32)input->magnitudeRange + 1U) + input->magnitudeBase;
            packet.directionX = (s16)(product * firstQuarter);
            packet.directionY = (s16)(-speed * secondQuarter);
            packet.directionZ = (s16)(product * firstPrimary);
            packet.field22 = (u32)func_150ADA20() % ((u32)input->field22Range + 1U) + input->field22Base;
            packet.field2A = (u32)func_150ADA20() % ((u32)input->field2ARange + 1U) + input->field2ABase;
            packet.field24 = (u32)func_150ADA20() % ((u32)input->field24Range + 1U) + input->field24Base;
            packet.field26 = (u32)func_150ADA20() % ((u32)input->field26Range + 1U) + input->field26Base;
            func_15167D84(&packet, 0, 0, -1, mode, owner);
            remaining--;
        } while (remaining != 0);
    }
}

typedef struct {
    s16 countBase, countRange;
    u8 palette, reserved05;
    u16 code;
    u32 header, field0C;
    s16 lifetimeBase, lifetimeRange;
    u32 valueBase, valueRange;
    u8 colors[7], byteBase, byteRange, field25;
    s16 field26, field28, field2A;
    f32 scale, extentBase, extentRange;
    struct17 position;
    s16 yawBase, pitchBase, yawRange, pitchRange;
    f32 speedBase, speedRange, parameterBase, parameterRange;
    u32 flags;
    s8 field60, field61;
    u8 field62, field63, selector, reserved65[3];
    f32 payload;
} AngularEmission;

typedef struct {
    u32 header, field04;
    u16 code;
    s16 lifetime;
    u32 field0C, value;
    u8 colors[7], sampledByte, field1C, palette;
    s16 field1E, field20, field22;
    f32 scale, extentX, extentY;
    struct17 position;
    u8 reserved3C[12];
    f32 motionX, motionY, motionZ, parameter;
    u32 flags, reserved5C;
    u8 field60, field61;
    s8 field62, field63;
    u8 reserved64[2], mask, reserved67[9];
} AngularParticle;

void *func_15130280(void *, u8, void *, s32, u8, s32);

/* Reuse the fixed fields across the burst. Each successful spawn gets
 * the same four-byte payload captured before the first angle draw. */
void func_15153634(AngularEmission *settings, u8 mask, u8 channel, s32 context) {
    AngularParticle particle;
    f32 payload;
    u32 remaining;
    s16 yaw, pitch;
    f32 pitchPrimary, pitchQuarter, yawPrimary, yawQuarter, speed;
    void *created;

    remaining = (u32)func_150ADA20() % (settings->countRange + 1) + settings->countBase;
    payload = settings->payload;
    particle.palette = settings->palette;
    particle.code = settings->code;
    particle.field04 = settings->field0C;
    particle.header = settings->header;
    particle.field0C = 0;
    particle.colors[0] = settings->colors[0];
    particle.colors[1] = settings->colors[1];
    particle.colors[2] = settings->colors[2];
    particle.colors[3] = settings->colors[3];
    particle.colors[4] = settings->colors[4];
    particle.colors[5] = settings->colors[5];
    particle.colors[6] = settings->colors[6];
    particle.position = settings->position;
    particle.flags = settings->flags;
    particle.field1C = settings->field25;
    particle.field62 = settings->field60;
    particle.field63 = settings->field61;
    particle.field1E = settings->field26;
    particle.field20 = settings->field28;
    particle.field60 = settings->field62;
    particle.field61 = settings->field63;
    particle.field22 = settings->field2A;
    particle.scale = settings->scale;
    particle.mask = mask;

    while (remaining != 0) {
        yaw = (u32)func_150ADA20() % (settings->yawRange + 1) + settings->yawBase;
        pitch = (u32)func_150ADA20() % (settings->pitchRange + 1) + settings->pitchBase;
        pitchPrimary = func_151423D8((u8)pitch);
        pitchQuarter = func_151423D8((u8)(pitch - 0x40));
        yawPrimary = func_151423D8((u8)yaw);
        yawQuarter = func_151423D8((u8)(yaw - 0x40));
        speed = func_150ADA68() * settings->speedRange + settings->speedBase;
        particle.lifetime = (u32)func_150ADA20() % (settings->lifetimeRange + 1) + settings->lifetimeBase;
        particle.value = (u32)func_150ADA20() % (settings->valueRange + 1) + settings->valueBase;
        particle.extentX = particle.extentY = func_150ADA68() * settings->extentRange + settings->extentBase;
        particle.motionX = speed * pitchPrimary * yawQuarter;
        particle.motionY = -speed * pitchQuarter;
        particle.motionZ = speed * pitchPrimary * yawPrimary;
        particle.parameter = func_150ADA68() * settings->parameterRange + settings->parameterBase;
        particle.sampledByte = (u32)func_150ADA20() % (settings->byteRange + 1) + settings->byteBase;
        created = func_15130280(&particle, settings->selector, NULL, sizeof(payload), channel, context);
        if (created != NULL) {
            memcpy((u8 *)created + 0xA8, &payload, sizeof(payload));
        }
        remaining--;
    }
}


typedef struct { f32 x, y, z; } WideOrigin;

typedef struct {
    s16 countBase;
    s16 countRange;
    WideOrigin origin;
    s16 firstAngleBase;
    s16 secondAngleBase;
    s16 firstAngleRange;
    s16 secondAngleRange;
    f32 firstValueBase;
    f32 firstValueRange;
    f32 secondValueBase;
    f32 secondValueRange;
    u8 copiedBytes[9];
    u8 private31;
    s16 shortBase;
    s16 shortRange;
    u16 fixed36;
    f32 floatBase;
    f32 floatRange;
    u8 byteBase;
    u8 byteRange;
    s16 fixed42;
    s16 fixed44;
    u8 kind;
    u8 privateTail47;
} WidePacketInput;

typedef struct {
    WideOrigin origin;
    f32 directionX;
    f32 directionY;
    f32 directionZ;
    f32 firstValue;
    f32 secondValue;
    u8 copiedBytes[9];
    u8 private29;
    s16 randomShort;
    u16 fixed2C;
    u8 private2E[2];
    f32 randomFloat;
    s8 randomByte;
    u8 private35;
    s16 fixed36;
    s16 fixed38;
    u8 privateTail3A[2];
} WidePacket;

s32 func_150ADA20(void);
f32 func_150ADA68(void);
void *func_15156190(void *packet, u8 kind, s32 zero, u8 mode, s32 owner);
/* Emit randomized wide effect packets from a complete live input record. */
void func_151539B4(WidePacketInput *input, u8 mode) {
    WidePacket packet;
    f32 secondPrimary;
    f32 secondQuarter;
    f32 firstPrimary;
    f32 firstQuarter;
    s16 firstAngle;
    s16 secondAngle;
    s32 remaining;

    remaining = (u32)func_150ADA20() % ((u32)input->countRange + 1U) + input->countBase;
    /* Snapshot the origin once. Per-packet ranges remain live across submissions. */
    packet.origin = input->origin;
    packet.copiedBytes[0] = input->copiedBytes[0];
    packet.copiedBytes[1] = input->copiedBytes[1];
    packet.copiedBytes[2] = input->copiedBytes[2];
    packet.copiedBytes[3] = input->copiedBytes[3];
    packet.copiedBytes[4] = input->copiedBytes[4];
    packet.copiedBytes[5] = input->copiedBytes[5];
    packet.copiedBytes[6] = input->copiedBytes[6];
    packet.copiedBytes[7] = input->copiedBytes[7];
    packet.copiedBytes[8] = input->copiedBytes[8];
    packet.fixed2C = input->fixed36;
    packet.fixed36 = input->fixed42;
    packet.fixed38 = input->fixed44;
    if (remaining != 0) {
        do {
            firstAngle = (u32)func_150ADA20() % ((u32)input->firstAngleRange + 1U) + input->firstAngleBase;
            secondAngle = (u32)func_150ADA20() % ((u32)input->secondAngleRange + 1U) + input->secondAngleBase;
            secondPrimary = func_151423D8((u8)secondAngle);
            secondQuarter = func_151423D8((u8)(secondAngle - 0x40));
            firstPrimary = func_151423D8((u8)firstAngle);
            firstQuarter = func_151423D8((u8)(firstAngle - 0x40));
            packet.directionX = (10.0f * secondPrimary) * firstQuarter;
            packet.directionY = -10.0f * secondQuarter;
            packet.directionZ = (10.0f * secondPrimary) * firstPrimary;
            packet.firstValue = func_150ADA68() * input->firstValueRange + input->firstValueBase;
            packet.secondValue = func_150ADA68() * input->secondValueRange + input->secondValueBase;
            packet.randomShort = (u32)func_150ADA20() % ((u32)input->shortRange + 1U) + input->shortBase;
            packet.randomFloat = func_150ADA68() * input->floatRange + input->floatBase;
            packet.randomByte = (u32)func_150ADA20() % ((u32)input->byteRange + 1U) + input->byteBase;
            func_15156190(&packet, input->kind, 0, mode, 0);
            remaining--;
        } while (remaining != 0);
    }
}

typedef struct {
    struct { f32 x, y, z; } position;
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
} LocalizedTrailInput;

typedef struct {
    s16 firstAngleBase;
    s16 firstAngleRange;
    s16 secondAngleBase;
    s16 secondAngleRange;
} AngularTrailInput;
void func_15143794(s16, s16, f32, f32 *);
u8 *func_151DA6F8(void *, void *, f32, s16, s32, f32, s32, s32,
                  f32, f32, s32, s32, s32, s16, s16, s32, s32, s32);
void func_15153CCC(void *, LocalizedTrailInput *, s32, s32, s32);

void func_15153C84(s32 arg0, s32 arg1, s32 arg2, u8 arg3, s32 arg4) {
    u8 temp[0x2C];

    func_1514F640((u8 *)arg0, temp);
    func_15153CCC(temp, (LocalizedTrailInput *)arg1, arg2, arg3, arg4);
}

void func_15153CCC(void *arg0, LocalizedTrailInput *arg1, s32 arg2,
                    s32 arg3, s32 arg4) {
    s32 remaining;
    f32 velocity[3];

    if (func_1514F6E8(arg0) != 0) {
        remaining = (u32)func_150ADA20() % ((u32)arg1->countRange + 1U) + arg1->countBase;
        if (remaining != 0) {
            do {
                func_1514F808(arg0,
                              func_150ADA68() * arg1->radiusRange + arg1->radiusBase,
                              velocity);
#if !defined(__sgi) || defined(__GNUC__)
                f32 scale = func_150ADA68();
                u32 duration = (u32)func_150ADA20();
                u32 mode = (u32)func_150ADA20();
                f32 time = func_150ADA68();
                u32 request = (u32)func_150ADA20();
#endif
                func_151DA6F8(
                    arg1,
                    velocity,
                    TRAIL_REAL(scale) * arg1->scaleRange + arg1->scaleBase,
                    (s16)(TRAIL_INTEGER(duration) % ((u32)arg1->durationRange + 1U) + arg1->durationBase),
                    TRAIL_INTEGER(mode) % ((u32)arg1->modeRange + 1U) + arg1->modeBase,
                    TRAIL_REAL(time) * arg1->timeRange + arg1->timeBase,
                    TRAIL_INTEGER(request) % ((u32)arg1->requestSelectorRange + 1U) + arg1->requestSelectorBase,
                    func_150ADA68() < arg1->opaqueChance,
                    1.7f,
                    1.7f,
                    1,
                    arg1->selector,
                    arg2,
                    arg1->firstValue,
                    arg1->secondValue,
                    arg1->requestValue,
                    TRAIL_CHANNEL(arg3),
                    arg4);
                remaining--;
            } while (remaining != 0);
        }
    }
}

/* Emit angular localized trails from a complete live configuration. */
#define TRAIL_ANGLES ((AngularTrailInput *)angles)
#define TRAIL_SETTINGS ((LocalizedTrailInput *)settings)
void func_15153F18(void *angles, void *settings, s32 arg2, u32 channel, s32 arg4) {
    s32 remaining;
    f32 velocity[3];

    remaining = (u32)func_150ADA20() % ((u32)TRAIL_SETTINGS->countRange + 1U)
                + TRAIL_SETTINGS->countBase;
    if (remaining != 0) {
        do {
#if !defined(__sgi) || defined(__GNUC__)
            u32 firstAngle = (u32)func_150ADA20();
            u32 secondAngle = (u32)func_150ADA20();
#endif
            func_15143794(
                (s16)(TRAIL_INTEGER(firstAngle) % ((u32)TRAIL_ANGLES->firstAngleRange + 1U)
                      + TRAIL_ANGLES->firstAngleBase),
                (s16)(TRAIL_INTEGER(secondAngle) % ((u32)TRAIL_ANGLES->secondAngleRange + 1U)
                      + TRAIL_ANGLES->secondAngleBase),
                func_150ADA68() * TRAIL_SETTINGS->radiusRange + TRAIL_SETTINGS->radiusBase,
                velocity);
#if !defined(__sgi) || defined(__GNUC__)
            f32 scale = func_150ADA68();
            u32 duration = (u32)func_150ADA20();
            u32 mode = (u32)func_150ADA20();
            f32 time = func_150ADA68();
            u32 request = (u32)func_150ADA20();
#endif
            func_151DA6F8(
                settings,
                velocity,
                TRAIL_REAL(scale) * TRAIL_SETTINGS->scaleRange + TRAIL_SETTINGS->scaleBase,
                (s16)(TRAIL_INTEGER(duration) % ((u32)TRAIL_SETTINGS->durationRange + 1U)
                      + TRAIL_SETTINGS->durationBase),
                TRAIL_INTEGER(mode) % ((u32)TRAIL_SETTINGS->modeRange + 1U) + TRAIL_SETTINGS->modeBase,
                TRAIL_REAL(time) * TRAIL_SETTINGS->timeRange + TRAIL_SETTINGS->timeBase,
                TRAIL_INTEGER(request) % ((u32)TRAIL_SETTINGS->requestSelectorRange + 1U)
                    + TRAIL_SETTINGS->requestSelectorBase,
                func_150ADA68() < TRAIL_SETTINGS->opaqueChance,
                1.7f,
                1.7f,
                1,
                TRAIL_SETTINGS->selector,
                arg2,
                TRAIL_SETTINGS->firstValue,
                TRAIL_SETTINGS->secondValue,
                TRAIL_SETTINGS->requestValue,
                TRAIL_CHANNEL(channel),
                arg4);
            remaining--;
        } while (remaining != 0);
    }
}
#undef TRAIL_ANGLES
#undef TRAIL_SETTINGS
#undef TRAIL_CHANNEL

extern f32 D_800BE9A4;
f32 sqrtf(f32);

typedef struct {
    f32 age, lifetime, size, alpha, fade;
    u8 flags;
} FadingBurst;

extern f32 D_800A6004, D_800A6008, D_800A600C, D_800A6010, D_800A6014, D_800A6018;

/* Spawn model 0x54 with the quadratic fade consumed by lifetime callback 15. */
u8 *func_151541B8(struct17 *position, f32 lifetime, f32 size, f32 alpha, f32 height, u8 slot, s32 context) {
    u8 *actor;
    BurstModelDescriptor15152190 model;
    FadingBurst burst;
    s32 fixedHeight;

    if (lifetime <= 0.0f) {
        return NULL;
    }
    burst.age = 0.0f;
    burst.lifetime = lifetime;
    burst.size = size;
    burst.alpha = alpha;
    burst.fade = alpha / (lifetime * lifetime);
    fixedHeight = height ? 1 : 0;
    burst.flags = fixedHeight;

    model.field00 = 1.0f;
    model.field04 = 1.0f;
    model.field08 = 0.0f;
    model.field0C = height;
    model.rotation[0] = height ? 0.0f : func_150ADA68() * 360.0f;
    model.rotation[1] = func_150ADA68() * 360.0f;
    model.rotation[2] = height ? 0.0f : func_150ADA68() * 360.0f;
    model.scale[0] = 1.0f;
    model.scale[1] = 1.0f;
    model.scale[2] = 1.0f;
    model.position = *position;
    model.velocity[0] = 0.0f;
    model.velocity[1] = 0.0f;
    model.velocity[2] = 0.0f;
    model.field40[0] = height ? 0.0f : func_150ADA68() * D_800A6004 + D_800A6008;
    model.field40[1] = height ? func_150ADA68() * D_800A600C + D_800A6010 : 0.0f;
    model.field40[2] = height ? 0.0f : func_150ADA68() * D_800A6014 + D_800A6018;
    model.field4C = 0.0f;
    model.flags = 0x100140;
    model.resource = 0x54;
    model.field58 = 0;
    model.spatialLeaf = NULL;
    model.field60 = (u32)alpha;
    model.field61 = 15;
    model.field62 = 0;
    model.field63 = 0;
    model.field64 = 0;
    model.field65 = 0;
    model.field66 = 0;
    model.field67 = 0;
    model.field68 = 2;
    model.field6A = 0;
    model.field6C = 0;
    model.field70 = 0;
    model.field72 = 1;
    model.field74 = 255;
    model.duration = 300;
    actor = func_15132A4C(&model, 0, 0, sizeof(burst), slot, context);
    if (actor != NULL) {
        memcpy(actor + 0x170, &burst, sizeof(burst));
    }
    return actor;
}

/* Lifetime callback 15. Update size and opacity before testing expiry. */
s32 func_1515452C(u8 *actor) {
    FadingBurst *burst = (FadingBurst *)(actor + 0x170);
    {
        f32 size = sqrtf(burst->age) * burst->size;

        *(f32 *)(actor + 0x18) = size;
        if (!(burst->flags & 1)) {
            *(f32 *)(actor + 0x1C) = size;
        }
    }
    actor[0x70] = (u32)(burst->alpha - burst->fade * burst->age * burst->age);
    burst->age += D_800BE9A4;
    if (burst->age > burst->lifetime) {
        return 0;
    }
    *(f32 *)(actor + 0x20) += *(f32 *)(actor + 0x50) * D_800BE9A4;
    *(f32 *)(actor + 0x24) += *(f32 *)(actor + 0x54) * D_800BE9A4;
    *(f32 *)(actor + 0x28) += *(f32 *)(actor + 0x58) * D_800BE9A4;
    return 1;
}

typedef struct {
    s16 countBase;
    s16 countRange;
    void *providerType;
    u8 private8[2];
    s16 secondAngleBase;
    s16 privateC;
    s16 secondAngleRange;
    f32 radiusBase;
    f32 radiusRange;
    f32 scaleBase;
    f32 scaleRange;
    f32 mode;
    u8 selectorBase;
    u8 selectorRange;
    s16 durationBase;
    s16 durationRange;
    u8 private2A[2];
    f32 timeBase;
    f32 timeRange;
    f32 opaqueChance;
    s32 requestValue;
} DirectionEffectInput;
void *func_151C5F44(void *, f32 *, f32, f32, u8, s16, f32, u8, void *, u8, s32);

/* Emit randomized directional effects from a complete live configuration. */
void func_15154684(DirectionEffectInput *input, u8 channel, s32 owner) {
    s32 remaining;
    f32 direction[3];

    remaining = (u32)func_150ADA20() % ((u32)input->countRange + 1U)
                + input->countBase;
    if (remaining > 0) {
        do {
#if !defined(__sgi) || defined(__GNUC__)
            u32 firstAngle = (u32)func_150ADA20();
            u32 secondAngle = (u32)func_150ADA20();
#endif
            func_15143794(
                (s16)(TRAIL_INTEGER(firstAngle) & 0xFF),
                (s16)(TRAIL_INTEGER(secondAngle) % ((u32)input->secondAngleRange + 1U)
                      + input->secondAngleBase),
                func_150ADA68() * input->radiusRange + input->radiusBase,
                direction);
#if !defined(__sgi) || defined(__GNUC__)
            f32 scale = func_150ADA68();
            u32 selector = (u32)func_150ADA20();
            u32 duration = (u32)func_150ADA20();
            f32 time = func_150ADA68();
            f32 opacity = func_150ADA68();
#endif
            func_151C5F44(
                input->providerType,
                direction,
                TRAIL_REAL(scale) * input->scaleRange + input->scaleBase,
                input->mode,
                TRAIL_INTEGER(selector) % ((u32)input->selectorRange + 1U)
                    + input->selectorBase,
                TRAIL_INTEGER(duration) % ((u32)input->durationRange + 1U)
                    + input->durationBase,
                TRAIL_REAL(time) * input->timeRange + input->timeBase,
                TRAIL_REAL(opacity) < input->opaqueChance,
                (void *)input->requestValue,
                channel,
                owner);
            remaining--;
        } while (remaining > 0);
    }
}
#undef TRAIL_INTEGER
#undef TRAIL_REAL

typedef struct { f32 x, y, z; } EffectVector15154884;
typedef struct {
    f32 field00;
    f32 field04;
    f32 field08;
    f32 field0C;
    f32 rotation[3];
    f32 scale[3];
    EffectVector15154884 position;
    EffectVector15154884 velocity;
    f32 field40;
    f32 field44;
    f32 field48;
    f32 field4C;
    u32 flags;
    s16 duration;
    s16 resource;
    u8 field58;
    u8 reserved59[3];
    u32 field5C;
    u8 field60;
    u8 field61;
    u8 field62;
    u8 field63;
    u8 field64;
    u8 field65;
    u8 field66;
    u8 field67;
    u8 field68;
    u8 reserved69;
    u8 field6A;
    u8 reserved6B;
    u32 field6C;
    u8 field70;
    u8 reserved71;
    s16 field72;
    s16 field74;
    u8 reserved76[2];
} EffectActorDescriptor15154884;
typedef struct {
    f32 lifetime;
    f32 amplitude;
    f32 height;
    f32 phase;
    f32 rate;
} EffectActorPayload15154884;
extern f32 D_800A601C;
extern f32 D_800A6020;
extern f32 D_800A6024;
extern f32 D_800A6028;
extern f32 D_800A602C;
f32 func_150ADA68(void);
void *func_15132A4C(void *, s32, s32, s32, u8, s32);
void *memcpy(void *, const void *, u32);

/* Create a randomized effect actor and attach its complete motion payload. */
void *func_15154884(EffectVector15154884 *position, f32 lifetime,
                      f32 amplitude, f32 height, u8 slot, s32 context) {
    void *created;
    f32 sample;
    EffectActorDescriptor15154884 descriptor;
    EffectActorPayload15154884 payload;

    if (lifetime <= 0.0f) {
        return NULL;
    }
    payload.lifetime = lifetime;
    payload.amplitude = amplitude;
    payload.height = height;
    payload.phase = 0.0f;
    payload.rate = D_800A601C / lifetime;
    descriptor.field00 = 1.0f;
    descriptor.field04 = 1.0f;
    descriptor.field08 = 0.0f;
    descriptor.field0C = 0.0f;
    /* Draw the three rotations before reading the live position. */
    sample = func_150ADA68();
    descriptor.rotation[0] = sample * 360.0f;
    sample = func_150ADA68();
    descriptor.rotation[1] = sample * 360.0f;
    sample = func_150ADA68();
    descriptor.rotation[2] = sample * 360.0f;
    descriptor.scale[0] = 1.0f;
    descriptor.scale[1] = 1.0f;
    descriptor.scale[2] = 1.0f;
    descriptor.position = *position;
    descriptor.velocity.x = 0.0f;
    descriptor.velocity.y = 0.0f;
    descriptor.velocity.z = 0.0f;
    sample = func_150ADA68();
    descriptor.field40 = sample * D_800A6020 + D_800A6024;
    descriptor.field44 = 0.0f;
    sample = func_150ADA68();
    descriptor.field48 = sample * D_800A6028 + D_800A602C;
    descriptor.field4C = 0.0f;
    descriptor.flags = 0x140;
    descriptor.resource = 0x55;
    descriptor.field58 = 0;
    descriptor.field5C = 0;
    descriptor.field60 = 0xFF;
    descriptor.field61 = 0x12;
    descriptor.field62 = 0;
    descriptor.field63 = 0;
    descriptor.field64 = 0;
    descriptor.field65 = 0;
    descriptor.field66 = 0;
    descriptor.field67 = 0;
    descriptor.field68 = 2;
    descriptor.field6A = 0;
    descriptor.field6C = 0;
    descriptor.field70 = 0;
    descriptor.field72 = 1;
    descriptor.field74 = 0xFF;
    descriptor.duration = 0x12C;
    created = func_15132A4C(&descriptor, 0, 0, sizeof(payload), slot, context);
    if (created != NULL) {
        memcpy((u8 *)created + 0x170, &payload, sizeof(payload));
    }
    return created;
}

extern f32 D_800BE9A4;
f32 sinf(f32);

/* Update a sine-scaled effect actor and report whether its lifetime remains active. */
s32 func_15154A88(u8 *actor) {
    f32 *payload = (f32 *)(actor + 0x170);
    f32 wave = sinf(*(f32 *)(actor + 0x17C));
    f32 scale = payload[1] * wave;

    *(f32 *)(actor + 0x18) = *(f32 *)(actor + 0x1C) = scale;
    actor[0x70] = (u8)((u8)payload[2] * wave);
    payload[0] -= D_800BE9A4;
    if (payload[0] <= 0.0f) {
        return 0;
    }
    payload[3] += payload[4] * D_800BE9A4;
    *(f32 *)(actor + 0x20) += *(f32 *)(actor + 0x50) * D_800BE9A4;
    *(f32 *)(actor + 0x24) += *(f32 *)(actor + 0x54) * D_800BE9A4;
    *(f32 *)(actor + 0x28) += *(f32 *)(actor + 0x58) * D_800BE9A4;
    return 1;
}

/* Advance a live effect, dispatch its update and limit the fading byte. */
void func_15154C90(u8 *owner) {
    u8 *effect = owner;
    s8 expired;
    s32 method;
    s16 opacity;
    expired = 0;
    if (*(u16 *)(owner + 0x24) & 1) {
        *(s16 *)(owner + 0x22) = (u32)*(s16 *)(effect + 0x22) - (u32)D_800BE9E4;
        if (*(s16 *)(effect + 0x22) < 0) expired = 1;
    }
    if ((method = effect[0x68] & 15) && !expired) {
        if (!D_8008ACC8[method](effect)) expired = 1;
    }
    if ((*(u16 *)(effect + 0x24) & 8) &&
        *(s16 *)(effect + 0x22) < *(s16 *)(effect + 0x26)) {
        opacity = *(s16 *)(effect + 0x28) * *(s16 *)(effect + 0x22);
        if (opacity < effect[0x2E]) effect[0x2E] = opacity;
    }
    if (expired) func_1516972C(effect);
}

typedef struct {
    u32 unk0;
    u8 unk4, pad5;
    u16 unk6, unk8;
    u8 unkA, unkB;
} GameTextureSource;
typedef struct {
    u8 link[0x10];
    f32 x, y, halfWidth, halfHeight;
    u8 texture, reserved21[3];
    u16 flags;
    u8 reserved26[5];
    u8 direct[4], color[4], opacity;
    u32 renderFlags, geometry0, geometry1;
    s32 renderIndex;
    u8 reserved44[3], material;
    u32 extra0, extra1;
    s8 primitiveMode, environmentMode;
    u8 reserved52[2], view, reserved55[3];
    f32 scaleX, scaleY, offsetS, offsetT;
} RectEffect15154D80;
typedef struct {
    u8 reserved00[0x14];
    f32 scaleX, scaleY;
    u8 reserved1C[0x18];
    f32 centerX, centerY;
    u8 reserved3C[0x144];
} RectViewport15154D80;

extern s32 D_80082FA4;
extern RectViewport15154D80 *D_800BE628;
extern u8 D_800C35EA;
extern GameTextureSource D_80090B60[];
extern u32 D_800D2C9C, D_800A4AC8[][2];
s32 func_15181CC8(s32);
s32 func_1517EF00(s32);
Gfx *func_15142E24(Gfx *, GameTextureSource *, s32, s32, s32, s32, s32, u8, u8 *, u8 *, s32);
Gfx *func_15142B7C(Gfx *, u32, u32);
/* Pass signed mode bytes as full o32 words. Both helpers consume the low byte. */
void func_151441A4(s16 *, s16 *, s16 *, s16 *, u8, u8, u8, u8, u8, u8, u8, u8, u8, s32);
void func_151442FC(s16 *, s16 *, s16 *, s16 *, u8, u8, u8, u8, u8, u8, u8, u8, u8, s32);
Gfx *func_15142C10(Gfx *, s32, s32, s32, s32, u8 *);
Gfx *func_15142CF0(Gfx *, s32, s32, s32, s32, s32, s32, u8 *);
Gfx *func_1513F4E4(Gfx *, u8, u8 *);
Gfx *func_15142FBC(Gfx *, u32, u32, u8 *);

/* Draw a view-filtered effect as a clipped texture rectangle. */
Gfx *func_15154D80(Gfx *output, void *record, s16 view) {
    RectEffect15154D80 *node = record;
    u8 sync = 1;
    s32 s, t, dsdx, dtdy;
    f32 xl, yl, xh, yh;
    f32 x, y, halfWidth, halfHeight;
    f32 texWidth, texHeight;
    f32 width, height;
    s16 primitiveR, primitiveG, primitiveB, primitiveA;
    s16 environmentR, environmentG, environmentB, environmentA;
    RectViewport15154D80 *viewport = &D_800BE628[D_80082FA4];

    if ((node->flags & 0x10) && view != node->view) return output;
    if ((node->flags & 0x40) && D_800C35EA == 1) return output;
    /* The dispatcher supplies a view index from 0 through 3. */
    if ((node->flags & (1U << (view + 11))) &&
        (!func_15181CC8(view) || func_1517EF00(view) > 200)) return output;

    /* 0xFF skips the bind. Its dimensions still drive the texture steps below. */
    if (node->texture != 255) {
        output = func_15142E24(output, &D_80090B60[node->texture], 0,
            (node->flags & 0x200) ? 0 : 2, 0, 0, node->texture, 0, NULL, &sync,
            (node->flags & 0x400) ? 62 : 3);
    }
    output = func_15142B7C(output, node->geometry0, node->geometry1);
    func_151441A4(&primitiveR, &primitiveG, &primitiveB, &primitiveA,
        node->color[0], node->color[1], node->color[2], node->color[3],
        node->direct[0], node->direct[1], node->direct[2], node->direct[3],
        node->opacity, node->primitiveMode);
    func_151442FC(&environmentR, &environmentG, &environmentB, &environmentA,
        node->color[0], node->color[1], node->color[2], node->color[3],
        node->direct[0], node->direct[1], node->direct[2], node->direct[3],
        node->opacity, node->environmentMode);
    output = func_15142C10(output, environmentR, environmentG, environmentB, environmentA, &sync);
    output = func_15142CF0(output, 0, 0, primitiveR, primitiveG, primitiveB, primitiveA, &sync);
    output = func_1513F4E4(output, node->material, &sync);
    output = func_15142FBC(output,
        node->renderFlags | D_800D2C9C | G_TF_BILERP | G_TC_FILT | node->extra0 | node->extra1,
        D_800A4AC8[node->renderIndex][0] | D_800A4AC8[node->renderIndex][1], &sync);

    /* The bounds are in quarter pixels. Both endpoints count toward the span. */
    x = viewport->centerX + node->x * viewport->scaleX;
    y = viewport->centerY + node->y * viewport->scaleY;
    halfWidth = node->halfWidth * viewport->scaleX;
    halfHeight = node->halfHeight * viewport->scaleY;
    texWidth = D_80090B60[node->texture].unk6;
    xl = (x - halfWidth) * 4.0f;
    yl = (y - halfHeight) * 4.0f;
    xh = (x + halfWidth) * 4.0f;
    yh = (y + halfHeight) * 4.0f;
    texHeight = D_80090B60[node->texture].unk8;
    width = xh - xl + 1.0f;
    height = yh - yl + 1.0f;
    if (node->flags & 0x80) {
        width *= node->scaleX;
        height *= node->scaleY;
    }
    dsdx = width != 0.0f ? (s32)(4096.0f * texWidth / width) : 0;
    dtdy = height != 0.0f ? (s32)(4096.0f * texHeight / height) : 0;
    /* Flips start on the last texel. The SDK adjusts S and T for clipping. */
    s = 0;
    t = 0;
    if (node->flags & 2) {
        s = (D_80090B60[node->texture].unk6 - 1U) << 5;
        dsdx = (0U - (u32)dsdx) & 0xFFFF;
    }
    if (node->flags & 4) {
        t = (D_80090B60[node->texture].unk8 - 1U) << 5;
        dtdy = (0U - (u32)dtdy) & 0xFFFF;
    }
    if (node->flags & 0x100) {
        s += node->offsetS;
        t += node->offsetT;
    }
    gSPScisTextureRectangle(output++, (s32)xl, (s32)yl, (s32)xh, (s32)yh,
        G_TX_RENDERTILE, s, t, dsdx, dtdy);
    return output;
}

extern u8 D_800DCE50[];

typedef struct {
    s32 index[2];
} EffectOverlapColumns151555AC;
extern EffectOverlapColumns151555AC D_800A6030;

typedef struct EffectOverlapNode151555AC {
    u8 reserved00[8];
    struct EffectOverlapNode151555AC *next;
    u8 reserved0C[4];
    f32 x, y;
    f32 extent[2];
    u8 reserved20[10];
    u8 tag;
} EffectOverlapNode151555AC;

typedef EffectOverlapNode151555AC *EffectRow151555AC[104];

s32 func_151555AC(f32 *, f32 *, s32 *, s32);
void *func_15167A68(s32, s32, s32, s32, u8, u8);

/* Allocate an effect record after an optional overlap check. */
void *func_1515548C(u8 *descriptor, s32 callback, s32 *pair, s32 pairCount,
                    s32 extraBytes, u8 slot, s32 context) {
    u8 *created;
    f32 position[2];

    if (pair != NULL && pairCount > 0) {
        position[0] = *(f32 *)(descriptor + 8);
        position[1] = *(f32 *)(descriptor + 0xC);
        if (func_151555AC((f32 *)descriptor, position, pair, pairCount)) {
            return NULL;
        }
    }

    created = func_15167A68((*(u16 *)(descriptor + 0x14) & 0x20) ? 0x57 : 0x5D,
                            context, extraBytes + 0x70, 1, slot, 1);
    if (created == NULL) {
        return NULL;
    }
    memcpy(created + 0x10, descriptor, 0x58);
    created[0x68] = 0;
    created[0x68] |= (u8)callback;
    return created;
}

void func_15155564(u8 *arg0, s32 arg1, u8 arg2) {
    void (*callback)(u8 *, s32, u8) = D_8008AD04[arg0[0x2A]];

    if (callback != NULL) {
        callback(arg0, arg1, arg2);
    }
}

/* Report whether a tagged live effect overlaps the requested rectangle. */
s32 func_151555AC(f32 *center, f32 *extent, s32 *tags, s32 tagCount) {
    s32 row;
    EffectOverlapColumns151555AC columns = D_800A6030;
    u8 column;

    /* Snapshot the selected columns once and scan the tag list backwards. */
    for (row = 0; row < 2; row++) {
        for (column = 0; column < 2; column++) {
            EffectOverlapNode151555AC *node = ((EffectRow151555AC *)D_800DCE50)[row][columns.index[(s32)column]];
            EffectOverlapNode151555AC *next;
            if (node != NULL) {
                do {
                    next = node->next;
                    {
                        s32 index = tagCount;
                        s32 matched = 0;
                        if (index > 0) {
                            do {
                                if (node->tag == tags[index - 1]) {
                                    matched = 1;
                                } else {
                                    index--;
                                }
                            } while (index > 0 && matched == 0);
                        }
                        if (matched != 0) {
                            f32 extentX = extent[0] + node->extent[0];
                            f32 extentY = extent[1] + node->extent[1];
                            if (center[0] - extentX <= node->x &&
                                node->x <= center[0] + extentX &&
                                center[1] - extentY <= node->y &&
                                node->y <= center[1] + extentY) {
                                return 1;
                            }
                        }
                    }
                } while ((node = next) != NULL);
            }
        }
    }
    return 0;
}

void func_1515572C(void *arg0, u8 arg1) {
    TwoWord17CAF0 tmp;

    tmp = *(TwoWord17CAF0 *) D_800A6038;
    func_15169260(&tmp, 2, arg0, arg1);
}
