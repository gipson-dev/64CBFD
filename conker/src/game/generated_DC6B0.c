#include <ultra64.h>
#include <string.h>
#include "structs.h"
extern s8 D_800DD190;
extern struct102 *D_800DCE94;
extern void *D_800DD198[];
extern u8 D_800C3E78;
void func_1516972C(struct102 *);
extern s32 D_800BE9F0;
void func_150AF200(s32, u8);
void func_15179008(s32);
void func_151CF898(u8 *, f32, f32);
extern f32 D_800BE9A4;
f32 func_15144B68(f32);
u8 *func_151149AC(u8);

/* Recovered routines for the text-only slice asm/DC6B0.s. */

s32 func_15131828();
s32 func_15131958();
s32 func_1515FF74();

typedef struct {
    s8 unk0;
    s8 unk1;
    s8 unk2;
    u8 pad3;
    s16 unk4;
    s8 unk6;
} UnkAF738;

typedef struct {
    f32 offset;
    f32 amplitude;
    f32 angle;
    f32 angularSpeed;
} AngularMotion;

typedef struct {
    u8 pad0[0x10];
    f32 output;
    u8 pad14[0x5C];
    AngularMotion values;
} AngularState;

typedef struct {
    f32 unk0;
    f32 unk4;
    u8 *record;
    f32 unkC;
    f32 unk10;
    f32 unk14;
} UnkB060C;

extern u8 D_800CC3D4;
extern u8 *D_800DBEF4;
extern u32 *D_800DBF94;
extern struct127 D_800CC2D0[];
s32 func_1505D024(struct127 *, s32, u16, s32);

/* The first enabled record takes priority over the alternate. */
void func_150AF200(s32 first, u8 alternate) {
    s32 index;

    if (!D_800CC3D4) {
        index = (func_151149AC(first) - D_800DBEF4) / 0xA0;
        if (D_800DBF94[index] & 1) {
            func_1505D024(D_800CC2D0, 0x3F, 0x6E00, -1);
        } else {
            index = (func_151149AC(alternate) - D_800DBEF4) / 0xA0;
            if (D_800DBF94[index] & 1) {
                func_1505D024(D_800CC2D0, 0x3F, 0xEE00, -1);
            }
        }
    }
}

/* Pass the upper and lower height bounds from the signed descriptor fields. */
void func_150AF2E0(u8 *owner, u8 *descriptor) {
    func_151CF898(owner, (f32)(*(s16 *)(descriptor + 8) + *(s16 *)(descriptor + 2)),
                  (f32)*(s16 *)(descriptor + 2));
}

f32 func_150ADA68(void);
u32 func_150ADA20(void);

typedef struct { f32 x, y, z; } RandomParticlePointDC6B0;

typedef struct {
    u32 flags00, zero04;
    s16 code08, lifetime;
    u32 zero0C, zero10;
    u8 rgba14[4], rgba18[4];
    u8 value1C, paletteIndex;
    s16 value1E, value20, value22;
    f32 scale, extentX, extentY;
    RandomParticlePointDC6B0 position, velocity, acceleration;
    f32 parameter;
    u32 flags58, reserved5C;
    u8 value60, value61, value62;
    s8 value63, value64, value65;
    u8 reserved66[2];
    s16 reserved68;
    u8 reserved6A[2];
    f32 reserved6C;
} RandomParticleDefinitionDC6B0;

typedef struct {
    u8 first, second, width, height;
    f32 offsetX, offsetY, depth;
} RandomParticleExtraDC6B0;

typedef struct {
    RandomParticlePointDC6B0 position;
    f32 accumulator;
} RandomParticleEmitterDC6B0;

typedef struct {
    struct260 header;
    u8 reserved24[4];
    RandomParticleEmitterDC6B0 emitter;
} RandomParticleRecordDC6B0;

void *func_15130280(RandomParticleDefinitionDC6B0 *, u8, void *, s32, u8, s32);

/* Accumulate the emission rate and attach a randomized packet to each allocated particle. */
void func_150AF328(struct260 *record) {
    f32 randomValue;
    RandomParticleDefinitionDC6B0 definition;
    RandomParticleExtraDC6B0 extra;
    register RandomParticleEmitterDC6B0 *emitter;
    u8 *effect;
    u32 firstFlag;

    emitter = (RandomParticleEmitterDC6B0 *)((u8 *)record + 0x28);
    randomValue = func_150ADA68();
    emitter->accumulator += (1352.0f + randomValue * 1698.0f) * 0.0001f * D_800BE9A4;
    if (emitter->accumulator > 1.0f) {
        extra.first = 0;
        extra.second = 0;
        extra.depth = 0.9704700112f;
        definition.paletteIndex = 0x6C;
        definition.code08 = 0x5103;
        definition.flags00 = 0x200005;
        definition.value1E = 70;
        definition.value20 = 3;
        definition.flags58 = 0x80DE07;
        definition.value60 = 8;
        definition.value61 = 6;
        definition.zero04 = 0;
        definition.zero0C = 0;
        definition.zero10 = 0;
        definition.value62 = 22;
        definition.value63 = -1;
        definition.value64 = -1;
        definition.value65 = 0;
        definition.value22 = 70;
        definition.rgba14[0] = 199;
        definition.rgba14[1] = 120;
        definition.rgba14[2] = 8;
        definition.rgba14[3] = 255;
        definition.rgba18[0] = 48;
        definition.rgba18[1] = 14;
        definition.rgba18[2] = 0;
        definition.value1C = 255;
        definition.scale = 1.021028996f;
        definition.position = emitter->position;
        definition.velocity.x = 0.0f;
        definition.velocity.y = 0.0f;
        definition.velocity.z = 0.0f;
        definition.acceleration.x = 0.0f;
        definition.acceleration.y = 0.0f;
        definition.acceleration.z = 0.0f;
        do {
            extra.width = func_150ADA20() % 5U + 4;
            extra.height = func_150ADA20() % 5U + 4;
            extra.offsetX = func_150ADA68() * 11.0f;
            extra.offsetY = func_150ADA68() * 11.0f;
            definition.parameter = func_150ADA68() * 0.1720000058f + 0.09800000489f;
            definition.flags58 &= ~0xC0U;
            firstFlag = (func_150ADA20() & 1U) ? 0x80 : 0;
            definition.flags58 = (((func_150ADA20() & 1U) ? 0x40 : 0) | firstFlag) | definition.flags58;
            definition.rgba18[3] = func_150ADA20() % 101U + 100;
            definition.lifetime = func_150ADA20() % 51U + 80;
            definition.extentX = definition.extentY = func_150ADA68() * 71.0f + 80.0f;
            effect = func_15130280(&definition, 0, 0, sizeof(extra), ((u8 *)record)[0xC], ((u8 *)record)[1]);
            if (effect != 0) {
                memcpy(effect + 0xA8, &extra, sizeof(extra));
            }
            emitter->accumulator -= 1.0f;
        } while (emitter->accumulator > 1.0f);
    }
}

s32 func_150AF6E4(u8 *arg0, s32 arg1) {
    u8 *temp_a2 = arg0 + 0xA8;

    func_15131828(arg0, arg0 + 0xAC, temp_a2, arg0 + 0xAA);
    func_15131958(arg0 + 0x58, *(s32 *) (temp_a2 + 0xC));
    return 1;
}

void func_150AF738(s16 arg0, u8 arg1, s32 arg2) {
    UnkAF738 sp18;

    sp18.unk0 = 1;
    sp18.unk1 = -1;
    sp18.unk2 = 2;
    sp18.unk4 = arg0;
    sp18.unk6 = 0;
    func_1515FF74(&sp18, 0, arg1, arg2);
}

void func_150AF790(u8 arg0, u8 *arg1) {
    func_150B1DB0(arg1, arg1 + 0x1ECC0);
}

extern s32 D_800BE9E4;
u8 func_151D8E6C(void);
void *func_1515548C(u8 *, s32, s32 *, s32, s32, u8, s32);

typedef struct {
    f32 x, y, scaleX, scaleY;
    u8 resource, reserved11;
    s16 lifetime;
    u16 flags;
    s16 field16, field18;
    u8 enabled, color1B, color1C, color1D, opacity, color1F;
    u8 color20, color21, color22, color23;
    s32 field24, field28, field2C, field30, field34, field38, field3C;
    u8 mode40, mode41;
    u8 reserved42[2], slot, reserved45[19];
} TimedEffectDescriptorDC6B0;

typedef struct {
    f32 x, y, angle, speed;
} TimedEffectMotionDC6B0;

/* Slot 75 runs two independent countdowns. Only the first effect takes motion data. */
void func_150AF7C4(struct260 *record) {
    s16 *timers;
    TimedEffectDescriptorDC6B0 first;
    TimedEffectMotionDC6B0 motion;
    u8 *created;
    TimedEffectDescriptorDC6B0 second;
    u32 flag4;
    u32 flag2;

    timers = (s16 *)((u8 *)record + 0x28);
    timers[0] -= D_800BE9E4;
    if (timers[0] < 0) {
        motion.x = func_150ADA68() * 280.0f + (-140.0f);
        motion.y = func_150ADA68() * 50.0f;
        motion.angle = func_150ADA68() * 3.1415927f * 2.0f;
        motion.speed = func_150ADA68() * 0.268f;
        first.x = 0.0f;
        first.y = 0.0f;
        /* Retail advances the random stream once more before choosing the lifetime. */
        func_150ADA68();
        first.scaleX = 1.0f;
        first.scaleY = 115.0f;
        first.resource = 255;
        first.lifetime = func_150ADA20() % 71U + 20;
        if (record->unkE < first.lifetime) {
            first.lifetime = record->unkE;
        }
        first.flags = 0x21;
        first.field16 = 1;
        first.field18 = 255;
        first.enabled = 0;
        first.color1B = 255;
        first.color1C = 255;
        first.color1D = 255;
        first.opacity = func_150ADA20() % 71U + 40;
        first.color1F = 255;
        first.color20 = 255;
        first.color21 = 255;
        first.color22 = 255;
        first.color23 = 255;
        first.field24 = 0;
        first.field28 = 0x200004;
        first.field2C = 0x1F0601;
        first.field30 = 25;
        first.field34 = 84;
        first.field38 = 128;
        first.field3C = 32;
        first.mode40 = 0;
        first.mode41 = 10;
        first.slot = 0;
        created = func_1515548C((u8 *)&first, 6, NULL, 0, sizeof(motion), ((u8 *)record)[0xC], ((u8 *)record)[1]);
        if (created != NULL) {
            memcpy(created + 0x70, &motion, sizeof(motion));
        }
        timers[0] = func_150ADA20() % 41U + 45;
    }

    timers[1] -= D_800BE9E4;
    if (timers[1] < 0) {
        second.x = func_150ADA68() * 280.0f + (-140.0f);
        second.y = func_150ADA68() * 200.0f + (-100.0f);
        second.scaleX = second.scaleY = func_150ADA68() * 2.0f + 1.0f;
        second.resource = func_151D8E6C();
        second.lifetime = func_150ADA20() % 7U + 5;
        if (record->unkE < second.lifetime) {
            second.lifetime = record->unkE;
        }
        flag2 = func_150ADA20() ? 2 : 0;
        flag4 = func_150ADA20() ? 4 : 0;
        second.flags = flag2 | (flag4 | 1) | 0x20;
        second.field16 = 1;
        second.field18 = 255;
        second.enabled = 0;
        second.color1B = 255;
        second.color1C = 255;
        second.color1D = 255;
        second.opacity = func_150ADA20() % 121U + 80;
        second.color1F = 255;
        second.color20 = 255;
        second.color21 = 255;
        second.color22 = 255;
        second.color23 = 255;
        second.field24 = 0;
        second.field28 = 0x200004;
        second.field2C = 0x1F0601;
        second.field30 = 25;
        second.field34 = 85;
        second.field38 = 128;
        second.field3C = 32;
        second.mode40 = 0;
        second.mode41 = 7;
        second.slot = 0;
        func_1515548C((u8 *)&second, 0, NULL, 0, 0, ((u8 *)record)[0xC], ((u8 *)record)[1]);
        timers[1] = func_150ADA20() % 11U + 3;
    }
}

/* Method 6 in D_8008ACC8. Keep the effect alive after updating its sine term. */
s32 func_150AFBF4(u8 *effect) {
    AngularMotion *values;

    ((AngularState *)effect)->values.angle +=
        ((AngularState *)effect)->values.angularSpeed * D_800BE9A4;
    values = &((AngularState *)effect)->values;
    values->angle = func_15144B68(values->angle);
    ((AngularState *)effect)->output =
        sinf(values->angle) * values->amplitude + values->offset;
    return 1;
}

void func_1516D99C(
    s16 arg0, s16 arg1, s16 arg2, u8 arg3, u8 arg4, u8 arg5,
    u8 arg6, u8 arg7, u8 arg8, u8 arg9, u8 arg10, u8 arg11,
    u8 arg12, u8 arg13, u8 arg14, u8 arg15, u8 arg16, u8 arg17,
    u8 arg18, u8 arg19, u8 arg20, u8 arg21, u8 arg22, u8 arg23,
    u8 arg24, u8 arg25, u8 arg26, s16 arg27, s16 arg28, s16 arg29,
    s16 arg30, u16 arg31, u8 arg32, u8 arg33, u8 arg34, u8 arg35,
    s16 arg36, u16 arg37, u16 arg38, u8 arg39, u8 arg40, u8 arg41,
    u8 arg42, u8 arg43, s32 arg44, u8 arg45, u8 arg46, s32 arg47,
    s32 arg48);

/* Submit the fixed visual-effect descriptor with caller-supplied parameters. */
void func_150AFC68(s32 arg0, s32 arg1, s32 arg2, s32 arg3, u8 arg4, s32 arg5) {
    func_1516D99C(1, 0, 0, 13, 0, 0, 0, 0, 0, 0, 0, 0, 4, 0, 0, 0,
        255, 255, 255, 0, 255, 0, 1, 0, 0, 0, 0, 170, 170, 170, 170,
        arg2, arg3, 0, arg0, 240, 80, 80, 1, 4, 0, 1, 0, 0, 0, arg1, 0, arg4, arg5);
}

/* Release list nodes owned by the current object, preserving nested iterators. */
void func_150AFDB0(void) {
    struct102 *node;

    D_800DD190++;
    node = D_800DCE94;
    while (node != NULL) {
        D_800DD198[D_800DD190] = (struct102 *)node->unk8;
        if (D_800C3E78 == node->pad3E[1]) {
            func_1516972C(node);
        }
        node = D_800DD198[D_800DD190];
    }
    D_800DD190--;
}

extern struct127 *D_800D154C;
void func_150A7960(f32 *, f32, f32, f32, f32 *, f32 *, f32 *);
void func_150E1AB0(s32, f32, f32, f32, f32, f32, f32, f32, f32, f32, f32,
    s16, u16, s8, s16, s16, void *, u8, u8, s32, u8, u8,
    f32, f32, f32, f32, f32, f32);
void func_150E2DB4(void *, u8, s16, s32, f32, f32, f32, f32, f32, f32,
    s16, s16, u16, u8);

/* Transform two points from the selected actor matrix and submit both effects. */
void func_150AFE64(s32 selector) {
    f32 firstX;
    f32 firstY;
    f32 firstZ;
    f32 secondX;
    f32 secondY;
    f32 secondZ;
    s32 matrixIndex;
    f32 *matrix;
    f32 zero;

    if (D_800D154C->unk1D4 != NULL) {
        if (selector == 0) {
            matrixIndex = 3;
        } else {
            matrixIndex = 2;
        }
        zero = 0.0f;
        /* Keep this selected matrix across both transform callbacks. */
        matrix = (f32 *)((u8 *)D_800D154C->unk1D4 + matrixIndex * 64);
        firstX = zero;
        firstY = zero;
        firstZ = -20.0f;
        func_150A7960(matrix, firstX, firstY, firstZ, &firstX, &firstY, &firstZ);
        secondX = zero;
        secondY = zero;
        secondZ = -150.0f;
        func_150A7960(matrix, secondX, secondY, secondZ, &secondX, &secondY, &secondZ);
        func_150E1AB0(0, firstX, firstY, firstZ, secondX, secondY, secondZ,
            40.0f, zero, 2.0f, 120.0f, 60, 35, 0, 0, 0, NULL,
            0, 0, 0, 0, 0, zero, zero, zero, zero, zero, zero);
        /* The factory callback may replace the current actor. */
        func_150E2DB4(D_800D154C, D_800D154C->unique_id, (s16)matrixIndex, -1,
            zero, zero, -39.0f, zero, zero, -150.0f, 3, 255, 4, 0);
    }
}

/* Select the command pair, with the extra setup call in category 6. */
void func_150B003C(s32 unused) {
    if (D_800BE9F0 == 6) {
        func_15179008(0);
        func_150AF200(0xE2, 0xE1U);
        return;
    }
    func_150AF200(0xDF, 0xDEU);
}

typedef struct {
    f32 field00, field04, field08, field0C;
    struct17 rotation, scale, position, velocity, angularVelocity;
    f32 field4C;
    u32 flags;
    s16 duration;
    u16 resource;
    u8 field58, retained59[3];
    void *spatialLeaf;
    u8 field60, field61, field62, field63, field64, field65, field66, field67, field68;
    u8 retained69, field6A, retained6B;
    u32 field6C;
    u8 field70, retained71;
    s16 field72, field74;
    u8 retained76[2];
    u32 field78;
} DirectedModelDescriptor150B0094;

typedef struct { u8 *owner; u32 zero; } DirectedModelPayload150B0094;
extern f32 D_8009F7D8;
extern struct17 D_800A5480;
s32 func_15145128(struct17 *, struct17 *, f32 *, f32 *);
void func_15145974(struct17 *, f32 *, f32 *);
void *func_1513264C(u8 *, s32, s32, void *, s32, u8, s32);
u8 *func_151B7328(const void *, u8, s32, u8, s32);

/* Spawn a model along a nonzero direction, then attach its callback record. */
void func_150B0094(const struct17 *start, const struct17 *end, u8 priority, s32 context) {
    DirectedModelDescriptor150B0094 descriptor;
    struct17 direction;
    f32 length;
    f32 reciprocalLength;
    u8 *created;
    DirectedModelPayload150B0094 payload;
    u8 **attachment;

    payload.zero = 0;
    direction.unk0 = end->unk0 - start->unk0;
    direction.unk4 = end->unk4 - start->unk4;
    direction.unk8 = end->unk8 - start->unk8;
    if (func_15145128(&direction, &direction, &length, &reciprocalLength)) {
        descriptor.field00 = 1.0f;
        descriptor.field04 = 1.0f;
        descriptor.field0C = D_8009F7D8;
        descriptor.field08 = D_8009F7D8;
        descriptor.position = *start;
        descriptor.velocity.unk0 = direction.unk0 * 80.0f;
        descriptor.velocity.unk4 = direction.unk4 * 80.0f;
        descriptor.velocity.unk8 = direction.unk8 * 80.0f;
        func_15145974(&descriptor.velocity, &descriptor.rotation.unk4, &descriptor.rotation.unk0);
        descriptor.scale.unk0 = 1.0f;
        descriptor.scale.unk4 = 1.0f;
        descriptor.scale.unk8 = 1.0f;
        descriptor.rotation.unk8 = 0.0f;
        descriptor.angularVelocity = D_800A5480;
        descriptor.field4C = 0.0f;
        descriptor.flags = 0x19A0;
        descriptor.duration = 300;
        descriptor.resource = 210;
        descriptor.field58 = 7;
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
        descriptor.field72 = 1;
        descriptor.field74 = 255;
        descriptor.field78 = 0;
        created = func_1513264C((u8 *)&descriptor, 3, 255, NULL, 4, priority, context);
        if (created != NULL) {
            attachment = (u8 **)(created + 0x170);
            memcpy(attachment, &payload.zero, 4);
            payload.owner = created;
            *attachment = func_151B7328(&payload, 1, 8, priority, context);
        }
    }
}

s32 func_150B02C0(u8 *arg0) {
    u8 *temp_a1 = arg0;

    if (*(s32 volatile *)(temp_a1 + 0x170) != 0) {
        func_1516972C((struct102 *)*(s32 volatile *)(temp_a1 + 0x170));
    }
}

s32 func_150B02F0(s32 arg0) {
    func_150B02C0(arg0);
    func_15132570(arg0);
}

s32 func_150B031C(s32 arg0) {
    func_150B02C0(arg0);
    func_1513259C(arg0);
}

typedef struct {
    s16 count, countRange;
    u8 kind, retained05;
    u16 field06;
    u32 header, field0C;
    s16 field10, field12;
    u32 field14, field18;
    u8 field1C, field1D, field1E, field1F;
    u8 field20, field21, field22, field23, field24, field25;
    s16 field26, field28, field2A;
    f32 field2C, field30, field34;
    struct17 position;
    s16 field44, field46, field48, field4A;
    f32 field4C, field50, field54, field58;
    u32 flags;
    s8 field60, field61;
    u8 field62, field63, field64, retained65[3];
    f32 payloadValue;
} ActorEmission150B0348;
typedef struct {
    s32 count, countRange;
    struct17 position;
    s16 angle, angleRange, pitch, pitchRange;
    f32 speed, speedRange, vertical, verticalRange;
    s16 lifetime, lifetimeRange;
    f32 scale, scaleRange, spread;
} ActorBurst150B0348;
extern f32 D_8009F7DC, D_8009F7E0, D_8009F7E4, D_8009F7E8, D_8009F7EC;
extern f32 D_8009F7F0, D_8009F7F4, D_8009F7F8, D_8009F7FC, D_8009F800;
extern s32 D_8009F790[5];
extern f32 D_8009F7A4[5];
void func_15153634(ActorEmission150B0348 *, u8, u8, s32);
void func_15152190(ActorBurst150B0348 *, s32 *, f32 *, s32, f32, u8, u8, s32);

/* Snapshot the actor position once and submit emission and burst presets.
 * The second preset keeps that snapshot across the first effect callback. */
void func_150B0348(u8 *actor, u8 priority, s32 context) {
    struct17 position;

    position.unk0 = *(f32 *)(actor + 0x14);
    position.unk4 = *(f32 *)(actor + 0x18) + 30.0f;
    position.unk8 = *(f32 *)(actor + 0x1C);
    {
        ActorEmission150B0348 emission;
        ActorBurst150B0348 burst;
        emission.count = 10;
        emission.countRange = 7;
        emission.kind = 108;
        emission.field06 = 0x5103;
        emission.header = 0x200005;
        emission.field10 = 30;
        emission.field12 = 15;
        emission.field1F = 255;
        emission.field1C = 127;
        emission.field0C = 0;
        emission.field14 = 0;
        emission.field18 = 0;
        emission.field1D = 75;
        emission.field1E = 6;
        emission.field20 = 128;
        emission.field21 = 83;
        emission.field22 = 0;
        emission.field23 = 100;
        emission.field24 = 100;
        emission.field25 = 255;
        emission.field26 = 32;
        emission.field28 = 7;
        emission.field2A = 32;
        emission.field2C = D_8009F7DC;
        emission.field30 = D_8009F7E0;
        emission.field34 = 200.0f;
        emission.position = position;
        emission.field44 = 0;
        emission.field46 = -25;
        emission.field48 = 255;
        emission.field4A = 21;
        emission.flags = 0x40E07;
        emission.field60 = 16;
        emission.field61 = -1;
        emission.field62 = 8;
        emission.field63 = 6;
        emission.field64 = 1;
        emission.field4C = 5.0f;
        emission.field50 = 25.0f;
        emission.field54 = D_8009F7E4;
        emission.field58 = D_8009F7E8;
        emission.payloadValue = D_8009F7EC;
        func_15153634(&emission, 255, priority, context);

        burst.count = 36;
        burst.countRange = 10;
        burst.position = position;
        burst.angle = 0;
        burst.angleRange = 255;
        burst.pitch = -40;
        burst.pitchRange = 20;
        burst.speed = 11.0f;
        burst.speedRange = 8.0f;
        burst.vertical = D_8009F7F0;
        burst.verticalRange = D_8009F7F4;
        burst.lifetime = 34;
        burst.lifetimeRange = 15;
        burst.scale = D_8009F7F8;
        burst.scaleRange = D_8009F7FC;
        burst.spread = D_8009F800;
        func_15152190(&burst, D_8009F790, D_8009F7A4, 5, 65.0f, 0, priority, context);
    }
}

s32 func_150B060C(u8 arg0, UnkB060C *arg1) {
    arg1->record = func_151149AC(arg0);
    if (arg1->record == NULL) {
        return 0;
    }

    arg1->unk0 = -150.0f;
    arg1->unk4 = 4.5f;
    arg1->unkC = (f32)*(s16 *)(arg1->record + 0x10);
    arg1->unk10 = (f32)*(s16 *)(arg1->record + 0x12);
    arg1->unk14 = (f32)*(s16 *)(arg1->record + 0x14);
    return 1;
}
