#include <ultra64.h>
#include "structs.h"
typedef struct { f32 x, y, z; } GroundEffectPosition1BF090;
typedef struct HeightResult71820 {
    f32 height;
    s16 vertices[9];
    s16 pad16;
    u32 metadata;
    u8 flags, state;
    u16 pad1E;
    s32 value;
} HeightResult71820;
typedef struct HeightActor71820 HeightActor71820;
typedef struct {
    u8 *owner;
    u8 identity;
    GroundEffectPosition1BF090 position;
    s32 channel;
    f32 zero, value1C, value20;
    HeightResult71820 surface;
    f32 value48, value4C;
    s16 value50, value52;
    u8 value54, value55;
    f32 value58, value5C, value60;
    u8 value64;
} OwnerGroundEffect1BF090;
void func_1504715C(HeightResult71820 *, HeightActor71820 *);
struct260 *func_15149130(s16, s8, s8, s8, u8, u8, struct37 *, u8, s32);
void *memcpy(void *, const void *, u32);

void func_15131C84(u8 *, s8 *, f32, f32 *, f32 *, f32 *);

/* Ground effects for asm/1BF090.s. */

/* Build the owner's surface snapshot and create a 104-byte ground effect. */
void *func_15191BE0(u8 *owner, GroundEffectPosition1BF090 *position, u8 channel,
                   f32 value1C, f32 value20, s16 lifetime, f32 value48, f32 value4C,
                   s16 value50, s16 value52, u8 value54, u8 value55,
                   f32 value58, f32 value5C, f32 value60, u8 value64,
                   u8 priority, s32 context) {
    u8 *created;
    OwnerGroundEffect1BF090 packet;

    if (owner == NULL) {
        return NULL;
    }
    packet.owner = owner;
    packet.identity = owner[0x3B];
    packet.position = *position;
    packet.channel = channel << 6;
    packet.value1C = value1C;
    packet.zero = 0.0f;
    packet.value20 = value20;
    func_1504715C(&packet.surface, (HeightActor71820 *)owner);
    packet.value48 = value48;
    packet.value4C = value4C;
    packet.value50 = value50;
    packet.value52 = value52;
    packet.value54 = value54;
    packet.value55 = value55;
    packet.value58 = value58;
    packet.value5C = value5C;
    packet.value60 = value60;
    packet.value64 = value64;
    created = (u8 *)func_15149130(lifetime == -1 ? 300 : lifetime,
                                 -1, 29, -1, lifetime == -1 ? 0 : 1,
                                 29, (struct37 *)sizeof(packet), priority, context);
    if (created != NULL) {
        memcpy(created + 0x28, &packet, sizeof(packet));
    }
    return created;
}

typedef struct { s16 vertices[9]; } SurfaceTriangle1519203C;
extern f32 D_800A80E8, D_800A80EC, D_800A80F0, D_800BE9A4;
void func_15143134(f32 *, f32 *, u8 *);
s32 func_1514672C(struct17 *);
s32 func_15046F84(f32 *, u16, f32, HeightResult71820 *);
s32 func_150ADA20(void);
f32 func_150ADA68(void);
void *func_1519203C(GroundEffectPosition1BF090 *position, GroundEffectPosition1BF090 *velocity,
                    f32 value, s16 lifetime, u8 first, u8 second, f32 scale, s32 unusedMode,
                    f32 value10, SurfaceTriangle1519203C *triangle, u8 variant, u8 slot, s32 context);

/* Update ground effect 29 and emit particles while the parent transform exists. */
void func_15191D54(struct260 *effect) {
    OwnerGroundEffect1BF090 *state;
    u8 *owner;
    GroundEffectPosition1BF090 position;
    s32 mode;
    GroundEffectPosition1BF090 velocity;
    f32 height;
    f32 sample;

    state = (OwnerGroundEffect1BF090 *)((u8 *)effect + 0x28);
    owner = state->owner;
    if (*(s32 *)owner == 0 || state->identity != owner[0x3B]) {
        effect->unkE = -1;
        return;
    }
    sample = func_150ADA68();
    state->zero += (state->value1C + sample * state->value20) * D_800BE9A4;
    if (state->zero > 1.0f) {
        if (*(u8 **)(owner + 0x1D4) != NULL) {
            func_15143134(&state->position.x, &position.x, *(u8 **)(owner + 0x1D4) + state->channel);
            if (state->value60 > 0.0f) {
                if (!func_1514672C((struct17 *)&position)) {
                    height = D_800A80E8;
                } else {
                    sample = D_800A80EC;
                    if (func_15046F84(&position.x, 0, sample, &state->surface)) {
                        height = state->surface.height;
                    } else {
                        height = sample;
                    }
                }
            } else {
                height = D_800A80F0;
            }
            do {
                mode = func_150ADA68() < state->value60 ? 1 : 0;
                velocity.x = 0.0f;
                velocity.y = 0.0f;
                velocity.z = 0.0f;
                /* IDO evaluates these arguments left to right. Preserve that draw order on hosts. */
#if defined(__sgi) && !defined(__GNUC__)
                func_1519203C(&position, &velocity, func_150ADA68() * state->value4C + state->value48,
                              (u32)func_150ADA20() % (state->value52 + 1) + state->value50,
                              (u32)func_150ADA20() % (state->value55 + 1) + state->value54, 255,
                              func_150ADA68() * state->value5C + state->value58, mode, height,
#else
                f32 valueDraw = func_150ADA68();
                u32 lifeDraw = func_150ADA20();
                u32 colorDraw = func_150ADA20();
                f32 scaleDraw = func_150ADA68();
                func_1519203C(&position, &velocity, valueDraw * state->value4C + state->value48,
                              lifeDraw % (state->value52 + 1) + state->value50,
                              colorDraw % (state->value55 + 1) + state->value54, 255,
                              scaleDraw * state->value5C + state->value58, mode, height,
#endif
                              (SurfaceTriangle1519203C *)state->surface.vertices,
                              state->value64, ((u8 *)effect)[0xC], ((u8 *)effect)[1]);
                state->zero -= 1.0f;
            } while (state->zero > 1.0f);
        } else {
            /* Consume elapsed intervals even when the transform is missing. */
            while (state->zero > 1.0f) {
                state->zero -= 1.0f;
            }
        }
    }
}

typedef struct {
    u32 type, field04;
    s16 mode, lifetime;
    u32 field0C, field10;
    u8 red, green, blue, alpha, field18, field19, field1A, field1B, field1C, effectId;
    s16 field1E, field20, field22;
    f32 scale, width, height;
    GroundEffectPosition1BF090 position, offset, velocity;
    f32 value54;
    u32 flags;
    u8 reserved5C[4];
    u8 field60, field61, field62;
    s8 field63, field64;
    u8 field65, reserved66[10];
} SurfaceDescriptor1519203C;
typedef struct {
    f32 scale;
    u8 seedX, seedY, rateX, rateY;
    f32 sizeX, sizeY, value10;
    SurfaceTriangle1519203C triangle;
    /* The factory receives 40 bytes, including the untouched byte after variant. */
    u8 variant;
} SurfacePayload1519203C;

extern f32 D_800A80F4, D_800A80F8;
extern u8 (*D_8008FCD0[])(void);
void *func_15130374(void *, u8, s32, u8, s32);

/* Build a surface effect and attach its triangle and randomized dimensions. */
void *func_1519203C(GroundEffectPosition1BF090 *position, GroundEffectPosition1BF090 *velocity,
                    f32 value, s16 lifetime, u8 first, u8 second, f32 scale, s32 unusedMode,
                    f32 value10, SurfaceTriangle1519203C *triangle, u8 variant, u8 slot, s32 context) {
    u8 *created;
    SurfaceDescriptor1519203C packet;
    SurfacePayload1519203C payload;
    u32 draw;
    s32 flag;

    packet.mode = 0x4401;
    packet.type = 0x200005;
    packet.field04 = 0;
    packet.field0C = 0;
    packet.field10 = 0;
    packet.red = 0;
    packet.green = 0;
    packet.blue = 0;
    packet.alpha = 255;
    packet.field18 = 0;
    packet.field19 = 0;
    packet.field1A = 0;
    packet.field1B = first;
    packet.field1C = second;
    packet.position = *position;
    packet.offset.x = 0.0f;
    packet.offset.y = 0.0f;
    packet.offset.z = 0.0f;
    packet.velocity = *velocity;
    packet.value54 = value;
    packet.field22 = 1;
    packet.scale = 1.0f;
    /* Keep the two random flag draws in order. */
    draw = func_150ADA20();
    flag = (draw & 1) ? 0x40 : 0;
    packet.flags = 0xC207 | ((func_150ADA20() & 1) ? 0x80 : 0) | flag | 0x10000;
    packet.lifetime = lifetime + 18;
    packet.field1E = 18;
    packet.field20 = 14;
    packet.field60 = 6;
    packet.field61 = 8;
    packet.field62 = 15;
    packet.field63 = -1;
    packet.field64 = -1;
    packet.field65 = 3;
    payload.seedX = func_150ADA20();
    payload.seedY = func_150ADA20();
    /* Select the effect before drawing its rates and dimensions. */
    packet.effectId = D_8008FCD0[variant]();
    payload.scale = packet.width = packet.height = scale;
    payload.rateX = func_150ADA20() % 6U + 5;
    payload.rateY = func_150ADA20() % 6U + 5;
    payload.sizeX = (func_150ADA68() * 0.25f + D_800A80F4) * payload.scale;
    payload.sizeY = (func_150ADA68() * 0.25f + D_800A80F8) * payload.scale;
    payload.value10 = value10;
    payload.triangle = *triangle;
    payload.variant = variant;
    created = func_15130374(&packet, 1, sizeof(payload), slot, context);
    if (created != NULL) {
        memcpy(created + 0xA8, &payload, sizeof(payload));
    }
    return created;
}

s32 func_15192308(u8 *arg0, s32 arg1) {
    func_15131C84(arg0 + 0xAC, (s8 *)(arg0 + 0xAE), *(f32 *)(arg0 + 0xA8),
                  (f32 *)(arg0 + 0xB0), (f32 *)(arg0 + 0x38), (f32 *)(arg0 + 0x3C));
    return 1;
}

typedef struct {
    f32 scale;
    u8 reserved4[0xC];
    f32 groundHeight;
    u8 burstInput[0x12];
    u8 preset;
} GroundContactMotion1BF090;

typedef struct {
    u8 reserved0;
    u8 context;
    u8 reserved2[0xA];
    u8 channel;
    u8 reservedD[0x1E];
    u8 mode;
    u8 reserved2C[0x14];
    vertex position;
    u8 reserved4C[0x5C];
    GroundContactMotion1BF090 motion;
} GroundContactEffect1BF090;

extern f32 D_800A80FC, D_800A8100, D_800A8104, D_800A8108;
extern f32 D_800A810C, D_800A8110, D_800A8114, D_800A8118;
void func_151436B4(f32, f32, f32, vertex *);
void func_151D9B8C(u8, f32, u8, s32, struct17 *, s16, u8, u8, u8, u8, s32);
u8 *func_151DA6F8(void *, void *, f32, s16, u8, f32, s32, u8,
    f32, f32, u8, u8, s32, s16, s16, s32, u8, s32);

/* End the effect at ground contact and publish its burst and randomized trail. */
s32 func_15192358(GroundContactEffect1BF090 *effect, s32 context) {
    u8 keep;
    struct17 position;
    vertex velocity;
    f32 first;
    f32 second;
    f32 third;
    f32 scale;
    u32 durationSample;
    u32 selectorSample;
    GroundContactMotion1BF090 *motion;

    keep = 1;
    motion = &effect->motion;
    if (effect->position.y < motion->groundHeight) {
        keep = 0;
        position.unk0 = effect->position.x;
        position.unk4 = motion->groundHeight + 2.0f;
        position.unk8 = effect->position.z;
        func_151D9B8C(motion->preset, motion->scale * D_800A80FC,
            effect->mode, (s32)motion->burstInput, &position,
            100, 0, 1, 0, effect->channel, effect->context);
        first = func_150ADA68();
        second = func_150ADA68();
        third = func_150ADA68();
        func_151436B4(first * D_800A8104,
            (second * 1000.0f + D_800A8108) * D_800A8100,
            (third * D_800A810C + D_800A8110) * D_800A8100, &velocity);
        scale = func_150ADA68();
        durationSample = (u32)func_150ADA20();
        selectorSample = (u32)func_150ADA20();
        func_151DA6F8(&position, &velocity, scale * D_800A8114 + D_800A8114,
            (s16)(durationSample % 21U + 35U), effect->mode,
            motion->scale * D_800A8118, selectorSample % 7U + 5U,
            0, 1.0f, 1.0f, 1, motion->preset, 0, 16, 15, 0,
            effect->channel, effect->context);
    }
    return keep;
}


s32 func_1519257C(u8 *arg0, s32 arg1) {
    s32 call_result = func_15192308(arg0, arg1);
    u8 result = call_result;

    if (call_result != 0) {
        result = func_15192358((GroundContactEffect1BF090 *)arg0, arg1);
    }

    return result;
}

extern GroundEffectPosition1BF090 D_800A8030[];
extern u8 D_800A8060[], D_800A80E4[];
extern f32 D_800A8064[], D_800A8074[], D_800A8084[], D_800A8094[];
extern s16 D_800A80A4[], D_800A80AC[];
extern f32 D_800A80B4[], D_800A80C4[], D_800A80D4[];

/* Select the owner's ground-effect preset and forward its complete packet. */
void *func_151925C4(u8 *owner, s16 lifetime, u8 priority, s32 context) {
    s32 preset;
    void *created;

    if (owner == NULL) {
        return NULL;
    }
    preset = -1;
    created = NULL;
    switch (owner[4]) {
        case 0:
        case 1:
        case 2:
        case 3:
        case 4:
            preset = 0;
            break;
        case 16:
            preset = 1;
            break;
        case 88:
            preset = 2;
            break;
        case 121:
            preset = 3;
            break;
    }
    if (preset != -1) {
        created = func_15191BE0(owner, &D_800A8030[preset], D_800A8060[preset],
            D_800A8064[preset], D_800A8074[preset], lifetime,
            D_800A8084[preset], D_800A8094[preset],
            D_800A80A4[preset], D_800A80AC[preset], 100, 155,
            D_800A80B4[preset], D_800A80C4[preset], D_800A80D4[preset],
            D_800A80E4[preset], priority, context);
    }
    return created;
}

void func_1519277C(u8 *arg0, s32 arg1, u8 arg2) {
    func_15169850(arg1, arg2, arg0 + 0x28, arg0 + 0x2C, arg0);
}
