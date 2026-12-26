#include <ultra64.h>
typedef struct { f32 x, y, z; } EffectPoint173D40;
typedef struct {
    s32 countBase;
    s32 countRange;
    EffectPoint173D40 position;
    f32 field14;
    f32 field18;
    s16 minimum1C;
    s16 range1E;
    s16 minimum20;
    s16 range22;
    f32 field24;
    f32 field28;
    f32 field2C;
    f32 field30;
    f32 field34;
    f32 field38;
    u8 mode;
    u8 reserved3D;
    s16 value3E;
    s16 value40;
    u8 reserved42[2];
} PointEffectDescriptor173D40;
extern f32 D_800A5708, D_800A570C, D_800A5710, D_800A5714, D_800A5718, D_800A571C;
void func_15150F90(PointEffectDescriptor173D40 *, u8, u8, s32);


extern f32 D_800A5728, D_800A572C;
extern f32 D_800A5720, D_800A5724;
void func_15141F78(u8, u8 *, f32, u8, f32 *, u8);
extern f32 D_800A573C,D_800A5740,D_800A5744,D_800A5748,D_800A574C,D_800A5750;
extern s32 (*D_8008FD04)(void);
extern s32 (*D_8008FD1C)(void);
extern s32 (*D_8008FD30)(void);
void func_15142180(u8, f32 *, s32, f32, f32);

/* Partially recovered text-only slice asm/173D40.s. */

void func_15146BF8();

typedef struct HeightResult71820 {
    f32 height;
    s16 vertices[9];
    s16 pad16;
    u32 metadata;
    u8 flags;
    u8 state;
    u16 pad1E;
    s32 value;
} HeightResult71820;
typedef struct HeightActor71820 HeightActor71820;
void func_15142314(u8 *, s32, f32 *);
void func_1504715C(HeightResult71820 *, HeightActor71820 *);
s32 func_15046C80(f32 *, u16, f32, HeightResult71820 *);

/* Resolve the selected actor point and optionally query its vertical interval. */
s32 func_15146890(position, actor, result, mode)
f32 *position;
u8 *actor;
HeightResult71820 *result;
u8 mode;
{
    f32 start[3];
    s32 index;

    if (mode != 1 && mode != 2) {
        return 0;
    }
    if (mode == 1) {
        index = 0x13;
    } else {
        index = 0x17;
    }
    func_15142314(*(u8 **)(actor + 0x1D4), index, position);
    if (result == 0) {
        return 1;
    }
    start[0] = position[0];
    start[1] = position[1] + 10.0f;
    start[2] = position[2];
    func_1504715C(result, (HeightActor71820 *)actor);
    return func_15046C80(start, 0, position[1] - 50.0f, result);
}

/* Select the actor effect, consulting state or the five-ID list when needed. */
s32 func_15146970(s32 kind, u8 *actor) {
    extern s32 D_800BE9F0;
    extern u8 D_800CC2D0[];
    extern s32 func_151420F8(u8 *);
    extern s32 func_150A2AEC(s32, s32, s32 *);
    switch (kind) {
        case 8: return 16;
        case 7: return 15;
        case 5: return 5;
        case 2: return 2;
        case 0: return 0;
        case 1:
            if (D_800BE9F0 == 4) {
                if (func_151420F8(actor)) {
                    return 6;
                } else {
                    return 3;
                }
            } else {
                return 1;
            }
        case 4: return 4;
        case 3: return 3;
        case 6: {
            typedef struct { s32 ids[5]; } EffectChoices;
            extern const EffectChoices D_800A56D0;
            EffectChoices choices = D_800A56D0;
            if (func_150A2AEC((s32)((u32)actor - (u32)D_800CC2D0) / 0x32C,
                              5, choices.ids) == -1) {
                return -1;
            } else {
                return 6;
            }
        }
    }
    return -1;
}

/* Submit the point effect using the attached actor's selected position. */
void func_15146A98(u8 *actor, s32 context, s32 unused) {
    EffectPoint173D40 position;
    PointEffectDescriptor173D40 descriptor;

    if (*(u32 *)(actor + 0x1D4) == 0) return;
    func_15146890(&position.x, actor, (HeightResult71820 *)0, (u8)context);
    descriptor.countBase = 5;
    descriptor.countRange = 22;
    descriptor.position = position;
    descriptor.field14 = D_800A5708;
    descriptor.field18 = D_800A570C;
    descriptor.minimum1C = 0;
    descriptor.range1E = 255;
    descriptor.minimum20 = -20;
    descriptor.range22 = 14;
    descriptor.field24 = 6.0f;
    descriptor.field28 = 3.0f;
    descriptor.field2C = D_800A5710;
    descriptor.field30 = D_800A5714;
    descriptor.field34 = D_800A5718;
    descriptor.field38 = D_800A571C;
    descriptor.mode = 3;
    descriptor.value3E = 25;
    descriptor.value40 = 25;
    func_15150F90(&descriptor, 0, 255, 1);
}

void func_15146BB8(register s32 arg0, register s32 arg1, register s32 arg2) {
    func_15146BF8(arg0, arg1, arg2, 0);
}

void func_15146BD8(register s32 arg0, register s32 arg1, register s32 arg2) {
    func_15146BF8(arg0, arg1, arg2, 1);
}

/* Both emitters promote the low mode byte at each call so IDO shares its saved value. */
/* Emit the flagged point effect and its additional high-intensity effect. */
void func_15146BF8(u8 *actor, s32 mode, s32 amount, s32 flag) {
    f32 position[3];
    HeightResult71820 result;
    s32 slot;
    if (*(s32 *)(actor + 0x1D4) == 0) return;
    if (func_15146890(position, actor, &result, (s32)(u8)mode) != 0) {
        if ((u8)flag) slot = 12; else slot = 11;
        func_15141F78((u8)slot, (u8 *)&result, (f32)amount * D_800A5720,
                      (u8)(u32)(*(f32 *)(actor + 0x40) * D_800A5724), position, (s32)(u8)mode);
        if (amount >= 115) func_15142180(2, position, result.metadata, 1.0f, 1.0f);
    }
}

/* Emit a point/height-interval effect using the live actor tag and requested scale. */
void func_15146D60(u8 *actor, s32 mode, s32 amount) {
    f32 position[3];
    HeightResult71820 result;

    if (*(s32 *)(actor + 0x1D4) == 0) return;
    if (func_15146890(position, actor, &result, (s32)(u8)mode) != 0) {
        func_15141F78(10, (u8 *)&result, (f32)amount * D_800A5728,
                      (u8)(u32)(*(f32 *)(actor + 0x40) * D_800A572C), position, (s32)(u8)mode);
    }
}

u8 func_151D8E20(void);
s32 func_150ADA20(void);
f32 func_150ADA68(void);
void func_151D9B8C(u8, f32, u8, s16 *, f32 *, s16, u8, u8, u8, u8, s32);
void func_151DAB58(u8, f32, u8, void *, u8, u8, s32);

/* Emit one of two randomized effects at the actor point. */
void func_15146E84(u8 *actor, s32 mode, s32 amount) {
    f32 position[3];
    HeightResult71820 result;
    u8 slot;
    f32 effectPosition[3];
    u32 randomB;
    u32 randomA;
    f32 randomFloat;
    if (*(s32 *)(actor + 0x1D4) == 0) return;
    if (!func_15146890(position, actor, &result, (u8)mode)) return;
    slot = func_151D8E20();
    if (amount >= 71) func_15142180(slot, position, result.metadata, 1.0f, 1.0f);
    effectPosition[0] = position[0];
    effectPosition[1] = result.height;
    effectPosition[2] = position[2];
    if (func_150ADA20() & 1) {
        randomFloat = func_150ADA68();
        randomA = func_150ADA20();
        randomB = func_150ADA20();
        func_151D9B8C(slot, randomFloat * 10.0f + 10.0f, randomA % 101U + 100,
                      result.vertices, effectPosition, randomB % 41U + 80, 1, 1, 0, 255, 1);
    } else {
        randomFloat = func_150ADA68();
        randomA = func_150ADA20();
        func_151DAB58(slot, randomFloat * 8.0f + 5.0f, randomA % 101U + 100,
                      effectPosition, 1, 255, 1);
    }
}

s32 func_15146890();
s32 func_150ADA20(void);
f32 func_150ADA68(void);
void func_1514C678(f32, f32, f32, f32, s16, s16, s16, u8, s32, f32, void *, u8);

/* Submit a randomized type-22 burst at the attached object's selected point. */
void func_15147040(u8 *actor, u8 context, s32 unused) {
    f32 position[3];
    s16 count;

    if (*(void **)(actor + 0x1D4) == NULL) {
        return;
    }
    func_15146890(position, actor, (HeightResult71820 *)0, context);
    count = (u32)func_150ADA20() % 11U + 5;
    func_1514C678(position[0], position[1], position[2], func_150ADA68() * 11.0f,
        0, 255, count, 0x16, 0, 0.0f, NULL, 255);
}

typedef struct RadialPacket173D40 {
    u32 field00, field04;
    s16 field08, field0A;
    u32 field0C, field10;
    u8 field14, field15, field16, field17;
    u8 field18, field19, field1A, field1B;
    u8 field1C, field1D;
    s16 field1E, field20, field22;
    f32 field24, field28, field2C;
    f32 position[3];
    f32 field3C, field40, field44;
    EffectPoint173D40 direction;
    f32 field54;
    u32 flags;
    u8 reserved5C[4];
    u8 field60, field61, field62;
    s8 field63;
    u8 reserved64[12];
} RadialPacket173D40;
extern f32 D_800A5730, D_800A5734, D_800A5738;
void func_15143794(s16, s16, f32, EffectPoint173D40 *);
void *func_15130374(void *, u8, s32, u8, s32);
void *memcpy(void *, const void *, size_t);

/* The O32 callback reloads the signed low half of the angle word.
 * Native builds must agree with the byte argument in RadialCallback176A00. */
#if defined(__sgi) && !defined(__GNUC__)
typedef s16 RadialAngle173D40;
#else
typedef u8 RadialAngle173D40;
#endif

/* Submit a randomized radial effect descriptor. */
s32 func_151470FC(s32 kind, s16 index, f32 x, f32 y, f32 z,
                    f32 unused5, f32 unused6, f32 unused7, RadialAngle173D40 angle, u8 unused9,
                    f32 unused10, s32 unused11, f32 unused12, s32 unused13, u8 slot) {
    RadialPacket173D40 packet;
    f32 sample;
    f32 bonus;
    void *allocated;
    u32 random;
    packet.field1D = 41;
    packet.field08 = 0xE03;
    packet.field00 = 0x200005;
    packet.field04 = 0;
    packet.field0A = ((u32)func_150ADA20() & 15) + 20;
    packet.field0C = 0;
    packet.field10 = 0;
    packet.field18 = 176;
    packet.field19 = 160;
    packet.field1A = 42;
    packet.field14 = 64;
    packet.field15 = 11;
    packet.field16 = 106;
    packet.field17 = 255;
    packet.field1B = (u32)func_150ADA20() % 101U + 100;
    packet.field1C = 255;
    packet.field60 = 3;
    packet.field61 = 3;
    sample = func_150ADA68();
    packet.field28 = packet.field2C = sample * 95.0f + 101.0f;
    packet.position[0] = x;
    packet.position[1] = y;
    packet.position[2] = z;
    random = func_150ADA20();
    sample = func_150ADA68();
    func_15143794(angle, (s16)(random % 11U - 11), (sample * 396.0f + 202.0f) * D_800A5730, &packet.direction);
    packet.flags = 0xE05;
    packet.field54 = 0.0f;
    if (func_150ADA20() & 1) packet.flags |= 0x40;
    if (func_150ADA20() & 1) packet.flags |= 0x80;
    packet.field62 = 10;
    packet.field63 = -1;
    packet.field1E = 20;
    packet.field20 = 12;
    packet.field22 = 27;
    packet.field24 = D_800A5734;
    bonus = D_800A5738;
    allocated = func_15130374(&packet, 1, 4, slot, 1);
    if (allocated != NULL) memcpy((u8 *)allocated + 0xA8, &bonus, 4);
    return 1;
}

/* Submit the optional point effect before choosing the main effect. */
void func_15147318(u8 *actor, s32 mode, s32 amount) {
    f32 position[3];
    HeightResult71820 result;
    s32 slot;
    if (*(s32 *)(actor + 0x1D4) == 0) return;
    if (func_15146890(position, actor, &result, (s32)(u8)mode) != 0) {
        if (amount >= 115) func_15142180(0, position, result.metadata, 1.0f, 1.0f);
        slot = D_8008FD04();
        func_15141F78((u8)slot, (u8 *)&result, (f32)amount * D_800A573C,
                      (u8)(u32)(*(f32 *)(actor + 0x40) * D_800A5740), position, (s32)(u8)mode);
    }
}

/* Submit the optional slot-6 point effect after the main effect. */
void func_15147478(u8 *actor, s32 mode, s32 amount) {
    f32 position[3];
    HeightResult71820 result;
    s32 slot;
    if (*(s32 *)(actor + 0x1D4) == 0) return;
    if (func_15146890(position, actor, &result, (s32)(u8)mode) != 0) {
        slot = D_8008FD1C();
        func_15141F78((u8)slot, (u8 *)&result, (f32)amount * D_800A5744,
                      (u8)(u32)(*(f32 *)(actor + 0x40) * D_800A5748), position, (s32)(u8)mode);
        if (amount >= 115) func_15142180(6, position, result.metadata, 1.0f, 1.0f);
    }
}

/* Submit the optional slot-11 point effect after the main effect. */
void func_151475D8(u8 *actor, s32 mode, s32 amount) {
    f32 position[3];
    HeightResult71820 result;
    s32 slot;
    if (*(s32 *)(actor + 0x1D4) == 0) return;
    if (func_15146890(position, actor, &result, (s32)(u8)mode) != 0) {
        slot = D_8008FD30();
        func_15141F78((u8)slot, (u8 *)&result, (f32)amount * D_800A574C,
                      (u8)(u32)(*(f32 *)(actor + 0x40) * D_800A5750), position, (s32)(u8)mode);
        if (amount >= 115) func_15142180(11, position, result.metadata, 1.0f, 1.0f);
    }
}
