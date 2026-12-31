#include <ultra64.h>
#include "structs.h"

typedef struct {
    s32 flags;
    s16 lifetime;
    u8 kind;
    u8 pad7;
    s32 value8, valueC;
    u8 value10, value11, value12, value13, value14, value15;
    u8 pad16[2];
    s32 resource;
    u8 pad1C[12];
} EffectDescriptor108E90;
typedef struct { f32 x, y, z; u8 padC[8]; } EffectPosition108E90;
f32 func_150ADA68(void);
s32 func_150ADA20(void);
struct210 *func_1513C73C(s32, u8, u8, s32, f32, f32, f32, f32, f32, u8, u8, s32, u8, s32);


u8 *func_151491F4(s16, s8, s8, u8, u8, s32, u8, s32);
void func_1516972C(u8 *record);


/* Non-matching placeholders for the text-only asm slice asm/108E90.s. */

typedef struct { f32 x, y, z; } OrientedEffectPosition;
typedef struct {
    OrientedEffectPosition position;
    f32 fieldCBase, field10Range, field14Base, field18Range, speedBase, speedRange;
    s16 countBase, countRange, firstAngleBase, firstAngleRange;
    s16 secondAngleBase, secondAngleRange, byteBase, byteRange, shortBase, shortRange;
    u8 fixed38, fixed39, private3A[2];
    s32 argument3C, argument40, argument44, argument48, argument4C, argument50;
    u8 fixed54, fixed55, privateTail56[2];
} OrientedEffectInput;
extern f32 D_800A0C24, D_800A0C28, D_800A0C2C, D_800A0C30;
void func_15152F70(OrientedEffectInput *, u8);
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
} ShortEffectInput150DB9E0;
extern f32 D_800A0C00, D_800A0C04, D_800A0C08, D_800A0C0C;
extern f32 D_800A0C10, D_800A0C14, D_800A0C18, D_800A0C1C, D_800A0C20;
extern u8 D_80090514[];
u8 *func_15196438(struct127 *, s32, s32, s32);
void func_15153298(ShortEffectInput150DB9E0 *, u8, s32);

/* Start or advance the two-stage attached effect using the caller's byte channel. */
void func_150DB9E0(struct127 *actor, s32 transition, u8 channel) {
    OrientedEffectInput oriented;
    ShortEffectInput150DB9E0 shortInput;

    if (actor != NULL) {
        switch (transition) {
        case 0:
            func_15196438(actor, 1, channel & 0xFF, 0);
            oriented.position.x = D_800A0C00;
            oriented.position.y = D_800A0C04;
            oriented.position.z = D_800A0C08;
            oriented.speedBase = 9.0f;
            oriented.speedRange = 8.0f;
            oriented.countBase = 8;
            oriented.countRange = 8;
            oriented.firstAngleBase = -75;
            oriented.secondAngleBase = -38;
            oriented.field14Base = D_800A0C0C;
            oriented.field18Range = 0.0f;
            oriented.firstAngleRange = 22;
            oriented.secondAngleRange = 35;
            oriented.byteBase = 3;
            oriented.byteRange = 2;
            oriented.shortBase = 41;
            oriented.shortRange = 0;
            oriented.fieldCBase = 3.0f;
            oriented.field10Range = 3.0f;
            oriented.fixed38 = 10;
            oriented.fixed39 = 40;
            oriented.argument3C = 1;
            oriented.argument40 = 0;
            oriented.argument44 = 0;
            oriented.argument48 = 0;
            oriented.argument4C = 0;
            oriented.argument50 = 0;
            oriented.fixed54 = 255;
            oriented.fixed55 = 255;
            func_15152F70(&oriented, channel);
            func_151491F4(30, -1, 0, 1, 0, 0, channel, 0);
            shortInput.x = D_800A0C10;
            shortInput.y = D_800A0C14;
            shortInput.z = D_800A0C18;
            shortInput.countBase = 6;
            shortInput.countRange = 3;
            shortInput.firstAngleBase = -74;
            shortInput.secondAngleBase = -38;
            shortInput.firstAngleRange = 21;
            shortInput.secondAngleRange = 35;
            shortInput.speedBase = D_800A0C1C;
            shortInput.speedRange = D_800A0C20;
            shortInput.magnitudeBase = 14;
            shortInput.magnitudeRange = 14;
            shortInput.field22Base = -61;
            shortInput.field22Range = 28;
            shortInput.fixed1F = -1;
            shortInput.fixed34 = 18;
            shortInput.field2ABase = 6;
            shortInput.field2ARange = 6;
            shortInput.fixed0E = 0;
            shortInput.field24Base = 174;
            shortInput.field24Range = 115;
            shortInput.field26Base = 115;
            shortInput.field26Range = 135;
            shortInput.owner = (s32)D_80090514;
            shortInput.color = 255;
            shortInput.alpha = 255;
            func_15153298(&shortInput, channel, 1);
            break;
        case 1:
            func_15196438(actor, 2, channel & 0xFF, 0);
            break;
        }
    }
}


/* Submit the original oriented-effect descriptor with the owner's byte mode. */
void func_150DBC60(struct260 *owner) {
    OrientedEffectInput input;
    input.position.x = D_800A0C24;
    input.position.y = D_800A0C28;
    input.position.z = D_800A0C2C;
    input.speedBase = 7.0f;
    input.speedRange = 5.0f;
    input.field14Base = D_800A0C30;
    input.field18Range = 0.0f;
    input.countBase = 1;
    input.countRange = 2;
    input.firstAngleBase = -75;
    input.secondAngleBase = -38;
    input.firstAngleRange = 22;
    input.secondAngleRange = 35;
    input.byteBase = 3;
    input.byteRange = 2;
    input.shortBase = 41;
    input.shortRange = 0;
    input.fieldCBase = 2.0f;
    input.field10Range = 2.0f;
    input.fixed38 = 10;
    input.fixed39 = 40;
    input.argument3C = 1;
    input.argument40 = 0;
    input.argument44 = 0;
    input.argument48 = 0;
    input.argument4C = 0;
    input.argument50 = 0;
    input.fixed54 = 255;
    input.fixed55 = 255;
    func_15152F70(&input, ((u8 *)owner)[0x0C]);
}

typedef struct {
    f32 x, y, z;
    s16 lifetime;
    u16 flags;
    s32 type;
    u8 reserved14, capacity, reserved16[6];
} EffectRequestDBD70;

typedef struct {
    f32 amplitudeX;
    u8 phaseX, pad05;
    s16 phaseRangeX;
    f32 amplitudeZ;
    u8 phaseZ, pad0D;
    s16 phaseRangeZ;
    f32 originX, originZ, accelerationY, pointRate, pointCredit, height;
    u8 intensity, pointAlpha, pad2A[2];
    f32 baseWidth, widthAmplitude;
    u8 widthPhase, pad35;
    s16 widthPhaseRange;
    f32 initialVelocityY;
    u8 textureStep, pad3D;
    s16 textureRange;
    u8 texturePhase, textureIndex, renderModes, pad43;
    s32 options[7];
    u8 variant, pad61[3];
    f32 particleRate, particleCredit, particleRadius;
    s16 elevationBase, elevationRange;
    f32 speedBase, speedRange;
    s16 particleScale, sizeBase;
    f32 sizeRange;
    s16 variationBase, variationRange, durationBase, pad8A;
    f32 durationRange;
    void *resource90;
    s32 field94;
    s8 field98;
    u8 pad99[3];
    f32 impactRate, impactCredit, impactRadius;
    s16 impactAngle, impactAngleRange;
    f32 impactSpeed, impactSpeedRange, impactTime, impactTimeRange, impactScale, impactScaleRange;
    s16 impactDuration, impactSelector, impactSelectorRange;
    u8 fieldCA, padCB;
    f32 sprayRate, sprayCredit, sprayRadius;
    s16 sprayAngle, sprayAngleRange;
    f32 spraySpeed, spraySpeedRange;
    s16 sprayScale, spraySize, spraySizeRange, sprayVariation, sprayVariationRange, sprayDuration;
    f32 sprayDurationRange;
    void *resourceF4;
    s32 fieldF8;
    s8 fieldFC;
    u8 padFD[3];
    f32 surfaceY, surfaceRate, surfaceCredit, surfaceSize, surfaceSizeRange;
    u8 soundTimer, pad115;
    s16 field116, field118, pad11A;
} EffectPayloadDBD70;

extern u8 D_800903C8[], D_80090414[];
u8 *func_15083E90(u8);
u8 *func_15147A80(void *, s32, s32, s32, s32, s32, s32, s32, void *, u8, s32);
void *memcpy(void *, const void *, u32);

/* Select the effect origin and both resource blocks before allocating the actor. */
u8 *func_150DBD70(u8 selector) {
    EffectRequestDBD70 request;
    EffectPayloadDBD70 payload;
    u8 *created;
    u8 *resource;

    /* Retail copies the full records, including untouched padding. */
    payload.pointCredit = 0.0f;
    payload.texturePhase = 0;
    request.flags = 0;
    payload.widthPhase = 0;
    switch (selector) {
    case 0:
    case 5:
        switch (selector) {
        case 0:
            request.x = 5.0f;
            request.y = 115.0f;
            request.z = -1938.0f;
            payload.height = 40.4f;
            break;
        case 5:
            request.x = -693.79346f;
            request.y = 205.64001f;
            request.z = -1944.8138f;
            payload.height = 90.0f;
            break;
        }
        request.capacity = 25;
        request.lifetime = 133;
        payload.field118 = 120;
        payload.originX = request.x;
        payload.originZ = request.z;
        payload.accelerationY = -1.6f;
        payload.pointRate = 1.67f;
        payload.intensity = 255;
        payload.pointAlpha = 255;
        payload.baseWidth = 14.0f;
        payload.widthAmplitude = 4.0f;
        payload.widthPhaseRange = 12;
        payload.initialVelocityY = 0.0f;
        payload.textureStep = 2;
        payload.textureRange = 2;
        payload.amplitudeX = 6.0f;
        payload.phaseX = 0;
        payload.phaseRangeX = 10;
        payload.amplitudeZ = 3.6f;
        payload.phaseZ = 0;
        payload.phaseRangeZ = 5;
        request.flags = 1;
        payload.textureIndex = 24;
        payload.renderModes = 81;
        payload.options[0] = 8;
        payload.options[1] = 0;
        payload.options[2] = 0;
        payload.options[3] = 0;
        payload.options[4] = 0;
        payload.options[5] = 5;
        payload.options[6] = 0;
        payload.variant = 1;
        payload.particleRate = 0.0f;
        payload.particleCredit = 0.0f;
        payload.particleRadius = 45.19f;
        payload.elevationBase = 63;
        payload.elevationRange = 0;
        payload.speedBase = 40.0f;
        payload.speedRange = 25.0f;
        payload.particleScale = 56;
        payload.sizeBase = -128;
        payload.sizeRange = -185.0f;
        payload.variationBase = 8;
        payload.variationRange = 10;
        payload.durationBase = 385;
        payload.durationRange = 385.0f;
        payload.resource90 = D_800903C8;
        payload.field94 = 0;
        payload.field98 = -1;
        payload.impactRate = 0.225f;
        payload.impactCredit = 0.0f;
        payload.impactRadius = 25.0f;
        payload.impactAngle = -63;
        payload.impactAngleRange = 43;
        payload.impactSpeed = 5.95f;
        payload.impactSpeedRange = 5.63f;
        payload.impactTime = 5.0f;
        payload.impactTimeRange = 6.0f;
        payload.impactScale = 1.1f;
        payload.impactScaleRange = 0.42f;
        payload.impactDuration = 86;
        payload.impactSelector = 3;
        payload.impactSelectorRange = 3;
        payload.fieldCA = 12;
        payload.sprayRate = 1.48f;
        payload.sprayCredit = 0.0f;
        payload.sprayRadius = 17.19f;
        payload.sprayAngle = -62;
        payload.sprayAngleRange = 7;
        payload.spraySpeed = 270.0f;
        payload.spraySpeedRange = 154.0f;
        payload.sprayScale = 56;
        payload.spraySize = -57;
        payload.spraySizeRange = 21;
        payload.sprayVariation = 7;
        payload.sprayVariationRange = 3;
        payload.sprayDuration = 309;
        payload.sprayDurationRange = 173.0f;
        payload.resourceF4 = D_800903C8;
        payload.fieldF8 = 0;
        payload.fieldFC = -1;
        payload.surfaceY = 60.0f;
        payload.surfaceRate = 0.0f;
        payload.surfaceCredit = 0.0f;
        payload.surfaceSize = 100.0f;
        payload.surfaceSizeRange = 100.0f;
        break;
    case 1:
    case 2:
    case 3:
    case 4:
        /* The central group uses the resource state to select its height. */
        resource = func_15083E90(6);
        if (resource == NULL) {
            return NULL;
        }
        if (*(u16 *)(resource + 0x84) == 6) {
            payload.height = 498.0f;
        } else {
            payload.height = -37.0f;
        }
        request.y = 736.0f;
        switch (selector) {
        case 1:
            request.x = 650.0f;
            request.z = -650.0f;
            break;
        case 2:
            request.x = -650.0f;
            request.z = -650.0f;
            break;
        case 3:
            request.z = 650.0f;
            request.x = -650.0f;
            break;
        case 4:
            request.x = 650.0f;
            request.z = 650.0f;
            break;
        }
        request.capacity = 30;
        request.lifetime = 160;
        payload.field118 = 110;
        payload.originX = request.x;
        payload.originZ = request.z;
        payload.accelerationY = -2.0f;
        payload.pointRate = 1.26f;
        payload.intensity = 255;
        payload.pointAlpha = 255;
        payload.baseWidth = 132.0f;
        payload.widthAmplitude = 17.6f;
        payload.widthPhaseRange = 12;
        payload.initialVelocityY = -9.1f;
        payload.textureStep = 1;
        payload.textureRange = 3;
        payload.amplitudeX = 22.0f;
        payload.phaseX = 0;
        payload.phaseRangeX = 6;
        payload.amplitudeZ = 22.0f;
        payload.phaseZ = 0;
        payload.phaseRangeZ = 6;
        request.flags |= 1;
        payload.textureIndex = 25;
        payload.renderModes = 81;
        payload.options[0] = 8;
        payload.options[1] = 0;
        payload.options[2] = 6;
        payload.options[3] = 0;
        payload.options[4] = 0;
        payload.options[5] = 0;
        payload.options[6] = 0;
        payload.variant = 2;
        payload.particleRate = 0.32f;
        payload.particleCredit = 0.0f;
        payload.particleRadius = 114.9f;
        payload.elevationBase = 36;
        payload.elevationRange = 26;
        payload.speedBase = 1039.0f;
        payload.speedRange = 769.0f;
        payload.particleScale = 600;
        payload.sizeBase = -72;
        payload.sizeRange = -51.0f;
        payload.variationBase = 6;
        payload.variationRange = 3;
        payload.durationBase = 1300;
        payload.durationRange = 500.0f;
        payload.resource90 = D_80090414;
        payload.field94 = 171;
        payload.field98 = 12;
        payload.impactRate = 0.31f;
        payload.impactCredit = 0.0f;
        payload.impactRadius = 139.53f;
        payload.impactAngle = -58;
        payload.impactAngleRange = 11;
        payload.impactSpeed = 18.8f;
        payload.impactSpeedRange = 25.0f;
        payload.impactTime = 15.0f;
        payload.impactTimeRange = 12.0f;
        payload.impactScale = 2.75f;
        payload.impactScaleRange = 1.19f;
        payload.impactDuration = 70;
        payload.impactSelector = 4;
        payload.impactSelectorRange = 2;
        payload.fieldCA = 9;
        payload.sprayRate = 0.72f;
        payload.sprayCredit = 0.0f;
        payload.sprayRadius = 131.0f;
        payload.sprayAngle = -56;
        payload.sprayAngleRange = 10;
        payload.spraySpeed = 2366.0f;
        payload.spraySpeedRange = 1231.0f;
        payload.sprayScale = 600;
        payload.spraySize = -223;
        payload.spraySizeRange = 64;
        payload.sprayVariation = 6;
        payload.sprayVariationRange = 4;
        payload.sprayDuration = 1300;
        payload.sprayDurationRange = 500.0f;
        payload.resourceF4 = D_80090414;
        payload.fieldF8 = 171;
        payload.fieldFC = 12;
        payload.surfaceY = 3.0f;
        payload.surfaceRate = 0.078f;
        payload.surfaceCredit = 0.0f;
        payload.surfaceSize = 100.0f;
        payload.surfaceSizeRange = 100.0f;
        break;
    default:
        return NULL;
    }
    request.type = 5;
    payload.field116 = 440;
    created = func_15147A80(&request, 288, 24, 4, 4, 4, 0, 0, NULL, 255, 1);
    if (created != NULL) {
        memcpy(*(void **)(created + 0x98), &payload, 284);
    }
    return created;
}

typedef struct {
    f32 x, y, z, velocityY, width;
    s16 alpha;
    u8 texture, pad17;
} EffectPointDCEA0;

typedef struct {
    u8 pad00, owner, pad02[10], channel, pad0D[3];
    f32 x, y, z;
    u8 pad1C[2];
    u16 flags;
    u8 pad20[5], capacity, pad26[6];
    s8 count, tail, head;
    u8 pad2F, emitting, pad31[0x23];
    OrientedEffectPosition anchor;
    u8 pad60[0x34];
    EffectPointDCEA0 *points;
    EffectPayloadDBD70 *payload;
} EffectActorDCEA0;

typedef struct {
    void *resource;
    u8 pad04[8];
    s16 zero, index, x, y, z, vx, vz;
    u8 pad1A[2], red, green, blue;
    s8 marker;
    s16 vy, size, lifetime, initialLifetime, scale;
    u8 variation, pad2B, r, g, b, a, dr, dg, db, pad33;
    s16 kind, pad36;
} EffectParticleDCEA0;

extern s32 D_800BE9E4;
extern f32 D_800BE9A4, D_800A0CF4;
f32 func_151423D8(u8);
u8 *func_15167D84(void *, s32, s32, s8, u8, s32);

extern f32 D_800A0CF0;
u8 *func_151DA6F8(void *, void *, f32, s16, u8, f32, s32, u8, f32, f32, u8, u8, s32, s16, s16, s32, u8, s32);
struct210 *func_1513C5B0(s32, s32, u8, u8, f32, f32, f32, f32, f32, u8, u8, s32, u8, s32);
u16 func_10010F30(s32, u16, u8, s16, u8);

/* Integrate newest to oldest. The first point below the surface becomes the new tail. */
s32 func_150DC558(EffectActorDCEA0 *actor) {
    EffectPayloadDBD70 *p = actor->payload;
    EffectPointDCEA0 *points;
    EffectPointDCEA0 *point;
    OrientedEffectPosition pos, vel;
    f32 speed, sinA, cosA, sinB, cosB, distance, radius;
    f32 speed2, sinA2;
    EffectParticleDCEA0 particle;
    f32 cosA2, sinB2, cosB2, distance2, radius2;
    u8 angle, available, active;
    f32 size;
    u8 bearing, elevation, elevation2;
    s32 timer;
    EffectDescriptor108E90 desc;
    EffectDescriptor108E90 *request = &desc;
    s32 index;

    points = actor->points;
    index = actor->head;
    while (index != actor->tail) {
        if (--index < 0) {
            index = actor->capacity - 1;
        }
        point = (EffectPointDCEA0 *)((u8 *)points + index * 24);
        point->velocityY += p->accelerationY * D_800BE9A4;
        point->y += point->velocityY * D_800BE9A4;
        if (point->y < p->height) {
            p->impactCredit += p->impactRate;
            while (p->impactCredit > 1.0f) {
                speed = func_150ADA68() * p->impactSpeedRange + p->impactSpeed;
                angle = func_150ADA20();
                sinA = func_151423D8(angle);
                cosA = func_151423D8(angle - 64);
                elevation = (u32)func_150ADA20() % (p->impactAngleRange + 1) + p->impactAngle;
                sinB = func_151423D8(elevation);
                cosB = func_151423D8(elevation - 64);
                distance = func_150ADA68() * p->impactRadius;
                pos.x = point->x + distance * cosA;
                pos.y = p->height;
                pos.z = point->z + distance * sinA;
                radius = speed * sinB;
                vel.x = radius * cosA;
                vel.y = -speed * cosB;
                vel.z = radius * sinA;
                /* IDO draws scale, time, then selector in argument order. */
                func_151DA6F8(&pos, &vel, func_150ADA68() * p->impactScaleRange + p->impactScale, p->impactDuration,
                    p->textureIndex == 24 ? 125 : 255, func_150ADA68() * p->impactTimeRange + p->impactTime,
                    (u32)func_150ADA20() % (p->impactSelectorRange + 1) + p->impactSelector,
                    1, D_800A0CF0, D_800A0CF0, 1, p->textureIndex == 24 ? 7 : 2, 0, 16, 15, 0, actor->channel, actor->owner);
                p->impactCredit -= 1.0f;
            }
            p->sprayCredit += p->sprayRate;
            if (p->sprayCredit > 1.0f) {
                particle.red = 0;
                particle.blue = 0;
                particle.green = 0;
                particle.r = 255;
                particle.g = 255;
                particle.b = 255;
                particle.dr = 0;
                particle.dg = 0;
                particle.db = 0;
                particle.a = 255;
                particle.marker = p->fieldFC;
                particle.kind = 18;
                particle.zero = 0;
                particle.index = p->fieldF8;
                particle.resource = p->resourceF4;
                particle.y = p->height;
                particle.scale = p->sprayScale;
                available = 1;
                do {
                    speed2 = func_150ADA68() * p->spraySpeedRange + p->spraySpeed;
                    bearing = func_150ADA20();
                    sinA2 = func_151423D8(bearing);
                    cosA2 = func_151423D8(bearing - 64);
                    elevation2 = (u32)func_150ADA20() % (p->sprayAngleRange + 1) + p->sprayAngle;
                    sinB2 = func_151423D8(elevation2);
                    cosB2 = func_151423D8(elevation2 - 64);
                    distance2 = func_150ADA68() * p->sprayRadius;
                    particle.x = point->x + distance2 * cosA2;
                    particle.z = point->z + distance2 * sinA2;
                    radius2 = speed2 * sinB2;
                    particle.vx = radius2 * cosA2;
                    particle.vy = -speed2 * cosB2;
                    particle.vz = radius2 * sinA2;
                    particle.size = (u32)func_150ADA20() % (p->spraySizeRange + 1) + p->spraySize;
                    particle.variation = (u32)func_150ADA20() % (p->sprayVariationRange + 1) + p->sprayVariation;
                    particle.lifetime = particle.initialLifetime = func_150ADA68() * p->sprayDurationRange + p->sprayDuration;
                    if (func_15167D84(&particle, 0, 0, -1, actor->channel, actor->owner) == NULL) {
                        available = 0;
                    }
                    p->sprayCredit -= 1.0f;
                } while (p->sprayCredit > 1.0f && available);
                while (p->sprayCredit > 1.0f) {
                    p->sprayCredit -= 1.0f;
                }
            }
            p->surfaceCredit += p->surfaceRate;
            if (p->surfaceCredit > 1.0f) {
                active = 1;
                request->value8 = 0;
                request->valueC = 0;
                request->flags = 1;
                request->lifetime = 100;
                request->value10 = 255;
                request->value11 = 255;
                request->value12 = 0;
                request->value13 = 0;
                request->value14 = 0;
                request->value15 = 255;
                request->resource = 0x30001;
                do {
                    size = func_150ADA68() * p->surfaceSizeRange + p->surfaceSize;
                    switch (func_150ADA20() & 1) {
                        case 0: request->kind = 29; break;
                        case 1: request->kind = 30; break;
                    }
                    /* IDO draws the phase before both single-bit variations. */
                    if (func_1513C5B0((s32)request, 0, 5, 0, point->x, p->surfaceY, point->z,
                            size, size, func_150ADA20() & 255, (func_150ADA20() & 1) + (func_150ADA20() & 1), 0, 255, 0) == NULL) {
                        active = 0;
                    }
                    p->surfaceCredit -= 1.0f;
                } while (p->surfaceCredit > 1.0f && active);
                while (p->surfaceCredit > 1.0f) {
                    p->surfaceCredit -= 1.0f;
                }
            }
            while (index != actor->tail) {
                if (++actor->tail == actor->capacity) {
                    actor->tail = 0;
                }
                actor->count--;
            }
            points[actor->tail].y = p->height;
        }
    }
    index = actor->tail;
    points[index].alpha = 0;
    if (++index == actor->capacity) {
        index = 0;
    }
    point = (EffectPointDCEA0 *)((u8 *)points + index * 24);
    point->alpha = 63;
    if (++index == actor->capacity) {
        index = 0;
    }
    point = (EffectPointDCEA0 *)((u8 *)points + index * 24);
    point->alpha = 127;
    if (++index == actor->capacity) {
        index = 0;
    }
    point = (EffectPointDCEA0 *)((u8 *)points + index * 24);
    point->alpha = 190;
    if (p->field116 != 0) {
        timer = p->soundTimer;
        timer -= D_800BE9E4;
        if (timer <= 0) {
            func_10010F30((u32)func_150ADA20() % 10 + p->field116, 32767, 64, 0, 0);
            timer = func_150ADA20() & 12;
        }
        p->soundTimer = timer;
    }
    if (actor->count > 0) {
        actor->anchor = *(OrientedEffectPosition *)((u8 *)points + actor->tail * 24);
    } else {
        actor->anchor.z = actor->anchor.y = actor->anchor.x = 0.0f;
    }
    return 1;
}

/* Interpolate the emitter path, append points and fade the newest edge at expiry. */
s32 func_150DCEA0(EffectActorDCEA0 *actor) {
    EffectPayloadDBD70 *p = actor->payload;
    EffectPointDCEA0 *points = actor->points;
    f32 inverse, elapsed;
    /* Keep the frame interval in its original stack slot across particle calls. */
    volatile f32 interval;
    f32 dx, dz, x, z;
    f32 speed, sinA, cosA;
    EffectParticleDCEA0 particle;
    f32 sinB, cosB;
    u8 elevation;
    u8 angle, available;
    s32 index;
    f32 delta, radius;
    f32 stepX, stepZ;

    p->phaseX += ((u32)func_150ADA20() % (p->phaseRangeX + 1)) * D_800BE9E4;
    p->phaseZ += ((u32)func_150ADA20() % (p->phaseRangeZ + 1)) * D_800BE9E4;
    p->pointCredit += p->pointRate * D_800BE9A4;
    if (p->pointCredit > D_800A0CF4) {
        /* This scope keeps IDO's frame delta load after the reciprocal. */
        {
            extern f32 D_800BE9A4;
            inverse = 1.0f / p->pointCredit;
            delta = D_800BE9A4;
        }
        interval = delta * inverse;
        elapsed = delta;
        x = p->originX;
        z = p->originZ;
        dx = func_151423D8(p->phaseX - 64) * p->amplitudeX + actor->x - p->originX;
        dz = func_151423D8(p->phaseZ - 64) * p->amplitudeZ + actor->z - p->originZ;
        stepX = dx * inverse;
        stepZ = dz * inverse;
        while (p->pointCredit > 1.0f) {
            p->particleCredit += p->particleRate;
            if (p->particleCredit > 1.0f) {
                particle.red = 0;
                particle.blue = 0;
                particle.green = 0;
                particle.r = 255;
                particle.g = 255;
                particle.b = 255;
                particle.dr = 0;
                particle.dg = 0;
                particle.db = 0;
                particle.a = 255;
                particle.marker = p->field98;
                particle.kind = 18;
                particle.zero = 0;
                particle.index = p->field94;
                particle.resource = p->resource90;
                particle.y = actor->y;
                particle.scale = p->particleScale;
                available = 1;
                do {
                    speed = func_150ADA68() * p->speedRange + p->speedBase;
                    angle = func_150ADA20();
                    sinA = func_151423D8(angle);
                    cosA = func_151423D8(angle - 64);
                    elevation = (u32)func_150ADA20() % (p->elevationRange + 1) + p->elevationBase;
                    sinB = func_151423D8(elevation);
                    cosB = func_151423D8(elevation - 64);
                    particle.x = actor->x + p->particleRadius * cosA;
                    particle.z = actor->z + p->particleRadius * sinA;
                    radius = speed * sinB;
                    particle.vx = radius * cosA;
                    particle.vy = -speed * cosB;
                    particle.vz = radius * sinA;
                    particle.size = func_150ADA68() * p->sizeRange + p->sizeBase;
                    particle.variation = (u32)func_150ADA20() % (p->variationRange + 1) + p->variationBase;
                    particle.lifetime = particle.initialLifetime = func_150ADA68() * p->durationRange + p->durationBase;
                    if (func_15167D84(&particle, 0, 0, -1, actor->channel, actor->owner) == NULL) {
                        available = 0;
                    }
                    p->particleCredit -= 1.0f;
                } while (p->particleCredit > 1.0f && available);
                /* Discard the remaining whole emissions after allocation failure. */
                while (p->particleCredit > 1.0f) {
                    p->particleCredit -= 1.0f;
                }
            }

            points[actor->head].x = x;
            points[actor->head].y = actor->y;
            points[actor->head].z = z;
            points[actor->head].velocityY = p->initialVelocityY;
            p->widthPhase += (u32)func_150ADA20() % (p->widthPhaseRange + 1);
            points[actor->head].width = func_151423D8(p->widthPhase - 64) * p->widthAmplitude + p->baseWidth;
            points[actor->head].alpha = p->pointAlpha;
            points[actor->head].texture = p->texturePhase;
            p->texturePhase += p->textureStep + (u32)func_150ADA20() % (p->textureRange + 1);
            points[actor->head].velocityY += p->accelerationY * elapsed;
            points[actor->head].y += points[actor->head].velocityY * elapsed;
            if (++actor->head == actor->capacity) {
                actor->head = 0;
            }
            actor->count++;
            if (actor->head == actor->tail) {
                if (++actor->tail == actor->capacity) {
                    actor->tail = 0;
                }
                actor->count--;
            }
            x += stepX;
            z += stepZ;
            elapsed -= interval;
            p->pointCredit -= 1.0f;
        }
        p->originX = x;
        p->originZ = z;
    }
    p->field118 -= D_800BE9E4;
    if (p->field118 < 0) {
        index = actor->head - 1;
        if (index < 0) {
            index = actor->capacity - 1;
        }
        points[index].alpha = 0;
        index--;
        if (index < 0) {
            index = actor->capacity - 1;
        }
        points[index].alpha = 63;
        index--;
        if (index < 0) {
            index = actor->capacity - 1;
        }
        points[index].alpha = 127;
        index--;
        if (index < 0) {
            index = actor->capacity - 1;
        }
        points[index].alpha = 190;
        actor->emitting = 0;
        actor->flags &= ~2;
    }
    return 1;
}

typedef struct {
    OrientedEffectPosition pos;
    f32 velocityY, width;
    s16 alpha;
    u8 texture, pad;
} TrailPoint;
typedef struct { u8 pad[6]; u16 width; u32 tail; } RibbonTexture;
extern RibbonTexture D_80090B60[];
extern u32 D_800A4AC8[][2], D_800D2C9C;
extern f32 D_800DD1D8[], D_800DD1E8[];
void func_151D5D60(void *, s16, s32, Vtx **, u8 *);
Gfx *func_15142E24(Gfx *, RibbonTexture *, s32, s32, s32, s32, s32, u8, u8 *, u8 *, s32);
Gfx *func_15142B7C(Gfx *, u32, u32);
Gfx *func_15142C10(Gfx *, s32, s32, s32, s32, u8 *);
Gfx *func_1513F4E4(Gfx *, u8, u8 *);
Gfx *func_15142FBC(Gfx *, u32, u32, u8 *);

/* Walk the trail backwards, reusing the last vertex pair until the texture wraps. */
Gfx *func_150DD640(EffectActorDCEA0 *actor, Gfx *dl, s16 view) {
    Vtx *cursor;
    s32 pad; /* Keep the two position copies at the retail stack offsets. */
    OrientedEffectPosition next, start;
    s32 index, previous;
    TrailPoint *points;
    u8 axis[2]; /* Texture coordinates along and across the strip. */
    u8 phase, oldPhase;
    u8 sync, blend, material;
    EffectPayloadDBD70 *p;
    f32 sine, cosine;

    if (actor->count >= 2) {
        func_151D5D60((u8 *)actor + 0x84, view, sizeof(Vtx) * (actor->capacity * 2 + 10), &cursor, NULL);
        if (cursor != NULL) {
            p = actor->payload;
            points = (TrailPoint *)actor->points;
            sync = 1;
            blend = p->renderModes & 15;
            material = (p->renderModes & 0xF0) >> 4;
            sine = D_800DD1D8[view];
            cosine = D_800DD1E8[view];
            if (p->variant == 2) {
                axis[0] = 1;
                axis[1] = 0;
            } else {
                axis[0] = 0;
                axis[1] = 1;
            }
            dl = func_15142E24(dl, &D_80090B60[p->textureIndex], 0, 0, 0, 0, p->textureIndex, 0, NULL, &sync, 3);
            dl = func_15142C10(dl, p->intensity, p->intensity, p->intensity, 255, &sync);
            dl = func_1513F4E4(dl, material, &sync);
            dl = func_15142B7C(dl, 1, 0x160600);
            dl = func_15142FBC(dl, D_800D2C9C | 0x80000 | 0x2CA0, D_800A4AC8[blend][0] | D_800A4AC8[blend][1], &sync);
            if (actor->flags & 2) {
                index = actor->head - 1;
                if (index < 0) index = actor->capacity - 1;
#ifdef __GNUC__
                start.x = actor->x;
                start.y = actor->y;
                start.z = actor->z;
#else
                start = *(OrientedEffectPosition *)&actor->x;
#endif
                next = points[index].pos;
                oldPhase = phase = points[index].texture;
#ifdef __GNUC__
                /* Retail reads a stale stack index here. Use the newest point on native builds. */
                previous = index;
#endif
            } else {
                previous = actor->head - 1;
                if ((previous < 0) != 0) previous = actor->capacity - 1;
                index = previous - 1;
                if (index < 0) index = actor->capacity - 1;
                start = points[previous].pos;

                next = points[index].pos;
                oldPhase = points[previous].texture;
                phase = points[index].texture;
            }
            cursor->v.ob[0] = start.x + points[index].width * cosine;
            cursor->v.ob[1] = start.y;
            cursor->v.ob[2] = start.z - points[index].width * sine;
            if (axis[0]) {
                cursor->v.tc[axis[0]] = oldPhase << 6;
            } else {
                cursor->v.tc[axis[0]] = oldPhase << 6;
            }
            cursor->v.tc[axis[1]] = 0;
            cursor->v.cn[0] = 255;
            cursor->v.cn[1] = 255;
            cursor->v.cn[2] = 255;
            cursor->v.cn[3] = points[previous].alpha;
            cursor->v.flag = 0;
            cursor++;
            cursor->v.ob[0] = start.x - points[index].width * cosine;
            cursor->v.ob[1] = start.y;
            cursor->v.ob[2] = start.z + points[index].width * sine;
            if (axis[0]) {
                cursor->v.tc[axis[0]] = oldPhase << 6;
            } else {
                cursor->v.tc[axis[0]] = oldPhase << 6;
            }
            if (axis[1]) {
                cursor->v.tc[axis[1]] = (D_80090B60[p->textureIndex].width - 1) << 6;
            } else {
                cursor->v.tc[axis[1]] = (D_80090B60[p->textureIndex].width - 1) << 6;
            }
            cursor->v.cn[0] = 255;
            cursor->v.cn[1] = 255;
            cursor->v.cn[2] = 255;
            cursor->v.cn[3] = points[previous].alpha;
            cursor->v.flag = 0;
            cursor++;

            do {
                cursor->v.ob[0] = next.x + points[index].width * cosine;
                cursor->v.ob[1] = next.y;
                cursor->v.ob[2] = next.z - points[index].width * sine;
                if (axis[0]) {
                    cursor->v.tc[axis[0]] = phase << 6;
                } else {
                    cursor->v.tc[axis[0]] = phase << 6;
                }
                cursor->v.cn[0] = 255;
                cursor->v.tc[axis[1]] = 0;
                cursor->v.cn[1] = 255;
                cursor->v.cn[2] = 255;
                cursor->v.cn[3] = points[index].alpha;
                cursor->v.flag = 0;
                cursor++;
                cursor->v.ob[0] = next.x - points[index].width * cosine;
                cursor->v.ob[1] = next.y;
                cursor->v.ob[2] = next.z + points[index].width * sine;
                if (axis[0]) {
                    cursor->v.tc[axis[0]] = phase << 6;
                } else {
                    cursor->v.tc[axis[0]] = phase << 6;
                }
                if (axis[1]) {
                    cursor->v.tc[axis[1]] = (D_80090B60[p->textureIndex].width - 1) << 6;
                } else {
                    cursor->v.tc[axis[1]] = (D_80090B60[p->textureIndex].width - 1) << 6;
                }
                cursor->v.cn[0] = 255;
                cursor->v.cn[1] = 255;
                cursor->v.cn[2] = 255;
                cursor->v.cn[3] = points[index].alpha;
                cursor->v.flag = 0;
                cursor++;
                gSPVertex(dl++, cursor - 4, 4, 0);
                gSP1Triangle(dl++, 0, 1, 2, 0);
                gSP1Triangle(dl++, 1, 3, 2, 0);
                /* Duplicate the seam before moving the old edge back one texture period. */
                if (oldPhase < phase) {
                    memcpy(cursor, cursor - 2, 32);
                    cursor[-2].v.tc[axis[0]] -= 16384;
                    cursor++;
                    cursor[-2].v.tc[axis[0]] -= 16384;
                    cursor++;
                }
                oldPhase = phase;
                previous = index;
                index--;

                if (index < 0) {
                    index = actor->capacity - 1;
                }
                start = points[previous].pos;
                next = points[index].pos;
                phase = points[index].texture;
            } while (previous != actor->tail);
        }
    }
    return dl;
}

/* Create a short-lived record, then select its byte mode from the owner's subtype. */
void func_150DDED0(u8 *owner) {
    u8 *record;

    record = func_151491F4(100, 2, -1, 1, 0, 1, 255, 0);
    if (record != NULL) {
        switch (owner[0x72]) {
            case 0xFB: record[0x28] = 1; break;
            case 0xFC: record[0x28] = 2; break;
            case 0xFD: record[0x28] = 4; break;
            case 0xFE: record[0x28] = 3; break;
            default: func_1516972C(record); break;
        }
    }
}

void func_150DDF88(u8 *arg0) {
    func_150DBD70(*(u8 *)(arg0 + 0x28));
}

/* Build and submit an effect for the selected actor position. */
s32 func_150DDFAC(u8 *actor, f32 previousX, f32 previousY, f32 previousZ, f32 height, void *parameter) {
    u8 *payload = *(u8 **)(actor + 0x98);
    EffectPosition108E90 *positions = *(EffectPosition108E90 **)(actor + 0x94);
    EffectDescriptor108E90 descriptor;
    f32 range = func_150ADA68() * 70.0f + 10.0f;
    s32 third, second, first;

    payload[0x20] = 4;
    switch (func_150ADA20() & 1) {
        case 0: descriptor.kind = 29; break;
        case 1: descriptor.kind = 30; break;
    }
    descriptor.value8 = 0;
    descriptor.valueC = 0;
    descriptor.flags = 17;
    descriptor.lifetime = 100;
    descriptor.value10 = 255;
    descriptor.value11 = 255;
    descriptor.value12 = 0;
    descriptor.value13 = 0;
    descriptor.value14 = 0;
    descriptor.value15 = 255;
    descriptor.resource = 0x30002;
    first = func_150ADA20();
    second = func_150ADA20();
    third = func_150ADA20();
    func_1513C73C((s32)&descriptor, 5, 0, (s32)parameter,
                 positions[*(s8 *)(actor + 0x2D)].x, height,
                 positions[*(s8 *)(actor + 0x2D)].z, range, range,
                 first & 255, (third & 1) + (second & 1), 0,
                 actor[0x0C], actor[1]);
    return 1;
}

/* Submit the smaller randomized effect from the captured actor state. */
s32 func_150DE12C(u8 *actor, f32 previousX, f32 previousY, f32 previousZ, f32 height, void *parameter) {
    u8 *payload = *(u8 **)(actor + 0x98);
    EffectPosition108E90 *positions = *(EffectPosition108E90 **)(actor + 0x94);
    EffectDescriptor108E90 descriptor;
    f32 range = func_150ADA68() * 10.0f + 10.0f;
    s32 third, second, first;

    payload[0x20] = 4;
    switch (func_150ADA20() & 1) {
        case 0: descriptor.kind = 27; break;
        case 1: descriptor.kind = 28; break;
    }
    descriptor.value8 = 0;
    descriptor.valueC = 0;
    descriptor.flags = 17;
    descriptor.lifetime = 100;
    descriptor.value10 = 255;
    descriptor.value11 = 255;
    descriptor.value12 = 0;
    descriptor.value13 = 0;
    descriptor.value14 = 0;
    descriptor.value15 = 170;
    descriptor.resource = 0x30002;
    first = func_150ADA20();
    second = func_150ADA20();
    third = func_150ADA20();
    func_1513C73C((s32)&descriptor, 5, 0, (s32)parameter,
                 positions[*(s8 *)(actor + 0x2D)].x, height,
                 positions[*(s8 *)(actor + 0x2D)].z, range, range,
                 first & 255, (third & 1) + (second & 1), 0,
                 actor[0x0C], actor[1]);
    return 1;
}

s32 func_150DE2A4(u8 *arg0) {
    s16 value = *(s16 *)(arg0 + 0x1C);

    if (value < 0x20) {
        arg0[0x28] = value << 3;
    }
    return 1;
}

void func_150DE2C4(u8 *arg0) {
    *(s16 *) (arg0 + 0x34) = *(s16 *) (arg0 + 0x34) - 0x1A;
    *(s16 *) (arg0 + 0x36) = *(s16 *) (arg0 + 0x36) - 0x1A;
    if ((*(s16 *) (arg0 + 0x34) < 0xA) || (*(s16 *) (arg0 + 0x36) < 0xA)) {
        *(s16 *) (arg0 + 0x38) = 0;
    }
}
