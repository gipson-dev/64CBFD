#include <ultra64.h>

#include "functions.h"
/* This owner reads the retail base-pointer word at D_800D3098. */
#define D_800D3098 D_800D3098_legacy_array
#define D_80082ECC D_80082ECC_legacy_callbacks
#include "variables.h"
#undef D_80082ECC
#undef D_800D3098

typedef struct {
    u8 reserved[0x15];
    u8 kindFlags;
    u8 tail[0x1E];
} DispatchRecord40490;
typedef s32 (*RecordCallback40490)(DispatchRecord40490 *);
extern DispatchRecord40490 *D_800D3098;
extern RecordCallback40490 D_80082E30[];
typedef void (*RecordModeCallback40490)(u8 *, f32);
extern RecordModeCallback40490 D_80082F28[];
extern f32 D_80096650;
extern u8 D_800C35E8;

/* The packet layout is constrained by func_15149550's original field reads. */
typedef struct {
    f32 x, y, z;
    f32 size0, delta0, size1, delta1, delta2;
    s16 code0, code1, duration;
    u8 firstColor[3], alpha;
    u16 flags2A;
    u8 secondColor[3], enabled;
    s32 zero30;
    u8 kind34;
    u8 reserved35[3];
    f32 zero38, value3C, value40, value44;
} RadialEffectPacket15013DE8;

typedef s32 (*RecordEffectCallback40490)(struct16 *);
extern RecordEffectCallback40490 D_80082ECC[];
extern f32 D_80096654, D_80096658, D_8009665C;
extern f32 D_80096660, D_80096664, D_80096668, D_8009666C;
extern f32 D_80096670, D_80096674, D_80096678;
void *func_15149550(RadialEffectPacket15013DE8 *, u8, u8, u8, u8, s32);

/* Only the fields copied into the factory payload are constrained here. */
typedef struct {
    DispatchRecord40490 *owner;
    f32 scaledLow;
    f32 scaledHigh;
    f32 low;
    f32 high;
    f32 zero;
} ScaledEffectPayload150142EC;

extern f32 D_80096680, D_80096684;

/* Field widths and offsets are constrained by the original 56-byte copy. */
typedef struct {
    DispatchRecord40490 *owner;
    u32 selected;
    u32 minimum;
    u32 extraRange;
    u16 code0, code1;
    f32 weight0, weight1;
    f32 yaw, pitch;
    f32 angle, value;
    f32 duration, reciprocal, rate;
} TransformedEffectPayload150144B8;

extern f32 D_80096688, D_8009668C;
void func_150A7960(f32 matrix[4][4], f32, f32, f32, f32 *, f32 *, f32 *);
void func_15145974(struct17 *, f32 *, f32 *);

/* The complete quad/height payload is constrained by the original 64-byte copy. */
typedef struct { f32 x, z; } QuadPoint1501474C;
typedef struct {
    QuadPoint1501474C first, second;
    QuadPoint1501474C firstEdge, secondEdge;
    f32 upper, lower;
    f32 weight0, weight1, zero, value0, value1;
    u8 codes[4];
} QuadEffectPayload1501474C;
extern f32 D_80096690, D_80096694;

/* Tail padding is copied by retail but is not initialized by this callback. */
typedef struct {
    struct17 position, rotation;
    f32 scale[3];
    struct225 *children[6];
    f32 finalScale;
    DispatchRecord40490 *owner;
    u8 enabled;
} SixPartEffectPayload15014B60;
extern f32 D_80096698, D_8009669C, D_800966A0, D_800966A4;
extern f32 D_800966A8, D_800966AC, D_800966B0;
extern u8 D_800A0938[];
struct225 *func_151602C0(Header *, Header2 *, s32, s32, s32, s32,
                       u8, u8, s32, u8, s32);

/* Six unwritten padding bytes remain part of the provider's36-byte copy. */
typedef struct {
    u8 selector;
    struct17 upper, lower;
    f32 height;
    u8 flags;
} StripSpanDescriptor150156F4;
s32 func_151ACBD4(void *descriptor, s32 extraBytes);

/* The factory copies all thirteen initialized floats, with no padding. */
typedef struct {
    struct17 position;
    struct17 direction;
    f32 diameter;
    f32 width;
    f32 rotationX, rotationY;
    f32 zero;
    f32 parameter0, parameter1;
} ColumnEffectPayload15013778;
extern f32 D_80096640, D_80096644;

/* Preset stride and fields follow the original table accesses. */
typedef struct {
    f32 value;
    f32 values[4];
    s16 code0, code1;
    f32 weights[6];
    u8 color[3], sound, spatial;
    u8 reserved35[3];
} EffectPreset150139AC;
extern EffectPreset150139AC D_80095FA0[];
extern f32 D_80096648, D_8009664C;
void func_1510F800(s32 context);
/* Retail copies the 25 unwritten bytes without clearing them. */
typedef struct {
    DispatchRecord40490 *owner;
    f32 area, value, zero, upper;
    f32 values[4];
    s16 code0, code1;
    f32 weights[6];
    u8 color[3], reserved43;
    u16 sound;
    u8 reserved46[2];
    f32 scalar;
    u8 reserved4C[20];
    s32 zero60;
    u8 zero64, zero65, reserved66[2];
    s32 zero68;
    u8 *leaf;
} PresetEffectPayload150139AC;

/* The retail factory reads a 76-byte descriptor and a separate source packet. */
typedef struct {
    u8 model, mode;
    s16 parameter, lifetime;
    u8 reserved06[2];
    s32 zero08, zero0C;
    u8 color[4];
    f32 zero14, zero18;
    struct17 position, endpoint;
    f32 scale[3];
    u32 flags;
    u8 channel0, channel1, zero46, kind;
    u8 *leaf;
    u8 reserved4C[12];
} ActorDescriptor150130B4;
/* Retail asks the factory to copy 96, 112 or 120 bytes from this 92-byte
 * source, including 4, 20 or 28 bytes of incoming homes beyond it. Preserve
 * the complete guest ABI copy and leave its unwritten bytes uncleared. */
typedef struct {
    f32 width0, width1, height0, height1;
    f32 parameter0, parameter1, weight0, weight1, parameter2;
    u8 reserved24[36];
    f32 unit;
    u8 reserved4C[8];
    u8 zero54, zero55, zero56, zero57, behavior;
    u8 reserved59[3];
} ActorSource150130B4;
typedef struct { s32 values[3]; } ActorCodes150130B4;
typedef struct { u8 values[6]; } ActorIDs150130B4;
typedef struct {
    f32 offset, rate;
    u8 *target;
    struct17 position;
} FollowPayload150130B4;
extern ActorCodes150130B4 D_80096580;
extern ActorIDs150130B4 D_80082E98;
extern s32 D_8009658C[];
extern u32 D_800965A0[], D_800965B0[];
extern f32 D_800965D4, D_800965D8, D_800965DC, D_800965E0;
extern f32 D_80096630, D_80096634, D_80096638, D_8009663C;
u8 *func_151407D0(void *, s32, u8 *, u8, u8, u8, u8, s8, u8, s32);
u8 *func_151149AC(u8);

/* Retail places these locals at SP+0x4C, +0x68, +0x80, +0x90 and +0xD3.
 * Keep the unwritten gaps: the matrix and payload addresses constrain this
 * workspace, while the ID array, selector and kind remain separate locals. */
typedef struct {
    FollowPayload150130B4 follow;
    u8 reservedAfterFollow[4];
    ActorCodes150130B4 codes;
    u8 reservedAfterCodes[12];
    f32 extra[4];
    f32 matrix[4][4];
    u8 reservedBeforeSpatial[3], spatial;
} ActorLowerWorkspace150130B4;

/* Generated placeholder declarations. */
void func_15013000(void);
s32 func_150130B4(DispatchRecord40490 *record);
s32 func_15013778(DispatchRecord40490 *record);
s32 func_150139AC(DispatchRecord40490 *record);
s32 func_15013DE8(struct16 *record);
s32 func_150142EC(DispatchRecord40490 *record);
s32 func_150144B8(DispatchRecord40490 *record);
s32 func_1501474C(DispatchRecord40490 *record);
s32 func_15014B60(DispatchRecord40490 *record);
s32 func_15014F6C(DispatchRecord40490 *record);
s32 func_150151D4(struct16 *record);
void func_15015354(struct16 *record);
s32 func_150156F4(DispatchRecord40490 *record);
/* End generated placeholder declarations. */
u8 *func_1515F1B0(u8 *arg0);
void *func_1515D088(void *);
void *func_151CD2C0(void *source, u8 variant, s32 parameter);

void *func_151BE850(struct17 *arg0, f32 arg1, u8 arg2, u8 arg3, u8 arg4, u8 arg5, u8 arg6);
void func_151A9390(u8 arg0, u8 arg1, const void *position, const f32 *floatPosition, f32 arg4, f32 arg5, s32 arg6, u8 arg7, s32 arg8);

void func_15012FE0(void) {
    D_800BE570 = 0;
    D_800BE574 = 0;
    D_800BE575 = 0;
}

/* Reset both accumulators and dispatch each record's type callback. */
void func_15013000(void) {
    u32 index;
    RecordCallback40490 callback;

    D_800DCDC4 = 0;
    D_800DCD90 = 0.0f;
    {
        u8 kindFlags;
        for (index = 0; index < (u32)D_800D3094; index++) {
            kindFlags = D_800D3098[index].kindFlags;
            callback = D_80082E30[(u8)(kindFlags >> 2)];
            if (callback != NULL) {
                callback(&D_800D3098[index]);
            }
        }
    }
}
/* Snapshot the record, construct its descriptor, then select an actor behavior.
 * The final factory result reuses record only after its last input-field read. */
s32 func_150130B4(DispatchRecord40490 *record) {
    ActorSource150130B4 packet;
    ActorDescriptor150130B4 descriptor;
    u32 kind;
    u32 selector;
    ActorLowerWorkspace150130B4 lower;

    ((u8 *)record)[0x16] |= 4;
    lower.spatial = (*(u32 *)((u8 *)record + 0x20) >> 24) & 0xFF;
    kind = *(u32 *)((u8 *)record + 0x1C);
    descriptor.position.unk0 = *(s16 *)((u8 *)record + 0);
    descriptor.position.unk4 = *(s16 *)((u8 *)record + 2);
    descriptor.position.unk8 = *(s16 *)((u8 *)record + 4);
    func_150A8050(lower.matrix, *(f32 *)((u8 *)record + 0x0C),
                 *(f32 *)((u8 *)record + 0x10), 0.0f);
    func_150A7960(lower.matrix, 0.0f, 0.0f, -500.0f,
                 &descriptor.endpoint.unk0, &descriptor.endpoint.unk4,
                 &descriptor.endpoint.unk8);
    descriptor.endpoint.unk0 += descriptor.position.unk0;
    descriptor.endpoint.unk4 += descriptor.position.unk4;
    descriptor.endpoint.unk8 += descriptor.position.unk8;
    packet.width0 = packet.width1 = *(s16 *)((u8 *)record + 6);
    packet.height0 = packet.height1 = *(s16 *)((u8 *)record + 8);
    packet.weight0 = (f32)((*(u32 *)((u8 *)record + 0x20) >> 8) & 0xFF) * D_800965D4;
    packet.weight1 = (f32)(*(u32 *)((u8 *)record + 0x20) & 0xFF) * D_800965D4;
    selector = (*(u32 *)((u8 *)record + 0x18) >> 24) & 0xFF;
    descriptor.parameter = D_800965A0[selector] + 3U;
    descriptor.lifetime = 300;
    descriptor.zero08 = 0;
    descriptor.zero0C = 0;
    descriptor.model = D_8009658C[selector];
    /* Unpack the low three bytes in low-to-high order. */
    descriptor.color[0] = (*(u32 *)((u8 *)record + 0x18)) & 0xFF;
    descriptor.color[1] = (*(u32 *)((u8 *)record + 0x18) >> 8) & 0xFF;
    descriptor.color[2] = (*(u32 *)((u8 *)record + 0x18) >> 16) & 0xFF;
    descriptor.color[3] = 255;
    descriptor.zero14 = descriptor.zero18 = 0.0f;
    descriptor.scale[0] = 1.0f;
    descriptor.scale[1] = 1.0f;
    descriptor.scale[2] = 1.0f;
    descriptor.channel1 = 255;
    descriptor.channel0 = 255;
    descriptor.zero46 = 0;
    descriptor.kind = 6;
    descriptor.mode = 3;
    packet.zero54 = packet.zero55 = packet.zero56 = packet.zero57 = 0;
    packet.unit = 1.0f;
    packet.parameter0 = D_800965D8;
    packet.parameter1 = D_800965DC;
    packet.parameter2 = D_800965E0;
    if (lower.spatial != 0) {
        func_1510F800(0);
        descriptor.leaf = func_1510FD20((s32)descriptor.position.unk0,
                                      (s32)descriptor.position.unk8);
    } else {
        descriptor.leaf = NULL;
        lower.spatial = 0;
    }
    packet.behavior = 0;
    descriptor.flags = ((*(u32 *)((u8 *)record + 0x20) >> 16) & 0xFF ? 0x10 : 0) |
                       ((lower.spatial != 0 ? 0x1000000 : 0) | 0x2006) |
                       0x40000 | 0x80000 | 0x10000 | 0x400000;
    switch (kind) {
    case 8:
        lower.extra[0] = D_80096630;
        lower.extra[1] = D_80096634;
        lower.extra[2] = 0.0f;
        lower.extra[3] = D_80096638;
        record = (DispatchRecord40490 *)func_151407D0(&packet, 0x70, (u8 *)&descriptor, 0, 0x29, 0, 0, -1, 255, 1);
        if (record != NULL) {
            memcpy((u8 *)record + 0x170, lower.extra, 0x10);
        }
        break;
    case 1: case 2: case 3: case 4:
        packet.behavior = D_800965B0[kind];
        func_151407D0(&packet, 0x60, (u8 *)&descriptor, 0, 0, 0, 0, -1, 255, 1);
        break;
    case 9: case 10: case 11: case 12:
        packet.behavior = D_800965A0[kind];
        func_151407D0(&packet, 0x60, (u8 *)&descriptor, 0, 0, 0, 0, -1, 255, 1);
        break;
    case 5: case 6: case 7:
        lower.codes = D_80096580;
        packet.behavior = lower.codes.values[kind - 5];
        func_151407D0(&packet, 0x60, (u8 *)&descriptor, 0, 0, 0, 0, -1, 255, 1);
        break;
    case 13: case 14: case 15: case 16: case 17: case 18: {
        ActorIDs150130B4 ids = D_80082E98;
        lower.follow.target = func_151149AC(ids.values[kind - 13]);
        if (lower.follow.target == NULL) {
            return 1;
        }
        lower.follow.offset = -80.0f;
        lower.follow.rate = fabsf(D_8009663C);
        lower.follow.position.unk0 = *(s16 *)(lower.follow.target + 0x10);
        lower.follow.position.unk4 = *(s16 *)(lower.follow.target + 0x12);
        lower.follow.position.unk8 = *(s16 *)(lower.follow.target + 0x14);
        packet.behavior = 0;
        record = (DispatchRecord40490 *)func_151407D0(&packet, 0x78, (u8 *)&descriptor, 0x25, 0, 0, 0, -1, 255, 1);
        if (record != NULL) {
            memcpy((u8 *)record + 0x170, &lower.follow, 0x18);
        }
        break;
    }
    case 19:
        packet.behavior = 17;
        descriptor.flags &= ~2;
        func_151407D0(&packet, 0x60, (u8 *)&descriptor, 0, 0, 0, 0, -1, 255, 1);
        break;
    default:
        func_151407D0(&packet, 0x60, (u8 *)&descriptor, 0, 0, 0, 0, -1, 255, 1);
        break;
    }
    return 1;
}


s32 func_1501370C(struct16 *arg0) {
    u8 idx = arg0->unk17;
    void (*func)(void) = D_80082EA0[idx];

    if (func != NULL) {
        func();
    }
    return 1;
}

s32 func_1501374C(struct16 *arg0) {
    arg0->unk16 |= 4;
    func_1515D088(arg0);
    return 1;
}

/* Construct an oriented column and submit its positional sound independently. */
s32 func_15013778(DispatchRecord40490 *record) {
    struct260 *effect;
    ColumnEffectPayload15013778 packet;

    if (*(s16 *)((u8 *)record + 8) != 0) {
        {
            f32 matrix[4][4];
            f32 inverse;
            packet.diameter = (f32)*(s16 *)((u8 *)record + 8) * 2.0f;
            inverse = 1.0f / packet.diameter;
            packet.width = *(s16 *)((u8 *)record + 6);
            packet.rotationX = *(f32 *)((u8 *)record + 0x0C);
            packet.rotationY = *(f32 *)((u8 *)record + 0x10);
            packet.zero = 0.0f;
            packet.parameter0 = D_80096640;
            packet.parameter1 = D_80096644;
            packet.position.unk0 = *(s16 *)((u8 *)record + 0);
            packet.position.unk4 = *(s16 *)((u8 *)record + 2);
            packet.position.unk8 = *(s16 *)((u8 *)record + 4);
            func_150A8050(matrix, *(f32 *)((u8 *)record + 0x0C),
                         *(f32 *)((u8 *)record + 0x10), 0.0f);
            func_150A7960(matrix, 0.0f, packet.diameter, 0.0f,
                         &packet.direction.unk0, &packet.direction.unk4,
                         &packet.direction.unk8);
            packet.direction.unk0 *= inverse;
            packet.direction.unk4 *= inverse;
            packet.direction.unk8 *= inverse;
            effect = func_15149130(300, -1, 0x19, -1, 0, 0x17,
                                  (struct37 *)sizeof(packet), 255, 0);
            if (effect != NULL) {
                memcpy((u8 *)effect + 0x28, &packet, sizeof(packet));
            }
            /* The legacy sound ABI carries its callback as a 32-bit address word. */
            func_1000FA64(0x67C, *(s16 *)((u8 *)record + 0),
                         (s16)(*(s16 *)((u8 *)record + 8) + *(s16 *)((u8 *)record + 2)),
                         *(s16 *)((u8 *)record + 4), 12000,
                         *(s16 *)((u8 *)record + 8) * 2,
                         *(s16 *)((u8 *)record + 8) / 2,
                         (s32)func_1000EF40, NULL, 0, 8, 0);
        }
    }
    return 1;
}


s32 func_1501396C(struct16 *arg0) {
    u8 idx = arg0->unk17;
    RecordEffectCallback40490 func = D_80082ECC[idx];

    if (func != NULL) {
        func(arg0);
    }
    return 1;
}

/* Snapshot a preset payload, then resolve its optional leaf and sound. */
s32 func_150139AC(DispatchRecord40490 *record) {
    PresetEffectPayload150139AC packet;
    EffectPreset150139AC *preset;
    u32 index;

    ((u8 *)record)[0x16] |= 4;
    index = *(u32 *)((u8 *)record + 0x18);
    packet.owner = record;
    packet.zero = 0.0f;
    switch (((u8 *)record)[0x15] & 3) {
    case 2:
        packet.area = (f32)(*(s16 *)((u8 *)record + 0x0A) *
                            *(s16 *)((u8 *)record + 6)) * 4.0f;
        packet.upper = *(s16 *)((u8 *)record + 8) + *(s16 *)((u8 *)record + 2);
        break;
    case 0:
    case 1:
        packet.area = (f32)(*(s16 *)((u8 *)record + 6) *
                            *(s16 *)((u8 *)record + 6)) * D_80096648;
        packet.upper = *(s16 *)((u8 *)record + 8) + *(s16 *)((u8 *)record + 2);
        break;
    default:
        packet.area = 1.0f;
        packet.upper = 1000.0f;
        break;
    }
    preset = &D_80095FA0[index];
    packet.values[0] = preset->values[0];
    packet.values[1] = preset->values[1];
    packet.values[2] = preset->values[2];
    packet.values[3] = preset->values[3];
    packet.code0 = preset->code0;
    packet.code1 = preset->code1;
    packet.weights[0] = preset->weights[0];
    packet.weights[1] = preset->weights[1];
    packet.weights[2] = preset->weights[2];
    packet.weights[3] = preset->weights[3];
    packet.weights[4] = preset->weights[4];
    packet.weights[5] = preset->weights[5];
    packet.value = preset->value;
    packet.color[0] = preset->color[0];
    packet.color[1] = preset->color[1];
    packet.color[2] = preset->color[2];
    packet.scalar = D_8009664C;
    packet.zero60 = 0;
    packet.zero64 = 0;
    packet.zero65 = 0;
    packet.zero68 = 0;
    if (preset->spatial) {
        func_1510F800(0);
        packet.leaf = func_1510FD20(*(s16 *)((u8 *)record + 0),
                                  *(s16 *)((u8 *)record + 4));
    } else {
        packet.leaf = NULL;
    }
    if (preset->sound) {
        packet.sound = func_1000FA64(0x4D, *(s16 *)((u8 *)record + 0),
                                   *(s16 *)((u8 *)record + 2),
                                   *(s16 *)((u8 *)record + 4),
                                   24000, 1000, 300, 0, NULL, 0, 0, 0);
    } else {
        packet.sound = 0;
    }
    /* Reuse the input pointer only after its last record read. */
    record = (DispatchRecord40490 *)func_151491F4(300, -1, 6, 0, 10, sizeof(packet), 255, 0);
    if (record != NULL) {
        memcpy((u8 *)record + 0x28, &packet, sizeof(packet));
    }
    return 1;
}


/* Dispatch the record's scaled value unless the current mode suppresses it. */
s32 func_15013C38(u8 *record) {
    RecordModeCallback40490 callback;
    s32 mode;
    f32 scaled;

    record[0x16] |= 4;
    mode = *(s32 *)(record + 0x18);
    if ((((u8 *)D_800D2E4C)[0x11] & 4) && D_800BE9F0 == 0x13) {
        return 1;
    }
    if (D_800C35EA == 1 &&
        (D_800C35E8 == 0xF || D_800C35E8 == 0x10 ||
         D_800C35E8 == 0x11)) {
        return 1;
    }
    if (mode >= 6) {
        return 1;
    }
    callback = D_80082F28[mode];
    if (callback != NULL) {
        scaled = (f32)*(u32 *)(record + 0x1C) * D_80096650;
        callback(record, scaled);
    }
    return 1;
}

s32 func_15013D38(u8 *arg0) {
    struct17 tmp;
    s32 storedValue;

    arg0[0x16] |= 4;
    tmp.unk0 = *(s16 *)(arg0 + 0);
    tmp.unk4 = *(s16 *)(arg0 + 2);
    tmp.unk8 = *(s16 *)(arg0 + 4);

    storedValue = *(s32 *)(arg0 + 0x18);

    func_151BE850(&tmp, *(f32 *)(arg0 + 0x10), storedValue != 0 ? storedValue : 1, arg0[0x1F], 1, 0xFF, 1);
    return 1;
}

/* Set the record's processed bit and submit its scaled radial effect. */
s32 func_15013DE8(struct16 *record) {
    RadialEffectPacket15013DE8 packet;
    f32 firstScale;
    f32 secondScale;
    u8 *source = (u8 *)record;

    source[0x16] |= 4;
    firstScale = (f32)*(s16 *)(source + 6) * D_80096654;
    secondScale = (f32)*(s16 *)(source + 8) * D_80096658;
    /* Keep each group in one expression to preserve the IDO store order. */
    packet.code0 = 0x6231,
    packet.code1 = 0x1A4D,
    packet.firstColor[0] = 0;
    packet.firstColor[1] = 0;
    packet.firstColor[2] = 0;
    packet.alpha = 0xFF;
    packet.flags2A = 0;
    packet.secondColor[1] = 0xFF;
    packet.zero30 = 0;
    packet.secondColor[2] = 0;
    packet.enabled = 0;
    packet.kind34 = 0;
    packet.value3C = D_8009665C;
    packet.x = *(s16 *)(source + 0);
    packet.y = *(s16 *)(source + 2);
    packet.z = *(s16 *)(source + 4);
    packet.duration = 300;
    packet.zero38 = 0.0f;
    packet.value40 = D_80096660;
    packet.value44 = D_80096664;
    packet.secondColor[0] = (u32)func_150ADA20() % 56U + 200;
    packet.size0 = D_80096668 * firstScale;
    packet.size1 = D_8009666C * firstScale;
    packet.delta0 = D_80096670 * secondScale,
    packet.delta1 = D_80096674 * secondScale,
    packet.delta2 = D_80096678 * secondScale;
    func_15149550(&packet, 10, 1,
                 *(s32 *)(source + 0x18) != 0 ? 2 : 1, 0xFF, 1);
    return 1;
}


s32 func_15013F9C(void *source) {
    func_151CD2C0(source, 0xFF, 1);
    return 1;
}

s32 func_15013FC4(struct133 *arg0) {
    u8 idx = arg0->unk1B;
    void (*func)(void) = D_80082F40[idx];

    if (func != NULL) {
        func();
    }
    return 1;
}

s32 func_15014004(struct134 *arg0) {
    s32 temp_v1 = arg0->unk1C;
    if (temp_v1 < 0) {
        return 1;
    }
    if (temp_v1 >= 6) {
        return 1;
    }
    D_800E0900[temp_v1] = arg0;
    return 1;
}

s32 func_15014040(struct134 *arg0) {
    s32 temp_v0 = arg0->unk18;
    arg0->unk16 |= 4;
    if (temp_v0 == 0) {
        D_800D9A20 = arg0;
    } else if (temp_v0 == 1) {
        D_800D9A24 = arg0;
    }
    return 1;
}

s32 func_1501407C(s32 arg0) {
    D_800D987C = (u8)0;
    return 1;
}

/* Spawn a type-0x21 effect with the original partially initialized record. */
s32 func_15014094(u8 *record) {
    /* Retail copies the untouched payload bytes; do not clear this buffer. */
    u8 data[0x34];
    u8 *effect;

    record[0x16] |= 4;
    *(void **)(data + 0) = record;
    *(f32 *)(data + 4) = func_15144598((struct134 *)record);
    *(f32 *)(data + 8) = 0.0f;
    func_1510F800(0);
    *(s32 *)(data + 0xC) = (s32)func_1510FD20(*(s16 *)(record + 0), *(s16 *)(record + 4));
    data[0x2C] = 0;
    effect = (u8 *)func_15149130(0x12C, -1, 0x21, -1, 0, 0, (struct37 *)0x34, 0xFF, 1);
    if (effect != NULL) {
        memcpy(effect + 0x28, data, 0x34);
    }
    /* The record dispatcher ignores this callback's incidental return value. */
}
/* Submit record effect flags, inverting bit 1 and preserving bits 0..4. */
s32 func_15014144(u8 *record) {
    s32 bits = *(s32 *)(record + 0x18);

    func_151A9390((bits & 1 ? 1 : 0) | (bits & 2 ? 0 : 2) | (bits & 4 ? 4 : 0) | (bits & 8 ? 8 : 0) | (bits & 0x10 ? 0x10 : 0), record[0x1F], record, NULL,
        *(f32 *)&D_8009667C, 100.0f, -1, 0xFF, 1);
    return 1;
}

s32 func_15014220(u8 *arg0) {
    struct {
        f32 unk0;
        void *unk4;
        u8 unk8;
        u8 pad[3];
    } data;
    u8 *temp_v0;

    arg0[0x16] |= 4;
    data.unk0 = 0.0f;
    data.unk4 = arg0;
    data.unk8 = 1;

    temp_v0 = (u8 *)func_15149130(0x12C, -1, 0x26, -1, 0, 0x24, (struct37 *)0xC, 0xFF, 0);
    if (temp_v0 != NULL) {
        memcpy(temp_v0 + 0x28, &data, 0xC);
    }
    return 1;
}
s32 func_150142AC(u8 *arg0) {
    s32 idx;

    arg0[0x16] |= 4;
    idx = arg0[0x1B];
    if ((idx < 0) || (idx >= 3)) {
        return 1;
    }
    D_800D9AA0[idx] = (struct134 *)arg0;
    return 1;
}

/* Gate the record's scaled effect and attach its complete 24-byte payload. */
s32 func_150142EC(DispatchRecord40490 *record) {
    ScaledEffectPayload150142EC packet;
    u32 packed;
    f32 firstLow;
    f32 firstHigh;
    f32 secondLow;
    f32 secondHigh;
    u32 secondPacked;
    f32 factor;

    ((u8 *)record)[0x16] |= 4;
    if (D_80082FA0 >= 2) {
        return 1;
    }
    if ((((u8 *)D_800D2E4C)[0x11] & 4) && D_800BE9F0 == 0x13) {
        return 1;
    }
    packed = *(u32 *)(((u8 *)record) + 0x1C);
    firstLow = (f32)(packed & 0xFFFF) * D_80096680;
    firstHigh = (f32)((packed >> 16) & 0xFFFF) * D_80096680;
    secondPacked = *(u32 *)(((u8 *)record) + 0x20);
    secondLow = (f32)(secondPacked & 0xFFFF) * D_80096680;
    secondHigh = (f32)((secondPacked >> 16) & 0xFFFF) * D_80096680;
    factor = func_1514462C((struct134 *)record);
    packet.owner = record;
    packet.scaledLow = firstLow * factor * D_80096684;
    packet.scaledHigh = firstHigh * factor * D_80096684;
    packet.low = secondLow;
    packet.high = secondHigh;
    packet.zero = 0.0f;
    /* The packet retains the original owner. Reuse record for the factory result.
     * The existing factory ABI carries the payload size in a pointer word. */
    record = (DispatchRecord40490 *)func_15149130(300, -1, 0x29, -1, 0, 0,
                                                 (struct37 *)sizeof(packet), 0xFF, 0);
    if (record != NULL) {
        memcpy((u8 *)record + 0x28, &packet, sizeof(packet));
    }
    return 1;
}

/* Build the direction, snapshot the range, then submit the complete effect payload. */
s32 func_150144B8(DispatchRecord40490 *record) {
    TransformedEffectPayload150144B8 packet;
    f32 angleScale;
    f32 matrix[4][4];
    struct17 point;

    ((u8 *)record)[0x16] |= 4;
    if (D_80082FA0 >= 2) {
        return 1;
    }
    func_150A8050(matrix, *(f32 *)((u8 *)record + 0x0C),
                 *(f32 *)((u8 *)record + 0x10), 0.0f);
    func_150A7960(matrix, 0.0f, 100.0f, 0.0f,
                 &point.unk0, &point.unk4, &point.unk8);
    func_15145974(&point, &packet.yaw, &packet.pitch);
    angleScale = D_80096688;
    packet.yaw *= angleScale;
    packet.pitch *= angleScale;
    packet.minimum = *(u32 *)((u8 *)record + 0x18) & 0xFF;
    packet.extraRange = (*(u32 *)((u8 *)record + 0x18) >> 8) & 0xFF;
    packet.selected = (u32)func_150ADA20() % (packet.extraRange + 1) + packet.minimum;
    packet.owner = record;
    packet.code0 = (*(u32 *)((u8 *)record + 0x18) >> 16) & 0xFF;
    packet.code1 = (*(u32 *)((u8 *)record + 0x18) >> 24) & 0xFF;
    packet.weight0 = (f32)(*(u32 *)((u8 *)record + 0x1C) & 0xFF) * (1.0f / 64.0f);
    packet.weight1 = (f32)((*(u32 *)((u8 *)record + 0x1C) >> 8) & 0xFF) * (1.0f / 64.0f);
    packet.duration = (f32)((*(u32 *)((u8 *)record + 0x1C) >> 24) & 0xFF);
    packet.reciprocal = 1.0f / packet.duration;
    packet.rate = (f32)*(s16 *)((u8 *)record + 8) * packet.reciprocal;
    packet.angle = func_150484A0(*(s16 *)((u8 *)record + 6), *(s16 *)((u8 *)record + 8));
    packet.value = (f32)((*(u32 *)((u8 *)record + 0x1C) >> 16) & 0xFF) * (1.0f / 256.0f) * D_8009668C;
    /* The existing factory ABI carries the payload size in a pointer word. */
    record = (DispatchRecord40490 *)func_15149130(300, -1, 0x2A, -1, 0, 0,
                               (struct37 *)sizeof(packet), 0xFF, 0);
    if (record != NULL) {
        memcpy((u8 *)record + 0x28, &packet, sizeof(packet));
    }
    return 1;
}

/* Rotate four corners and submit the complete quad/height effect payload. */
s32 func_1501474C(DispatchRecord40490 *record) {
    QuadEffectPayload1501474C packet;
    u8 *effect;
    QuadPoint1501474C corners[4];
    f32 sine;
    f32 cosine;
    struct17 center;

    ((u8 *)record)[0x16] |= 4;
    center.unk0 = *(s16 *)((u8 *)record + 0);
    center.unk8 = *(s16 *)((u8 *)record + 4);
    sine = sinf(*(f32 *)((u8 *)record + 0x10) * D_80096690);
    cosine = cosf(*(f32 *)((u8 *)record + 0x10) * D_80096694);
    corners[0].x = *(s16 *)((u8 *)record + 10) * sine + (*(s16 *)((u8 *)record + 6) * cosine + center.unk0);
    corners[0].z = *(s16 *)((u8 *)record + 10) * cosine + center.unk8 - *(s16 *)((u8 *)record + 6) * sine;
    corners[1].x = -*(s16 *)((u8 *)record + 10) * sine + (*(s16 *)((u8 *)record + 6) * cosine + center.unk0);
    corners[1].z = -*(s16 *)((u8 *)record + 10) * cosine + center.unk8 - *(s16 *)((u8 *)record + 6) * sine;
    corners[2].x = -*(s16 *)((u8 *)record + 10) * sine + (-*(s16 *)((u8 *)record + 6) * cosine + center.unk0);
    corners[2].z = -*(s16 *)((u8 *)record + 10) * cosine + center.unk8 - -*(s16 *)((u8 *)record + 6) * sine;
    corners[3].x = *(s16 *)((u8 *)record + 10) * sine + (-*(s16 *)((u8 *)record + 6) * cosine + center.unk0);
    corners[3].z = *(s16 *)((u8 *)record + 10) * cosine + center.unk8 - -*(s16 *)((u8 *)record + 6) * sine;
    packet.first = corners[1];
    packet.second = corners[2];
    packet.firstEdge.x = corners[0].x - corners[1].x;
    packet.firstEdge.z = corners[0].z - corners[1].z;
    packet.secondEdge.x = corners[3].x - corners[2].x;
    packet.secondEdge.z = corners[3].z - corners[2].z;
    packet.upper = *(s16 *)((u8 *)record + 8) + *(s16 *)((u8 *)record + 2);
    packet.lower = *(s16 *)((u8 *)record + 2);
    packet.weight0 = (f32)(*(u32 *)((u8 *)record + 0x1C) & 0xFF) * (1.0f / 256.0f) * 0.5f;
    packet.weight1 = (f32)((*(u32 *)((u8 *)record + 0x1C) >> 8) & 0xFF) * (1.0f / 256.0f) * 0.5f;
    packet.zero = 0.0f;
    packet.value0 = (f32)((*(u32 *)((u8 *)record + 0x1C) >> 16) & 0xFF) * (1.0f / 256.0f) * 250.0f;
    packet.value1 = (f32)((*(u32 *)((u8 *)record + 0x1C) >> 24) & 0xFF) * (1.0f / 256.0f) * 250.0f;
    /* Store the four packed effect codes least significant byte first. */
    packet.codes[0] = *(u32 *)((u8 *)record + 0x18) & 0xFF;
    packet.codes[1] = (*(u32 *)((u8 *)record + 0x18) >> 8) & 0xFF;
    packet.codes[2] = (*(u32 *)((u8 *)record + 0x18) >> 16) & 0xFF;
    packet.codes[3] = (*(u32 *)((u8 *)record + 0x18) >> 24) & 0xFF;
    /* The existing factory ABI carries payload size in a pointer word. */
    effect = (u8 *)func_15149130(300, -1, 0x2C, -1, 0, 0,
                               (struct37 *)sizeof(packet), 0xFF, 0);
    if (effect != NULL) {
        memcpy(effect + 0x28, &packet, sizeof(packet));
    }
    return 1;
}

/* Build six child effects, transferring their ownership only on factory success. */
s32 func_15014B60(DispatchRecord40490 *record) {
    SixPartEffectPayload15014B60 packet;
    f32 scaleUnit, scaleFactor;
    Header2 position;
    Header header;
    u32 value;
    s32 index;

    ((u8 *)record)[0x16] |= 4;
    packet.enabled = 1;
    packet.owner = record;
    packet.position.unk0 = *(s16 *)((u8 *)record + 0);
    packet.position.unk4 = *(s16 *)((u8 *)record + 2);
    packet.position.unk8 = *(s16 *)((u8 *)record + 4);
    value = osGetCount();
    packet.rotation.unk0 = (f32)(((u32)func_150ADA20() * value) & 0xFFFF) * D_80096698 * 360.0f;
    value = osGetCount();
    packet.rotation.unk4 = (f32)(((u32)func_150ADA20() * value) & 0xFFFF) * D_8009669C * 360.0f;
    value = osGetCount();
    /* The loop index slot holds the last random sample until the child loop. */
    index = func_150ADA20();
    scaleUnit = D_800966A0;
    scaleFactor = D_800966A4;
    packet.rotation.unk8 = (f32)(((u32)index * value) & 0xFFFF) * D_800966A8 * 360.0f;
    packet.scale[0] = (f32)(*(u32 *)((u8 *)record + 0x18) & 0xFFFF) * scaleUnit * scaleFactor;
    packet.scale[1] = (f32)((*(u32 *)((u8 *)record + 0x18) >> 16) & 0xFFFF) * scaleUnit * scaleFactor;
    packet.scale[2] = (f32)(*(u32 *)((u8 *)record + 0x1C) & 0xFFFF) * scaleUnit * scaleFactor;
    packet.finalScale = (f32)((*(u32 *)((u8 *)record + 0x1C) >> 16) & 0xFFFF) * D_800966AC * D_800966B0;
    position.unk0 = *(s16 *)((u8 *)record + 0);
    position.unk4 = *(s16 *)((u8 *)record + 2);
    position.unk8 = *(s16 *)((u8 *)record + 4);
    for (index = 0; index < 6; index++) {
        s16 red, green;

        header.unk0 = 2;
        header.unk1 = -1;
        header.unk2 = 300;
        header.unk4 = 0;
        red = D_800BE9F0 == 0x40 ? 255 : D_800A0938[index * 3];
        green = D_800BE9F0 == 0x40 ? 0 : D_800A0938[index * 3 + 1];
        /* The counter word is reused for blue after all three samples. */
        value = D_800BE9F0 == 0x40 ? 0 : D_800A0938[index * 3 + 2];
        packet.children[index] = func_151602C0(&header, &position, 5,
            red, green, value, 255, 0, 0, 255, 0);
    }
    /* The legacy factory's seventh pointer word carries the payload size. */
    record = (DispatchRecord40490 *)func_15149130(300, -1, 0x2E, -1, 0, 0x29,
                               (struct37 *)sizeof(packet), 255, 0);
    if (record != NULL) {
        memcpy((u8 *)record + 0x28, &packet, sizeof(packet));
    } else {
        for (index = 0; index < 6; index++) {
            if (packet.children[index] != NULL) {
                func_1516972C((struct102 *)packet.children[index]);
            }
        }
    }
    return 1;
}

typedef struct {
    u8 *owner;
    u32 minimum;
    u32 extraRange;
    u32 selected;
    f32 matrix[4][4];
    u8 mode;
    u8 variant;
    u8 padding52[2];
} RandomizedEffectPacket40490;

/* Snapshot the range, build the transform, then attach the complete effect packet. */
s32 func_15014F6C(DispatchRecord40490 *record) {
    RandomizedEffectPacket40490 packet;
    u8 *source = (u8 *)record;
    u8 *result;
    s32 mode;

    source[0x16] |= 4;
    packet.variant = *(u32 *)(source + 0x20);
    mode = (*(u32 *)(source + 0x1C) & 1) ? 1 : 0;
    packet.mode = mode;
    packet.owner = source;
    packet.minimum = *(u32 *)(source + 0x18) & 0xFFFF;
    packet.extraRange = (*(u32 *)(source + 0x18) >> 16) & 0xFFFF;
    packet.selected = (u32)func_150ADA20() % (packet.extraRange + 1) + packet.minimum;
    func_150A8050(packet.matrix, *(f32 *)(source + 0x0C), *(f32 *)(source + 0x10), 0.0f);
    packet.matrix[3][0] = *(s16 *)(source + 0);
    packet.matrix[3][1] = *(s16 *)(source + 2);
    packet.matrix[3][2] = *(s16 *)(source + 4);
    /* The existing factory declaration carries the payload size in a pointer-typed word. */
    result = (u8 *)func_15149130(300, -1, 0x31, -1, 0, 0x2A, (struct37 *)sizeof(packet), 0xFF, 0);
    if (result != NULL) {
        memcpy(result + 0x28, &packet, sizeof(packet));
    }
    return 1;
}

s32 func_150150A4(u8 *arg0) {
    u8 *temp_v0 = func_1515F1B0(arg0);
    if (temp_v0 == NULL) {
        return 1;
    }

    func_1515F25C(&D_800DCDC4, temp_v0);
    D_800DCD90 += *(f32 *)(temp_v0 + 8);
    return 1;
}

s32 func_15015104(u8 *arg0) {
    struct {
        void *unk0;
        u8 unk4;
        u8 pad5[3];
        s32 unk8;
        u8 unkC;
        u8 padD[3];
        s32 unk10;
    } data;
    u8 *temp_v0;
    s32 flags;

    arg0[0x14] = 1;
    data.unk0 = arg0;
    data.unk4 = *(s32 *)(arg0 + 0x1C);
    func_1510F800(0);
    data.unk8 = (s32)func_1510FD20(*(s16 *)(arg0 + 0), *(s16 *)(arg0 + 4));

    flags = *(s32 *)(arg0 + 0x20);
    data.unkC = (flags ? 1 : 0) | (flags ? 2 : 0);
    data.unk10 = 0;

    temp_v0 = (u8 *)func_15149130(0x12C, -1, -1, -1, 0, 0x2C, (struct37 *)0x14, 0xFF, 0);
    if (temp_v0 != NULL) {
        memcpy(temp_v0 + 0x28, &data, 0x14);
    }
    return 1;
}

extern f32 D_800966B4;
typedef struct {
    struct16 *source;
    f32 elapsed;
    s16 index;
    u8 reserved0A[2];
    struct17 position;
    f32 value18, value1C, limit;
    u8 reserved24[0x14];
    s32 zero38;
    u8 zero3C, zero3D, reserved3E[2];
    s32 zero40;
    u8 *leaf;
} EffectPacket150151D4;

/* D_80082ECC[6]. Retail copies the entire packet, including untouched bytes. */
s32 func_150151D4(struct16 *record) {
    EffectPacket150151D4 packet;
    u8 *effect;

    record->unk16 |= 4;
    record->unk14 = 1;
    packet.source = record;
    packet.elapsed = 0.0f;
    packet.index = -1;
    packet.position.unk0 = *(s16 *)((u8 *)record + 0);
    packet.position.unk4 = *(s16 *)((u8 *)record + 2);
    packet.position.unk8 = *(s16 *)((u8 *)record + 4);
    packet.value18 = *(s16 *)((u8 *)record + 6);
    packet.value1C = *(s16 *)((u8 *)record + 8);
    packet.limit = D_800966B4;
    packet.zero40 = 0;
    packet.zero3D = 0;
    packet.zero3C = 0;
    packet.zero38 = 0;
    func_1510F800(0);
    packet.leaf = func_1510FD20(*(s16 *)((u8 *)record + 0), *(s16 *)((u8 *)record + 4));
    effect = (u8 *)func_15149130(300, -1, 0x3C, -1, 0, 0x2D,
                                 (struct37 *)sizeof(packet), 0xFF, 0);
    if (effect != NULL) {
        memcpy(effect + 0x28, &packet, sizeof(packet));
    }
    return 1;
}

s32 func_15015300(struct134 *arg0) {
    void (*func)(struct16 *);
    s32 idx = arg0->unk1C;

    if ((idx < 0) || (idx >= 2)) {
        return 1;
    }

    func = D_80082F70[idx];
    if (func != NULL) {
        func((struct16 *)arg0);
    }

    return 1;
}



typedef struct {
    struct16 *source;
    s16 index;
    u8 reserved06[2];
    f32 elapsed;
    struct17 corners[4];
    struct17 edges[4];
    u8 *leaf;
    s32 zero70;
} QuadPacket15015354;

/* Build a rotated rectangle and the four directed edges around its perimeter. */
void func_15015354(struct16 *record) {
    QuadPacket15015354 packet;
    u8 i;
    struct17 center;
    struct17 offsets[4];
    f32 matrix[4][4];
    u8 *effect;

    packet.source = record;
    packet.index = -1;
    packet.elapsed = 0.0f;
    record->unk14 = 1;
    center.unk0 = *(s16 *)((u8 *)record + 0);
    center.unk4 = *(s16 *)((u8 *)record + 2);
    center.unk8 = *(s16 *)((u8 *)record + 4);
    offsets[0].unk0 = *(s16 *)((u8 *)record + 6);
    offsets[0].unk4 = 0.0f;
    offsets[0].unk8 = *(s16 *)((u8 *)record + 10);
    offsets[1].unk0 = *(s16 *)((u8 *)record + 6);
    offsets[1].unk4 = 0.0f;
    offsets[1].unk8 = -*(s16 *)((u8 *)record + 10);
    offsets[2].unk0 = -*(s16 *)((u8 *)record + 6);
    offsets[2].unk4 = 0.0f;
    offsets[2].unk8 = -*(s16 *)((u8 *)record + 10);
    offsets[3].unk0 = -*(s16 *)((u8 *)record + 6);
    offsets[3].unk4 = 0.0f;
    offsets[3].unk8 = *(s16 *)((u8 *)record + 10);

    func_150A8050(matrix, *(f32 *)((u8 *)record + 0xC), *(f32 *)((u8 *)record + 0x10), 0.0f);
    matrix[3][0] = center.unk0;
    matrix[3][1] = center.unk4;
    matrix[3][2] = center.unk8;
    for (i = 0; i < 4; i++) {
        func_150A7960(matrix, offsets[i].unk0, offsets[i].unk4, offsets[i].unk8,
            &packet.corners[i].unk0, &packet.corners[i].unk4, &packet.corners[i].unk8);
    }
    packet.edges[0].unk0 = packet.corners[1].unk0 - packet.corners[0].unk0;
    packet.edges[0].unk4 = packet.corners[1].unk4 - packet.corners[0].unk4;
    packet.edges[0].unk8 = packet.corners[1].unk8 - packet.corners[0].unk8;
    packet.edges[1].unk0 = packet.corners[2].unk0 - packet.corners[1].unk0;
    packet.edges[1].unk4 = packet.corners[2].unk4 - packet.corners[1].unk4;
    packet.edges[1].unk8 = packet.corners[2].unk8 - packet.corners[1].unk8;
    packet.edges[2].unk0 = packet.corners[3].unk0 - packet.corners[2].unk0;
    packet.edges[2].unk4 = packet.corners[3].unk4 - packet.corners[2].unk4;
    packet.edges[2].unk8 = packet.corners[3].unk8 - packet.corners[2].unk8;
    packet.edges[3].unk0 = packet.corners[0].unk0 - packet.corners[3].unk0;
    packet.edges[3].unk4 = packet.corners[0].unk4 - packet.corners[3].unk4;
    packet.edges[3].unk8 = packet.corners[0].unk8 - packet.corners[3].unk8;

    func_1510F800(0);
    packet.leaf = func_1510FD20(*(s16 *)((u8 *)record + 0), *(s16 *)((u8 *)record + 4));
    packet.zero70 = 0;
    effect = (u8 *)func_15149130(300, -1, 0x3D, -1, 0, 0x2E,
                                 (struct37 *)sizeof(packet), 0xFF, 0);
    if (effect != NULL) {
        memcpy(effect + 0x28, &packet, sizeof(packet));
    }
}

s32 func_15015644(u8 *arg0) {
    struct {
        void *unk0;
        f32 unk4;
        s32 unk8;
        u8 unkC;
        u8 padD[3];
    } data;
    u8 *temp_v0;

    arg0[0x16] |= 4;
    arg0[0x14] = 1;
    data.unk0 = arg0;
    data.unk4 = func_15144598((struct134 *)arg0);
    func_1510F800(0);
    data.unk8 = (s32)func_1510FD20(*(s16 *)(arg0 + 0), *(s16 *)(arg0 + 4));
    data.unkC = 0;

    temp_v0 = (u8 *)func_15149130(0x12C, -1, 0x44, -1, 0, 0x2F, (struct37 *)0x10, 0xFF, 0);
    if (temp_v0 != NULL) {
        memcpy(temp_v0 + 0x28, &data, 0x10);
    }
    return 1;
}
/* Submit independently selected upper/lower points for a vertical strip. */
s32 func_150156F4(DispatchRecord40490 *record) {
    struct17 points[2];
    f32 matrix[4][4];
    StripSpanDescriptor150156F4 packet;

    if (D_800BE9F0 == 11) {
        if (*(u32 *)((u8 *)record + 0x18) < 6) {
            return 1;
        }
    } else if (D_800BE9F0 == 44) {
        if (*(u32 *)((u8 *)record + 0x18) < 7) {
            return 1;
        }
    } else if (D_800BE9F0 == 38) {
        if (*(u32 *)((u8 *)record + 0x18) < 2) {
            return 1;
        }
    }
    func_150A8050(matrix, *(f32 *)((u8 *)record + 0x0C),
                 *(f32 *)((u8 *)record + 0x10), 0.0f);
    matrix[3][0] = *(s16 *)((u8 *)record + 0);
    matrix[3][1] = *(s16 *)((u8 *)record + 2);
    matrix[3][2] = *(s16 *)((u8 *)record + 4);
    func_150A7960(matrix, 0.0f, *(s16 *)((u8 *)record + 8), 0.0f,
                 &points[1].unk0, &points[1].unk4, &points[1].unk8);
    points[0].unk0 = *(s16 *)((u8 *)record + 0);
    points[0].unk4 = *(s16 *)((u8 *)record + 2);
    points[0].unk8 = *(s16 *)((u8 *)record + 4);
    packet.selector = *(u32 *)((u8 *)record + 0x18);
    packet.upper = points[points[0].unk4 < points[1].unk4];
    packet.lower = points[points[1].unk4 < points[0].unk4];
    packet.height = fabsf(points[1].unk4 - points[0].unk4);
    packet.flags = 0;
    func_151ACBD4(&packet, 0);
    return 1;
}
