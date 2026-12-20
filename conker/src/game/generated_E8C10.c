#include <ultra64.h>

/* Recovered C for asm/E8C10.s. */

/* The factory consumes all 124 bytes, including the untouched reserved bytes. */
typedef struct {
    f32 field00, field04, field08, field0C;
    f32 rotation[3], scale[3], position[3], velocity[3];
    f32 field40, field44, field48, field4C;
    u32 flags;
    s16 duration;
    u16 resource;
    u8 field58, retained59[3];
    u32 field5C;
    u8 field60, field61, field62, field63, field64, field65, field66, field67, field68;
    s8 field69;
    u8 field6A, retained6B;
    void *owner;
    u8 field70, retained71;
    s16 field72, field74;
    u8 retained76[2];
    u32 field78;
} ActorEmitterDescriptorE8C10;
s32 func_150ADA20(void);
f32 func_150ADA68(void);
f32 func_151423D8(u8);
void *func_15132A4C(void *, s32, s32, s32, u8, s32);
extern f32 D_8009FE94, D_8009FE98, D_8009FE9C, D_8009FEA0, D_8009FEA4;


/* Emit an attached particle using cached actor dimensions and heading. */
/* The known caller ignores the result; retail falls through after the factory. */
s32 func_150BB760(u8 *actor) {
    ActorEmitterDescriptorE8C10 descriptor;
    f32 width;
    f32 height;
    f32 headingSine;
    f32 sample;
    f32 driftX;
    f32 driftZ;
    u8 angle;
    f32 radialSine;
    f32 radialCosine;
    f32 radius;
    f32 offsetX;
    f32 offsetZ;
    u8 spreadAngle;
    f32 spreadSine;
    f32 spreadCosine;
    f32 speed;
    f32 velocityX;
    f32 velocityZ;
    f32 firstSize;

    /* This type read deliberately precedes the retail null check. */
    if (actor[4] != 32) return 1;
    if (actor != 0 && *(s32 *)actor != 0 && *(s32 *)(actor + 0x1D4) != 0) {
        width = *(s16 *)(actor + 0xE4);
        height = *(s16 *)(actor + 0xE6);
        headingSine = func_151423D8((u8)(*(u16 *)(actor + 0x76) >> 8));
        sample = func_151423D8((u8)((*(u16 *)(actor + 0x76) >> 8) + 64));
        driftX = (*(f32 *)(actor + 0x3C) * headingSine) * 0.5f;
        driftZ = (*(f32 *)(actor + 0x3C) * sample) * 0.5f;
        descriptor.resource = 1;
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
        descriptor.field6A = 1;
        descriptor.owner = actor;
        descriptor.scale[0] = 1.0f;
        descriptor.scale[1] = 1.0f;
        descriptor.scale[2] = 1.0f;
        descriptor.field48 = 0.0f;
        descriptor.field4C = -1.0f;
        descriptor.field70 = actor[0x3B];
        descriptor.field72 = 32;
        descriptor.field74 = 7;
        angle = func_150ADA20();
        radialSine = func_151423D8(angle);
        radialCosine = func_151423D8((u8)(angle - 64));
        radius = func_150ADA68() * width;
        offsetX = radialSine * radius;
        offsetZ = -radialCosine * radius;
        angle = func_150ADA20();
        spreadAngle = (*(u16 *)(actor + 0x76) >> 8) - (angle & 63U) - 32U;
        spreadSine = func_151423D8(spreadAngle);
        spreadCosine = func_151423D8((u8)(spreadAngle - 64));
        speed = func_150ADA68() * 5.0f + 3.0f;
        velocityX = spreadCosine * speed;
        velocityZ = spreadSine * speed;
        firstSize = func_150ADA68() * D_8009FE94 + D_8009FE98;
        /* The earlier heading sample is dead; reuse its scalar for the second size. */
        sample = func_150ADA68() * D_8009FE9C + D_8009FEA0;
        descriptor.field08 = firstSize;
        descriptor.field0C = sample;
        descriptor.field00 = (firstSize + sample) * 0.5f;
        descriptor.rotation[0] = func_150ADA68() * 360.0f;
        descriptor.rotation[1] = func_150ADA68() * 360.0f;
        descriptor.rotation[2] = func_150ADA68() * 360.0f;
        descriptor.position[0] = *(f32 *)(actor + 0x14) + offsetX;
        radius = func_150ADA68();
        descriptor.position[1] = (radius * height + *(f32 *)(actor + 0x18)) + 4.0f;
        descriptor.position[2] = *(f32 *)(actor + 0x1C) + offsetZ;
        descriptor.velocity[0] = velocityX + driftX;
        descriptor.velocity[1] = func_150ADA68() * 5.0f + 3.0f;
        descriptor.velocity[2] = velocityZ + driftZ;
        descriptor.field40 = 25.0f - func_150ADA68() * 50.0f;
        descriptor.field44 = 25.0f - func_150ADA68() * 50.0f;
        descriptor.duration = ((u32)func_150ADA20() & 31U) + 60U;
        descriptor.field04 = func_150ADA68() * D_8009FEA4 + 0.25f;
        func_15132A4C(&descriptor, 3, 255, 0, 255, 0);
    }
}

extern f32 D_8009FEA8, D_8009FEAC, D_8009FEB0, D_8009FEB4, D_8009FEB8;
u8 *func_151DA6F8(void *, void *, f32, s16, s32, f32, s32, s32,
                  f32, f32, s32, s32, s32, s16, s16, s32, s32, s32);

typedef struct {
    u8 reserved[128];
    u32 alpha;
    u8 reserved84[4];
    s16 rotation, angle, x, y, z, width, height, ground, kind;
    u8 reserved9A[6];
    u8 mode, flags;
    s8 index;
    u8 reservedA3[9];
} BurstMark;
void func_1516865C(void *, u8, u8, u8, u8);
void *func_15168800(void *, u8, s32);
u16 func_10010F88(s32, u16, s16, u8, s32, s16, s16, s16, s16, s16);

/* Emit a mark, two particle passes and a final pair with inherited motion.
 * The assembly caller ignores v0. Only the type rejection sets it explicitly. */
s32 func_150BBB5C(u8 *actor) {
    ActorEmitterDescriptorE8C10 packet;
    BurstMark mark;
    f32 width, height;
    f32 sizeDraw;
    f32 sample;
    f32 retainedStack;
    f32 trailSize;
    f32 speed;
    f32 driftX, driftZ;
    f32 cosine;
    f32 trailCos;
    f32 headingSin;
    f32 radialX;
    f32 retainedStack2;
    f32 offsetZ, offsetX;
    f32 headingCos;
    f32 radialZ;
    f32 retainedStack3;
    f32 pitchSin;
    f32 baseSize;
    f32 radius;
    f32 endSize;
    f32 position[3], velocity[3];
    f32 horizontal;
    f32 directionCos;
    f32 retainedStack4;
    f32 vertical;
    s16 heading;
    s16 pitch;
    s16 trailAngle;
    s32 remaining;
    s32 trails;
    s32 alpha;
    s8 index;
    s32 durationDraw;
    s32 alphaDraw;
    u8 angle;

    if (actor[4] != 0x20) {
        return 1;
    }
    if ((actor != NULL) && (*(s32 *)actor != 0)) {
        width = (f32) *(s16 *)(actor + 0xE4);
        height = (f32) *(s16 *)(actor + 0xE6);
        remaining = (func_150ADA20() & 3) + 6;
        trails = (func_150ADA20() & 3) + 0xA;
        sample = func_151423D8((s32) *(u16 *)(actor + 0x76) >> 8);
        directionCos = func_151423D8(((s32) *(u16 *)(actor + 0x76) >> 8) + 0x40);
        radius = *(f32 *)(actor + 0x3C);
        driftX = radius * sample * 0.5f;
        driftZ = radius * directionCos * 0.5f;
        if (*(s32 *)(actor + 0x1D4) != 0) {
            alpha = (u8)(255 - ((*(u32 *)(actor + 0x184) >> 5 & 3) << 6));
        } else {
            alpha = 255;
        }

        mark.angle = 0x80;
        mark.rotation = 0;
        mark.x = (s16) (s32) *(f32 *)(actor + 0x14);
        mark.y = (s16) (s32) (*(f32 *)(actor + 0x180) + 60.0f);
        mark.z = (s16) (s32) *(f32 *)(actor + 0x1C);
        mark.width = (s16) (s32) width;
        mark.height = (s16) (s32) height;
        mark.ground = (s16) (s32) *(f32 *)(actor + 0x180);
        mark.index = -1;
        mark.mode = 0x2E;
        mark.kind = 0x34;
        mark.alpha = alpha;
        mark.flags = 0;
        func_1516865C(&mark, 0xFF, 0xFF, 0xFF, 0xFF);
        func_15168800(&mark, 0xFF, 0);

        packet.resource = 1;
        packet.duration = 0x78;
        packet.flags = 0x29E9;
        packet.field58 = 0;
        packet.field5C = 0;
        packet.field60 = 0xFF;
        packet.field61 = 1;
        packet.field62 = 0;
        packet.field63 = 2;
        packet.field64 = 0;
        packet.field65 = 0;
        packet.field66 = 0;
        packet.field67 = 0;
        packet.field68 = 0;
        packet.field6A = 0;
        packet.owner = 0;
        packet.field70 = 0;
        packet.field72 = 0x20;
        packet.field74 = 7;
        packet.field04 = D_8009FEA8;
        packet.scale[0] = 1.0f;
        packet.scale[1] = 1.0f;
        packet.scale[2] = 1.0f;
        packet.field48 = 0.0f;
        packet.field4C = -1.5f;
        if (remaining > 0) {
            baseSize = D_8009FEAC;
            do {
                angle = func_150ADA20();
                sample = func_151423D8(angle);
                cosine = func_151423D8(angle - 0x40);
                radius = func_150ADA68() * width;
                offsetX = sample * radius;
                offsetZ = -cosine * radius;
                angle = func_150ADA20();
                sample = func_151423D8(angle);
                cosine = func_151423D8(angle - 0x40);
                radius = (func_150ADA68() * 4.0f) + 2.0f;
                radialX = cosine * radius;
                radialZ = sample * radius;
                sample = (func_150ADA68() * baseSize) + baseSize;
                sizeDraw = func_150ADA68() * baseSize;
                packet.field08 = sample;
                endSize = sizeDraw + baseSize;
                packet.field0C = endSize;
                packet.field00 = (sample + endSize) * 0.5f;
                packet.rotation[0] = func_150ADA68() * 360.0f;
                packet.rotation[1] = func_150ADA68() * 360.0f;
                packet.rotation[2] = func_150ADA68() * 360.0f;
                packet.position[0] = *(f32 *)(actor + 0x14) + offsetX;
                packet.position[1] = *(f32 *)(actor + 0x18) + (func_150ADA68() * height) + 5.0f;
                packet.position[2] = *(f32 *)(actor + 0x1C) + offsetZ;
                packet.velocity[0] = driftX + radialX;
                vertical = (func_150ADA68() * 7.0f) + 13.0f;
                packet.velocity[1] = vertical;
                packet.velocity[2] = driftZ + radialZ;
                packet.field40 = 25.0f - (func_150ADA68() * 50.0f);
                packet.field44 = 25.0f - (func_150ADA68() * 50.0f);
                func_15132A4C(&packet, 3, 0xFF, 0, 0xFF, 0);
                remaining -= 1;
            } while (remaining > 0);
        }

        if (trails > 0) {
            do {
                radialX = func_150ADA68() * width;
                radialZ = (func_150ADA68() * 7.0f) + 7.0f;
                trailAngle = func_150ADA20() & 0xFF;
                sample = func_151423D8(trailAngle);
                trailCos = func_151423D8(trailAngle - 0x40);
                position[0] = *(f32 *)(actor + 0x14) + (sample * radialX);
                position[1] = *(f32 *)(actor + 0x18) + (func_150ADA68() * height) + 5.0f;
                position[2] = *(f32 *)(actor + 0x1C) - (trailCos * radialX);
                velocity[0] = (trailCos * radialZ) + driftX;
                velocity[1] = (func_150ADA68() * 9.0f) + 15.0f;
                velocity[2] = (sample * radialZ) + driftZ;
                durationDraw = func_150ADA20();
                alphaDraw = func_150ADA20();
                trailSize = func_150ADA68();
                func_151DA6F8(position, velocity, 1.6f,
                              (s16) ((durationDraw & 7) + 0x19), (alphaDraw & 0x7F) + 0x80,
                              (trailSize * D_8009FEB0 * width) + 13.0f, (func_150ADA20() & 3) + 2,
                              0, 1.0f, 1.0f, 1, 1, 0, 0x10, 0xF, 0, 0xFF, 0);
                trails -= 1;
            } while (trails > 0);
        }

        packet.resource = 0;
        packet.duration = (func_150ADA20() & 0xF) + 0x10;
        packet.field04 = D_8009FEB4;
        packet.rotation[0] = *(f32 *)(actor + 0xB8);
        packet.rotation[1] = *(f32 *)(actor + 0x40);
        packet.rotation[2] = *(f32 *)(actor + 0xC4);
        packet.flags = 0x39E8;
        packet.scale[0] = 1.0f;
        packet.scale[1] = 1.0f;
        packet.scale[2] = 1.0f;
        packet.field48 = 0.0f;
        packet.field4C = D_8009FEB8;
        packet.position[0] = *(f32 *)(actor + 0x14);
        packet.position[1] = *(f32 *)(actor + 0x18);
        packet.position[2] = *(f32 *)(actor + 0x1C);
        packet.field00 = *(f32 *)(actor + 0x14C) * 20.0f;
        packet.field08 = 2.0f * *(f32 *)(actor + 0x14C);
        packet.field58 = 0;
        packet.field5C = 0;
        packet.field60 = 0xFF;
        packet.field61 = 1;
        packet.field62 = 0;
        packet.field63 = 0;
        packet.field64 = 0;
        packet.field65 = 0;
        packet.field66 = 0;
        packet.field67 = 0;
        packet.field68 = 0;
        packet.field6A = 0;
        packet.owner = 0;
        packet.field70 = 0;
        packet.field72 = 0x10;
        packet.field74 = 0xF;
        packet.field0C = packet.field08;
        for (index = 0; index < 2; index++) {
            speed = func_150ADA68() * 30.0f * *(f32 *)(actor + 0x150) + 10.0f;
            heading = func_150ADA20() & 0x7F;
            pitch = -0x20 - (func_150ADA20() & 0x1F);
            headingSin = func_151423D8(heading);
            headingCos = func_151423D8(heading - 0x40);
            pitchSin = func_151423D8(pitch);
            directionCos = func_151423D8(pitch - 0x40);
            horizontal = speed * pitchSin;
            packet.velocity[0] = (horizontal * headingCos) + driftX;
            packet.velocity[1] = -speed * directionCos;
            packet.velocity[2] = (horizontal * headingSin) + driftZ;
            packet.field40 = 30.0f - (func_150ADA68() * 60.0f);
            packet.field44 = 30.0f - (func_150ADA68() * 60.0f);
            func_15132A4C(&packet, 3, 0xFF, 0, 0xFF, 0);
        }
        func_10010F88(0xAA, 0x6590, 0, 0, 0,
                      (s32) *(f32 *)(actor + 0x14), (s32) *(f32 *)(actor + 0x18),
                      (s32) *(f32 *)(actor + 0x1C), 0xC8, 0x7D0);
    }
}

extern f32 D_8009FEBC, D_8009FEC0, D_8009FEC4, D_8009FEC8, D_8009FECC, D_8009FED0, D_8009FED4, D_8009FED8, D_8009FEDC, D_8009FEE0;

/* Type 32 must be checked before the active word. The caller ignores v0.
 * A failed factory call stops only the first burst, leaving both later passes active. */
s32 func_150BC488(u8 *actor) {
    f32 width;
    f32 speed, sine;
    s32 count;
    s32 coin;
    ActorEmitterDescriptorE8C10 packet;
    f32 pitchCos;
    f32 sample;
    f32 retainedStack[2];
    f32 offsetX, offsetZ;
    f32 trailSpeed;
    f32 sizeDraw;
    f32 cosine;
    f32 retainedStack2;
    f32 trailSin;
    f32 xComponent;
    f32 trailCos;
    f32 zComponent;
    f32 verticalScale;
    f32 position[3], velocity[3];
    f32 retainedStack3;
    f32 radius;
    f32 radialSpeed;
    f32 endSize;
    f32 widthScale;
    s16 heading;
    s16 pitch;
    s16 trailAngle;
    s32 remaining;
    s32 activeOrCount;
    s8 index;
    s32 durationDraw;
    s32 alphaDraw;
    u8 angle;

    if (actor[4] != 0x20) {
        return 1;
    }
    if ((actor != NULL) && (*(s32 *)actor != 0)) {
        width = (f32) *(s16 *)(actor + 0xE4);
        remaining = (func_150ADA20() & 3) + 6;
        packet.resource = 1;
        packet.flags = 0x29E9;
        packet.field58 = 0;
        packet.field5C = 0;
        packet.field60 = 0xFF;
        packet.field61 = 1;
        packet.field62 = 0;
        packet.field63 = 2;
        packet.field64 = 0;
        packet.field65 = 0;
        packet.field66 = 0;
        packet.field67 = 0;
        packet.field68 = 0;
        packet.field6A = 0;
        packet.owner = 0;
        packet.field70 = 0;
        packet.field72 = 0x20;
        packet.field74 = 7;
        activeOrCount = 1;
        packet.scale[0] = 1.0f;
        packet.scale[1] = 1.0f;
        packet.scale[2] = 1.0f;
        packet.field04 = D_8009FEBC;
        packet.field48 = 0.0f;
        packet.field4C = -1.5f;
        if (remaining != 0) {
            do {
                void *created;
                angle = func_150ADA20();
                sample = func_151423D8(angle);
                cosine = func_151423D8(angle - 0x40);
                radius = func_150ADA68() * width;
                offsetX = sample * radius;
                offsetZ = -cosine * radius;
                angle = func_150ADA20();
                sample = func_151423D8(angle);
                cosine = func_151423D8(angle - 0x40);
                radialSpeed = (func_150ADA68() * 4.0f) + 4.0f;
                xComponent = cosine * radialSpeed;
                zComponent = sample * radialSpeed;
                verticalScale = *(f32 *)(actor + 0x20) * D_8009FEC0;
                sample = (func_150ADA68() * D_8009FEC4) + D_8009FEC8;
                endSize = (func_150ADA68() * D_8009FECC) + D_8009FED0;
                packet.field08 = sample;
                packet.field0C = endSize;
                packet.field00 = (sample + endSize) * 0.5f;
                packet.rotation[0] = func_150ADA68() * 360.0f;
                packet.rotation[1] = func_150ADA68() * 360.0f;
                packet.rotation[2] = func_150ADA68() * 360.0f;
                packet.position[0] = *(f32 *)(actor + 0x14) + offsetX;
                packet.position[1] = *(f32 *)(actor + 0x18);
                packet.position[2] = *(f32 *)(actor + 0x1C) + offsetZ;
                packet.velocity[0] = xComponent;
                packet.velocity[1] = verticalScale;
                packet.velocity[2] = zComponent;
                packet.field40 = 25.0f - (func_150ADA68() * 50.0f);
                packet.field44 = 25.0f - (func_150ADA68() * 50.0f);
                packet.duration = (func_150ADA20() & 0x3F) + 0x64;
                created = func_15132A4C(&packet, 3, 0xFF, 0, 0xFF, 0);
                remaining -= 1;
                if (!created) {
                    activeOrCount = 0;
                }
            } while (remaining && activeOrCount);
        }

        activeOrCount = (func_150ADA20() & 3) + 2;
        if (activeOrCount > 0) {
            widthScale = D_8009FED4;
            verticalScale = D_8009FED8;
            do {
                trailSpeed = (func_150ADA68() * 7.0f) + 7.0f;
                trailAngle = func_150ADA20() & 0xFF;
                trailSin = func_151423D8(trailAngle);
                trailCos = func_151423D8(trailAngle - 0x40);
                position[0] = *(f32 *)(actor + 0x14);
                position[1] = *(f32 *)(actor + 0x18) + (func_150ADA68() * 5.0f);
                position[2] = *(f32 *)(actor + 0x1C);
                velocity[0] = trailCos * trailSpeed;
                velocity[1] = 0.0f;
                velocity[2] = trailSin * trailSpeed;
                durationDraw = func_150ADA20();
                alphaDraw = func_150ADA20();
                sizeDraw = func_150ADA68();
                func_151DA6F8(position, velocity, verticalScale,
                              (s16) ((durationDraw & 7) + 0x19), (alphaDraw & 0x7F) + 0x80,
                              (sizeDraw * widthScale * width) + 5.0f, (func_150ADA20() & 1) + 2,
                              0, 1.0f, 1.0f, 1, 1, 0, 0x10, 0xF, 0, 0xFF, 0);
                activeOrCount -= 1;
            } while (activeOrCount != 0);
        }

        coin = func_150ADA20();
        count = (func_150ADA20() & 1) + (coin & 1);
        if (count != 0) {
            packet.resource = 0;
            packet.duration = (func_150ADA20() & 0xF) + 0x10;
            packet.field04 = D_8009FEDC;
            packet.rotation[0] = *(f32 *)(actor + 0xB8);
            packet.rotation[1] = *(f32 *)(actor + 0x40);
            packet.rotation[2] = *(f32 *)(actor + 0xC4);
            packet.scale[0] = 1.0f;
            packet.scale[1] = 1.0f;
            packet.scale[2] = 1.0f;
            packet.field48 = 0.0f;
            packet.field4C = D_8009FEE0;
            packet.flags = 0x39E8;
            packet.position[0] = *(f32 *)(actor + 0x14);
            packet.position[1] = *(f32 *)(actor + 0x18);
            packet.position[2] = *(f32 *)(actor + 0x1C);
            packet.field00 = *(f32 *)(actor + 0x14C) * 20.0f;
            packet.field08 = 2.0f * *(f32 *)(actor + 0x14C);
            packet.field58 = 0;
            packet.field5C = 0;
            packet.field60 = 0xFF;
            packet.field61 = 1;
            packet.field62 = 0;
            packet.field63 = 0;
            packet.field64 = 0;
            packet.field65 = 0;
            packet.field66 = 0;
            packet.field67 = 0;
            packet.field68 = 0;
            packet.field6A = 0;
            packet.owner = 0;
            packet.field70 = 0;
            packet.field72 = 0x10;
            packet.field74 = 0xF;
            packet.field0C = packet.field08;
            for (index = 0; index < count; index++) {
                speed = (func_150ADA68() * 5.0f) + 8.0f;
                heading = func_150ADA20() & 0x7F;
                pitch = 0x20 - ((u32)func_150ADA20() & 0x3F);
                sine = func_151423D8(heading);
                xComponent = func_151423D8(heading - 0x40);
                zComponent = func_151423D8(pitch);
                pitchCos = func_151423D8(pitch - 0x40);
                radius = speed * zComponent;
                packet.velocity[0] = radius * xComponent;
                packet.velocity[1] = -speed * pitchCos;
                packet.velocity[2] = radius * sine;
                packet.field40 = 30.0f - (func_150ADA68() * 60.0f);
                packet.field44 = 30.0f - (func_150ADA68() * 60.0f);
                func_15132A4C(&packet, 3, 0xFF, 0, 0xFF, 0);
            }
        }
    }
}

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

typedef struct {
    u8 reserved[0x10];
    f32 extent;
    f32 damping;
    u8 reserved18[0x24];
    f32 height;
    f32 reserved40;
    f32 velocity[3];
    f32 rotationVelocity[3];
    f32 reserved5C;
    u32 flags;
} ReboundRecordE8C10;
extern f32 D_8009FEF8;

/* Set the ground height, then stop or reflect and damp the record's motion. */
s32 func_150BCFB8(ReboundRecordE8C10 *record, f32 x, f32 y, f32 z,
                 f32 groundHeight, f32 *normal) {
    record->height = record->extent * D_8009FEF8 + groundHeight;
    if (record->velocity[1] > -2.0f) {
        record->velocity[0] = 0.0f;
        record->flags &= 0xFFFFFF90U;
        record->velocity[1] = 0.0f;
        record->velocity[2] = 0.0f;
    } else {
        f32 damping = record->damping;
        record->velocity[0] *= damping;
        record->velocity[1] = -record->velocity[1] * damping;
        record->velocity[2] *= damping;
        record->rotationVelocity[0] *= damping;
        record->rotationVelocity[1] *= damping;
        record->rotationVelocity[2] *= damping;
    }
    return 1;
}

typedef struct { s16 x, y, z; u8 pad[46]; } EffectSource;
typedef union { u16 pair; u8 index[2]; } EffectSourcePair;
typedef struct { f32 x, y, z; } EffectVector;
typedef struct {
    u32 flags, field04;
    s16 kind, duration;
    u32 field0C, field10;
    u8 color[8], field1C, field1D;
    s16 field1E, field20, lifetime;
    f32 scale, width, height;
    EffectVector position, rotation, velocity;
    f32 drift;
    u32 mode, field5C;
    u8 field60, field61, field62;
    s8 field63, field64;
    u8 field65, field66, pad67;
    s16 field68;
    u8 pad6A[2];
    f32 field6C;
} SecondaryEmitter;
extern EffectSourcePair D_8009FE90;
extern EffectSource *D_800D3098;
extern EffectVector D_800A5480;
void func_1514470C(EffectSource *, void *);
void func_15143794(s16, s16, f32, void *);
void *func_1513264C(void *, s32, s32, void *, s32, u8, s32);
u8 *func_15130280(void *, u8, void *, s32, u8, s32);
void *memcpy(void *, const void *, size_t);
void func_151D5334(EffectVector *, f32, f32, f32, s32, u8, s32);
void func_151D5404(EffectVector *, f32, f32, f32, s32, s32, u8, s32);

/* Scatter two batches across the source pair, then emit both point effects at the first source. */
/* Command 51 emits two independent bursts from the same pair of sources.
 * Read source zero again after the first closing effect. */
void func_150BD070(u8 slot, s32 context) {
    EffectSource *sources[2];
    EffectSourcePair pair = D_8009FE90;
    u32 heading;
    ActorEmitterDescriptorE8C10 a;
    u8 *child;
    SecondaryEmitter b;
    f32 extra;
    u32 pitch;
    EffectVector first, second;

    sources[0] = &D_800D3098[pair.index[0]];
    sources[1] = &D_800D3098[pair.index[1]];
    {
        s16 remaining = (u32)func_150ADA20() % 9 + 13;
        a.field00 = 1.0f;
        a.field04 = 1.0f;
        a.scale[0] = 1.0f;
        a.scale[1] = 1.0f;
        a.scale[2] = 1.0f;
        a.field44 = 0.0f;
        a.flags = 0x12DE8;
        a.resource = 1;
        a.field58 = 0;
        a.field5C = 0;
        a.field60 = 255;
        a.field61 = 8;
        a.field62 = 0;
        a.field63 = 0;
        a.field64 = 0;
        a.field65 = 0;
        a.field66 = 0;
        a.field67 = 0;
        a.field68 = 2;
        a.field69 = -1;
        a.field6A = 2;
        a.owner = NULL;
        a.field70 = 0;
        a.field72 = 12;
        a.field74 = 21;
        a.field78 = 0;
        if (remaining > 0) do {
            a.duration = (u32)func_150ADA20() % 26 + 40;
            a.field08 = a.field0C = func_150ADA68() * 0.24700000882148743f + 0.203000009059906f;
            a.rotation[0] = func_150ADA68() * 360.0f;
            a.rotation[1] = func_150ADA68() * 360.0f;
            a.rotation[2] = func_150ADA68() * 360.0f;
            a.field40 = func_150ADA68() * 45.46600341796875f + -22.733001708984375f;
            a.field48 = func_150ADA68() * 45.46600341796875f + -22.733001708984375f;
            func_1514470C(sources[func_150ADA20() & 1], a.position);
            heading = func_150ADA20();
            pitch = func_150ADA20();
            func_15143794(heading % 31 - 84, pitch % 26 - 45,
                          func_150ADA68() * 21.80000114440918f + 30.200000762939453f, a.velocity);
            a.field4C = func_150ADA68() * 1.1290000677108765f + -1.909000039100647f;
            func_1513264C(&a, 3, 255, NULL, 0, slot, context);
        } while (--remaining > 0);
    }
    {
        s16 remaining = (u32)func_150ADA20() % 9 + 17;
        b.flags = 0x200005;
        b.field04 = 0;
        b.kind = 0x5103;
        b.field0C = 0;
        b.field10 = 0;
        b.color[0] = 212;
        b.color[1] = 170;
        b.color[2] = 8;
        b.color[3] = 255;
        b.color[4] = 21;
        b.color[5] = 4;
        b.color[6] = 0;
        b.field1C = 255;
        b.field1D = 108;
        b.field1E = 35;
        b.field20 = 7;
        b.scale = 1.0125370025634766f;
        b.rotation = D_800A5480;
        heading = (func_150ADA20() & 1) ? 64 : 0;
        pitch = (func_150ADA20() & 1) ? 128 : 0;
        b.mode = pitch | 7 | heading | 0xCE00 | 0x20000 | 0x800000;
        b.field5C = 0;
        b.field60 = 8;
        b.field61 = 6;
        b.field62 = 16;
        b.field63 = -1;
        b.field64 = -1;
        b.field65 = 0;
        b.field66 = 255;
        b.field68 = 0;
        b.field6C = 0.0f;
        extra = 0.917015016078949f;
        if (remaining > 0) do {
            b.lifetime = b.duration = (u32)func_150ADA20() % 31 + 30;
            b.color[7] = (u32)func_150ADA20() % 101 + 155;
            b.width = b.height = func_150ADA68() * 755.0f + 1262.0f;
            func_1514470C(sources[func_150ADA20() & 1], &b.position);
            heading = func_150ADA20();
            pitch = func_150ADA20();
            func_15143794(heading % 41 - 89, pitch % 51 - 64,
                          func_150ADA68() * 45.60000228881836f + 18.80000114440918f, &b.velocity);
            b.drift = func_150ADA68() * 0.5590000152587891f + -0.7770000100135803f;
            child = func_15130280(&b, 1, NULL, 4, slot, context);
            if (child) memcpy(child + 168, &extra, sizeof(extra));
        } while (--remaining > 0);
    }
    first.x = sources[0]->x;
    first.y = sources[0]->y;
    first.z = sources[0]->z;
    func_151D5334(&first, 0.0f, 1000.0f, 0.001f, 5, slot, context);
    second.x = sources[0]->x;
    second.y = sources[0]->y;
    second.z = sources[0]->z;
    func_151D5404(&second, 506.0f, 1013.0f, 0.0009871668880805373f, 15, 20, slot, context);
}

typedef struct { f32 axis[3]; } EdgeEffectPoint150BD740;
extern EdgeEffectPoint150BD740 D_8009FF40[4], D_8009FF70[4], D_8009FFA0[4];
void func_15143134(f32 *, f32 *, u8 *);
void func_1514C470(f32, f32, f32, f32, f32, f32, f32, s32, s32, f32, void *, u8);

/* Transform three four-point sets, then sample their last two edges. */
/* Retail homes the third incoming word but does not use its value. */
void func_150BD740(u8 *actor, u8 flags, s32 unusedMode) {
    EdgeEffectPoint150BD740 first[4];
    EdgeEffectPoint150BD740 second[4];
    EdgeEffectPoint150BD740 third[4];
    EdgeEffectPoint150BD740 secondDirection;
    EdgeEffectPoint150BD740 firstDirection;
    const EdgeEffectPoint150BD740 *firstInput;
    EdgeEffectPoint150BD740 *firstOutput;
    const EdgeEffectPoint150BD740 *secondInput;
    EdgeEffectPoint150BD740 *secondOutput;
    const EdgeEffectPoint150BD740 *thirdInput;
    EdgeEffectPoint150BD740 *thirdOutput;
    EdgeEffectPoint150BD740 *limit;
    f32 sampleCount;

    if (actor != NULL && *(u8 **)(actor + 0x1D4) != NULL) {
        firstInput = D_8009FF40;
        firstOutput = first;
        secondInput = D_8009FF70;
        secondOutput = second;
        thirdInput = D_8009FFA0;
        thirdOutput = third;
        limit = third + 4;
        do {
            func_15143134((f32 *)firstInput->axis, firstOutput->axis,
                         *(u8 **)(actor + 0x1D4));
            func_15143134((f32 *)secondInput->axis, secondOutput->axis,
                         *(u8 **)(actor + 0x1D4));
            func_15143134((f32 *)thirdInput->axis, thirdOutput->axis,
                         *(u8 **)(actor + 0x1D4));
            thirdOutput++;
            firstInput++;
            firstOutput++;
            secondInput++;
            secondOutput++;
            thirdInput++;
        } while (thirdOutput != limit);
        firstDirection.axis[0] = third[2].axis[0] - second[2].axis[0];
        firstDirection.axis[1] = third[2].axis[1] - second[2].axis[1];
        firstDirection.axis[2] = third[2].axis[2] - second[2].axis[2];
        sampleCount = func_150ADA68() * 6.0f + 14.0f;
        func_1514C470(first[2].axis[0], first[2].axis[1], first[2].axis[2],
                      first[3].axis[0], first[3].axis[1], first[3].axis[2],
                      sampleCount, 13, 0, 0.0f, &firstDirection, flags);
        secondDirection.axis[0] = third[3].axis[0] - second[3].axis[0];
        secondDirection.axis[1] = third[3].axis[1] - second[3].axis[1];
        secondDirection.axis[2] = third[3].axis[2] - second[3].axis[2];
        sampleCount = func_150ADA68() * 6.0f + 14.0f;
        func_1514C470(first[3].axis[0], first[3].axis[1], first[3].axis[2],
                      first[0].axis[0], first[0].axis[1], first[0].axis[2],
                      sampleCount, 13, 0, 0.0f, &secondDirection, flags);
    }
}

#include "structs.h"

typedef struct {
    vertex position;
    s16 lifetime,field0E;
    s32 active;
    u8 reserved14,count,reserved16[6];
} RadialRequest150BD954;
typedef struct {
    f32 field00;
    vertex velocity;
    f32 field10,field14;
    u8 field18,kind,alpha,field1B;
    u8 reserved1C[4];
} RadialPayload150BD954;
typedef struct {
    s32 field00,field04,field08,field0C,field10,field14,field18;
    u8 field1C,field1D,reserved1E[2];
} RadialRender150BD954;
f32 func_150ADA68(void);
void *func_15147DA0(void *,void *,s32,s32,s32,s32,s32,s32,s32,s32,s32,void *,s32,u8,s32);
extern f32 D_8009FFD0,D_8009FFD4,D_8009FFD8,D_8009FFDC;
extern f32 D_8009FFE0,D_8009FFE4;

/* Emit a randomized effect along the supplied direction vector. */
s32 func_150BD954(s32 source,s16 index,f32 x,f32 y,f32 z,
    f32 originX,f32 originY,f32 originZ,s16 angle,u8 start,f32 radius,
    s32 style,f32 extra,vertex *direction,u8 slot) {
    f32 sample;
    RadialRequest150BD954 request;
    RadialPayload150BD954 payload;
    f32 speed;
    RadialRender150BD954 render;
    render.field00 = 0;
    render.field04 = 1;
    render.field08 = 0x160600;
    render.field0C = 3;
    render.field10 = 16;
    render.field14 = 128;
    render.field18 = 32;
    render.field1C = 0;
    render.field1D = 9;
    request.active = 1;
    request.field0E = 1;
    request.position.x = x;
    request.position.y = y;
    payload.field14 = y;
    payload.kind = 9;
    payload.alpha = 255;
    payload.field18 = 8;
    request.position.z = z;
    sample = func_150ADA68();
    speed = (sample * 127.0f + 85.0f) * D_8009FFD0;
    payload.velocity.x = direction->x * speed;
    payload.velocity.y = direction->y * speed;
    payload.velocity.z = direction->z * speed;
    payload.field1B = (u32)func_150ADA20() % 86U + 180;
    request.count = ((u32)func_150ADA20() & 3U) + 3;
    request.lifetime = (u32)func_150ADA20() % 31U + 39;
    payload.field00 = (func_150ADA68() * D_8009FFD4 + D_8009FFD8) * D_8009FFDC;
    payload.field10 = (func_150ADA68() * 356.0f + D_8009FFE0) * D_8009FFE4;
    func_15147DA0(&request,&payload,0,1,11,0,0,0,0,0,0,&render,0,slot,1);
    return 1;
}


// Matched with guarded scalar-temporary register normalization.
s32 func_150BDB3C(u8 *arg0) {
    u8 *temp_v0 = *(u8 **) (arg0 + 0x98);
    s32 temp_v1 = *(s16 *) (arg0 + 0x1C);
    {
        s32 shifted = temp_v1 << 3;

        if (shifted < *(temp_v0 + 0x1B)) {
            *(temp_v0 + 0x1B) = shifted;
        }
    }
    return 1;
}
