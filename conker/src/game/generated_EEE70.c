#include <ultra64.h>
#include "effect_descriptor_1518ca80.h"

/* Non-matching placeholders for the text-only asm slice asm/EEE70.s. */

s32 func_150C19C0(void *arg0, u8 *arg1, u8 arg2) {
    s32 command;

    switch (arg2) {
        case 1:
            command = 0x18;
            break;
        case 2:
            command = 0x15;
            break;
    }
    func_15142314(*(s32 *) (arg1 + 0x1D4), command, arg0);
    return 1;
}

s32 func_150C1A2C(s32 arg0, s32 arg1) {
    return 7;
}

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
    u8 retained69, field6A, retained6B;
    void *owner;
    u8 field70, retained71;
    s16 field72, field74;
    u8 retained76[6];
} StepParticle150C1A40;
s32 func_150ADA20(void);
f32 func_150ADA68(void);
f32 func_151423D8(u8);
void *func_15132A4C(void *, s32, s32, s32, u8, s32);
void func_1514C2F0(f32, f32, f32, f32, u8, s8, s16, u8, s32, f32, s32, u8);
void func_15165F80(s32, s32, s32, s32, s32, s32, s32, u8, s32);

/* Effect slot 7. The dispatcher passes side 1 or 2 for the attachment lookup.
 * Keep the height truncation before the two-unit offset for the second ring. */
void func_150C1A40(u8 *actor, s32 side, s32 unused) {
    /* The attachment helper writes XYZ. The scatter uses X and Z with ground height. */
    union {
        struct { f32 x, y, z; } axis;
        f32 values[3];
    } position;
    f32 scale;
    StepParticle150C1A40 d;
    u8 angle;
    u8 theta;
    u32 count;
    f32 speed, x, z;
    f32 size;
    f32 radius;
    u8 *child;

    if (*(u8 **)(actor + 0x1D4)) {
        scale = (*(f32 *)(actor + 0x150) + *(f32 *)(actor + 0x14C)) * 0.5f;
        func_150C19C0(position.values, actor, side);
        angle = (*(u16 *)(actor + 0x76) >> 8) + 64;
        radius = scale * 70.0f;
        func_1514C2F0(position.axis.x, *(f32 *)(actor + 0x180), position.axis.z, radius,
                      angle, side == 1 ? 16 : -16, 8, 0, 0, radius * 4.04f, 0, 255);
        func_15165F80(-1, (s32)position.axis.x, (s32)(*(f32 *)(actor + 0x180)) + 2.0f,
                      (s32)position.axis.z, 8, 21, 0, 255, 0);
        d.resource = 5;
        d.flags = 0x29E9;
        d.field58 = 0;
        d.field5C = 0;
        d.field60 = 255;
        d.field61 = 1;
        d.field62 = 0;
        d.field63 = 0;
        d.field64 = 0;
        d.field65 = 0;
        d.field66 = 0;
        d.field67 = 0;
        d.field68 = 0;
        d.field6A = 1;
        d.owner = actor;
        d.scale[0] = 1.0f;
        d.scale[1] = 1.0f;
        d.scale[2] = 1.0f;
        d.field04 = 0.4f;
        d.field48 = 0.0f;
        d.field4C = -0.9f;
        d.field70 = actor[0x3B];
        d.field72 = 16;
        d.field74 = 15;
        count = (func_150ADA20() & 7) + 5;
        while (count--) {
            theta = func_150ADA20() % 256U;
            speed = (func_150ADA68() * 0.9f + 0.1f) * 9.0f * scale;
            x = func_151423D8((u8)(theta - 64));
            z = func_151423D8(theta);
            d.duration = (func_150ADA20() & 15) + 30;
            d.position[0] = radius * x + position.axis.x;
            d.position[1] = *(f32 *)(actor + 0x180) + 2.0f;
            d.position[2] = radius * z + position.axis.z;
            d.velocity[0] = speed * x;
            d.velocity[1] = speed + speed;
            d.velocity[2] = speed * z;
            size = (func_150ADA68() * 0.9f + 0.1f) * scale * 1.5f;
            d.field08 = size;
            d.field0C = size;
            d.field00 = size;
            d.rotation[0] = func_150ADA68() * 360.0f;
            d.rotation[1] = func_150ADA68() * 360.0f;
            d.rotation[2] = func_150ADA68() * 360.0f;
            d.field40 = 25.0f - func_150ADA68() * 50.0f;
            d.field44 = 25.0f - func_150ADA68() * 50.0f;
            child = func_15132A4C(&d, 3, 255, 4, 255, 0);
            if (child) *(f32 *)(child + 0x170) = *(f32 *)(actor + 0x180);
        }
    }
}

typedef EffectDescriptor1518CA80 EffectDescriptor150C1E34;
extern f64 D_800A0228;
void func_151429E0(u8, u8 *, u8 *, u8 *);

s32 func_150C1E34(s32 type, s32 index, f32 x, f32 y, f32 z,
                  f32 previousX, f32 previousY, f32 previousZ,
                  s32 angle, s32 originalAngle, f32 radius,
                  s32 unused, f32 scale, s32 extra, s32 flags) {
    EffectDescriptor150C1E34 descriptor;
    descriptor.position.x = x;
    descriptor.position.y = y;
    descriptor.position.z = z;
    descriptor.value16 = (s16)(s32)scale;
    descriptor.value18 = (s16)(s32)scale;
    descriptor.value1A = (s16)(s32)(scale * D_800A0228);
    descriptor.value1C = (s16)(s32)(scale * D_800A0228);
    descriptor.value1E = (s16)(s32)((x - previousX) * 10.0f);
    descriptor.value20 = (s16)(s32)((z - previousZ) * 10.0f);
    descriptor.value22 = 150;
    descriptor.value24 = 20;
    descriptor.value26 = 600;
    func_151429E0(0, &descriptor.firstRGB[0], &descriptor.firstRGB[1], &descriptor.firstRGB[2]);
    func_151429E0(0, &descriptor.secondRGB[0], &descriptor.secondRGB[1], &descriptor.secondRGB[2]);
    descriptor.alpha = 255;
    descriptor.value2F = 255;
    descriptor.value30 = (func_150ADA20() & 15) + 12;
    descriptor.flags = 1;
    func_1518CA80(&descriptor, 1);
    return 1;
}
