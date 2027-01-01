#include <ultra64.h>
#include "structs.h"

/* The shared callback registry uses this view; the callback decodes its compact sprite below. */
typedef struct {
    u8 unidentified00[0x98];
    s16 phase;
    s16 speed;
    u8 unidentified9C[0xC];
    u16 flags;
    u8 unidentifiedAA[6];
    u8 textureIndex;
    u8 unidentifiedB1;
    s8 callbackIndex;
    u8 unidentifiedB3[5];
} SpriteFrameState;

/* Recovered emitter constructor/update and remaining placeholders from asm/1E6B40.s. */

typedef struct {
    u8 *texture;
    u32 renderSettings;
    s32 orientation;
    s16 phase, rate;
    s16 x, y, z;
    s16 velocityX, velocityZ;
    s16 parameter1A;
    u8 fractionX, fractionZ, fractionY;
    s8 callbackIndex;
    s16 velocityY, accelerationY;
    s16 width, height, remaining;
    s8 fadeStep;
    u8 randomByte;
    u8 red, green, blue, alpha;
    u8 environmentRed, environmentGreen, environmentBlue;
    u8 unidentified33;
    u16 flags;
    u8 unidentified36[2];
} RadialSpritePacket1E6B40;

extern u8 *D_8008CA4C[];
s32 func_150ADA20(void);
f32 sinf(f32);
f32 cosf(f32);
u8 *func_15167D84(void *, s32, s32, s8, u8, s32);

/* Emit a randomized radial sprite while retaining the original packed Y. */
void func_151B9690(s32 textureIndex, s32 orientation, s16 x, s16 y, s16 z,
                  s32 unused, f32 heading, s32 headingRange,
                  s32 verticalBase, s32 verticalRange, volatile s16 speedBase,
                  s16 speedRange, s16 spawnDistance, s16 packedHigh,
                  s16 size, u8 view, s32 owner) {
    RadialSpritePacket1E6B40 packet;
    s32 initialY;
    f32 velocityX;
    f32 degreesToRadians;
    f32 offsetX;
    f32 offsetZ;
    f32 sine;
    f32 cosine;
    f32 baseSpeed;
    f32 speed;
    s32 velocityY;
    u8 red;
    u8 green;
    u8 blue;

    initialY = y;
    heading += 180.0f;
    heading += (s32)((u32)func_150ADA20() % (u32)(s32)((s16)headingRange) -
                     (u32)(((s16)headingRange) >> 1));
    degreesToRadians = 0.01745329238f;
    sine = sinf(heading * degreesToRadians);
    cosine = cosf(heading * degreesToRadians);
    /* Snapshot the signed speed before the second random draw. */
    baseSpeed = speedBase;
    if (speedRange == 0) {
        speedRange = 1;
    }
    speed = baseSpeed;
    speed += (s32)((u32)func_150ADA20() % (u32)(s32)speedRange -
                   (u32)(speedRange >> 1));
    offsetX = spawnDistance * sine;
    offsetZ = spawnDistance * cosine;
    x = (s32)(x + offsetX);
    z = (s32)(z + offsetZ);
    y++;
    velocityY = (s32)((u32)func_150ADA20() % (u32)(s32)((s16)verticalRange) -
        (u32)(((s16)verticalRange) >> 1));
    velocityY = (s32)((u32)(s32)((s16)verticalBase) + (u32)velocityY);
    switch (orientation) {
    case 2:
        red = 104;
        green = 56;
        blue = 16;
        break;
    case 0:
    case 1:
    case 3:
    default:
        blue = 255;
        green = 255;
        red = 255;
        break;
    }
    /* Fraction and environment bytes are left untouched by this emitter. */
    packet.texture = D_8008CA4C[textureIndex];
    packet.renderSettings = ((u32)(s32)packedHigh << 16) | (initialY & 0xFFFF);
    packet.orientation = orientation;
    packet.phase = 0;
    packet.rate = 256;
    packet.x = x;
    packet.y = y;
    packet.z = z;
    velocityX = speed * sine;
    packet.velocityX = (s32)velocityX;
    packet.velocityZ = (s32)(speed * cosine);
    packet.parameter1A = size;
    packet.callbackIndex = 0;
    packet.velocityY = velocityY;
    packet.accelerationY = -160;
    packet.width = size;
    packet.height = size;
    packet.remaining = 400;
    packet.fadeStep = 0;
    packet.randomByte = func_150ADA20();
    packet.red = red;
    packet.green = green;
    packet.blue = blue;
    packet.alpha = 255;
    packet.flags = 0;
    func_15167D84(&packet, 0, 0, -1, view, owner);
}

typedef struct {
    u8 kind, owner;
    u8 unknown02[10];
    u8 view;
    u8 unknown0D[3];
    u32 textureAddress;
    s32 renderSettings;
    s32 orientation;
    s16 phase, rate;
    s16 x, y, z;
    s16 velocityX, velocityZ;
    s16 radius;
    u8 fractionX, fractionZ, fractionY;
    s8 callbackIndex;
    s16 velocityY, accelerationY;
    s16 width, height, remaining;
    s8 fadeStep;
    u8 randomByte;
    u8 red, green, blue, alpha;
} RadialSprite1E6B40;

extern s32 D_800BE9E4;
extern f32 D_800AA584, D_800AA588, D_800AA58C;
f32 func_15048A40(u8);
f32 func_150489B0(u8);
s32 func_150ADA20(void);
void func_15171D4C(f32, f32, f32, s16, u16, u8, f32, s32, s32,
                  s32, s32, s32, u8, s32);
u16 func_10010F88(s32, u16, s16, u8, s32, s16, s16, s16, s16, s16);

/* Animate the sprite shape and trigger ground particles, sound and fading. */
void func_151B9964(SpriteFrameState *base) {
    RadialSprite1E6B40 *record = (RadialSprite1E6B40 *)base;
    s32 settings;
    s32 width;
    s32 minimumWidth;
    f32 radius;
    s16 groundY;
    s32 value;
    s32 orientation = record->orientation;
    u8 angle;

    if (orientation == 1) {
        f32 wave;
        value = (u32)record->randomByte + ((u32)D_800BE9E4 << 2) + ((u32)D_800BE9E4 << 1);
        value &= 0xFF;
        record->randomByte = value;
        angle = value;
        record->radius = (s32)(record->radius * D_800AA584);
        radius = record->radius;
        wave = func_15048A40(angle);
        value = (&angle)[0];
        record->width = (s32)((wave + 3.0f) * radius * D_800AA588);
        record->height = (s32)((func_150489B0((u8)value) + 3.0f) * radius * D_800AA58C);
        settings = record->renderSettings;
    } else {
        settings = record->renderSettings;
        minimumWidth = settings >> 16;
        width = record->width;
        if (minimumWidth != width) {
            value = (s32)((u32)width - ((u32)D_800BE9E4 << 2));
            if (value < minimumWidth) {
                value = minimumWidth;
            }
            record->width = record->height = value;
        }
    }
    value = (s16)settings;
    if (value >= record->y) {
        record->remaining = 0;
        if (orientation == 0) {
            groundY = value;
            if ((func_150ADA20() & 0xFF) < 64) {
                func_15171D4C(record->x, (&groundY)[0], record->z, 10, 0, 19, 0.0f,
                              0, 50, 15, 256, 0, record->view, record->owner);
            }
            if ((func_150ADA20() & 0xFF) < 15) {
                func_150ADA20();
                func_10010F88(0x70, 5000, 0, 0, 0, record->x, (&groundY)[0],
                              record->z, 500, 2000);
            }
        }
    } else if (record->velocityY < 0) {
        settings = record->y - value;
        if (settings < 64) {
            record->alpha = settings << 2;
        }
    }
}

typedef struct {
    u8 kind, owner;
    u8 unknown02[10];
    u8 view;
    u8 unknown0D[3];
    u32 positionAddress;
    u8 textureIndex, orientation;
    s16 x, y, z;
    s16 verticalBase, verticalRange;
    s16 speedBase, speedRange;
    s16 packedHigh, size, burstCount, remaining;
} RadialBurstEmitter1E6B40;
void *func_15167A68(s32, s32, s32, s32, u8, u8);

/* Create a type-7 radial emitter with its position source and burst parameters. */
void func_151B9BF0(s32 textureIndex, s32 orientation, s16 x, s16 y,
    s16 z, s16 verticalBase, s16 verticalRange, s16 speedBase, s16 speedRange, s16 packedHigh, s16 size, s16 burstCount,
    s16 remaining, u32 positionAddress, u8 view, s32 owner) {
    RadialBurstEmitter1E6B40 *record = func_15167A68(7, owner, 0x2C, 0, view, 1);

    if (record != NULL) {
        record->textureIndex = textureIndex;
        record->orientation = orientation;
        record->x = x;
        record->y = y;
        record->z = z;
        record->verticalBase = verticalBase;
        record->verticalRange = verticalRange;
        record->speedBase = speedBase;
        record->speedRange = speedRange;
        record->packedHigh = packedHigh;
        record->size = size;
        record->burstCount = burstCount;
        record->remaining = remaining;
        record->positionAddress = positionAddress;
    }
}

extern s32 D_800BE9E4;
void func_1516972C(struct102 *record);

/* Emit the configured radial burst, then four stronger particles, and age it. */
void func_151B9CB0(struct102 *base) {
    RadialBurstEmitter1E6B40 *record = (RadialBurstEmitter1E6B40 *)base;
    s16 x, y, z;
    s32 i;
    s32 remaining;
    RadialBurstEmitter1E6B40 *parameters = record;
    f32 *position = (f32 *)record->positionAddress;

    if (position == NULL) {
        x = record->x;
        y = record->y;
        z = record->z;
    } else {
        x = (s32)position[0];
        y = (s32)position[1];
        z = (s32)position[2];
    }
    for (i = 0; i < parameters->burstCount; i++) {
        func_151B9690(record->textureIndex, record->orientation, x, y, z, -80,
            0.0f, 360, record->verticalBase, record->verticalRange,
            record->speedBase, record->speedRange, 15,
            record->packedHigh, record->size, record->view,
            record->owner);
    }
    for (i = 0; i < 4; i++) {
        func_151B9690(record->textureIndex, record->orientation, x, y, z, -80,
            0.0f, 360, record->verticalBase * 3 / 2,
            record->verticalRange * 2, record->speedBase,
            record->speedRange, 15, record->packedHigh,
            record->size, record->view, record->owner);
    }
    remaining = record->remaining;
    remaining = (s32)((u32)remaining - (u32)D_800BE9E4);
    if (remaining < 0) {
        func_1516972C(base);
    } else {
        record->remaining = remaining;
    }
}
