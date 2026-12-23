#include <ultra64.h>
#include "effect_descriptor_1518ca80.h"
#include "structs.h"

typedef s32 (*RadialCallback176A00)(s32, s16, f32, f32, f32, f32, f32, f32, u8, u8, f32, s32, f32, s32, u8);
extern RadialCallback176A00 D_8008AA00[];
f32 func_151423D8(u8);

extern f32 D_800A57A0, D_800A57A4, D_800A57A8, D_800A57AC;
void func_1513F680(struct171 *, u8, u8, u8, u8);

/* Partially recovered text-only slice asm/176A00.s. */

extern f32 D_800BE9A4;

s32 func_1514BC08(u8 *, u8 *);

/* ABI-only return recovery: this allocator body remains a placeholder. */
typedef struct {
    f32 widthUpper, widthLower, widthTarget;
    s16 widthTimer, widthPeriod;
    f32 widthBlend;
    f32 heightMiddle, heightLower, heightUpper, heightTarget;
    s16 heightTimer, heightPeriod;
    f32 heightBlend;
    s32 valueUpper, valueLower, valueTarget;
    s16 valueTimer, valuePeriod;
    f32 valueBlend;
    f32 retained40, retained44;
    u8 nextKind;
    u8 retained49[3];
    f32 phase;
} TimedBillboardTargets15149838;

typedef struct {
    struct17 position;
    f32 velocityX, accelerationX, velocityZ, accelerationY, accelerationZ;
    s16 resource0, resource1, lifetime;
    u8 red, green, blue, alpha;
    s16 flags;
    u8 shade, secondaryAlpha, option, variant;
    u32 extra;
    u8 category, retainedPadding[3];
    f32 rate, phase, coefficient0, coefficient1;
} RandomEffectParams1514AD9C;
typedef struct {
    u8 kind;
    s16 mode, lifetime;
    s32 extra, value;
    u8 red, green, blue, alpha;
    f32 width, height;
    struct17 position, velocity;
    f32 rate, phase, scale;
    u32 flags;
    u8 shade, secondaryAlpha;
    u8 *handle;
    u8 tail[16];
} SprayRequest;

extern f32 D_800A5780, D_800A5784, D_800A5788;
s32 func_150ADA20(void);
void func_1510F800(s32);
u8 *func_1510FD20(s32, s32);
void *func_1513D524(void *, u8, u8, u8, u8, u8, s32, u8, s32);

/* Build the request and copy interpolation targets only after successful allocation. */
void *func_15149550(input, priority, lookup, mode, channel, group)
RandomEffectParams1514AD9C *input;
u8 priority;
u8 lookup;
u8 mode;
u8 channel;
s32 group;
{
    SprayRequest request;
    TimedBillboardTargets15149838 target;
    u8 *result;

    request.flags = (u16)input->flags | 0x40000000;
    request.position = input->position;
    if (lookup) {
        request.flags |= 0x01000000;
        func_1510F800(0);
        request.handle = func_1510FD20(request.position.unk0, request.position.unk8);
    } else {
        request.flags &= ~0x01000000;
        request.handle = NULL;
    }
    switch (mode) {
    case 1: request.kind = 19; break;
    case 2: request.kind = 113; break;
    case 0:
    default: request.kind = (func_150ADA20() & 1) ? 19 : 20; break;
    }
    request.mode = 0x301;
    request.lifetime = input->lifetime;
    request.red = input->red;
    request.green = input->green;
    request.blue = input->blue;
    request.alpha = input->alpha;
    request.shade = input->shade;
    request.secondaryAlpha = input->secondaryAlpha;
    request.velocity.unk0 = 0.0f;
    request.velocity.unk4 = 0.0f;
    request.velocity.unk8 = 0.0f;
    request.rate = input->rate;
    request.phase = 0.0f;
    request.scale = 1.0f;
    target.widthUpper = input->velocityX;
    target.widthLower = input->velocityZ;
    target.widthTarget = (target.widthUpper + target.widthLower) * 0.5f;
    target.widthTimer = 0;
    target.widthPeriod = 6;
    target.widthBlend = D_800A5780;
    target.heightMiddle = input->accelerationX;
    target.heightLower = input->accelerationY;
    target.heightUpper = input->accelerationZ;
    target.heightTarget = (target.heightMiddle + target.heightLower) * 0.5f;
    target.heightTimer = 0;
    target.heightPeriod = 17;
    target.heightBlend = D_800A5784;
    target.valueUpper = input->resource0;
    target.valueLower = input->resource1;
    target.valueTarget = 0;
    target.valueTimer = 0;
    target.valuePeriod = 15;
    target.valueBlend = D_800A5788;
    target.retained40 = input->coefficient0;
    target.retained44 = input->coefficient1;
    request.extra = 0;
    request.value = (target.valueUpper + target.valueLower) >> 1;
    request.width = 0.0f;
    request.height = 0.0f;
    target.nextKind = input->category;
    /* Some producers leave offset 0x3C untouched. Forward its representation
       to actor offset 0x15C without assigning a default phase. */
#if defined(__sgi) && !defined(__GNUC__)
    target.phase = input->phase;
#else
    memcpy(&target.phase, &input->phase, sizeof(target.phase));
#endif
    result = func_1513D524(&request, input->option, 14, input->variant, priority,
                           ((func_150ADA20() & 1) ? 1 : 0) | 2, input->extra + 80, channel, group);
    if (result) {
        memcpy(result + 0x110, &target, 80);
    }
    return result;
}


extern s32 D_800BE9E4;
s32 func_150ADA20(void);
f32 func_150ADA68(void);

/* Refresh three independent targets and approach their current actor values. */
s32 func_15149838(u8 *actor) {
    TimedBillboardTargets15149838 *params = (TimedBillboardTargets15149838 *)(actor + 0x110);
    u32 delay;
    s32 current;

    *(s16 *)(actor + 0x11C) = (s16)((u32)(s32)*(s16 *)(actor + 0x11C) - (u32)D_800BE9E4);
    if (*(s16 *)(actor + 0x11C) < 0) {
        delay = (u32)func_150ADA20();
        params->widthTimer = delay % (u32)(s32)params->widthPeriod;
        params->widthTarget = func_150ADA68() * (params->widthUpper - params->widthLower) + params->widthLower;
    }
    *(f32 *)(actor + 0x2C) += (params->widthTarget - *(f32 *)(actor + 0x2C)) * params->widthBlend;
    params->heightTimer = (s16)((u32)(s32)params->heightTimer - (u32)D_800BE9E4);
    if (params->heightTimer < 0) {
        delay = (u32)func_150ADA20();
        params->heightTimer = delay % (u32)(s32)params->heightPeriod;
        if (((u32)func_150ADA20() & 3u) != 0) {
            params->heightTarget = func_150ADA68() * (params->heightMiddle - params->heightLower) + params->heightLower;
        } else {
            params->heightTarget = func_150ADA68() * (params->heightUpper - params->heightMiddle) + params->heightMiddle;
        }
    }
    *(f32 *)(actor + 0x30) += (params->heightTarget - *(f32 *)(actor + 0x30)) * params->heightBlend;
    params->valueTimer = (s16)((u32)(s32)params->valueTimer - (u32)D_800BE9E4);
    if (params->valueTimer < 0) {
        delay = (u32)func_150ADA20();
        params->valueTimer = delay % (u32)(s32)params->valuePeriod;
        delay = (u32)func_150ADA20();
        params->valueTarget = delay % ((u32)params->valueUpper - (u32)params->valueLower + 1u) + (u32)params->valueLower;
    }
    current = *(s32 *)(actor + 0x24);
    *(s32 *)(actor + 0x24) = (s32)((u32)current + (u32)(s32)(((f32)params->valueTarget - (f32)current) * params->valueBlend));
    if (*(s16 *)(actor + 0x1C) < 5) {
        func_1513F680((struct171 *)actor, actor[0x70], params->nextKind, actor[0x72], actor[0x73]);
        *(s16 *)(actor + 0x1C) = 300;
        *(u32 *)(actor + 0x58) &= ~1u;
    }
    return 1;
}

extern f32 D_800A578C, D_800A5790;
/* Advance both actor extents and dispatch the associated effect states. */
s32 func_15149A94(u8 *actor) {
    u8 *params = actor + 0x110;
    s32 complete = 1;
    if (!(actor[0x74] & 2)) {
        *(f32 *)(actor + 0x2C) += (*(f32 *)(params + 8) - *(f32 *)(actor + 0x2C)) * *(f32 *)(params + 0x44);
        if (*(f32 *)(params + 8) * D_800A578C < *(f32 *)(actor + 0x2C)) {
            actor[0x74] |= 2;
        } else {
            complete = 0;
        }
    }
    if (!(actor[0x74] & 8)) {
        *(f32 *)(actor + 0x30) += (*(f32 *)(params + 0x20) - *(f32 *)(actor + 0x30)) * *(f32 *)(params + 0x44);
        if (*(f32 *)(params + 0x20) * D_800A5790 < *(f32 *)(actor + 0x30)) {
            actor[0x74] |= 8;
        } else {
            complete = 0;
        }
    }
    if (complete) {
        func_1513F680((struct171 *)actor, actor[0x70], 13, actor[0x72], actor[0x73]);
    }
    if (*(s16 *)(actor + 0x1C) < 5) {
        func_1513F680((struct171 *)actor, actor[0x70], actor[0x158], actor[0x72], actor[0x73]);
        *(s16 *)(actor + 0x1C) = 100;
        *(u32 *)(actor + 0x58) &= ~1;
    }
    return 1;
}

s32 func_15149BF4(u8 *arg0) {
    *(f32 *)(arg0 + 0x2C) -= *(f32 *)(arg0 + 0x2C) * *(f32 *)(arg0 + 0x150);
    *(f32 *)(arg0 + 0x30) -= *(f32 *)(arg0 + 0x30) * *(f32 *)(arg0 + 0x150);

    if (*(f32 *)(arg0 + 0x2C) < 2.0f || *(f32 *)(arg0 + 0x30) < 2.0f) {
        return 0;
    }
    return 1;
}

/* Damp billboard extents, integrate vertical motion and test the active bounds. */
s32 func_15149C58(u8 *actor) {
    *(f32 *)(actor + 0x2C) -= *(f32 *)(actor + 0x2C) * *(f32 *)(actor + 0x150);
    *(f32 *)(actor + 0x30) -= *(f32 *)(actor + 0x30) * *(f32 *)(actor + 0x150);
    *(f32 *)(actor + 0x50) += *(f32 *)(actor + 0x4C) * D_800BE9A4;
    *(f32 *)(actor + 0x38) += *(f32 *)(actor + 0x50) * D_800BE9A4;
    if (*(f32 *)(actor + 0x15C) < *(f32 *)(actor + 0x38)) {
        return 0;
    }
    if (*(f32 *)(actor + 0x2C) < 4.0f || *(f32 *)(actor + 0x30) < 4.0f) {
        return 0;
    }
    return 1;
}

extern f32 D_800DD1D8[], D_800DD1E8[];
void func_151D5D60(void *, s16, s32, Vtx **, u8 *);

/* Build a view-aligned quad, initializing both cached vertex banks when fresh. */
Vtx *func_15149D18(u8 *actor, s16 view) {
    Vtx *cursor, *first;
    f32 forward, side;
    u8 fresh;

    func_151D5D60(actor + 0x100, view, 0x40, &cursor, &fresh);
    first = cursor;
    if (cursor != NULL) {
        if (fresh) {
            memcpy(*(u8 **)(actor + 0x100 + view * 4), actor + 0xC0, 0x40);
            memcpy(*(u8 **)(actor + 0x100 + view * 4) + 0x40, actor + 0xC0, 0x40);
        }
    } else {
        return NULL;
    }
    forward = *(f32 *)(actor + 0x2C) * D_800DD1D8[view];
    side = *(f32 *)(actor + 0x2C) * D_800DD1E8[view];
    cursor[0].v.ob[0] = cursor[3].v.ob[0] = (s32)(*(f32 *)(actor + 0x34) + side);
    cursor[0].v.ob[1] = cursor[1].v.ob[1] = (s32)*(f32 *)(actor + 0x38);
    cursor[0].v.ob[2] = cursor[3].v.ob[2] = (s32)(*(f32 *)(actor + 0x3C) - forward);
    cursor[1].v.ob[0] = cursor[2].v.ob[0] = (s32)(*(f32 *)(actor + 0x34) - side);
    cursor[2].v.ob[1] = cursor[3].v.ob[1] = (s32)(*(f32 *)(actor + 0x30) + *(f32 *)(actor + 0x38));
    cursor[1].v.ob[2] = cursor[2].v.ob[2] = (s32)(*(f32 *)(actor + 0x3C) + forward);
    return first;
}


typedef EffectPosition1518CA80 EffectPosition176A00;
typedef EffectDescriptor1518CA80 EffectDescriptor176A00;
s32 func_150ADA20(void);
void func_151429E0(u8, u8 *, u8 *, u8 *);

/* Submit a position snapshot with ordered random fields and two color rows. */
s32 func_15149EC4(u8 *actor) {
    EffectDescriptor176A00 descriptor;

    descriptor.position = *(EffectPosition176A00 *)(actor + 0x34);
    descriptor.value16 = 0;
    descriptor.value18 = 0;
    descriptor.value1A = descriptor.value1C = (u32)func_150ADA20() % 6u + 8;
    descriptor.value1E = 0;
    descriptor.value20 = 0;
    descriptor.value22 = (u32)func_150ADA20() % 201u + 100;
    descriptor.value24 = (u32)func_150ADA20() % 5u + 3;
    descriptor.value26 = 600;
    func_151429E0(3, &descriptor.firstRGB[0], &descriptor.firstRGB[1], &descriptor.firstRGB[2]);
    func_151429E0(4, &descriptor.secondRGB[0], &descriptor.secondRGB[1], &descriptor.secondRGB[2]);
    descriptor.alpha = 255;
    descriptor.value2F = (u32)func_150ADA20() % 65u + 92;
    descriptor.value30 = (u32)func_150ADA20() % 3u + 1;
    descriptor.flags = 0;
    func_1518CA80(&descriptor, 1);
    return 0;
}

/* Build a view-aligned quad and clear every vertex flag. */
Vtx *func_15149FD0(u8 *actor, s16 view) {
    Vtx *cursor, *first;
    f32 forward, side;
    u8 fresh;

    func_151D5D60(actor + 0x100, view, 0x40, &cursor, &fresh);
    first = cursor;
    if (cursor != NULL) {
        if (fresh) {
            memcpy(*(u8 **)(actor + 0x100 + view * 4), actor + 0xC0, 0x40);
            memcpy(*(u8 **)(actor + 0x100 + view * 4) + 0x40, actor + 0xC0, 0x40);
        }
    } else {
        return NULL;
    }
    forward = *(f32 *)(actor + 0x2C) * D_800DD1D8[view];
    side = *(f32 *)(actor + 0x2C) * D_800DD1E8[view];
    cursor[0].v.flag = 0;
    cursor[1].v.flag = 0;
    cursor[2].v.flag = 0;
    cursor[3].v.flag = 0;
    cursor[0].v.ob[0] = cursor[3].v.ob[0] = (s32)(*(f32 *)(actor + 0x34) + side);
    cursor[0].v.ob[1] = cursor[1].v.ob[1] = (s32)*(f32 *)(actor + 0x38);
    cursor[0].v.ob[2] = cursor[3].v.ob[2] = (s32)(*(f32 *)(actor + 0x3C) - forward);
    cursor[1].v.ob[0] = cursor[2].v.ob[0] = (s32)(*(f32 *)(actor + 0x34) - side);
    cursor[2].v.ob[1] = cursor[3].v.ob[1] = (s32)(*(f32 *)(actor + 0x30) + *(f32 *)(actor + 0x38));
    cursor[1].v.ob[2] = cursor[2].v.ob[2] = (s32)(*(f32 *)(actor + 0x3C) + forward);
    return first;
}


extern s32 D_800BE9E4;
extern f32 D_800A5794, D_800A5798, D_800A579C;
f32 func_150ADA68(void);

/* Refresh randomized billboard extents and animation rate on independent timers. */
typedef struct {
    f32 widthUpper, widthLower, widthTarget;
    f32 heightMiddle, heightLower, heightUpper, heightTarget;
    s16 widthTimer, heightTimer;
    u8 retained20[0x18];
    f32 animationRateUpper, animationRateLower, animationRateTarget;
    s16 animationRateTimer;
} BillboardTargets1514A19C;

s32 func_1514A19C(u8 *actor) {
    BillboardTargets1514A19C *params = (BillboardTargets1514A19C *)(actor + 0x110);

    *(s16 *)(actor + 0x12E) = (s16)((u32)(s32)*(s16 *)(actor + 0x12E) - (u32)D_800BE9E4);
    if (*(s16 *)(actor + 0x12E) < 0) {
        u32 delay = (u32)func_150ADA20() % 6u;
        params->heightTimer = delay;
        if (((u32)func_150ADA20() & 3u) != 0) {
            params->heightTarget = func_150ADA68() *
                (params->heightMiddle - params->heightLower) + params->heightLower;
        } else {
            params->heightTarget = func_150ADA68() *
                (params->heightUpper - params->heightMiddle) + params->heightMiddle;
        }
    }
    *(f32 *)(actor + 0x30) += (params->heightTarget - *(f32 *)(actor + 0x30)) * D_800A5794;
    params->widthTimer = (s16)((u32)(s32)params->widthTimer - (u32)D_800BE9E4);
    if (params->widthTimer < 0) {
        params->widthTimer = (u32)func_150ADA20() % 17u;
        params->widthTarget = func_150ADA68() *
            (params->widthUpper - params->widthLower) + params->widthLower;
    }
    *(f32 *)(actor + 0x2C) += (params->widthTarget - *(f32 *)(actor + 0x2C)) * D_800A5798;
    params->animationRateTimer = (s16)((u32)(s32)params->animationRateTimer - (u32)D_800BE9E4);
    if (params->animationRateTimer < 0) {
        params->animationRateTimer = (u32)func_150ADA20() % 15u;
        params->animationRateTarget = func_150ADA68() *
            (params->animationRateUpper - params->animationRateLower) + params->animationRateLower;
    }
    *(s32 *)(actor + 0x24) = (s32)((u32)(s32)((params->animationRateTarget - (f32)*(s32 *)(actor + 0x24)) * D_800A579C) +
        (u32)*(s32 *)(actor + 0x24));
    return 1;
}


/* Approach both target extents, then select the settled update callback. */
s32 func_1514A380(u8 *owner) {
    s32 complete = 1;
    u8 *payload = owner + 0x110;

    if ((owner[0x74] & 2) == 0) {
        *(f32 *)(owner + 0x2C) +=
            (*(f32 *)(payload + 8) - *(f32 *)(owner + 0x2C)) * D_800A57A0;
        if (*(f32 *)(payload + 8) * D_800A57A4 < *(f32 *)(owner + 0x2C)) {
            owner[0x74] |= 2;
        } else {
            complete = 0;
        }
    }
    if ((owner[0x74] & 8) == 0) {
        *(f32 *)(owner + 0x30) +=
            (*(f32 *)(payload + 0x18) - *(f32 *)(owner + 0x30)) * D_800A57A8;
        if (*(f32 *)(payload + 0x18) * D_800A57AC < *(f32 *)(owner + 0x30)) {
            owner[0x74] |= 8;
        } else {
            complete = 0;
        }
    }
    if (complete) {
        func_1513F680((struct171 *)owner, owner[0x70], 4, owner[0x72], owner[0x73]);
    }
    return 1;
}

s32 func_1514A498(u8 *arg0) {
    f32 value0 = *(f32 *)(arg0 + 0x30);
    f32 scale = *(f32 *)(arg0 + 0x144);
    f32 value1 = *(f32 *)(arg0 + 0x2C);
    s32 index = *(s16 *)(arg0 + 0x1C);

    *(f32 *)(arg0 + 0x30) = value0 - (value0 * scale);
    *(f32 *)(arg0 + 0x2C) = value1 - (value1 * scale);
    if (index < *(s16 *)(arg0 + 0x156)) {
        arg0[0x5C] = (u32)index * (u32)*(s16 *)(arg0 + 0x158);
    }
    return 1;
}

/* Snapshot position, damp horizontal velocity and integrate the live timestep. */
s32 func_1514A4EC(u8 *actor) {
    f32 damping = *(f32 *)(actor + 0x140);

    *(u32 *)(actor + 0x40) = *(u32 *)(actor + 0x34);
    *(u32 *)(actor + 0x44) = *(u32 *)(actor + 0x38);
    *(u32 *)(actor + 0x48) = *(u32 *)(actor + 0x3C);
    *(f32 *)(actor + 0x130) *= damping;
    *(f32 *)(actor + 0x134) += *(f32 *)(actor + 0x13C) * D_800BE9A4;
    *(f32 *)(actor + 0x138) *= damping;
    *(f32 *)(actor + 0x34) += *(f32 *)(actor + 0x130) * D_800BE9A4;
    *(f32 *)(actor + 0x38) += *(f32 *)(actor + 0x134) * D_800BE9A4;
    *(f32 *)(actor + 0x3C) += *(f32 *)(actor + 0x138) * D_800BE9A4;
    return 1;
}

/* Integrate two points, then blend the second toward the first. */
s32 func_1514A594(u8 *owner) {
    f32 *record = (f32 *)owner;
    f32 dx, yComponent, zComponent;
    f32 weight;
    f32 firstX;

    *(f32 *)(owner + 0x130) *= *(f32 *)(owner + 0x140);
    *(f32 *)(owner + 0x134) += *(f32 *)(owner + 0x13C) * D_800BE9A4;
    *(f32 *)(owner + 0x138) *= *(f32 *)(owner + 0x140);
    dx = record[0x130 / 4] * D_800BE9A4;
    yComponent = record[0x134 / 4] * D_800BE9A4;
    zComponent = record[0x138 / 4] * D_800BE9A4;
    record[0x34 / 4] += dx;
    record[0x38 / 4] += yComponent;
    record[0x3C / 4] += zComponent;
    record[0x40 / 4] += dx;
    record[0x44 / 4] += yComponent;
    record[0x48 / 4] += zComponent;
    firstX = record[0x34 / 4];
    weight = record[0x54 / 4];
    /* The finished Y/Z steps can now hold the first-point coordinates. */
    yComponent = record[0x38 / 4];
    zComponent = record[0x3C / 4];
    record[0x40 / 4] = firstX + (record[0x40 / 4] - firstX) * weight;
    record[0x44 / 4] = yComponent + (record[0x44 / 4] - yComponent) * weight;
    record[0x48 / 4] = zComponent + (record[0x48 / 4] - zComponent) * weight;
    return 1;
}

extern struct108 *D_800DBFF0;

/* Build a camera-facing strip. Below the length threshold, adjust the
 * direction used by both cross products without moving the endpoint. */
Vtx *func_1514A6A0(u8 *actor, s16 view) {
    Vtx *cursor, *first;
    f32 *camera;
    struct17 end, delta, ray, offset;
    f32 magnitude, distance, factor;
    u8 fresh;
    f32 thresholdSquared, startScale, endScale;

    func_151D5D60(actor + 0x100, view, 0x40, &cursor, &fresh);
    first = cursor;
    if (cursor != NULL) {
        if (fresh) {
            memcpy(*(u8 **)(actor + 0x100 + view * 4), actor + 0xC0, 0x40);
            memcpy(*(u8 **)(actor + 0x100 + view * 4) + 0x40, actor + 0xC0, 0x40);
        }
    } else {
        return NULL;
    }

    camera = &D_800DBFF0[view].unk2F8;
    delta.unk0 = *(f32 *)(actor + 0x40) - *(f32 *)(actor + 0x34);
    delta.unk4 = *(f32 *)(actor + 0x44) - *(f32 *)(actor + 0x38);
    delta.unk8 = *(f32 *)(actor + 0x48) - *(f32 *)(actor + 0x3C);
    end.unk0 = delta.unk0 * *(f32 *)(actor + 0x30) + *(f32 *)(actor + 0x34);
    end.unk4 = delta.unk4 * *(f32 *)(actor + 0x30) + *(f32 *)(actor + 0x38);
    end.unk8 = delta.unk8 * *(f32 *)(actor + 0x30) + *(f32 *)(actor + 0x3C);
    delta.unk0 = end.unk0 - *(f32 *)(actor + 0x34);
    delta.unk4 = end.unk4 - *(f32 *)(actor + 0x38);
    delta.unk8 = end.unk8 - *(f32 *)(actor + 0x3C);

    distance = delta.unk0 * delta.unk0 + delta.unk4 * delta.unk4 + delta.unk8 * delta.unk8;
    thresholdSquared = *(f32 *)(actor + 0x4C) * *(f32 *)(actor + 0x4C);
    if (distance < thresholdSquared) {
        distance = sqrtf(distance);
        factor = 1.0f - distance / *(f32 *)(actor + 0x4C);
        delta.unk0 += delta.unk0 * factor;
        delta.unk4 += delta.unk4 * factor;
        delta.unk8 += delta.unk8 * factor;
    }

    ray.unk0 = *(f32 *)(actor + 0x34) - camera[0];
    ray.unk4 = *(f32 *)(actor + 0x38) - camera[1];
    ray.unk8 = *(f32 *)(actor + 0x3C) - camera[2];
    offset.unk0 = delta.unk4 * ray.unk8 - ray.unk4 * delta.unk8;
    offset.unk4 = delta.unk8 * ray.unk0 - ray.unk8 * delta.unk0;
    offset.unk8 = delta.unk0 * ray.unk4 - ray.unk0 * delta.unk4;
    magnitude = offset.unk0 * offset.unk0 + offset.unk4 * offset.unk4 + offset.unk8 * offset.unk8;
    if (magnitude == 0.0f) {
        offset.unk0 = 0.0f;
        offset.unk4 = 0.0f;
        offset.unk8 = 0.0f;
    } else {
        startScale = *(f32 *)(actor + 0x2C) / sqrtf(magnitude);
        offset.unk0 *= startScale;
        offset.unk4 *= startScale;
        offset.unk8 *= startScale;
    }

    cursor->v.ob[0] = (s32)(*(f32 *)(actor + 0x34) + offset.unk0);
    cursor->v.ob[1] = (s32)(*(f32 *)(actor + 0x38) + offset.unk4);
    cursor->v.ob[2] = (s32)(*(f32 *)(actor + 0x3C) + offset.unk8);
    (cursor++)->v.flag = 0;
    cursor->v.ob[0] = (s32)(*(f32 *)(actor + 0x34) - offset.unk0);
    cursor->v.ob[1] = (s32)(*(f32 *)(actor + 0x38) - offset.unk4);
    cursor->v.ob[2] = (s32)(*(f32 *)(actor + 0x3C) - offset.unk8);
    (cursor++)->v.flag = 0;

    /* Reverse the segment and recompute the offset at the far end. */
    delta.unk0 = -delta.unk0;
    delta.unk4 = -delta.unk4;
    delta.unk8 = -delta.unk8;
    ray.unk0 = end.unk0 - camera[0];
    ray.unk4 = end.unk4 - camera[1];
    ray.unk8 = end.unk8 - camera[2];
    offset.unk0 = delta.unk4 * ray.unk8 - ray.unk4 * delta.unk8;
    offset.unk4 = delta.unk8 * ray.unk0 - ray.unk8 * delta.unk0;
    offset.unk8 = delta.unk0 * ray.unk4 - ray.unk0 * delta.unk4;
    magnitude = offset.unk0 * offset.unk0 + offset.unk4 * offset.unk4 + offset.unk8 * offset.unk8;
    if (magnitude == 0.0f) {
        offset.unk0 = 0.0f;
        offset.unk4 = 0.0f;
        offset.unk8 = 0.0f;
    } else {
        endScale = *(f32 *)(actor + 0x2C) / sqrtf(magnitude);
        offset.unk0 *= endScale;
        offset.unk4 *= endScale;
        offset.unk8 *= endScale;
    }

    cursor->v.ob[0] = (s32)(end.unk0 + offset.unk0);
    cursor->v.ob[1] = (s32)(end.unk4 + offset.unk4);
    cursor->v.ob[2] = (s32)(end.unk8 + offset.unk8);
    (cursor++)->v.flag = 0;
    cursor->v.ob[0] = (s32)(end.unk0 - offset.unk0);
    cursor->v.ob[1] = (s32)(end.unk4 - offset.unk4);
    cursor->v.ob[2] = (s32)(end.unk8 - offset.unk8);
    cursor->v.flag = 0;
    return first;
}



/* Emit count radial particles, retaining the original per-burst descriptor state. */
void func_1514AB5C(f32 x, f32 y, f32 coordinateZ, f32 radiusRange, s16 count,
                   f32 baseScale, f32 scaleRange, f32 baseDrift, f32 driftRange,
                   s16 minimumLifetime, s16 lifetimeRange, u8 variant) {
    RandomEffectParams1514AD9C params;
    u8 angle;
    f32 quarter;
    f32 sample;
    f32 radius;
    f32 scale;
    f32 drift;
    s32 span;

    if (count > 0) {
        params.resource0 = 0x6231;
        params.resource1 = 0x1A4D;
        params.red = 0;
        params.green = 0;
        params.blue = 0;
        params.alpha = 255;
        params.flags = 1;
        params.shade = 255;
        params.secondaryAlpha = 255;
        params.extra = 0;
        params.option = 0;
        params.variant = variant;
        params.category = 15;
        params.position.unk4 = y;
        params.rate = 0.0f;
        params.coefficient0 = 0.045f;
        params.coefficient1 = 0.7f;
        span = lifetimeRange + 1;
        do {
            angle = func_150ADA20();
            quarter = func_151423D8((u8)(angle - 64));
            sample = func_151423D8(angle);
            radius = func_150ADA68() * radiusRange;
            scale = func_150ADA68() * scaleRange + baseScale;
            drift = func_150ADA68() * driftRange + baseDrift;
            params.position.unk0 = radius * quarter + x;
            params.position.unk8 = radius * sample + coordinateZ;
            params.velocityX = 22.6f * scale;
            params.velocityZ = 13.786f * scale;
            params.accelerationX = 57.969f * drift;
            params.accelerationY = 42.714f * drift;
            params.accelerationZ = 118.763f * drift;
            params.lifetime = (u32)func_150ADA20() % (u32)span + minimumLifetime;
            func_15149550(&params, 10, 0, 0, 255, 1);
            count--;
        } while (count != 0);
    }
}

extern f32 D_800A57CC, D_800A57D0, D_800A57D4, D_800A57D8, D_800A57DC;
extern f32 D_800A57E0, D_800A57E4, D_800A57E8, D_800A57EC, D_800A57F0;
extern f32 D_800A57F4, D_800A57F8, D_800A57FC, D_800A5800, D_800A5804;


void *func_1514AD9C(struct17 *position, u8 opacity, s32 group) {
    RandomEffectParams1514AD9C params;
    f32 firstScale;
    f32 secondScale;
    f32 sample;

    params.resource0 = 0x6231;
    params.resource1 = 0x1A4D;
    params.position = *position;
    params.red = 0;
    params.green = 0;
    params.blue = 0;
    params.alpha = 0xFF;
    params.secondaryAlpha = 0xFF;
    params.option = 0;
    params.variant = 1;
    params.extra = 0;
    params.flags = 1;
    params.category = 0x1C;
    params.phase = 0.0f;
    params.coefficient0 = D_800A57CC;
    params.coefficient1 = D_800A57D0;
    sample = func_150ADA68();
    firstScale = (sample * D_800A57D4 + D_800A57D8) * D_800A57DC;
    sample = func_150ADA68();
    params.velocityX = D_800A57E0 * firstScale;
    params.velocityZ = D_800A57E4 * firstScale;
    secondScale = (sample * D_800A57E8 + D_800A57EC) * D_800A57F0;
    params.accelerationX = D_800A57F4 * secondScale;
    params.accelerationY = D_800A57F8 * secondScale;
    params.accelerationZ = D_800A57FC * secondScale;
    params.lifetime = (u32)func_150ADA20() % 17U + 16;
    sample = func_150ADA68();
    params.rate = (sample * D_800A5800 + 50.0f) * D_800A5804;
    params.shade = (u32)func_150ADA20() % 156U + 100;
    return func_15149550(&params, 10, 0, 0, opacity, group);
}

/* Damp billboard extents and integrate position before advancing vertical velocity. */
s32 func_1514AF74(u8 *actor) {
    *(f32 *)(actor + 0x2C) -= *(f32 *)(actor + 0x2C) * *(f32 *)(actor + 0x150);
    *(f32 *)(actor + 0x30) -= *(f32 *)(actor + 0x30) * *(f32 *)(actor + 0x150);
    *(f32 *)(actor + 0x38) += *(f32 *)(actor + 0x50) * D_800BE9A4 +
        0.5f * *(f32 *)(actor + 0x4C) * D_800BE9A4 * D_800BE9A4;
    *(f32 *)(actor + 0x50) += *(f32 *)(actor + 0x4C) * D_800BE9A4;
    if (*(f32 *)(actor + 0x2C) < 10.0f || *(f32 *)(actor + 0x30) < 10.0f) {
        return 0;
    }
    return 1;
}

extern f32 D_800A5808, D_800A580C;
void func_15143874(s16, f32, f32 *, f32 *);

void func_1514B034(struct17 *position, u8 opacity, s32 group) {
    f32 remaining;
    RandomEffectParams1514AD9C params;
    f32 firstScale;
    f32 secondScale;
    s32 angle;
    u32 channel = opacity;

    remaining = (func_150ADA68() * 20.0f + 29.0f) * D_800A5808 * D_800A580C;
    /* Fractional counts stop at one. Each pass reuses the original height. */
    if (remaining > 1.0f) {
        params.resource0 = 0x6231;
        params.resource1 = 0x1A4D;
        params.position.unk4 = position->unk4;
        params.red = 0;
        params.green = 0;
        params.blue = 0;
        params.alpha = 0xFF;
        params.secondaryAlpha = 0xFF;
        params.option = 0;
        params.variant = 1;
        params.extra = 0;
        params.flags = 1;
        params.category = 0x1C;
        params.phase = 0.0f;

        do {
            angle = func_150ADA20();
            func_15143874(angle & 255, func_150ADA68() * 42.0f, &params.position.unk0, &params.position.unk8);
            params.position.unk0 += position->unk0;
            params.position.unk8 += position->unk8;
            params.coefficient0 = (func_150ADA68() * 16.0f + 29.0f) * 0.001f;
            params.coefficient1 = (func_150ADA68() * 600.0f + 400.0f) * 0.001f;
            firstScale = (func_150ADA68() * 1205.0f + 304.0f) * 0.001f;
            secondScale = func_150ADA68();
            params.velocityX = 22.6f * firstScale;
            params.velocityZ = 13.786f * firstScale;
            secondScale = (secondScale * 1006.0f + 504.0f) * 0.001f;
            params.accelerationX = 57.969f * secondScale;
            params.accelerationY = 42.714f * secondScale;
            params.accelerationZ = 118.763f * secondScale;
            params.lifetime = (u32)func_150ADA20() % 31U + 20;
            params.rate = func_150ADA68() * 497.0f * 0.001f;
            params.shade = (u32)func_150ADA20() % 156U + 100;
            func_15149550(&params, 10, 0, 0, channel, group);
            remaining -= 1.0f;
        } while (remaining > 1.0f);
    }
}

typedef struct {
    s32 field00;
    s32 field04;
    struct17 field08;
    f32 field14;
    f32 field18;
    f32 field1C;
    f32 field20;
    f32 field24;
    f32 field28;
    s16 field2C;
    s16 field2E;
    s16 field30;
    s16 field32;
    s32 field34;
    s32 field38;
    s16 field3C;
    s16 field3E;
    s16 field40;
    u8 field42;
    u8 field43;
    u8 field44;
    u8 field45;
    u8 field46;
    u8 field47;
    u8 field48;
    u8 field49;
    u8 field4A;
    u8 field4B;
    u8 field4C;
    u8 field4D;
    u8 field4E;
    u8 field4F;
    u8 field50;
    u8 field51;
    u8 field52;
    u8 field53;
    u8 field54;
    u8 field55;
    u8 field56;
    u8 field57;
    u8 field58;
    s32 field5C;
    s32 field60;
    s16 field64;
    s16 field66;
    s16 field68;
    u8 field6A;
    f32 field6C;
    s8 field70;
    s8 field71;
    s8 field72;
    s8 field73;
} CompositeBurst;
typedef struct {
    struct17 field00;
    f32 field0C;
    f32 field10;
    f32 field14;
    f32 field18;
    f32 field1C;
    f32 field20;
    s16 field24;
    s16 field26;
    s16 field28;
    s16 field2A;
    s16 field2C;
    s16 field2E;
    s16 field30;
    s16 field32;
    s16 field34;
    s16 field36;
    u8 field38;
    u8 field39;
    s32 field3C;
    s32 field40;
    s32 field44;
    s32 field48;
    s32 field4C;
    s32 field50;
    u8 field54;
    u8 field55;
} GroundSpray;
typedef struct {
    u8 field00;
    s16 field02;
    s16 field04;
    s32 field08;
    s32 field0C;
    u8 field10;
    u8 field11;
    u8 field12;
    u8 field13;
    f32 field14;
    f32 field18;
    f32 field1C;
    f32 field20;
    f32 field24;
    f32 field28;
    f32 field2C;
    f32 field30;
    f32 field34;
    f32 field38;
    f32 field3C;
    s32 field40;
    u8 field44;
    u8 field45;
    u8 field46;
    u8 field47;
    u8 tail[16];
} GroundFlash;
extern f32 D_800A5834, D_800A5838, D_800A583C, D_800A5840, D_800A5844, D_800A5848, D_800A584C, D_800A5850, D_800A5854, D_800A5858, D_800A585C;
s32 func_15046C80(struct17 *, u16, f32, u8 *);
void func_15152B38(CompositeBurst *, u8, s32);
void func_15152F70(GroundSpray *, u8);
u8 *func_1513D668(void *, s32, u8, u8, u8, u8, s16, f32, f32, s32, void *, u8, s32, u8, s32);

void func_1514B364(struct17 *actor, u8 *surface, u8 channel, s32 group) {
    struct17 origin, raised;
    CompositeBurst burst;
    GroundSpray spray;
    GroundFlash flash;
    s32 first, selector, second;
    s32 reserved[1];

    origin = *actor;
    raised.unk0 = actor->unk0;
    raised.unk4 = actor->unk4 + 200.0f;
    raised.unk8 = actor->unk8;
    if (func_15046C80(&raised, 0, actor->unk4 - 200.0f, surface)) {
        burst.field00 = 10;
        burst.field04 = 0;
        burst.field14 = D_800A5834;
        burst.field18 = 21.0f;
        burst.field1C = D_800A5838;
        burst.field20 = D_800A583C;
        burst.field24 = 30.0f;
        burst.field28 = D_800A5840;
        burst.field2C = 0;
        burst.field2E = 255;
        burst.field30 = -63;
        burst.field32 = 43;
        burst.field34 = 4;
        burst.field38 = 5;
        burst.field3C = 30;
        burst.field3E = 30;
        burst.field40 = 1;
        burst.field42 = 12;
        burst.field43 = 2;
        burst.field44 = 3;
        burst.field45 = 180;
        burst.field46 = 0;
        burst.field47 = 0;
        burst.field48 = 155;
        burst.field49 = 50;
        burst.field4A = 100;
        burst.field4B = 0;
        burst.field4C = 100;
        burst.field4D = 255;
        burst.field4E = 255;
        burst.field4F = 255;
        burst.field50 = 255;
        burst.field51 = 0;
        burst.field52 = 0;
        burst.field53 = 0;
        burst.field54 = 0;
        burst.field55 = 255;
        burst.field56 = 0;
        burst.field57 = 1;
        burst.field58 = 36;
        burst.field5C = 0x200005;
        burst.field60 = 0x60600;
        burst.field64 = 20;
        burst.field66 = 12;
        burst.field68 = 1;
        burst.field6A = 0;
        burst.field6C = 1.0f;
        burst.field70 = -1;
        burst.field71 = 0;
        burst.field72 = -1;
        burst.field73 = -1;
        burst.field08 = origin;
        func_15152B38(&burst, channel, group);
        spray.field00 = origin;
        spray.field0C = D_800A5844;
        spray.field10 = D_800A5848;
        spray.field14 = D_800A584C;
        spray.field18 = D_800A5850;
        spray.field1C = D_800A5854;
        spray.field20 = D_800A5858;
        spray.field24 = 8;
        spray.field26 = 8;
        spray.field28 = 0;
        spray.field2A = 255;
        spray.field2C = -64;
        spray.field2E = 44;
        spray.field30 = 5;
        spray.field32 = 4;
        spray.field34 = 66;
        spray.field36 = 30;
        spray.field38 = 10;
        spray.field39 = 33;
        spray.field3C = 1;
        spray.field40 = 12;
        spray.field44 = 0;
        spray.field48 = 0;
        spray.field4C = 0;
        spray.field50 = 0;
        spray.field54 = 255;
        spray.field55 = (u32)func_150ADA20() % 101u + 155;
        func_15152F70(&spray, 255);
        func_1514B034(&origin, channel, group);
        flash.field00 = 56;
        flash.field02 = 1;
        flash.field04 = 50;
        flash.field08 = 0;
        flash.field0C = 0x6666;
        flash.field13 = 255;
        flash.field14 = 1.0f;
        flash.field18 = 1.0f;
        flash.field1C = origin.unk0;
        flash.field20 = origin.unk4 + 10.0f;
        flash.field24 = origin.unk8;
        flash.field28 = 0.0f;
        flash.field2C = 0.0f;
        flash.field30 = 0.0f;
        flash.field34 = D_800A585C;
        flash.field38 = 1.0f;
        flash.field3C = 1.0f;
        flash.field40 = 0x400C0001;
        flash.field44 = (u32)func_150ADA20() % 101u + 100;
        flash.field45 = 255;
        flash.field46 = 0;
        flash.field47 = 6;
        flash.field10 = (u32)func_150ADA20() % 51u + 180;
        flash.field11 = (u32)func_150ADA20() % 101u;
        /* The blue component is zero but still consumes one draw. */
        flash.field12 = (u32)func_150ADA20() % 1u;
        /* Keep both variation draws before the selector on every compiler. */
        first = func_150ADA20();
        second = func_150ADA20();
        selector = func_150ADA20();
        func_1513D668(&flash, 0, 18, 29, 0, (second & 1) + (first & 1),
                      selector & 255, 100.0f, 100.0f, 0, surface + 4, 0, 0, channel, group);
    }
}

s32 func_1514B844(u8 *arg0) {
    u8 *temp_v0 = *(u8 **) (arg0 + 0x98);
    s32 temp_v1 = *(s16 *) (arg0 + 0x1C);

    if (temp_v1 < 0x10) {
        s32 shifted = temp_v1 << 4;

        if (shifted < *(temp_v0 + 0x1B)) {
            *(temp_v0 + 0x1B) = shifted;
        }
    }
    return 1;
}

s32 func_1514B87C(f32 *arg0) {
    f32 delta = arg0[0x4C / 4] * D_800BE9A4;

    arg0[0x2C / 4] += delta;
    arg0[0x30 / 4] += delta;
    return 1;
}

s32 func_1514B8B0(u8 *arg0) {
    s32 temp_v0 = *(s16 *)(arg0 + 0x1C);

    if (temp_v0 < 0x10) {
        s32 temp_v1 = temp_v0 << 4;
        if (temp_v1 < *(u8 *)(arg0 + 0x5C)) {
            *(u8 *)(arg0 + 0x5C) = temp_v1;
        }
    }
    return 1;
}

extern u8 D_800A4AA0[];
void *func_1513D2F0(void *, s32, u8, u8, u8, u8, u8, s32, s32, s32, u8, s32);

typedef struct {
    u8 kind, mode;
    s16 type, life, pad06;
    s32 user, phase;
    u8 color[4];
    f32 zero14, zero18;
    struct17 start, end, scale;
    u32 flags;
    u8 opacity, alpha, zero46, mask;
    s32 zero48;
    u8 pad4C[8];
    s16 first, second;
} Request1514B8E4;

typedef struct {
    f32 scaled[7], initial[7];
    struct17 offset;
    f32 x, y, z;
} Payload1514B8E4;

/* Create an effect with an optional offset and append its 0x50-byte payload. */
u8 *func_1514B8E4(f32 *position, f32 *size, s16 life, u8 opacity, void *offset,
    f32 x, f32 y, f32 z, u8 effectKind, u8 effectMode, u8 effectFirst, s32 kind, u8 flags,
    s16 first, s16 second, s32 extra, u8 channel, s32 context) {
    u8 *result;
    /* Retail leaves bytes 06-07 and 4C-53 of the copied descriptor untouched. */
    Request1514B8E4 request;
    Payload1514B8E4 payload;

    if (offset) {
        payload.offset = *(struct17 *)offset;
    } else {
        payload.offset.unk0 = 0.0f;
        payload.offset.unk4 = 0.0f;
        payload.offset.unk8 = 0.0f;
    }
    payload.x = x;
    payload.y = y;
    payload.z = z;
    payload.initial[0] = 0.0f;
    payload.initial[1] = 0.0f;
    payload.initial[5] = 0.0f;
    request.phase = 0x3E3F;
    payload.initial[6] = 15935.0f;
    payload.initial[4] = 15935.0f;
    payload.initial[2] = 6733.0f;
    payload.initial[3] = 18404.0f;
    payload.scaled[0] = size[0] * 15.04527187f;
    payload.scaled[2] = size[0] * 5.867655754f;
    payload.scaled[4] = size[0] * 12.11144447f;
    request.zero14 = 0.0f;
    payload.scaled[1] = size[1] * 0.3961740136f;
    payload.scaled[3] = size[1] * 0.1042563021f;
    payload.scaled[6] = size[1] * 0.5197371244f;
    payload.scaled[5] = size[1] * 0.3440458775f;
    request.zero18 = 0.0f;
    request.kind = kind;
    request.mode = 0;
    request.type = 0x2203;
    request.life = life == -1 ? 300 : life;
    request.user = 0;
    request.color[0] = 255;
    request.color[1] = 255;
    request.color[2] = 255;
    request.color[3] = 255;
    request.start = *(struct17 *)position;
    request.end.unk0 = position[0];
    request.end.unk4 = position[1] + 100.0f;
    request.end.unk8 = position[2];
    request.scale.unk0 = request.scale.unk4 = request.scale.unk8 = 1.0f;
    request.flags = (flags & 1 ? 0x800000 : 0) |
        ((life == -1 ? 0 : 1) | (flags & 2 ? 0x2000000 : 0) |
         0x40000 | 0x80000 | 0x200000 | 0x400000) | 0x40000000;
    /* Keep the byte argument in its incoming stack slot. */
    request.opacity = *(&opacity);
    request.alpha = 255;
    request.zero46 = 0;
    request.mask = 7;
    request.zero48 = 0;
    request.first = first;
    request.second = second;
    result = func_1513D2F0(&request, (s32)D_800A4AA0, effectKind, effectMode, effectFirst, 28,
        (func_150ADA20() & 1 ? 1 : 0) | 2, 0, 0, (s32)((u32)extra + 0x50), channel, context);
    if (result) {
        memcpy(result + 0x110, &payload, sizeof(payload));
    }
    return result;
}

extern f32 D_800A5888, D_800A588C, D_800A5890;

/* Refresh expired random targets, then smooth the actor fields in order. */
s32 func_1514BC08(u8 *actor, u8 *state) {
    f32 sample;
    *(f32 *)(state + 0x1C) -= D_800BE9A4;
    if (*(f32 *)(state + 0x1C) < 0.0f) {
        *(f32 *)(state + 0x1C) = func_150ADA68() * 4.0f;
        sample = func_150ADA68();
        *(f32 *)(state + 0x10) = *(f32 *)(state + 0) + *(f32 *)(state + 8) * sample;
    }
    *(f32 *)(actor + 0x2C) += (*(f32 *)(state + 0x10) - *(f32 *)(actor + 0x2C)) * D_800A5888;
    *(f32 *)(state + 0x20) -= D_800BE9A4;
    if (*(f32 *)(state + 0x20) < 0.0f) {
        *(f32 *)(state + 0x20) = func_150ADA68() * 9.0f;
        if (func_150ADA20() & 1) {
            sample = func_150ADA68();
            *(f32 *)(state + 0x14) = *(f32 *)(state + 4) + *(f32 *)(state + 0xC) * sample;
        } else {
            sample = func_150ADA68();
            *(f32 *)(state + 0x14) = *(f32 *)(state + 4) + *(f32 *)(state + 0x18) * sample;
        }
    }
    *(f32 *)(actor + 0x30) += (*(f32 *)(state + 0x14) - *(f32 *)(actor + 0x30)) * D_800A588C;
    *(f32 *)(state + 0x30) -= D_800BE9A4;
    if (*(f32 *)(state + 0x30) < 0.0f) {
        *(f32 *)(state + 0x30) = func_150ADA68() * 7.0f;
        sample = func_150ADA68();
        *(f32 *)(state + 0x2C) = *(f32 *)(state + 0x24) + *(f32 *)(state + 0x28) * sample;
    }
    *(f32 *)(state + 0x34) += (*(f32 *)(state + 0x2C) - *(f32 *)(state + 0x34)) * D_800A5890;
    *(s32 *)(actor + 0x24) = (s32)*(f32 *)(state + 0x34);
    return 1;
}

void func_1514BE00(register u8 *arg0) {
    func_1514BC08(arg0, arg0 + 0x110);
}

s32 func_15145128(struct17 *, struct17 *, f32 *, f32 *);

/* Reposition the secondary point on a 100-unit radius around the actor. */
s32 func_1514BE20(u8 *actor) {
    s32 normalized;
    struct17 target, interpolated, direction;
    f32 length, reciprocal;
    f32 fraction = *(f32 *)(actor + 0x15C);
    target.unk0 = *(f32 *)(actor + 0x34);
    target.unk4 = *(f32 *)(actor + 0x38) + 100.0f;
    target.unk8 = *(f32 *)(actor + 0x3C);
    interpolated.unk0 = *(f32 *)(actor + 0x40) + (target.unk0 - *(f32 *)(actor + 0x40)) * fraction;
    interpolated.unk4 = *(f32 *)(actor + 0x44) + (target.unk4 - *(f32 *)(actor + 0x44)) * fraction;
    interpolated.unk8 = *(f32 *)(actor + 0x48) + (target.unk8 - *(f32 *)(actor + 0x48)) * fraction;
    direction.unk0 = interpolated.unk0 - target.unk0;
    direction.unk4 = interpolated.unk4 - *(f32 *)(actor + 0x38);
    direction.unk8 = interpolated.unk8 - target.unk8;
    normalized = func_15145128(&direction, &direction, &length, &reciprocal);
    if (normalized) {
        *(f32 *)(actor + 0x40) = *(f32 *)(actor + 0x34) + direction.unk0 * 100.0f;
        *(f32 *)(actor + 0x44) = *(f32 *)(actor + 0x38) + direction.unk4 * 100.0f;
        *(f32 *)(actor + 0x48) = *(f32 *)(actor + 0x3C) + direction.unk8 * 100.0f;
    } else {
        *(struct17 *)(actor + 0x40) = *(struct17 *)(actor + 0x34);
    }
    return normalized;
}

void func_1514BF50(u8 *arg0) {
    *(f32 *) (arg0 + 0x40) = *(f32 *) (arg0 + 0x34);
    *(f32 *) (arg0 + 0x44) = *(f32 *) (arg0 + 0x38) + 100.0f;
    *(f32 *) (arg0 + 0x48) = *(f32 *) (arg0 + 0x3C);
}

void func_1514BF7C(register u8 *arg0) {
    func_1514BC08(arg0, arg0 + 0x110);
}

extern f32 D_800BE9A8;

typedef struct {
    u8 reserved[0x38];
    struct17 velocity;
    f32 verticalAcceleration;
    f32 damping;
} Motion1514BF9C;

/* Apply damping once per tick and integrate the midpoint velocity. */
void func_1514BF9C(u8 *actor) {
    Motion1514BF9C *motion = (Motion1514BF9C *)(actor + 0x110);
    struct17 oldVelocity;
    struct17 change;
    u32 ticks;

    oldVelocity = motion->velocity;
    ticks = D_800BE9E4;
    while (ticks != 0) {
        motion->velocity.unk0 *= motion->damping;
        motion->velocity.unk4 *= motion->damping;
        motion->velocity.unk8 *= motion->damping;
        ticks--;
    }

    motion->velocity.unk4 += motion->verticalAcceleration * D_800BE9A4;
    change.unk0 = (motion->velocity.unk0 - oldVelocity.unk0) * D_800BE9A8;
    change.unk4 = (motion->velocity.unk4 - oldVelocity.unk4) * D_800BE9A8;
    change.unk8 = (motion->velocity.unk8 - oldVelocity.unk8) * D_800BE9A8;

    *(f32 *)(actor + 0x34) += (oldVelocity.unk0 + 0.5f * change.unk0 * D_800BE9A4) * D_800BE9A4;
    *(f32 *)(actor + 0x38) += (oldVelocity.unk4 + 0.5f * change.unk4 * D_800BE9A4) * D_800BE9A4;
    *(f32 *)(actor + 0x3C) += (oldVelocity.unk8 + 0.5f * change.unk8 * D_800BE9A4) * D_800BE9A4;
}

s32 func_1514C258(s32 arg0) {
    func_1514BF9C((u8 *)arg0);
    func_1514BE20((u8 *)arg0);
    return 1;
}

s32 func_1514C288(s32 arg0) {
    func_1514BF9C((u8 *)arg0);
    func_1514BF50((u8 *)arg0);
    return 1;
}

s32 func_1514C2B8(u8 *arg0) {
    *(arg0 + 0x72) = 0;
    *(arg0 + 0x71) = 0x24;
    *(s16 *) (arg0 + 0x1C) = *(s16 *) (arg0 + 0x164);
    *(u32 *) (arg0 + 0x58) |= 0x8000000;
    *(f32 *) (arg0 + 0x154) = *(f32 *) (arg0 + 0x160);
    return 1;
}

/* Dispatch radial samples until the selected callback stops the loop. */
void func_1514C2F0(f32 x, f32 y, f32 z, f32 radius, u8 start, s8 step, s16 count, u8 selector, s32 arg8, f32 arg9, s32 arg10, u8 arg11) {
    s16 i;
    u8 angle = start;
    f32 quarter;
    f32 sample;
    f32 pointZ;
    RadialCallback176A00 callback;

    i = 0;
    while (i < count) {
        quarter = func_151423D8((u8)(angle - 64));
        sample = func_151423D8(angle);
        pointZ = radius * sample + z;
        callback = D_8008AA00[selector];
        if (callback != 0) {
            if (!callback(1, i, x + radius * quarter, y, pointZ,
                          x, y, z, angle, start, radius, arg8, arg9, arg10, arg11)) {
                return;
            }
        }
        angle += step;
        i++;
    }
}

/* Dispatch evenly spaced points until the selected constructor stops the line. */
void func_1514C470(f32 x, f32 y, f32 z, f32 endX, f32 endY, f32 endZ,
                   f32 count, s32 selector, s32 arg8, f32 arg9, void *context, u8 arg11) {
    s16 index = 0;
    f32 pointY, pointZ;
    f32 stepX, stepY, stepZ, reciprocal;
    RadialCallback176A00 *entry = &D_8008AA00[(u8)selector];
    RadialCallback176A00 callback;

    if (count < 2.0f) {
        return;
    }
    pointY = y;
    if ((s32)count & 1) {
        reciprocal = 1.0f / (count - 1.0f);
        stepX = (endX - x) * reciprocal;
        stepY = (endY - y) * reciprocal;
        stepZ = (endZ - z) * reciprocal;
    } else {
        reciprocal = 1.0f / (count - 1.0f);
        stepX = (endX - x) * reciprocal;
        stepY = (endY - y) * reciprocal;
        stepZ = (endZ - z) * reciprocal;
    }
    endX = x;
    pointZ = z;
    do {
        callback = *entry;
        if (callback != 0) {
            if (!callback(0, index, endX, pointY, pointZ,
                          x, y, z, 0, 0, 0.0f, arg8, arg9, (s32)context, arg11)) {
                return;
            }
        }
        count -= 1.0f;
        index++;
        endX += stepX;
        pointY += stepY;
        pointZ += stepZ;
    } while (count > 0.0f);
}

/* Note 313: original ROM implementation, retained as assembly until C conversion. */
typedef s32 (*AngularCallback176A00)(s32, s16, f32, f32, f32, f32, f32, f32, s32, s32, f32, s32, f32, s32, u8);
s32 func_150ADA20(void);

/* Sample the inclusive arc in either order, passing the original start to the callback. */
void func_1514C678(f32 x, f32 y, f32 z, f32 radius, s16 start, s16 end,
                   s16 count, u8 selector, s32 extra, f32 scale, void *context, u8 channel) {
    s16 span, minimum, index;
    u8 angle;
    f32 quarter, sample, pointY, pointX, pointZ;
    AngularCallback176A00 callback;

    if (end < start) {
        span = start - end + 1;
        minimum = end;
    } else {
        span = end - start + 1;
        minimum = start;
    }
    index = 0;
    if (count > 0) {
        do {
            angle = (u32)func_150ADA20() % (u32)(s32)span + (s32)minimum;
            quarter = func_151423D8((u8)(angle - 64));
            sample = func_151423D8(angle);
            pointY = y;
            pointX = radius * quarter + x;
            pointZ = radius * sample + z;
            callback = (AngularCallback176A00)D_8008AA00[selector];
            if (callback != 0) {
                if (!callback(2, index, pointX, pointY, pointZ, x, y, z, angle,
                              start, radius, extra, scale, (s32)context, channel)) {
                    return;
                }
            }
            index++;
        } while (index < count);
    }
}

/* Sample random angles while retaining the constructor's full start-angle word. */
void func_1514C858(f32 x, f32 y, f32 z, f32 radius, s16 start,
                   s16 low, s16 high, s16 count, u8 selector, s32 arg9,
                   f32 arg10, s32 context, u8 channel) {
    s16 span, minimum, index;
    u8 angle;
    f32 initialQuarter, initialSample, quarter, sample, baseX, baseZ, pointX, pointZ;
    RadialCallback176A00 *entry;
    AngularCallback176A00 callback;

    initialQuarter = func_151423D8((u8)((s16)start - 64));
    initialSample = func_151423D8((u8)start);
    if ((s16)high < (s16)low) {
        span = (s16)((s16)low - (s16)high + 1);
        minimum = (s16)high;
    } else {
        span = (s16)((s16)high - (s16)low + 1);
        minimum = (s16)low;
    }
    index = 0;
    if ((s16)count > 0) {
        baseX = radius * initialQuarter;
        baseZ = radius * initialSample;
        entry = &D_8008AA00[(u8)selector];
        do {
            angle = (u32)func_150ADA20() % (u32)(s32)span + (s32)minimum;
            quarter = func_151423D8((u8)(angle - 64));
            sample = func_151423D8(angle);
            pointX = baseX * sample + x;
            pointZ = baseZ * sample + z;
            callback = (AngularCallback176A00)*entry;
            if (callback != 0) {
                if (!callback(3, index, pointX, y - radius * quarter, pointZ,
                              x, y, z, angle, (s16)start, radius,
                              arg9, arg10, context, (u8)channel)) {
                    return;
                }
            }
            index++;
        } while (index < (s16)count);
    }
}
