#include <ultra64.h>
#include "structs.h"
#include "game/emitter.h"

/* Recovered text-only asm slice asm/F3BA0.s. */

s32 func_150C6D90();
s32 func_150C68C4();

void func_150C66F0(u8 *arg0) {
    if (*(u32 *) (arg0 + 0x6C) != 0) {
        u8 *temp_v0 = *(u8 **) (arg0 + 0x6C) + 0xB0;

        *(temp_v0 + 4) = 1;
    } else {
        *(u32 *) (arg0 + 0x6C) = func_150C6D90(arg0);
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
extern s32 D_800BE9E4;
s32 func_150ADA20(void);
f32 func_150ADA68(void);
/* Capture and clear notification, renew expired timing, then blend the signed rate. */
s32 func_150C673C(u8 *input) {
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
    u8 pad00[0x14];
    u8 *link;
} DetachedPayload;

/* Release both links before resetting the callback on this record. */
s32 func_150C682C(u8 *record) {
    DetachedPayload *payload = (DetachedPayload *)(*(u8 **)(record + 0xB0) + 0x58);

    payload->link = NULL;
    *(u8 **)(record + 0xB0) = NULL;
    *(u32 *)(record + 0x18) |= 2;
    func_1513F6C0((struct210 *)record, 0, 0);
    return 0;
}

void func_150C6870(u8 *arg0) {
    u8 *owner = *(u8 **)(arg0 + 0x18);

    if (*(u32 *)(arg0 + 0x70) != 0) {
        u8 *record = *(u8 **)(arg0 + 0x70) + 0x58;

        *(record + 4) = 1;
    } else {
        *(u32 *)(arg0 + 0x70) = func_150C68C4(owner, arg0);
    }
}

typedef struct { u8 *context; u8 active; u8 pad[3]; f32 height; } HeightPayload;
typedef struct {
    u32 zero0, zero4;
    u8 color; u8 pad09[3];
    u8 *owner;
    u8 flag; u8 pad11[3];
    f32 x, y, z, size, rate;
    s16 duration;
    u8 kind, variant, mode, extra;
    u8 pad2e[2];
} HeightDescriptor;
extern f32 D_800A0450, D_800A0454, D_800A0458;
s32 func_15045800(f32 *, u16, f32, void *);
void *func_1513418C(void *, s32, u8, s32);
void *memcpy(void *, const void *, u32);

/* Attach the ground-height payload to a new owner effect. */
s32 func_150C68C4(u8 *owner, u8 *context) {
    HeightDescriptor desc;
    struct { f32 point[3]; u32 gap; HeightPayload payload; } local;
    u8 *effect;
    local.payload.context = context;
    local.payload.active = 1;
    local.point[0] = *(f32 *)(owner + 0x14);
    local.point[1] = *(f32 *)(owner + 0x18) + D_800A0450;
    local.point[2] = *(f32 *)(owner + 0x1C);
    if (func_15045800(local.point, 0, *(f32 *)(owner + 0x18) - 100.0f, context + 0x34)) {
        local.payload.height = *(f32 *)(context + 0x34);
    } else {
        local.payload.height = *(f32 *)(owner + 0x18) + D_800A0454;
    }

    {
        enum { EFFECT_KIND = 10 };

        desc.zero0 = 0;
        desc.zero4 = 0;
        desc.color = owner[0x3B];
        desc.owner = owner;
        desc.flag = 0;
        desc.x = 0.0f;
        desc.y = 0.0f;
        desc.z = 0.0f;
        desc.size = 80.0f;
        desc.rate = D_800A0458;
        desc.duration = 300;
        desc.kind = EFFECT_KIND;
        desc.variant = 5;
        desc.mode = 2;
        desc.extra = 3;
        effect = func_1513418C(&desc, 12, 255, 0);
        if (effect != 0) memcpy(effect + 0x58, &local.payload, 12);
        return (s32)effect;
    }
}

extern f32 D_800A0460, D_800A0464, D_800A0468;
extern f32 D_800A046C, D_800A0470, D_800A0474, D_800A0478;

/* Emit from the current sample using the height in the emitter extension. */
#define EMIT_MOVING_PARTICLE func_150C6A08
#define PARTICLE_HEIGHT (*(f32 *)((u8 *)emitter + 0x60))
#define PARTICLE_FIRST_X D_800A0460
#define PARTICLE_FIRST_Y D_800A0464
#define PARTICLE_SECOND_X_RANGE D_800A0468
#define PARTICLE_SECOND_X_BASE D_800A046C
#define PARTICLE_SECOND_Y_RANGE D_800A0470
#define PARTICLE_SECOND_Y_BASE D_800A0474
#define PARTICLE_ANGLE_SCALE D_800A0478
#include "game/moving_particle.inc"

s32 func_150C6D1C(u8 *arg0) {
    s32 result = 1;

    if (*(u8 *)(arg0 + 0x5C) == 0) {
        result = 0;
    }
    *(u8 *)(arg0 + 0x5C) = 0;
    return result;
}

s32 func_150C6D40(u8 *arg0) {
    u8 *temp_v0 = *(u8 **)(arg0 + 0x58) + 0x58;

    *(s32 *)(temp_v0 + 0x18) = 0;
    func_151346EC(arg0);
}

s32 func_150C6D68(u8 *arg0) {
    u8 *temp_v0 = *(u8 **)(arg0 + 0x58) + 0x58;

    *(s32 *)(temp_v0 + 0x18) = 0;
    func_1513470C(arg0);
}

typedef struct {
    u8 *owner;
    u8 enabled, pad05[3];
    f32 base, range, zero;
    s16 zero14, count0, count1;
    u8 pad1a[2];
    f32 rate;
} GroundEffectPayload;
typedef struct {
    u32 flags;
    s16 duration;
    u8 kind, pad07;
    u32 zero08;
    s32 angle;
    u8 opacity, alpha, red, green, blue, alpha2, zero16, mode;
    u32 flags18;
    u8 untouched1c[12];
} GroundEffectDescriptor;
typedef struct { f32 coords[3]; } GroundVectorWords;
extern GroundVectorWords D_800887E0;
extern f32 D_800A047C,D_800A0480;
extern u8 D_800AB414[];
void func_15143134(f32 *, f32 *, u8 *);
s32 func_15045800(f32 *, u16, f32, void *);
s32 func_151D8E20(void); /* Create a ground-linked effect and its owner payload. */
u8 *func_1513C73C(s32,u8,u8,s32,f32,f32,f32,f32,f32,u8,u8,s32,u8,s32);
s32 func_150C6D90(u8 *context) {
    struct {
        f32 scale;
        GroundEffectPayload payload;
        GroundEffectDescriptor descriptor;
        f32 query[3];
        GroundVectorWords preset;
        u32 gap74;
        f32 position[3];
        u8 *result;
    } local;
    u8 index;
    u8 *actor;
    u32 second;
    u32 first;
    local.result = 0;
    actor = *(u8 **)(context + 0x18);
    if (*(u8 **)(actor + 0x1D4) != 0) {
        local.preset = D_800887E0;
        func_15143134(local.preset.coords, local.position, *(u8 **)(actor + 0x1D4));
    } else {
        local.position[0] = *(f32 *)(actor + 0x14);
        local.position[1] = *(f32 *)(actor + 0x18);
        local.position[2] = *(f32 *)(actor + 0x1C);
    }
    local.query[0] = local.position[0];
    local.query[1] = local.position[1] + 200.0f;
    local.query[2] = local.position[2];
    if (func_15045800(local.query, 0, local.position[1] - 200.0f, context + 0x34)) {
        index = func_151D8E20();
        local.query[1] = *(f32 *)(context + 0x34);
        local.scale = func_150ADA68() * 100.0f + 200.0f;
        local.payload.owner = context;
        local.payload.enabled = 1;
        local.payload.base = D_800A047C;
        local.payload.range = 32768.0f;
        local.payload.zero = 0.0f;
        local.payload.zero14 = 0;
        local.payload.count0 = 10;
        local.payload.count1 = 10;
        local.payload.rate = D_800A0480;
        local.descriptor.flags = 0x20300;
        local.descriptor.duration = 300;
        local.descriptor.kind = 0x38;
        local.descriptor.zero08 = 0;
        local.descriptor.angle = (s32)(32768.0f * 0.5f + D_800A047C);
        local.descriptor.opacity = 150;
        local.descriptor.alpha = 255;
        actor = D_800AB414 + index * 3;
        local.descriptor.red = actor[0];
        local.descriptor.green = actor[1];
        local.descriptor.blue = actor[2];
        local.descriptor.alpha2 = 255;
        local.descriptor.zero16 = 0;
        local.descriptor.mode = 6;
        local.descriptor.flags18 = 0x440001;
        first = (u32)func_150ADA20();
        second = (u32)func_150ADA20();
        local.result = func_1513C73C((s32)&local.descriptor, 9, 3, (s32)(context + 0x38),
            local.query[0], local.query[1], local.query[2], local.scale, local.scale,
            first & 255, (((u32)func_150ADA20() & 1) << 1) + (second & 1),
            32, context[0x0C], context[1]);
        if (local.result != 0) memcpy(local.result + 0xB0, &local.payload, 32);
    }
    return (s32)local.result;
}
