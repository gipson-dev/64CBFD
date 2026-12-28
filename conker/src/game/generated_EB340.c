#include <ultra64.h>
extern f32 D_800A0068;
extern s32 D_800BE9E4;
extern f32 D_800BE9A4;
extern u8 D_800CC2D0[];
extern void *func_15149130(s16 arg0, s8 arg1, s8 arg2, s8 arg3, u8 arg4,
                          u8 arg5, s32 arg6, u8 arg7, s32 arg8);

typedef struct {
    void *owner;
    s16 state;
} GeneratedEB340Owner;

/* Non-matching placeholders for the text-only asm slice asm/EB340.s. */

void func_150BDE90(void *arg0, u8 arg1, s32 arg2) {
    GeneratedEB340Owner owner;
    void *object;

    owner.owner = arg0;
    owner.state = 0;

    object = func_15149130(0x12C, -1, 0x4F, -1, 0, 0x3C, 8, arg1, arg2);
    if (object != NULL) {
        memcpy((u8 *)object + 0x28, &owner, sizeof(owner));
    }
}

f32 func_150ADA68(void);
s32 func_150ADA20(void);
void *func_1515548C(u8 *, s32, s32 *, s32, s32, u8, s32);
extern f32 D_800A0000;
extern f32 D_800A0004;

typedef struct {
    f32 x, y, extentX, extentY;
    u8 resource, retained11;
    u16 lifetime, flags14, value16, value18;
    u8 value1A, bytes1B[9];
    u32 value24, bits28, bits2C;
    s32 value30, value34, value38, value3C;
    u8 value40, value41, retained42[2], owner44, retained45[3];
    f32 scale48, scale4C, value50, value54;
} TimedEffectConfig88;

typedef struct {
    void *owner;
    u8 retained04[8];
    u8 value0C, value0D, retained0E[2];
    f32 rate;
    u8 retained14[68];
} TimedEffectPayload88;

/* Emit the configured effect when the owner's signed timer expires. */
void func_150BDF0C(u8 *record) {
    u32 shade;
    TimedEffectConfig88 config;
    u32 delaySample;
    TimedEffectPayload88 payload;
    GeneratedEB340Owner *context;
    void *created;

    *(u16 *)(record + 0x2C) = (u16)((u32)(s32)*(s16 *)(record + 0x2C) - (u32)D_800BE9E4);
    if (*(s16 *)(record + 0x2C) < 0) {
        config.x = func_150ADA68() * 270.0f + -135.0f;
        config.y = -120.0f;
        config.extentX = func_150ADA68() * 10.0f + 3.0f;
        config.extentY = func_150ADA68() * 17.0f + 9.0f;
        config.resource = 0xAB;
        config.lifetime = 1000;
        config.flags14 = 0x31;
        config.value16 = 1;
        config.value18 = 255;
        config.value1A = 7;
        config.bytes1B[0] = 255;
        config.bytes1B[1] = 255;
        config.bytes1B[2] = 255;
        shade = (u32)func_150ADA20();
        config.bytes1B[3] = shade % 156 + 100;
        config.bytes1B[4] = 255;
        config.bytes1B[5] = 255;
        config.bytes1B[6] = 255;
        config.bytes1B[7] = 255;
        config.bytes1B[8] = 255;
        config.value24 = 0;
        config.bits28 = 0x200004;
        config.bits2C = 0x1F0601;
        config.value30 = 3;
        config.value34 = 34;
        config.value38 = 128;
        config.value3C = 32;
        config.value40 = 0;
        config.value41 = 7;
        context = (GeneratedEB340Owner *)(record + 0x28);
        config.owner44 = ((u8 *)context->owner)[0x23D];
        config.scale48 = 1.0f;
        config.scale4C = 1.0f;
        config.value50 = 0.0f;
        config.value54 = 0.0f;
        payload.owner = context->owner;
        payload.value0D = 0;
        payload.value0C = 0;
        payload.rate = func_150ADA68() * D_800A0000 + D_800A0004;
        created = func_1515548C((u8 *)&config, 10, NULL, 0, sizeof(payload), record[0xC], 0);
        if (created != NULL) {
            memcpy((u8 *)created + 0x70, &payload, sizeof(payload));
        }
        delaySample = (u32)func_150ADA20();
        context->state = (s16)(delaySample % 151 + 25);
    }
}

void func_150BE150(u8 *arg0, u8 **arg1, u8 arg2) {
    if (arg2 == 0x21) {
        if (*(u8 **) (arg0 + 0x28) == *arg1) {
            func_1516972C(arg0);
        }
    } else if (arg2 == 0) {
        u8 *payload = *arg1;

        if (*(u8 **) (arg0 + 0x28) == *(u8 **) (payload + 0x318)) {
            func_1516972C(arg0);
        }
    }
}

s32 func_150BE1C4(u8 *arg0) {
    *(f32 *) (arg0 + 0x14) = *(f32 *) (arg0 + 0x80) * D_800BE9A4 + *(f32 *) (arg0 + 0x14);
    if (120.0f < *(f32 *) (arg0 + 0x14)) {
        return 0;
    }
    return 1;
}

void func_1511650C(u8 *, s32, s32, f32);
void func_100111C8(u16);

/* Advance the actor's angle and complete its state after the full turn. */
void func_150BE210(u8 *actor) {
    if ((actor[0x73] & 3) != 3) {
        func_1511650C(actor, 1, 0x62C, 500.0f);
        if (actor[0x4F] & 4) {
            *(f32 *)(actor + 0x84) += *(f32 *)(actor + 0x64);
        } else if (*(f32 *)(actor + 0x84) > 270.0f) {
            *(f32 *)(actor + 0x84) = 270.0f;
        }
        if (*(f32 *)(actor + 0x84) > 360.0f) {
            actor[0x73] &= ~3;
            actor[0x73] |= 3;
            *(f32 *)(actor + 0x64) = 0.0f;
            func_100111C8(*(u16 *)(actor + 0x74));
            *(u16 *)(actor + 0x74) = 0;
        }
    }
}

/* Advance actor position interpolation and fixed-point progress. */
void func_150BE2E8(s16 *p) {
    f32 x0 = p[0x7c/2], y0 = p[0x7e/2], z0 = p[0x80/2];
    f32 x1 = p[0x82/2], y1 = p[0x84/2], z1 = p[0x86/2];
    f32 step = p[0x3c/2] * (1.0f / 16384.0f);
    f32 t = p[0x3e/2] * (1.0f / 16384.0f);
    step = step - step * D_800A0068;
    t += step * D_800BE9E4;
    p[0x10/2] = (s32)((x1-x0)*t+x0);
    p[0x12/2] = (s32)((y1-y0)*t+y0);
    p[0x14/2] = (s32)((z1-z0)*t+z0);
    /* Interpolate before clamping the stored Q14 progress. */
    if (t > 1.0f) {
        t = 1.0;
    }
    p[0x3c/2] = (s32)(step * 16384.0f);
    p[0x3e/2] = (s32)(t * 16384.0f);
}


u8 *func_150BE438(u8 *arg0, s32 arg1) {
    u8 *entry = D_800CC2D0 + arg1 * 0x32C;
    s16 *dst = (s16 *) arg0;

    dst[0] = 0x68;
    dst[1] = *(s32 *) (entry + 0x2E8);
    dst[2] = 0xE;
    dst[3] = *(s32 *) (entry + 0x2E4);
    return arg0 + 8;
}

#include "structs.h"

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
typedef struct {
    struct17 position;
    f32 timeBase, timeRange, scaleBase, scaleRange, radiusBase, radiusRange;
    s16 countBase, countRange, requestSelectorBase, requestSelectorRange;
    s16 durationBase, durationRange, modeBase, modeRange;
    u8 selector, private35[3];
    f32 opaqueChance;
    s16 firstValue, secondValue;
    s32 requestValue;
} LocalizedTrailInput;
typedef struct {
    s16 firstAngleBase, firstAngleRange, secondAngleBase, secondAngleRange;
} AngularTrailInput;
typedef struct HeightResult71820 {
    f32 height;
    s16 vertices[9], pad16;
    u32 metadata;
    u8 flags, state;
    u16 pad1E;
    s32 value;
} HeightResult71820;
typedef struct HeightActor71820 HeightActor71820;
typedef struct { s32 kind; u16 value; u8 command; s32 count; } PointModifier161520;
extern s32 D_800A0010[], D_800A0060[];
extern f32 D_800A0038[], D_800A0064[];
extern f32 D_800A006C, D_800A0070, D_800A0074, D_800A0078, D_800A007C;
extern f32 D_800A0080, D_800A0084, D_800A0088, D_800A008C, D_800A0090;
extern f32 D_800A0094, D_800A0098, D_800A009C, D_800A00A0;
void func_1515C244(struct127 *, struct17 *, f32 *, f32 *);
void func_1504715C(HeightResult71820 *, HeightActor71820 *);
void func_1515080C(ExtendedPointConfiguration161520 *, s32 *, f32 *, s32,
    PointModifier161520 *, s32, u8, u8, s8, void *, f32, u8, u8, u8, s32);
void func_15152190(BurstConfiguration15152190 *, s32 *, f32 *, s32, f32, u8, u8, s32);
/* The retail call passes the surface in a2 and a byte in a3. Other
 * callers declare the same two arguments as full 32-bit words. */
#if defined(__sgi) && !defined(__GNUC__)
void func_15153F18(void *, void *, HeightResult71820 *, u8, s32);
#define TRAIL_SURFACE_150BE494(p) (p)
#else
#include "game/angular_trail.h"
#define TRAIL_SURFACE_150BE494(p) ((s32)(p))
#endif

/* Emit the point and model bursts, then reuse the trail settings for three selectors. */
void func_150BE494(struct127 *actor, u8 channel, s32 context) {
    struct17 origin;
    f32 width, height;
    f32 scale;
    HeightResult71820 ground;
    ExtendedPointConfiguration161520 points;
    BurstConfiguration15152190 models;

    if (actor == NULL) return;
    scale = (actor->xz_scale + actor->y_scale) * 0.5f;
    func_1515C244(actor, &origin, &width, &height);
    func_1504715C(&ground, (HeightActor71820 *)actor);

    points.count = 10;
    points.countRange = 0;
    points.position = origin;
    points.angle = 0;
    points.angleRange = 255;
    points.pitch = -64;
    points.pitchRange = 50;
    points.speed = 13.0f;
    points.speedRange = 9.0f;
    points.vertical = D_800A006C;
    points.verticalRange = D_800A0070;
    points.lifetime = 75;
    points.lifetimeRange = 40;
    points.scale = scale;
    points.scaleRange = 0.0f;
    points.spread = D_800A0074;
    points.alternateChance = 1.0f;
    points.identity = 11;
    func_1515080C(&points, D_800A0010, D_800A0038, 10, NULL, 0, 0, 1, -1,
        &ground, 55.0f, 0, 0, channel, context);

    models.count = 17;
    models.countRange = 9;
    models.position = origin;
    models.angle = 0;
    models.angleRange = 255;
    models.pitch = -63;
    models.pitchRange = 75;
    models.speed = 14.0f;
    models.speedRange = 11.0f;
    models.vertical = D_800A0078;
    models.verticalRange = D_800A007C;
    models.lifetime = 40;
    models.lifetimeRange = 20;
    models.scale = D_800A0080;
    models.scaleRange = D_800A0084;
    models.spread = D_800A0088;
    func_15152190(&models, D_800A0060, D_800A0064, 1, 10.0f, 0, channel, context);

    {
        LocalizedTrailInput trail;
        AngularTrailInput angles;
        trail.position = origin;
        trail.timeBase = D_800A008C;
        trail.timeRange = D_800A0090;
        trail.scaleBase = D_800A0094;
        trail.scaleRange = D_800A0098;
        trail.radiusBase = D_800A009C;
        trail.radiusRange = D_800A00A0;
        trail.countBase = 4;
        trail.countRange = 3;
        angles.firstAngleBase = 0;
        angles.firstAngleRange = 255;
        angles.secondAngleBase = -43;
        angles.secondAngleRange = 26;
        trail.requestSelectorBase = 3;
        trail.requestSelectorRange = 3;
        trail.durationBase = 30;
        trail.durationRange = 20;
        trail.modeBase = 155;
        trail.modeRange = 100;
        trail.opaqueChance = 0.5f;
        trail.firstValue = 16;
        trail.secondValue = 15;
        trail.requestValue = 0;
        trail.selector = 0;
        func_15153F18(&angles, &trail, TRAIL_SURFACE_150BE494(&ground), channel, context);
        trail.selector = 2;
        func_15153F18(&angles, &trail, TRAIL_SURFACE_150BE494(&ground), channel, context);
        trail.selector = 10;
        func_15153F18(&angles, &trail, TRAIL_SURFACE_150BE494(&ground), channel, context);
    }
}
#undef TRAIL_SURFACE_150BE494
