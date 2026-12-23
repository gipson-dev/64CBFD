#include <ultra64.h>
#include <string.h>
extern f32 *D_80088A3C, *D_80088A40;
extern f32 D_800A130C;

#include "structs.h"
extern void *D_800D9A20[];
extern f32 D_800A1378;
extern f32 D_800BE9A4;
extern f32 *D_80088A44[6];
extern f32 D_800A1310;
extern f32 D_800A1314;
extern f32 D_800A1318;
extern f32 D_800A131C;
extern f32 D_800A1320;
extern f32 D_800A1324;
extern f32 D_800A1328;
extern f32 D_800A132C;
extern f32 D_800A1330;
extern f32 D_800A1334;
extern f32 D_800A1338;
extern f32 D_800A133C;
extern f32 D_800A1340;
extern f32 D_800A1344;
extern f32 D_800A1348;
extern f32 D_800A134C;
extern f32 D_800A1354;
extern f32 D_800A1358;
extern f32 D_800A135C;
extern f32 D_800A1360;
extern f32 D_800A1364;
extern f32 D_800A137C;
extern f32 D_800A1380;
extern f32 D_800A1384;
extern f32 D_800A1388;
extern f32 D_800A138C;
extern f32 D_800A13B0;
extern f32 D_800A13B4;
extern f32 D_800A13B8;
extern f32 D_800A13BC;
extern f32 D_800A13C0;
extern f32 D_800A13C4;
extern u8 D_800A12F0[];
extern f32 D_800A12F4[];
typedef struct { s32 words[2]; } EffectPair113D60;
extern EffectPair113D60 D_80088A5C;
extern u8 D_80088A64;
/* The tag triplet is copied before the selection callback can change it. */
typedef struct { s32 words[3]; } EffectTags113D60;
extern EffectTags113D60 D_80088A68;
extern EffectTags113D60 D_80088A74;
extern s32 D_800BE9E8;
extern u8 *D_800DBFF0;
extern s32 D_80088A80[4];
extern u8 D_800BE9EB;
extern u8 *D_800DCDC4;
extern f32 D_800DCD90;
typedef struct EventPair113D60 {
    s32 first;
    s32 second;
} EventPair113D60;
typedef struct EventPayload113D60 {
    f32 field00;
    f32 field04;
    f32 field08;
} EventPayload113D60;
typedef struct EmitterPosition113D60 {
    f32 x;
    f32 y;
} EmitterPosition113D60;
typedef struct EmitterDescriptor113D60 {
    EmitterPosition113D60 position;
    f32 scale[2];
    u8 tag;
    u8 pad11;
    s16 id;
    u16 flags;
    s16 size0;
    s16 size1;
    u8 kind;
    u8 field1B;
    u8 field1C;
    u8 field1D;
    u8 duration;
    u8 field1F;
    u8 field20;
    u8 field21;
    u8 field22;
    u8 opacity;
    s32 field24;
    s32 field28;
    s32 field2C;
    s32 field30;
    s32 field34;
    s32 field38;
    s32 field3C;
    u8 field40;
    u8 field41;
    u8 reserved42[0x16];
} EmitterDescriptor113D60;
s32 func_1515548C(void *descriptor, s32 arg1, s32 *pair, s32 mode,
                 s32 arg4, u8 slot, s32 context);
typedef struct RandomPacket113D60 {
    u8 kind;
    u8 pad1;
    s16 duration;
    u8 count;
    u8 mode;
    s8 index;
    u8 pad7;
} RandomPacket113D60;
typedef struct CurvePayload113D60 {
    f32 value;
    f32 progress;
    s16 count;
    s16 cursor;
} CurvePayload113D60;

typedef struct WorldPosition113D60 {
    f32 x;
    f32 y;
    f32 z;
} WorldPosition113D60;
typedef struct EventPositionPayload113D60 {
    WorldPosition113D60 position;
    EventPayload113D60 parameters;
} EventPositionPayload113D60;

typedef struct ExtendedEventPositionPayload113D60 {
    EventPositionPayload113D60 payload;
    f32 field18;
    u8 reserved1C[0x14];
    s32 field30;
    u8 field34;
    u8 field35;
    u8 reserved36[2];
    s32 field38;
} ExtendedEventPositionPayload113D60;

typedef struct EventWeightNode113D60 {
    void *descriptor;
    s32 field04;
    f32 weight;
    struct EventWeightNode113D60 *next;
} EventWeightNode113D60;

typedef struct ChildEmissionDescriptor113D60 {
    u32 field00;
    u32 field04;
    s16 field08;
    s16 field0A;
    u32 field0C;
    u32 field10;
    u8 field14;
    u8 field15;
    u8 field16;
    u8 field17;
    u8 field18;
    u8 field19;
    u8 field1A;
    u8 field1B;
    u8 field1C;
    u8 field1D;
    s16 field1E;
    s16 field20;
    s16 field22;
    f32 field24;
    f32 field28;
    f32 field2C;
    vertex position;
    f32 field3C;
    f32 field40;
    f32 field44;
    f32 field48;
    f32 field4C;
    f32 field50;
    f32 field54;
    u32 flags;
    u8 reserved5C[4];
    u8 field60;
    u8 field61;
    u8 field62;
    s8 field63;
    u8 reserved64[0xC];
} ChildEmissionDescriptor113D60;

typedef struct ExtendedChildEmissionDescriptor113D60 {
    f32 field00;
    f32 field04;
    f32 field08;
    f32 field0C;
    f32 field10;
    f32 field14;
    f32 field18;
    f32 field1C;
    f32 field20;
    f32 field24;
    vertex position;
    f32 field34;
    f32 field38;
    f32 field3C;
    f32 field40;
    f32 field44;
    f32 field48;
    f32 field4C;
    u32 flags;
    s16 field54;
    u16 resource;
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
    u8 reserved76[6];
} ExtendedChildEmissionDescriptor113D60;

typedef struct WorldEmitterDescriptor113D60 {
    s16 field00;
    s16 field02;
    s16 field04;
    s16 field06;
    s32 field08;
    s32 field0C;
    WorldPosition113D60 position;
    f32 field1C;
    f32 field20;
    f32 field24;
    f32 field28;
    f32 field2C;
    f32 field30;
    s32 field34;
    s32 field38;
    f32 field3C;
    f32 field40;
    f32 field44;
    f32 field48;
    s16 field4C;
    s16 field4E;
    s16 field50;
    s16 field52;
    s16 field54;
    s16 field56;
    s8 field58;
    u8 pad59[3];
} WorldEmitterDescriptor113D60;
extern WorldPosition113D60 D_800A1290[8];
void func_151D3FF4(WorldPosition113D60 *position, u8 slot, s32 context);
void func_1514FCE8(WorldEmitterDescriptor113D60 *descriptor, u8 slot, s32 context);
s32 func_150E75A0(f32 *position, f32 scale, s16 id, u8 flags, u8 duration,
                 u8 opacity, s16 size0, s16 size1, s32 *pair, s32 mode,
                 u8 slot, s32 context);
s32 func_150E76D0(f32 scale, s16 id, u8 flags, u8 duration, u8 opacity,
                 s16 size0, s16 size1, s32 *pair, s32 mode, u8 slot, s32 context);
u16 func_10010F30(s32 arg0, u16 arg1, u8 arg2, s16 arg3, u8 arg4);
void func_15164F0C(u8 kind, u8 index, s32 arg2, u8 slot, s32 context);
s32 func_151D8868(void *packet, s32 arg1, s32 arg2, s32 arg3);
f32 func_150484A0(f32 x, f32 y);
f32 sqrtf(f32 value);
f32 func_150ADA68(void);
f32 func_151423D8(u8 angle);
void func_1514470C(void *descriptor, void *position);
f32 *func_15144B34(s32 player);
void func_151436B4(f32 angle0, f32 angle1, f32 radius, vertex *position);
void *func_15130374(void *descriptor, u8 mode, s32 payloadBytes, u8 slot, s32 context);
void *func_15132A4C(void *descriptor, s32 resource, s32 value, s32 payloadBytes,
                  u8 slot, s32 context);
s32 func_1514ECE0(void *node, s16 key, void **result);
void func_150E8930(void);
void func_150E8A80(void);
void func_150E90DC(void);
void func_15169260(void *pair, s32 count, s32 payload, u8 kind);
void *func_15149130(s16 arg0, s8 arg1, s8 arg2, s8 arg3, u8 arg4,
                    u8 arg5, s32 arg6, u8 arg7, s32 arg8);
struct260 *func_151491F4(s16 arg0, s8 arg1, s8 arg2, u8 arg3, u8 arg4,
                    s32 arg5, u8 arg6, s32 arg7);
void func_1512D748(void *actor, s32 arg1, s32 arg2);
f32 func_15142A80(f32 parameter);
f32 func_15142AC0(f32 parameter);
f32 func_15142B04(f32 parameter);
f32 func_15142B44(f32 parameter);

/* Directional effects and related callbacks from asm/113D60.s. */

typedef union EffectPoint113D60 {
    WorldPosition113D60 position;
    f32 coordinates[3];
} EffectPoint113D60;

typedef struct DirectionalEffectDescriptor113D60 {
    f32 probability;
    s8 origin;
    s8 target;
    s8 basis;
    u8 reserved07;
    s16 size0;
    s16 size1;
    u8 kind;
    u8 reserved0D[3];
} DirectionalEffectDescriptor113D60;

typedef struct DirectionalEffectPayload113D60 {
    f32 basis[8];
    f32 parameters[3];
    WorldPosition113D60 position;
    f32 scale;
    s16 size0;
    s16 size1;
    u8 kind;
    u8 reserved41[3];
} DirectionalEffectPayload113D60;

extern u8 D_800C35E8;
extern u8 D_800C35EA;
extern DirectionalEffectDescriptor113D60 D_800A1190[4];
extern void (*D_80088A20[3])(f32 *);
extern void (*D_80088A2C[2])(f32 *, u8 *);
extern void (*D_80088A34[2])(s32, s32, f32 *, f32 *);
extern f32 D_800A12F8;
extern f32 D_800A12FC;
extern f32 D_800A1300;

/* Build one directional effect from the current descriptor and live callback points. */
void func_150E68B0(struct127 *actor, s32 unusedSelector, void *unusedRecord, u8 index) {
    void *record;
    EffectPoint113D60 target;
    EffectPoint113D60 origin;
    EffectPoint113D60 direction;
    DirectionalEffectPayload113D60 payload;
    DirectionalEffectDescriptor113D60 *descriptor;

    if (actor == NULL) return;
    if (D_800C35EA == 1 && D_800C35E8 == 9) return;
    if (!(func_150ADA68() < (descriptor = &D_800A1190[index])->probability)) return;
    if (descriptor->origin == -1) return;

    if (descriptor->target != -1) {
        D_80088A2C[descriptor->target](target.coordinates, (u8 *)actor);
    } else {
        target.coordinates[0] = 0.0f;
        target.coordinates[1] = 0.0f;
        target.coordinates[2] = 0.0f;
    }
    if (descriptor->origin != -1) {
        D_80088A20[descriptor->origin](origin.coordinates);
    } else {
        origin.coordinates[0] = 0.0f;
        origin.coordinates[1] = 0.0f;
        origin.coordinates[2] = 0.0f;
    }
    direction.coordinates[0] = target.coordinates[0] - origin.coordinates[0];
    direction.coordinates[1] = target.coordinates[1] - origin.coordinates[1];
    direction.coordinates[2] = target.coordinates[2] - origin.coordinates[2];
    if (direction.coordinates[0] == 0 && direction.coordinates[2] == 0) return;

    if (descriptor->basis != -1) {
        /* These first two callback slots carry unused O32 pointer words. */
        D_80088A34[descriptor->basis]((s32)origin.coordinates,
            (s32)target.coordinates, direction.coordinates, payload.basis);
    } else {
        payload.basis[0] = 0.0f;
        payload.basis[2] = 0.0f;
        payload.basis[4] = 0.0f;
        payload.basis[1] = 0.0f;
        payload.basis[3] = 0.0f;
        payload.basis[5] = 0.0f;
    }
    payload.parameters[1] = func_150ADA68() * D_800A12F8 + D_800A12FC;
    payload.parameters[2] = 0.0f;
    payload.position = origin.position;
    payload.parameters[0] = 0.0f;
    payload.scale = (func_150ADA68() * 100.0f + 150.0f) * D_800A1300;
    payload.size0 = descriptor->size0;
    payload.size1 = descriptor->size1;
    payload.kind = descriptor->kind;
    record = func_151491F4((s16)(func_150ADA68() * 70.0f + 30.0f),
        -1, 15, 1, 11, sizeof(payload), 255, 1);
    if (record != NULL) memcpy((u8 *)record + 0x28, &payload, sizeof(payload));
}


extern f32 D_800A1304, D_800A1308;
f32 sinf(f32);
s32 func_150ADA20(void);
f32 func_15144528(f32, f32, f32);
void *func_150E5FD0(struct17 *, struct17 *, f32, f32, f32, u8, s32, u8, u8, s16, s8);

/* Named view of the payload written by func_150E68B0 at record + 0x28. */
typedef struct {
    f32 baseX, baseY, amplitudeX, amplitudeY;
    f32 angleX, angleY, rateX, rateY;
    f32 elapsed, rate, pending;
    struct17 position;
    f32 speed;
    s16 lifetime, variation;
    u8 trace;
} DirectionalEmitter113D60;

/* Keep a fractional emission count across updates. Retail waits for more
 * than one full unit before advancing either angle. */
void func_150E6B84(struct260 *record) {
    DirectionalEmitter113D60 *state;
    f32 inverse;
    /* Keep the countdown and its decrement rounded to single precision. */
    volatile f32 elapsed, timeStep;
    f32 angleX, angleY;
    f32 tenth, dx, dy;
    f32 duration;
    vertex direction;
    f32 angleValue, waveY, width, height;
    u32 subtypeDraw, lifetimeDraw;
    f32 stepX, stepY;

    state = (DirectionalEmitter113D60 *)((u8 *)record + 0x28);
    state->pending += state->rate * D_800BE9A4;
    if (state->pending > 1.0f) {
        inverse = 1.0f / state->pending;
        duration = state->elapsed + D_800BE9A4;
        timeStep = duration * inverse;
        dx = state->rateX * D_800BE9A4;
        dy = state->rateY * D_800BE9A4;
        stepX = dx * inverse;
        stepY = dy * inverse;
        angleX = state->angleX;
        angleY = state->angleY;
        tenth = D_800A1304;
        elapsed = duration;
        do {
            angleValue = sinf(angleX);
            waveY = sinf(angleY);
            func_151436B4(state->baseX + angleValue * state->amplitudeX,
                          state->baseY + waveY * state->amplitudeY, 5.0f, &direction);
            /* Both float draws precede the subtype and lifetime draws. */
            width = func_150ADA68();
            height = func_150ADA68();
            subtypeDraw = func_150ADA20();
            lifetimeDraw = func_150ADA20();
            func_150E5FD0(&state->position, (struct17 *)&direction, state->speed,
                          (width * 300.0f + 100.0f) * tenth,
                          (height * 700.0f + 300.0f) * tenth,
                          ((u8 *)record)[12], ((u8 *)record)[1], state->trace,
                          subtypeDraw % 86 + 170, lifetimeDraw % (state->variation + 1) + state->lifetime, -1);
            angleX += stepX;
            angleY += stepY;
            elapsed -= timeStep;
            state->pending -= 1.0f;
        } while (state->pending > 1.0f);
        /* Wrap both phases only after the last emission. */
        angleValue = D_800A1308;
        state->angleX = func_15144528(angleX, angleValue, 0.0f);
        state->angleY = func_15144528(angleY, angleValue, 0.0f);
        state->elapsed = elapsed;
    }
}

/* Select one range, then sample all three axes with a shared fraction. */
void func_150E6E34(f32 *output) {
    f32 *range;
    f32 fraction;

    if (func_150ADA68() < D_800A130C) {
        range = D_80088A3C;
    } else {
        range = D_80088A40;
    }
    fraction = func_150ADA68();
    output[0] = range[0] + (range[3] - range[0]) * fraction;
    output[1] = range[1] + (range[4] - range[1]) * fraction;
    output[2] = range[2] + (range[5] - range[2]) * fraction;
}

void func_150E6ED8(f32 *arg0) {
    func_1514470C(D_800D9A20[func_150ADA20() & 1], arg0);
}

void func_150E6F18(f32 *output) {
    f32 *range = D_80088A44[(u32)func_150ADA20() % 6];
    f32 fraction = func_150ADA68();

    output[0] = range[0] + (range[3] - range[0]) * fraction;
    output[1] = range[1] + (range[4] - range[1]) * fraction;
    output[2] = range[2] + (range[5] - range[2]) * fraction;
}

void func_150E6FAC(f32 *output, u8 *actor) {
    void *node;
    u8 *record;
    f32 radius;
    s16 angle;
    f32 xOffset;
    f32 zOffset;

    if (func_1514ECE0(*(void **)(actor + 0x2F4), 0x16, &node)) {
        radius = func_150ADA68() * 100.0f + 80.0f;
        angle = func_150ADA20() & 0xFF;
        xOffset = func_151423D8((u8)(angle - 0x40));
        zOffset = func_151423D8((u8)angle);
        record = *(u8 **)((u8 *)node + 0x10);
        output[0] = (*(f32 *)(record + 0x38) * -80.0f + *(f32 *)(actor + 0x14)) + xOffset * radius;
        output[1] = (*(f32 *)(record + 0x3C) * -80.0f + *(f32 *)(actor + 0x18)) + 100.0f;
        output[2] = (*(f32 *)(record + 0x40) * -80.0f + *(f32 *)(actor + 0x1C)) + zOffset * radius;
    } else {
        output[0] = *(f32 *)(actor + 0x14);
        output[1] = *(f32 *)(actor + 0x18);
        output[2] = *(f32 *)(actor + 0x1C);
    }
}

void func_150E70CC(f32 *arg0, u8 *arg1) {
    arg0[0] = *(f32 *)(arg1 + 0x14);
    arg0[1] = *(f32 *)(arg1 + 0x18);
    arg0[2] = *(f32 *)(arg1 + 0x1C);
}

void func_150E70EC(s32 arg0, s32 arg1, f32 *vector, f32 *output) {
    output[0] = func_150484A0(vector[0], vector[2]);
    output[2] = func_150ADA68() * D_800A1310;
    output[4] = func_150ADA68() * D_800A1314;
    output[6] = func_150ADA68() * 0.5f;
    output[1] = func_150484A0(sqrtf(vector[2] * vector[2] + vector[0] * vector[0]), vector[1]) - D_800A1318;
    output[3] = func_150ADA68() * D_800A131C;
    output[5] = func_150ADA68() * D_800A1320;
    output[7] = func_150ADA68() * 0.5f;
}

void func_150E71E4(s32 arg0, s32 arg1, f32 *vector, f32 *output) {
    output[0] = func_150484A0(vector[0], vector[2]);
    output[2] = D_800A1324;
    output[4] = func_150ADA68() * D_800A1328;
    output[6] = func_150ADA68() * D_800A132C;
    output[1] = D_800A1330;
    output[3] = D_800A1334;
    output[5] = func_150ADA68() * D_800A1338;
    output[7] = func_150ADA68() * D_800A133C;
}

/* Choose a positioned or edge effect, then send the common event packet. */
void func_150E7290(u8 index, u8 slot, s32 context) {
    EffectPair113D60 pair;
    f32 position[2];
    RandomPacket113D60 packet;
    u32 durationWord;
    u32 flag4OrId;
    u32 flag2;
    u32 idWord;
    f32 sample;

    if (func_150ADA68() < D_800A1340) {
        /* Snapshot both words before the next random draw. */
        pair = D_80088A5C;
        if (func_150ADA68() < D_800A1344) {
            position[0] = func_150ADA68() * 300.0f + -150.0f;
            position[1] = func_150ADA68() * 200.0f + -100.0f;
            sample = func_150ADA68();
            /* Draw the ID, both optional flag bits and the duration in order. */
            idWord = (u32)func_150ADA20();
            flag2 = (func_150ADA20() & 1) ? 2 : 0;
            flag4OrId = (func_150ADA20() & 1) ? 4 : 0;
            durationWord = (u32)func_150ADA20();
            func_150E75A0(position, (sample * 150.0f + 200.0f) * D_800A1348,
                         (s16)(idWord % 201 + 500), (u8)(flag4OrId | flag2) | 9,
                         durationWord % 26 + 100, 255, 64, 3, pair.words, 2, slot, context);
        } else {
            sample = func_150ADA68();
            /* This path uses the flag temporary for the alternate effect ID. */
            flag4OrId = (u32)func_150ADA20();
            durationWord = (u32)func_150ADA20();
            func_150E76D0((sample * 100.0f + 150.0f) * D_800A134C,
                         (s16)(flag4OrId % 201 + 500), 9, (u8)(durationWord % 26 + 100),
                         255, 64, 3, pair.words, 2, slot, context);
        }
        func_10010F30(0x360, 0x7FFF, 0, 0, 0);
        func_15164F0C(1, index, 0, slot, context);
        packet.kind = 1;
        packet.duration = (u32)func_150ADA20() % 26 + 25;
        packet.mode = 1;
        packet.count = (u32)func_150ADA20() % 6 + 3;
        packet.index = -1;
        func_151D8868(&packet, 0, 255, 0);
    }
}

s32 func_150E75A0(f32 *position, f32 scale, s16 id, u8 flags, u8 duration,
                 u8 opacity, s16 size0, s16 size1, s32 *pair, s32 mode,
                 u8 slot, s32 context) {
    u8 tag[1];
    EmitterDescriptor113D60 descriptor;

    /* Retain the sampled tag across the two-word position copy. */
    tag[0] = D_80088A64;

    descriptor.position = *(EmitterPosition113D60 *)position;
    descriptor.tag = tag[0];
    descriptor.id = id;
    descriptor.flags = flags | 0x40;
    descriptor.size1 = size1;
    descriptor.field20 = 255;
    descriptor.field21 = 255;
    descriptor.kind = 4;
    descriptor.field1B = 255;
    descriptor.field1C = 230;
    descriptor.field1D = 190;
    descriptor.field1F = 255;
    descriptor.size0 = size0;
    descriptor.duration = duration;
    descriptor.scale[0] = scale;
    descriptor.scale[1] = scale;
    descriptor.field22 = 255;
    descriptor.field24 = 1;
    descriptor.field28 = 0;
    descriptor.field2C = 0;
    descriptor.field40 = 0;
    descriptor.field41 = 10;
    descriptor.field30 = 7;
    descriptor.field34 = 60;
    descriptor.field38 = 128;
    descriptor.field3C = 32;
    descriptor.opacity = opacity;
    return func_1515548C(&descriptor, 0, pair, mode, 0, slot, context);
}

/* Choose a random edge and submit its tag and position in a kind-5 descriptor. */
s32 func_150E76D0(f32 scale, s16 id, u8 flags, u8 duration, u8 opacity,
                 s16 size0, s16 size1, s32 *pair, s32 mode, u8 slot, s32 context) {
    u32 tagIndex;
    EmitterDescriptor113D60 descriptor;
    u8 variant;
    EffectTags113D60 sideTags;
    EffectTags113D60 topTags;

    variant = func_150ADA20() & 3;

    descriptor.id = id;
    descriptor.flags = flags & 0xFFF9;
    descriptor.size0 = size0;
    descriptor.size1 = size1;
    descriptor.kind = 5;
    descriptor.field1B = 255;
    descriptor.field1C = 230;
    descriptor.field1D = 190;
    descriptor.duration = duration;
    descriptor.field1F = 255;
    descriptor.field20 = 255;
    descriptor.field21 = 255;
    descriptor.field22 = 255;
    descriptor.opacity = opacity;
    descriptor.field24 = 1;
    descriptor.field28 = 0;
    descriptor.field2C = 0;
    descriptor.field40 = 0;
    descriptor.field41 = 10;
    descriptor.field30 = 7;
    descriptor.field34 = 60;
    descriptor.field38 = 128;
    descriptor.field3C = 32;
    descriptor.scale[1] = scale;
    descriptor.scale[0] = scale;

    /* Variants 0 and 1 fix X. Variants 2 and 3 fix Y. */
    switch (variant) {
    case 0:
    case 1:
        sideTags = D_80088A68;
        tagIndex = (u32)func_150ADA20() % 3;
        descriptor.tag = sideTags.words[tagIndex];
        descriptor.position.y = func_150ADA68() * 160.0f + -80.0f;
        switch (variant) {
        case 0:
            descriptor.position.x = 145.0f - scale;
            descriptor.flags |= 2;
            break;
        case 1:
            descriptor.position.x = scale - 145.0f;
            break;
        }
        break;
    case 2:
    case 3:
        topTags = D_80088A74;
        tagIndex = (u32)func_150ADA20() % 3;
        descriptor.tag = topTags.words[tagIndex];
        descriptor.position.x = func_150ADA68() * 260.0f + -130.0f;
        switch (variant) {
        case 2:
            descriptor.position.y = 110.0f - scale;
            descriptor.flags |= 4;
            break;
        case 3:
            descriptor.position.y = scale - 110.0f;
            break;
        }
        break;
    }
    return func_1515548C(&descriptor, 0, pair, mode, 0, slot, context);
}

void *func_150E7994(s16 count, f32 value, u8 slot, s32 context) {
    u8 *record;
    CurvePayload113D60 payload;
    RandomPacket113D60 packet;
    EmitterPosition113D60 controls[4];
    f32 *output;
    f32 parameter;
    f32 step;
    f32 weight2;
    f32 weight1;
    f32 weight0;
    f32 weight3;
    s16 i;

    if (count < 2) {
        return NULL;
    }
    func_1512D748(D_800DBFF0 + D_800BE9E8 * 0x9A0, 0, 1);
    packet.kind = 1;
    packet.duration = (u32)func_150ADA20() % 11 + 30;
    packet.count = 8;
    packet.index = -1;
    packet.mode = 1;
    func_151D8868(&packet, 0, 255, 0);

    payload.value = value;
    payload.count = count;
    payload.cursor = 0;
    payload.progress = 0.0f;
    record = (u8 *)func_151491F4(300, -1, 16, 1, 12, count * 8 + 16, slot, context);
    if (record != NULL) {
        memcpy(record + 0x28, &payload, sizeof(payload));
        controls[0].x = -146.0f;
        controls[0].y = func_150ADA68() * 160.0f - 80.0f;
        controls[1].x = -50.0f;
        controls[1].y = func_150ADA68() * 160.0f - 80.0f;
        controls[2].x = 50.0f;
        controls[2].y = func_150ADA68() * 160.0f - 80.0f;
        controls[3].x = 146.0f;
        controls[3].y = func_150ADA68() * 160.0f - 80.0f;
        parameter = -1.0f;
        step = 3.0f / (count - 1);
        output = (f32 *)(record + 0x38);
        for (i = 0; i < count; i++) {
            weight2 = func_15142B04(parameter);
            weight1 = func_15142AC0(parameter);
            weight0 = func_15142A80(parameter);
            weight3 = func_15142B44(parameter);
            output[i * 2] = ((weight0 * controls[0].x + weight1 * controls[1].x) +
                weight2 * controls[2].x) + controls[3].x * weight3;
            weight2 = func_15142B04(parameter);
            weight1 = func_15142AC0(parameter);
            weight0 = func_15142A80(parameter);
            weight3 = func_15142B44(parameter);
            output[i * 2 + 1] = ((weight0 * controls[0].y + weight1 * controls[1].y) +
                weight2 * controls[2].y) + controls[3].y * weight3;
            parameter += step;
        }
    }
    return record;
}

void func_150E7C9C(u8 *record) {
    CurvePayload113D60 *payload = (CurvePayload113D60 *)(record + 0x28);
    /* Only X/Y are initialized; the third slot retains the retail frame extent. */
    f32 position[3];
    f32 sample;
    s32 flag0;
    s32 flag1;

    payload->progress += payload->value * D_800BE9A4;
    while (payload->progress > 1.0f && payload->cursor != payload->count) {
        position[0] = ((f32 *)payload)[payload->cursor * 2 + 4];
        position[1] = ((f32 *)payload)[payload->cursor * 2 + 5];
        sample = func_150ADA68();
        flag0 = (func_150ADA20() & 1) ? 4 : 0;
        flag1 = (func_150ADA20() & 1) ? 2 : 0;
        func_150E75A0(position, sample * 12.0f + 30.0f, 300, (u8)(flag1 | flag0),
                     (u32)(func_150ADA68() * 25.0f + 100.0f), 255, 1, 255,
                     NULL, 0, record[0xC], record[1]);
        func_10010F30(0x360, 0x7FFF, (u8)(position[0] * 0.4315068424f + 64.0f), 0, 0);
        payload->progress -= 1.0f;
        payload->cursor++;
    }
    if (payload->cursor >= payload->count) {
        *(s16 *)(record + 0xE) = -1;
    }
}

typedef struct {
    u32 flags;
    s16 lifetime;
    u8 kind, mode;
    u32 zero08, zero0C;
    u8 intensity, alpha, r, g, b, opacity, zero16, layer;
    u32 texture, reserved1C;
    u8 mask, reserved21;
    s16 size, field24;
} SurfaceSprite;

struct210 *func_1513C650(s32, u8, u8, s32, f32, f32, f32, f32, f32, u8, u8, s32, s32, s32, u8, s32);

/* Emit a tinted surface sprite with a randomized rotation and variant. */
void func_150E7FEC(f32 scale, u8 intensity, s16 *surface, void *position, s16 lifetime,
                   u8 enable, u8 alternate, u8 red, u8 green, u8 blue, u8 channel, s32 request) {
    struct17 *point = position;
    SurfaceSprite sprite;
    s32 mode, mask;
#if !defined(__sgi) || defined(__GNUC__)
    struct17 coords;
    u32 rotation, low, high;
#endif

    sprite.size = 20;
    sprite.field24 = 12;
    sprite.kind = 79;
    sprite.mode = 0;
    sprite.flags = (lifetime == -1 ? 0 : 1) | (enable ? 0x400 : 0) | 0x8000 | 0x1000 | 0x200 | 0x100 | 0x40000;
    sprite.lifetime = lifetime == -1 ? 300 : lifetime + 20;
    sprite.zero08 = 0;
    sprite.zero0C = 0;
    sprite.intensity = intensity;
    sprite.alpha = 255;
    sprite.r = red;
    sprite.g = green;
    sprite.b = blue;
    sprite.opacity = 255;
    sprite.texture = (alternate ? 2 : 1) + 0x480000;
    sprite.zero16 = 0;
    sprite.layer = 6;
    if (enable) {
        mode = 3;
        mask = 255;
    } else {
        mode = 0;
        mask = 0;
    }
    /* IDO evaluates these draws from left to right. Make that order
     * explicit on hosts with a different argument evaluation order. */
#if !defined(__sgi) || defined(__GNUC__)
    rotation = func_150ADA20();
    low = func_150ADA20();
    high = func_150ADA20();
    memcpy(&coords, position, sizeof(coords));
    point = &coords;
#endif
    func_1513C650((s32)&sprite, 0, 0, (s32)surface, point->unk0, point->unk4, point->unk8,
                  scale, scale,
#if defined(__sgi) && !defined(__GNUC__)
                  func_150ADA20() & 255,
                  (func_150ADA20() & 1) + ((func_150ADA20() & 1) << 1),
#else
                  rotation & 255, (low & 1) + ((high & 1) << 1),
#endif
                  mode, mask, 0, channel, request);
}

void func_150E81A8(u8 index, u8 slot, s32 context) {
    WorldPosition113D60 position;
    WorldEmitterDescriptor113D60 descriptor;
    RandomPacket113D60 packet;

    if (index == 4 || index == 5 || index == 6 || index == 7) {
        position = D_800A1290[index];
        position.y += 200.0f;
        func_151D3FF4(&position, slot, context);
        descriptor.field00 = 0;
        descriptor.field02 = 255;
        descriptor.field04 = -64;
        descriptor.field06 = 77;
        descriptor.field08 = 10;
        descriptor.field0C = 5;
        descriptor.position = position;
        descriptor.field1C = 252.0f;
        descriptor.field20 = 117.0f;
        descriptor.field24 = 308.0f;
        descriptor.field28 = 256.0f;
        descriptor.field2C = D_800A1354;
        descriptor.field30 = D_800A1358;
        descriptor.field34 = 4;
        descriptor.field38 = 7;
        descriptor.field3C = 27.0f;
        descriptor.field40 = D_800A135C;
        descriptor.field44 = D_800A1360;
        descriptor.field48 = D_800A1364;
        descriptor.field4C = 25;
        descriptor.field4E = 15;
        descriptor.field50 = 100;
        descriptor.field52 = 100;
        descriptor.field54 = 12;
        descriptor.field56 = 20;
        descriptor.field58 = 0;
        func_1514FCE8(&descriptor, slot, context);
        packet.kind = 1;
        packet.duration = (u32)func_150ADA20() % 11 + 30;
        packet.count = 8;
        packet.index = -1;
        packet.mode = 1;
        func_151D8868(&packet, 0, 255, 0);
    }
}

/* A duration of -1 initializes the timer to 300 with countdown disabled. */
void func_150E83AC(struct17 *position, s16 duration, u8 slot, s32 context) {
    struct {
        struct17 position;
        f32 field0C;
    } payload;
    void *record;

    payload.position = *position;
    payload.field0C = 0.0f;
    record = func_15149130(duration == -1 ? 300 : duration, -1, 0x28, -1,
                           duration == -1 ? 0 : 1, 0, sizeof(payload), slot, context);
    if (record != NULL) {
        memcpy((u8 *)record + 0x28, &payload, sizeof(payload));
    }
}

extern f32 D_800A1368, D_800A136C, D_800A1370;

typedef struct { f32 x, y, z; } ParticlePoint113D60;

typedef struct {
    u32 flags00, zero04;
    s16 code08, lifetime;
    u32 zero0C, zero10;
    u8 rgba14[4], rgba18[4];
    u8 value1C, paletteIndex;
    s16 value1E, value20, value22;
    f32 scale, extentX, extentY;
    ParticlePoint113D60 position, velocity, acceleration;
    f32 parameter;
    u32 flags58, reserved5C;
    u8 value60, value61, value62;
    s8 value63, value64, value65;
    u8 reserved66[2];
    s16 reserved68;
    u8 reserved6A[2];
    f32 reserved6C;
} PointParticleDefinition113D60;

typedef struct {
    u8 first, second, width, height;
    f32 offsetX, offsetY;
} PointParticleExtra113D60;

typedef struct {
    ParticlePoint113D60 position;
    f32 accumulator;
} PointParticleEmitter113D60;

void *func_15130280(void *, u8, void *, s32, u8, s32);

/* Callback 40 emits particles at the saved point and retains the fractional remainder. */
void func_150E8470(struct260 *record) {
    f32 zero;
    PointParticleDefinition113D60 definition;
    PointParticleExtra113D60 extra;
    register PointParticleEmitter113D60 *emitter;
    u8 *effect;
    u8 firstFlag;

    emitter = (PointParticleEmitter113D60 *)((u8 *)record + 0x28);
    emitter->accumulator += (D_800A1368 + func_150ADA68() * D_800A136C) * D_800BE9A4;
    if (emitter->accumulator > 1.0f) {
        zero = 0.0f;
        extra.first = 0;
        extra.second = 0;
        definition.paletteIndex = 0x6C;
        definition.code08 = 0x5103;
        definition.flags00 = 0x200005;
        definition.value1E = 115;
        definition.value20 = 2;
        definition.flags58 = 0x80DE07;
        definition.value60 = 8;
        definition.value61 = 6;
        definition.zero04 = 0;
        definition.zero0C = 0;
        definition.zero10 = 0;
        definition.value62 = 25;
        definition.value63 = -1;
        definition.value64 = -1;
        definition.value65 = 0;
        definition.value22 = 115;
        definition.rgba14[0] = 36;
        definition.rgba14[1] = 34;
        definition.rgba14[2] = 17;
        definition.rgba14[3] = 255;
        definition.rgba18[0] = 123;
        definition.rgba18[1] = 147;
        definition.rgba18[2] = 170;
        definition.value1C = 255;
        definition.scale = D_800A1370;
        definition.velocity.x = zero;
        definition.position = emitter->position;
        definition.velocity.y = zero;
        definition.velocity.z = zero;
        definition.acceleration.x = zero;
        definition.acceleration.y = zero;
        definition.acceleration.z = zero;
        do {
            extra.width = func_150ADA20() % 5U + 4;
            extra.height = func_150ADA20() % 5U + 4;
            extra.offsetX = func_150ADA68() * 13.0f;
            extra.offsetY = func_150ADA68() * 13.0f;
            definition.parameter = (func_150ADA68() * 40.0f + 68.0f) * 0.001f;
            definition.flags58 &= ~0xC0U;
            firstFlag = (func_150ADA20() & 1U) ? 0x80 : 0;
            definition.flags58 |= ((func_150ADA20() & 1U) ? 0x40 : 0) | firstFlag;
            definition.rgba18[3] = func_150ADA20() % 156U + 100;
            definition.lifetime = func_150ADA20() % 34U + 141;
            definition.extentX = definition.extentY = func_150ADA68() * 71.0f + 80.0f;
            effect = func_15130280(&definition, 1, 0, sizeof(extra), ((u8 *)record)[0xC], ((u8 *)record)[1]);
            if (effect != 0) {
                memcpy(effect + 0xA8, &extra, sizeof(extra));
            }
            emitter->accumulator -= 1.0f;
        } while (emitter->accumulator > 1.0f);
    }
}

s32 func_150E8824(u8 *arg0, u8 arg1) {
    func_15131828(arg0, arg0 + 0xAC, arg0 + 0xA8, arg0 + 0xAA);
    return 1;
}

void func_150E8854(void) {
    f32 payload;
    void *result;

    payload = 10.0f;
    result = func_15149130(0x12C, -1, 0x35, -1, 0, 0, 4, 0xFF, 1);
    if (result != 0) {
        memcpy((u8 *) result + 0x28, &payload, 4);
    }
}

void func_150E88C0(u8 *arg0) {
    f32 *timer = (f32 *) (arg0 + 0x28);

    *timer -= D_800BE9A4;
    if (*timer < 0.0f) {
        *timer = func_150ADA68() * D_800A1378 + 201.0f;
        func_150E8930();
    }
}

void func_150E8930(void) {
    EventPair113D60 pair = *(EventPair113D60 *)D_80088A80;
    RandomPacket113D60 packet;

    func_15169260(&pair, 2, 0, 0x1B);
    func_15164F0C(0, D_800BE9EB, 0, 0xFF, 1);
    packet.kind = 1;
    packet.duration = (u32)func_150ADA20() % 21 + 20;
    packet.mode = 1;
    packet.count = (u32)func_150ADA20() % 6 + 3;
    packet.index = -1;
    func_151D8868(&packet, 0, 255, 1);
    if (D_800DCDC4 != NULL) {
        func_150E8A80();
    }
    if (D_800DCDC4 != NULL) {
        func_150E90DC();
    }
    func_10010F30(0x4C8, 0x7FFF, 0x40, (s16)(0x200 - (func_150ADA20() & 0x400)), 0);
    func_10010F30(0x4CD, 0x5DC0, 0x40, (s16)(0x200 - (func_150ADA20() & 0x400)), 0);
}

void func_150E8A80(void) {
    void *result;
    EventPayload113D60 payload;

    payload.field00 = D_800A137C;
    payload.field04 = D_800A1380;
    payload.field08 = 0.0f;
    result = func_15149130((s16)((u32)func_150ADA20() % 41 + 30), -1, 0x33, -1,
                          1, 0, 12, 0xFF, 1);
    if (result != NULL) {
        memcpy((u8 *)result + 0x28, &payload, 12);
    }
}

void func_150E8B1C(u8 *record) {
    void *result;
    f32 limit;
    f32 first;
    f32 second;
    EventPayload113D60 *payload;
    EventWeightNode113D60 *node;
    f32 *origin;
    f32 fraction;
    f32 dx;
    f32 dy;
    f32 dz;
    EventPositionPayload113D60 child;

    origin = func_15144B34(D_800BE9E8);
    fraction = func_150ADA68();
    payload = (EventPayload113D60 *)(record + 0x28);
    payload->field08 += ((payload->field00 + fraction * payload->field04) * D_800BE9A4) * D_800DCD90;
    if (payload->field08 > 1.0f) {
        second = D_800A1384;
        first = D_800A1388;
        limit = D_800A138C;

        do {
            fraction = func_150ADA68();
            fraction *= D_800DCD90;
            node = (EventWeightNode113D60 *)D_800DCDC4;
            while (node->weight < fraction) {
                fraction -= node->weight;
                node = node->next;
            }
            func_1514470C(node->descriptor, &child.position);
            dx = child.position.x - origin[0];
            dy = child.position.y - origin[1];
            dz = child.position.z - origin[2];
            if ((dx * dx + dy * dy) + dz * dz < limit) {
                s16 duration;

                child.parameters.field00 = first;
                child.parameters.field04 = second;
                child.parameters.field08 = 0.0f;
                duration = (u32)func_150ADA20() % 13 + 5;
                result = func_15149130(duration, -1, 0x34, -1,
                                      1, 0, 24, record[0xC], record[1]);
                if (result != NULL) {
                    memcpy((u8 *)result + 0x28, &child, 24);
                }
            }
            payload->field08 -= 1.0f;
        } while (payload->field08 > 1.0f);
    }
}

/* Emit a child for each full step strictly above the threshold. */
void func_150E8D5C(u8 *record) {
    EventPositionPayload113D60 *payload = (EventPositionPayload113D60 *)(record + 0x28);
    ChildEmissionDescriptor113D60 descriptor;
    f32 secondAngle;
    f32 bonus;
    f32 sample;

    /* Consume the first draw before reading the rates or accumulator. */
    sample = func_150ADA68();
    payload->parameters.field08 +=
        (payload->parameters.field00 + sample * payload->parameters.field04) * D_800BE9A4;
    if (payload->parameters.field08 > 1.0f) {
        const f32 savedBonus = 0.9701f;

        /* Reserved bytes have no retail initializer; write only defined fields. */
        descriptor.field1D = 0x16;
        descriptor.field08 = 0xE01;
        descriptor.field00 = 0x200005;
        descriptor.field04 = 0;
        descriptor.field0C = 0;
        descriptor.field10 = 0;
        descriptor.flags = 0x801E05;
        descriptor.field60 = 3;
        descriptor.field61 = 3;
        descriptor.field62 = 0x1A;
        descriptor.field63 = -1;
        descriptor.field3C = 0.0f;
        descriptor.field40 = 0.0f;
        descriptor.field44 = 0.0f;
        descriptor.field54 = 0.0f;
        descriptor.field17 = 255;
        descriptor.field1C = 255;
        descriptor.field1E = 30;
        descriptor.field20 = 8;
        descriptor.field48 = 0.0f;
        descriptor.field50 = 0.0f;

        do {
            void *result;
            s32 firstFlag;
            s32 secondFlag;

            /* Copy the bonus into a fresh payload for each allocation attempt. */
            bonus = savedBonus;
            descriptor.field22 = descriptor.field0A = ((u32)func_150ADA20() & 15) + 40;
            descriptor.field1B = (u32)func_150ADA20() % 119 + 100;
            sample = func_150ADA68() * 59.0f + 80.0f;
            descriptor.field28 = sample;
            descriptor.field2C = sample;
            sample = func_150ADA68();
            descriptor.field24 = (sample * 3727.0f + 99979.0f) * 0.00001f;
            descriptor.flags &= ~0xC0;
            firstFlag = (func_150ADA20() & 1) ? 0x80 : 0;
            secondFlag = (func_150ADA20() & 1) ? 0x40 : 0;
            descriptor.flags |= secondFlag | firstFlag;
            descriptor.field18 = 0x44;
            descriptor.field19 = 0x3C;
            descriptor.field1A = 0x27;
            descriptor.field14 = 0xF;
            descriptor.field15 = 0x11;
            descriptor.field16 = 5;
            sample = func_150ADA68();
            secondAngle = func_150ADA68();
            func_151436B4(sample * 6.2831855f, secondAngle * 6.2831855f,
                          func_150ADA68() * 20.0f, &descriptor.position);
            descriptor.position.x += payload->position.x;
            descriptor.position.y += payload->position.y;
            descriptor.position.z += payload->position.z;
            sample = func_150ADA68();
            descriptor.field4C = (sample * 471.0f + -1242.0f) * 0.01f;
            result = func_15130374(&descriptor, 0, 4, record[0xC], record[1]);
            if (result != NULL) {
                memcpy((u8 *)result + 0xA8, &bonus, 4);
            }
            payload->parameters.field08 -= 1.0f;
        } while (payload->parameters.field08 > 1.0f);
    }
}

void func_150E90DC(void) {
    void *result;
    EventPayload113D60 payload;

    payload.field00 = D_800A13B0;
    payload.field04 = D_800A13B4;
    payload.field08 = 0.0f;
    result = func_15149130((s16)((u32)func_150ADA20() % 26 + 5), -1, 0x36, -1,
                          1, 0, 12, 0xFF, 1);
    if (result != NULL) {
        memcpy((u8 *)result + 0x28, &payload, 12);
    }
}

void func_150E9178(u8 *record) {
    void *result;
    f32 limit;
    f32 first;
    f32 second;
    f32 parameter;
    EventPayload113D60 *payload;
    EventWeightNode113D60 *node;
    f32 *origin;
    f32 fraction;
    f32 dx;
    f32 dy;
    f32 dz;
    ExtendedEventPositionPayload113D60 child;

    origin = func_15144B34(D_800BE9E8);
    fraction = func_150ADA68();
    payload = (EventPayload113D60 *)(record + 0x28);
    payload->field08 += ((payload->field00 + fraction * payload->field04) * D_800BE9A4) * D_800DCD90;
    if (payload->field08 > 1.0f) {
        parameter = D_800A13B8;
        second = D_800A13BC;
        first = D_800A13C0;
        limit = D_800A13C4;

        do {
            fraction = func_150ADA68();
            fraction *= D_800DCD90;
            node = (EventWeightNode113D60 *)D_800DCDC4;
            while (node->weight < fraction) {
                fraction -= node->weight;
                node = node->next;
            }
            func_1514470C(node->descriptor, &child.payload.position);
            dx = child.payload.position.x - origin[0];
            dy = child.payload.position.y - origin[1];
            dz = child.payload.position.z - origin[2];
            if ((dx * dx + dy * dy) + dz * dz < limit) {
                s16 duration;

                /* Retail leaves the reserved bytes unspecified. */
                child.payload.parameters.field00 = first;
                child.payload.parameters.field04 = second;
                child.payload.parameters.field08 = 0.0f;
                child.field18 = parameter;
                child.field30 = 0;
                child.field34 = 0;
                child.field35 = 0;
                child.field38 = 0;
                duration = (u32)func_150ADA20() % 13 + 5;
                result = func_15149130(duration, -1, 0x37, -1,
                                      1, 0, 60, record[0xC], record[1]);
                if (result != NULL) {
                    memcpy((u8 *)result + 0x28, &child, 60);
                }
            }
            payload->field08 -= 1.0f;
        } while (payload->field08 > 1.0f);
    }
}

/* Emit extended children for records dispatched through slot 0x37. */
void func_150E93DC(u8 *record) {
    EventPositionPayload113D60 *payload = (EventPositionPayload113D60 *)(record + 0x28);
    ExtendedChildEmissionDescriptor113D60 descriptor;
    f32 sample;
    u32 extra[7];

    sample = func_150ADA68();
    payload->parameters.field08 +=
        (payload->parameters.field00 + sample * payload->parameters.field04) * D_800BE9A4;
    if (payload->parameters.field08 > 1.0f) {
        const f32 spread = 27374.0f;

        /* Retail leaves descriptor holes and the extra payload unspecified. */
        descriptor.field00 = 0.0f;
        descriptor.field04 = 1.0f;
        descriptor.field1C = 1.0f;
        descriptor.field20 = 1.0f;
        descriptor.field24 = 1.0f;
        descriptor.flags = 0x49E8;
        descriptor.field34 = 0.0f;
        descriptor.field38 = 0.0f;
        descriptor.field3C = 0.0f;
        descriptor.field44 = 0.0f;
        descriptor.field58 = 0;
        descriptor.field5C = 0;
        descriptor.field60 = 255;
        descriptor.field62 = 0;
        descriptor.field63 = 0;
        descriptor.field64 = 0;
        descriptor.field65 = 0;
        descriptor.field66 = 0;
        descriptor.field67 = 0;
        descriptor.field68 = 2;
        descriptor.field6A = 2;
        descriptor.field6C = 0;
        descriptor.field70 = 0;
        descriptor.field72 = 1;
        descriptor.field74 = 255;

        do {
            void *result;
            f32 secondAngle;
            /* The resource table has one choice, but selecting it still consumes a draw. */
            s32 index = (u32)func_150ADA20() % 1;

            descriptor.resource = D_800A12F0[index];
            /* The draw precedes the scale table read. */
            sample = func_150ADA68();
            descriptor.field0C = ((sample * 351.0f + 400.0f) * D_800A12F4[index]) * 0.001f;
            descriptor.field08 = descriptor.field0C;
            descriptor.field10 = func_150ADA68() * 360.0f;
            descriptor.field14 = func_150ADA68() * 360.0f;
            descriptor.field18 = func_150ADA68() * 360.0f;
            descriptor.field4C = (func_150ADA68() * 423.0f + -1401.0f) * 0.001f;
            /* Retail consumes another draw even though the lifetime is fixed. */
            func_150ADA20();
            descriptor.field54 = 100;
            descriptor.field40 = (func_150ADA68() * spread + -13687.0f) * 0.001f;
            descriptor.field48 = (func_150ADA68() * spread + -13687.0f) * 0.001f;
            sample = func_150ADA68();
            secondAngle = func_150ADA68();
            func_151436B4(sample * 6.2831855f, secondAngle * 6.2831855f,
                          func_150ADA68() * 50.0f, &descriptor.position);
            descriptor.position.x += payload->position.x;
            descriptor.position.y += payload->position.y;
            descriptor.position.z += payload->position.z;
            descriptor.field61 = 8;
            result = func_15132A4C(&descriptor, 3, 0xFF, 0x1C, record[0xC], record[1]);
            if (result != NULL) {
                memcpy((u8 *)result + 0x170, extra, 0x1C);
            }
            payload->parameters.field08 -= 1.0f;
        } while (payload->parameters.field08 > 1.0f);
    }
}

/* Constructor copies 0x28 bytes, including unassigned fields. Extra local
 * space retains retail stack placement. */
typedef struct HeightEmissionDescriptor113D60 {
    u32 flags; s16 lifetime; u8 kind, field07;
    u32 field08, field0c; u8 field10, field11, field12, field13, field14, field15;
    u8 field16, field17; u32 resource; u8 untouched1c[6];
    s16 field22, field24; u8 untouched26[2]; u8 scratch28[4];
} HeightEmissionDescriptor113D60;
struct Motion15F680;
s32 func_151337C0(struct Motion15F680 *);
struct210 *func_1513C73C(s32, u8, u8, s32, f32, f32, f32, f32, f32,
                         u8, u8, s32, u8, s32);
/* Advance motion and emit an effect below the height limit. */
s32 func_150E971C(u8 *actor) {
    HeightEmissionDescriptor113D60 descriptor;
    f32 range;
    u8 *state;
    s32 random;
    func_151337C0((struct Motion15F680 *)actor);
    state = actor + 0x170;
    if (*(f32 *)(actor + 0x3C) < *(f32 *)state) {
        if ((*(u32 *)(state + 4) & 31) == 10) {
            range = func_150ADA68() * 20.0f + 20.0f;
            descriptor.kind = 11;
            descriptor.flags = 0x9701;
            descriptor.lifetime = 100;
            descriptor.field07 = 0;
            descriptor.field08 = 0;
            descriptor.field0c = 0;
            descriptor.field10 = 255;
            descriptor.field11 = 255;
            descriptor.field12 = 255;
            descriptor.field13 = 255;
            descriptor.field14 = 255;
            descriptor.field15 = 255;
            descriptor.resource = 0x3B0003;
            descriptor.field16 = 0;
            descriptor.field17 = 7;
            descriptor.field22 = 20;
            descriptor.field24 = 12;
            random = func_150ADA20();
            func_1513C73C((s32)&descriptor, 0, 0, (s32)(state + 8),
                *(f32 *)(actor + 0x38), *(f32 *)state + 5.0f,
                *(f32 *)(actor + 0x40), range, range, (random & 255), 0, 0,
                actor[0x0c], actor[1]);
        }
        return 0;
    }
    return 1;
}
