#include "game/actor_emitter.h"

/* Try one particle on either side of a type-32 actor. The caller ignores v0. */
s32 func_150BCBBC(u8 *actor) {
    f32 width, height;
    s32 remaining;
    s32 active;
    ActorEmitterDescriptorE8C10 descriptor;
    f32 speed;
    u8 angle;
    f32 sine;
    f32 cosine;
    f32 offsetX, offsetZ;
    f32 radius, spreadSine, spreadCosine;
    f32 firstSize, secondSize;
    f32 velocityX, velocityZ;

    /* Retail reads the type before checking the actor pointer. */
    if (actor[4] != 32) return 1;
    if (actor && *(s32 *)actor) {
        width = *(s16 *)(actor + 0xE4);
        height = *(s16 *)(actor + 0xE6);
        remaining = func_150ADA20() & 1;
        descriptor.resource = 1;
        descriptor.duration = 150;
        descriptor.flags = 0x29E9;
        descriptor.field58 = 0;
        descriptor.field5C = 0;
        descriptor.field60 = 255;
        descriptor.field61 = 1;
        descriptor.field62 = 0;
        descriptor.field63 = 2;
        descriptor.field64 = 0;
        descriptor.field65 = 0;
        descriptor.field66 = 0;
        descriptor.field67 = 0;
        descriptor.field68 = 0;
        descriptor.field6A = 0;
        descriptor.owner = NULL;
        descriptor.field70 = 0;
        descriptor.field72 = 32;
        descriptor.field74 = 7;
        descriptor.scale[0] = 1.0f;
        descriptor.scale[1] = 1.0f;
        descriptor.scale[2] = 1.0f;
        descriptor.field04 = 0.3f;
        descriptor.field48 = 0.0f;
        descriptor.field4C = -1.0f;
        active = 1;
        while (remaining && active) {
            angle = func_150ADA20();
            sine = func_151423D8(angle);
            cosine = func_151423D8((u8)(angle - 64));
            radius = func_150ADA68() * width;
            offsetX = sine * radius;
            offsetZ = -cosine * radius;
            firstSize = func_150ADA68() * 0.03f + 0.01f;
            secondSize = func_150ADA68() * 0.03f + 0.01f;
            if (func_150ADA20() & 1) {
                angle = (*(u16 *)(actor + 0x76) >> 8) + (8 - (func_150ADA20() & 15U));
            } else {
                angle = (*(u16 *)(actor + 0x76) >> 8) + (8 - (func_150ADA20() & 15U)) - 128;
            }
            spreadSine = func_151423D8(angle);
            spreadCosine = func_151423D8((u8)(angle - 64));
            speed = func_150ADA68() * 5.0f + 3.0f;
            velocityX = spreadCosine * speed;
            velocityZ = spreadSine * speed;
            descriptor.field08 = firstSize;
            descriptor.field0C = secondSize;
            descriptor.field00 = (firstSize + secondSize) * 0.5f;
            descriptor.rotation[0] = func_150ADA68() * 360.0f;
            descriptor.rotation[1] = func_150ADA68() * 360.0f;
            descriptor.rotation[2] = func_150ADA68() * 360.0f;
            descriptor.position[0] = *(f32 *)(actor + 0x14) + offsetX;
            descriptor.position[1] = *(f32 *)(actor + 0x18) + func_150ADA68() * height + 4.0f;
            descriptor.position[2] = *(f32 *)(actor + 0x1C) + offsetZ;
            descriptor.velocity[0] = velocityX;
            descriptor.velocity[1] = func_150ADA68() * 5.0f + 3.0f;
            descriptor.velocity[2] = velocityZ;
            descriptor.field40 = 25.0f - func_150ADA68() * 50.0f;
            descriptor.field44 = 25.0f - func_150ADA68() * 50.0f;
            if (!func_15132A4C(&descriptor, 3, 255, 0, 255, 0)) active = 0;
            remaining--;
        }
    }
}
