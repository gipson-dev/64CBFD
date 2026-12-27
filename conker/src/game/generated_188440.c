#include <ultra64.h>

extern f32 D_800BE9A4;

/* Non-matching placeholders for the text-only asm slice asm/188440.s. */

#include <string.h>
#include "structs.h"
typedef struct { f32 x, y, z; } GroundPoint1515AF90;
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
typedef struct {
    GroundPoint1515AF90 position;
    HeightResult71820 result;
} GroundQuery1515AF90;
typedef struct {
    GroundPoint1515AF90 position;
    f32 scale, zero, upperHeight;
} GroundPayload1515AF90;

typedef struct {
    f32 lowerHeight;
    GroundQuery1515AF90 lowerQuery, upperQuery;
    f32 cosine;
    f32 sine, radius;
    s16 angle;
    u8 retainedAA, accepted;
    s32 heading;
    f32 *position;
    GroundPayload1515AF90 payload;
} GroundWorkspace1515AF90;
extern struct108 *D_800DBFF0;
/* Retail angular conversion, radius span, query limits and scalar scale. */
extern f32 D_800A6420, D_800A6424, D_800A6428, D_800A642C, D_800A6430, D_800A6434;
s32 func_150ADA20(void);
f32 func_150ADA68(void);
f32 func_151423D8(u8);
s32 func_1504697C(f32 *, u16, f32, HeightResult71820 *);
struct260 *func_151491F4(s16, s8, s8, u8, u8, s32, u8, s32);

/* Occasionally place a ground effect on a randomized ring around the player. */
void func_1515AF90(s16 slot) {
    u32 retained; /* Retail's unused four-byte gap above the typed workspace. */
    GroundWorkspace1515AF90 work;
    struct260 *created;

    if ((func_150ADA20() & 15) == 0) {
        work.accepted = 1;
        work.position = &D_800DBFF0[slot].unk2F8;
        work.heading = D_800DBFF0[slot].unk380 * D_800A6420;
        work.angle = (u32)func_150ADA20() % 41U + work.heading - 20;
        work.radius = func_150ADA68() * D_800A6424 + 107.0f;
        work.sine = func_151423D8((u8)work.angle);
        work.cosine = func_151423D8((u8)(work.angle - 64));
        work.payload.position.x = work.position[0] - work.radius * work.cosine;
        work.payload.position.z = work.position[2] - work.radius * work.sine;
        work.upperQuery.position.x = work.payload.position.x;
        work.upperQuery.result.metadata = 0;
        work.upperQuery.result.flags = 0;
        work.upperQuery.result.state = 0;
        work.upperQuery.result.value = 0;
        work.upperQuery.position.y = D_800A6428;
        work.upperQuery.position.z = work.payload.position.z;
        work.upperQuery.result.height = D_800A642C;
        if (func_1504697C(&work.upperQuery.position.x, 0, work.position[1], &work.upperQuery.result)) {
            work.payload.upperHeight = work.upperQuery.result.height;
        } else {
            work.accepted = 0;
        }
        if (work.accepted) {
            work.lowerHeight = work.position[1] + -250.0f;
            work.lowerQuery.position.x = work.payload.position.x;
            work.lowerQuery.position.y = work.position[1];
            work.lowerQuery.position.z = work.payload.position.z;
            work.lowerQuery.result.height = D_800A6430;
            work.lowerQuery.result.metadata = 0;
            work.lowerQuery.result.flags = 0;
            work.lowerQuery.result.state = 0;
            work.lowerQuery.result.value = 0;
            if (func_1504697C(&work.lowerQuery.position.x, 0, work.lowerHeight, &work.lowerQuery.result)) {
                work.payload.position.y = work.lowerQuery.result.height;
            } else {
                work.payload.position.y = work.lowerHeight;
            }
        }
        func_150ADA68(); /* Retail advances the RNG even when the first query failed. */
        work.payload.scale = 195.0f * D_800A6434;
        work.payload.zero = 0.0f;
        if (work.accepted) {
            created = func_151491F4((s16)((u32)func_150ADA20() % 61U + 5), -1, 12, 1, 7, 24, 255, 0);
            if (created != NULL) memcpy((u8 *)created + 0x28, &work.payload, 24);
        }
    }
}

typedef struct {
    f32 scale;
    u8 mode04, mode05, choice06, choice07;
    f32 firstRate, secondRate, initialScale, inverseScale;
    u8 mode18, mode19, choice1A, choice1B;
    f32 firstVelocity, secondVelocity, upperHeight;
} AccumulatorPayload1515B21C;
typedef struct {
    u32 flags;
    s32 field04;
    s16 mode08, lifetime;
    s32 field0C, field10;
    u8 color14, color15, color16, color17, color18, color19, color1A, opacity;
    u8 alpha, resource;
    s16 field1E, field20, field22;
    f32 field24, scaleX, scaleY;
    GroundPoint1515AF90 position;
    f32 field3C, field40, field44, field48, angle, field50, field54;
    u32 renderFlags;
    u8 retained5C[4], mode60, mode61, mode62;
    s8 mode63;
    u8 retained64[12];
} AccumulatorDescriptor1515B21C;
typedef struct {
    AccumulatorPayload1515B21C payload;
    AccumulatorDescriptor1515B21C descriptor;
} AccumulatorWorkspace1515B21C;
extern const f32 D_800A6438, D_800A643C, D_800A6440, D_800A6444;
extern const f32 D_800A6448, D_800A644C, D_800A6450, D_800A6454;
void *func_151303BC(void *, u8, s32);

/* Consume accumulated emissions, retaining the original strict FP threshold. */
void func_1515B21C(struct260 *owner) {
    u32 retained;
    AccumulatorWorkspace1515B21C work;
    GroundPayload1515AF90 *state;
    void *created;

    state = (GroundPayload1515AF90 *)((u8 *)owner + 0x28);
    state->zero += state->scale * D_800BE9A4; /* zero is the emission accumulator. */
    if (1.0f < state->zero) {
        work.descriptor.resource = 47;
        work.descriptor.mode08 = 0xC01;
        work.descriptor.flags = 0x200005;
        work.descriptor.field04 = 0;
        work.descriptor.color1A = 0;
        work.descriptor.color19 = 0;
        work.descriptor.color18 = 0;
        work.descriptor.color17 = 0;
        work.descriptor.color16 = 0;
        work.descriptor.color15 = 0;
        work.descriptor.color14 = 0;
        work.descriptor.field10 = 0;
        work.descriptor.field0C = 0;
        work.descriptor.alpha = 255;
        work.descriptor.field22 = 0;
        work.descriptor.field24 = 0.0f;
        work.descriptor.renderFlags = 0x3207;
        work.descriptor.mode60 = 5;
        work.descriptor.mode61 = 5;
        work.descriptor.mode62 = 4;
        work.descriptor.mode63 = -1;
        work.descriptor.position = state->position;
        work.descriptor.field3C = 0.0f;
        work.descriptor.field40 = 0.0f;
        work.descriptor.field44 = 0.0f;
        work.descriptor.field1E = 50;
        work.descriptor.field20 = 5;
        work.payload.mode04 = 0;
        work.payload.mode05 = 0;
        work.payload.mode18 = 0;
        work.payload.mode19 = 0;
        work.descriptor.field48 = 0.0f;
        work.descriptor.field50 = 0.0f;
        work.payload.initialScale = 1.2000000476837158f;
        work.payload.inverseScale = 0.8333333134651184f;
        work.payload.upperHeight = state->upperHeight;
        if (func_150ADA20() & 1) work.descriptor.renderFlags |= 0x40;
        if (func_150ADA20() & 1) work.descriptor.renderFlags |= 0x80;
        do {
            work.descriptor.angle = (func_150ADA68() * 12.0f) * 0.10000000149011612f;
            work.descriptor.lifetime = (u32)func_150ADA20() % 152U + 150;
            work.descriptor.opacity = (u32)func_150ADA20() % 151U + 55;
            work.payload.scale = func_150ADA68() * 200.0f + 100.0f;
            work.descriptor.scaleX = work.payload.scale;
            work.descriptor.scaleY = work.payload.scale;
            work.payload.choice06 = (u32)func_150ADA20() % 5U + 4;
            work.payload.choice07 = (u32)func_150ADA20() % 5U + 4;
            work.payload.firstRate = (func_150ADA68() * 0.25f + 0.15000000596046448f) * work.payload.scale;
            work.payload.secondRate = (func_150ADA68() * 0.25f + 0.15000000596046448f) * work.payload.scale;
            work.payload.choice1A = (func_150ADA20() & 3) + 2;
            work.payload.choice1B = (func_150ADA20() & 3) + 2;
            work.payload.firstVelocity = (func_150ADA68() * 0.07000000029802322f + 0.05999999865889549f) * work.payload.scale;
            work.payload.secondVelocity = (func_150ADA68() * 0.07000000029802322f + 0.05999999865889549f) * work.payload.scale;
            work.descriptor.field54 = (func_150ADA68() * 1005.0f + 600.0f) * 0.0010000000474974513f;
            created = func_151303BC(&work.descriptor, 2, 40);
            if (created != NULL) memcpy((u8 *)created + 0xA8, &work.payload, 40);
            state->zero -= 1.0f;
        } while (1.0f < state->zero);
    }
}

void func_1515B5F4(arg0)
s16 arg0;
{
    s16 value[1];

    value[0] = arg0;
    func_1515572C(value, 0xB);
}

void func_1515B62C(u8 *arg0, s16 *arg1, u8 arg2) {
    if (arg2 == 0xB) {
        if (*(s16 *) (arg0 + 0x70) == *arg1) {
            func_1516972C(arg0);
        }
    }
}

typedef struct {
    s16 slot;
    u8 retained02[2];
    f32 acceleration, velocity, baseExtent, extentScale;
    u32 retained14;
} BurstPayload1515B674;
typedef struct {
    f32 x, y, scaleX, scaleY;
    u8 resource, retained11;
    s16 lifetime;
    u16 flags;
    s16 field16, field18;
    u8 enabled, color1B, color1C, color1D, opacity, color1F;
    u8 color20, color21, color22, color23;
    s32 field24, field28, field2C, field30, field34, field38, field3C;
    u8 mode40, mode41;
    u8 retained42[2], slot, retained45[19];
} BurstDescriptor1515B674;
typedef struct {
    BurstPayload1515B674 payload;
    u32 retained98;
    BurstDescriptor1515B674 descriptor;
} BurstWorkspace1515B674;
extern u8 (*D_8008FD04[])(void);
u8 func_151D8E20(void);
void *func_1515548C(u8 *, s32, s32 *, s32, s32, u8, s32);

/* Emit ten randomized transition particles; retain the packet flags between emissions. */
void func_1515B674(s16 slot) {
    u32 retained;
    BurstWorkspace1515B674 work;
    s16 remaining;
    void *created;

    func_150ADA20(); /* Retail advances the RNG before initializing either packet. */
    work.descriptor.flags = 25;
    work.descriptor.enabled = 1;
    work.descriptor.field16 = 20;
    work.descriptor.field18 = 12;
    work.descriptor.color1B = 255;
    work.descriptor.color1C = 255;
    work.descriptor.color1D = 255;
    work.descriptor.color1F = 255;
    work.payload.slot = slot;
    work.descriptor.slot = slot;
    work.descriptor.color20 = 255;
    work.descriptor.color21 = 255;
    work.descriptor.color22 = 255;
    work.descriptor.color23 = 255;
    work.descriptor.field24 = 0;
    work.descriptor.field28 = 0;
    work.descriptor.field2C = 0;
    work.descriptor.mode40 = 0;
    work.descriptor.mode41 = 9;
    work.descriptor.field30 = 7;
    work.descriptor.field34 = 60;
    work.descriptor.field38 = 128;
    work.descriptor.field3C = 32;
    remaining = 10;
    while (remaining--) {
        work.payload.acceleration = (func_150ADA68() * 105.0f + 105.0f) * 0.001f;
        work.payload.velocity = (func_150ADA68() * 3008.0f) * 0.001f;
        work.payload.baseExtent = (func_150ADA68() * 1579.0f + 489.0f) * 0.01f;
        work.descriptor.scaleX = work.payload.baseExtent;
        work.descriptor.scaleY = work.payload.baseExtent;
        work.payload.extentScale = (func_150ADA68() * 301.0f + 94.0f) * 0.01f;
        work.descriptor.x = func_150ADA68() * 200.0f + -100.0f;
        work.descriptor.y = func_150ADA68() * 148.0f + -100.0f;
        work.descriptor.resource = D_8008FD04[func_151D8E20()]();
        work.descriptor.lifetime = (u32)func_150ADA20() % 51U + 50;
        work.descriptor.opacity = (u32)func_150ADA20() % 101U + 100;
        if (func_150ADA20() & 1) work.descriptor.flags |= 2;
        if (func_150ADA20() & 1) work.descriptor.flags |= 4;
        created = func_1515548C((u8 *)&work.descriptor, 2, NULL, 0, 24, 255, 1);
        if (created != NULL) memcpy((u8 *)created + 0x70, &work.payload, 24);
    }
}

typedef struct {
    u8 reserved00[0x10];
    f32 x, y, halfWidth, halfHeight;
    u8 reserved20[0x50];
    BurstPayload1515B674 motion;
} BurstEffect1515B994;

/* Method 2 of D_8008ACC8. Recompute the extent from the spawn value each tick. */
s32 func_1515B994(u8 *effect) {
    BurstEffect1515B994 *burst = (BurstEffect1515B994 *)effect;
    f32 oldVelocity = burst->motion.velocity;
    f32 timestep = D_800BE9A4;
    f32 acceleration = burst->motion.acceleration;

    burst->y += oldVelocity * timestep + 0.5f * acceleration * timestep;
    burst->motion.velocity += acceleration * D_800BE9A4;
    burst->halfHeight = burst->motion.baseExtent +
        burst->motion.extentScale * (burst->motion.velocity + oldVelocity) * 0.5f;
    return 1;
}

void func_1515BA10(s32 arg0) {
}

void func_1515BA1C(s16 arg0) {
    func_1515AF90(arg0);
}

void func_1515BA48(s32 arg0) {
}

void func_1515BA54(s16 arg0) {
    func_1515B674(arg0);
}

s32 func_1515BA80(s16 arg0) {
    func_1515B5F4(arg0);
}

s32 func_1515BAAC(s16 arg0) {
    func_1515B5F4(arg0);
}
