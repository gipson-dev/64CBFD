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

s32 func_1515B21C() {
    return 0;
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
    f32 field04, field08, field0C, field10;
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
        work.payload.field04 = (func_150ADA68() * 105.0f + 105.0f) * 0.001f;
        work.payload.field08 = (func_150ADA68() * 3008.0f) * 0.001f;
        work.payload.field0C = (func_150ADA68() * 1579.0f + 489.0f) * 0.01f;
        work.descriptor.scaleX = work.payload.field0C;
        work.descriptor.scaleY = work.payload.field0C;
        work.payload.field10 = (func_150ADA68() * 301.0f + 94.0f) * 0.01f;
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

s32 func_1515B994(u8 *arg0) {
    f32 velocity;
    f32 acceleration;
    f32 timestep;
    f32 velocity_sum;

    velocity = *(f32 *) (arg0 + 0x78);
    acceleration = *(f32 *) (arg0 + 0x74);
    timestep = D_800BE9A4;
    *(f32 *) (arg0 + 0x14) += velocity * timestep +
        0.5f * acceleration * timestep;
    *(f32 *) (arg0 + 0x78) = velocity + acceleration * D_800BE9A4;
    velocity_sum = *(f32 *) (arg0 + 0x78) + velocity;
    *(f32 *) (arg0 + 0x1C) += *(f32 *) (arg0 + 0x80) *
        velocity_sum * 0.5f;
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
