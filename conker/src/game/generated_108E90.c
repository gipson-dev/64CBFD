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
            func_15196438(actor, 1, channel, 0);
            oriented.position.x = D_800A0C00;
            oriented.position.y = D_800A0C04;
            oriented.position.z = D_800A0C08;
            oriented.speedBase = 9.0f;
            oriented.speedRange = 8.0f;
            oriented.field14Base = D_800A0C0C;
            oriented.field18Range = 0.0f;
            oriented.countBase = 8;
            oriented.countRange = 8;
            oriented.firstAngleBase = -75;
            oriented.secondAngleBase = -38;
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
            func_15196438(actor, 2, channel, 0);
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
    f32 value9C, valueA0, valueA4;
    s16 fieldA8, fieldAA;
    f32 valueAC, valueB0, valueB4, valueB8, valueBC, valueC0;
    s16 fieldC4, fieldC6, fieldC8;
    u8 fieldCA, padCB;
    f32 valueCC, valueD0, valueD4;
    s16 fieldD8, fieldDA;
    f32 valueDC, valueE0;
    s16 fieldE4, fieldE6, fieldE8, fieldEA, fieldEC, fieldEE;
    f32 valueF0;
    void *resourceF4;
    s32 fieldF8;
    s8 fieldFC;
    u8 padFD[3];
    f32 value100, value104, value108, value10C, value110;
    s16 pad114, field116, field118, pad11A;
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
        payload.value9C = 0.225f;
        payload.valueA0 = 0.0f;
        payload.valueA4 = 25.0f;
        payload.fieldA8 = -63;
        payload.fieldAA = 43;
        payload.valueAC = 5.95f;
        payload.valueB0 = 5.63f;
        payload.valueB4 = 5.0f;
        payload.valueB8 = 6.0f;
        payload.valueBC = 1.1f;
        payload.valueC0 = 0.42f;
        payload.fieldC4 = 86;
        payload.fieldC6 = 3;
        payload.fieldC8 = 3;
        payload.fieldCA = 12;
        payload.valueCC = 1.48f;
        payload.valueD0 = 0.0f;
        payload.valueD4 = 17.19f;
        payload.fieldD8 = -62;
        payload.fieldDA = 7;
        payload.valueDC = 270.0f;
        payload.valueE0 = 154.0f;
        payload.fieldE4 = 56;
        payload.fieldE6 = -57;
        payload.fieldE8 = 21;
        payload.fieldEA = 7;
        payload.fieldEC = 3;
        payload.fieldEE = 309;
        payload.valueF0 = 173.0f;
        payload.resourceF4 = D_800903C8;
        payload.fieldF8 = 0;
        payload.fieldFC = -1;
        payload.value100 = 60.0f;
        payload.value104 = 0.0f;
        payload.value108 = 0.0f;
        payload.value10C = 100.0f;
        payload.value110 = 100.0f;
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
        payload.value9C = 0.31f;
        payload.valueA0 = 0.0f;
        payload.valueA4 = 139.53f;
        payload.fieldA8 = -58;
        payload.fieldAA = 11;
        payload.valueAC = 18.8f;
        payload.valueB0 = 25.0f;
        payload.valueB4 = 15.0f;
        payload.valueB8 = 12.0f;
        payload.valueBC = 2.75f;
        payload.valueC0 = 1.19f;
        payload.fieldC4 = 70;
        payload.fieldC6 = 4;
        payload.fieldC8 = 2;
        payload.fieldCA = 9;
        payload.valueCC = 0.72f;
        payload.valueD0 = 0.0f;
        payload.valueD4 = 131.0f;
        payload.fieldD8 = -56;
        payload.fieldDA = 10;
        payload.valueDC = 2366.0f;
        payload.valueE0 = 1231.0f;
        payload.fieldE4 = 600;
        payload.fieldE6 = -223;
        payload.fieldE8 = 64;
        payload.fieldEA = 6;
        payload.fieldEC = 4;
        payload.fieldEE = 1300;
        payload.valueF0 = 500.0f;
        payload.resourceF4 = D_80090414;
        payload.fieldF8 = 171;
        payload.fieldFC = 12;
        payload.value100 = 3.0f;
        payload.value104 = 0.078f;
        payload.value108 = 0.0f;
        payload.value10C = 100.0f;
        payload.value110 = 100.0f;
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

s32 func_150DC558() {
    return 0;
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
    u8 pad2F, emitting, pad31[0x63];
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
        inverse = 1.0f / p->pointCredit;
        delta = D_800BE9A4;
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

s32 func_150DD640() {
    return 0;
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
