#include <ultra64.h>
#include "effect_descriptor_1518ca80.h"
void *func_15132A4C(void *, s32, s32, s32, u8, s32);
typedef struct { f32 x, y, z; } BurstVector3;
typedef struct {
    f32 field00, field04, field08, field0C;
    BurstVector3 rotation, scale, position, velocity, angularVelocity;
    f32 field4C;
    u32 flags;
    s16 duration;
    u16 resource;
    u8 field58, retained59[3];
    void *spatialLeaf;
    u8 field60, field61, field62, field63, field64, field65, field66, field67, field68;
    u8 retained69, field6A, retained6B;
    u32 field6C;
    u8 field70, retained71;
    s16 field72, field74;
    u8 retained76[6];
} BurstDescriptor124;

s32 func_150ADA20(void);
f32 func_150ADA68(void);
f32 func_151423D8(u8);

void func_151429E0(u8, u8 *, u8 *, u8 *);

/* Scatter model fragments, then submit one effect at the original position. */
void func_1518B6B0(f32 x, f32 y, f32 z, u8 slot, s32 context) {
    BurstDescriptor124 p;
    s32 count;
    EffectDescriptor1518CA80 descriptor;
    u8 angle, pitch;
    f32 speed, dx, dz, rise, horizontal, size, radius;

    p.resource = 4;
    p.scale.z = p.scale.y = p.scale.x = 1.0f;
    p.flags = 0x29E8;
    p.field58 = 0;
    p.spatialLeaf = 0;
    p.field60 = 255;
    p.field61 = 1;
    p.field62 = 0;
    p.field63 = 0;
    p.field64 = 0;
    p.field65 = 0;
    p.field66 = 0;
    p.field67 = 0;
    p.field68 = 0;
    p.field6A = 2;
    p.field6C = 0;
    p.field70 = 0;
    p.field72 = 0x4000;
    p.field74 = 0;
    p.field04 = 0.4f;
    p.angularVelocity.z = 0.0f;
    p.field4C = -1.3f;

    count = (func_150ADA20() & 7) + 3;
    while (count > 0) {
        size = func_150ADA68() * 0.7f + 0.3f;
        angle = func_150ADA20() & 255;
        pitch = -16 - (func_150ADA20() & 31);
        speed = func_150ADA68() * 10.0f + 5.0f;
        dx = func_151423D8(angle - 64);
        dz = func_151423D8(angle);
        rise = func_151423D8(pitch - 64);
        horizontal = func_151423D8(pitch);
        radius = func_150ADA68() * 20.0f;
        p.position.x = radius * dx + x;
        p.position.y = y;
        p.position.z = radius * dz + z;
        p.velocity.x = speed * horizontal * dx;
        p.velocity.y = -speed * rise;
        p.velocity.z = speed * horizontal * dz;
        p.duration = (func_150ADA20() & 31) + 20;
        p.field0C = p.field08 = p.field00 = size;
        p.rotation.x = func_150ADA68() * 360.0f;
        p.rotation.y = func_150ADA68() * 360.0f;
        p.rotation.z = func_150ADA68() * 360.0f;
        p.angularVelocity.x = 25.0f - func_150ADA68() * 50.0f;
        p.angularVelocity.y = 25.0f - func_150ADA68() * 50.0f;
        func_15132A4C(&p, 3, 255, 0, slot, context);
        count--;
    }
    descriptor.position.x = x;
    descriptor.position.y = y;
    descriptor.position.z = z;
    descriptor.value16 = 500;
    descriptor.value18 = 500;
    descriptor.value1A = (func_150ADA20() & 15) + 50;
    descriptor.value1C = (func_150ADA20() & 15) + 50;
    descriptor.value1E = 0;
    descriptor.value20 = 0;
    descriptor.value22 = (u32)func_150ADA20() % 201 + 300;
    descriptor.value24 = 0;
    descriptor.value26 = 600;
    func_151429E0(1, &descriptor.firstRGB[0], &descriptor.firstRGB[1], &descriptor.firstRGB[2]);
    func_151429E0(1, &descriptor.secondRGB[0], &descriptor.secondRGB[1], &descriptor.secondRGB[2]);
    descriptor.alpha = 255;
    descriptor.value2F = 255;
    descriptor.value30 = 10;
    descriptor.flags = 0;
    func_1518CA80(&descriptor, 1);
}
