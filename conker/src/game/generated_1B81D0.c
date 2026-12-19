#include <ultra64.h>
void func_1518B2A8(f32 *, f32, f32, s32, u16, s32, u8);

typedef struct {
    u8 pad0[0x3C];
    f32 unk3C;
    u8 pad40[0x24];
    s16 unk64;
    u8 pad66[0xA];
    s8 unk70;
    u8 pad71[0xFF];
    f32 unk170;
} Func1518B1D8Object;

/* The opening routine in asm/1B81D0.s remains a placeholder. */

s32 func_1518AD20() {
    return 0;
}

s32 func_1518B1AC(u8 *arg0) {
    if (*(f32 *) (arg0 + 0x3C) < *(f32 *) (arg0 + 0x170)) {
        return 0;
    }
    return 1;
}

s32 func_1518B1D8(Func1518B1D8Object *arg0) {
    f32 delta = arg0->unk3C - arg0->unk170;
    s32 candidate;
    s32 delta_half;
    s32 selected;

    if (delta < 0.0f) {
        return 0;
    }

    candidate = arg0->unk64 << 2;
    if (candidate >= 0x100) {
        candidate = 0xFF;
    }

    delta_half = (s32) delta >> 1;
    selected = candidate;
    if (delta_half >= 0x100) {
        delta_half = 0xFF;
    }
    if (delta_half < candidate) {
        selected = delta_half;
    }

    if (selected < 0) {
        return 0;
    }
    arg0->unk70 = selected;
    return 1;
}

void func_1518B264(f32 *origin, f32 radius, f32 size, s32 count, u8 slot) {
    func_1518B2A8(origin, radius, size, count, 4, 0xFF, slot);
}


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

typedef struct {
    f32 height;
    s16 vertices[9], pad16;
    u32 metadata;
    u8 flags, state;
    u16 pad1E;
    s32 value;
} BurstHeight;
s32 func_15046C80(f32 *, u16, f32, BurstHeight *);

/* Scatter effects around the origin. Secondary effects share the sampled floor height. */
void func_1518B2A8(f32 *origin, f32 radius, f32 size, s32 count, u16 resource, s32 unused, u8 slot) {
    BurstDescriptor124 p;
    BurstHeight floor;
    Func1518B1D8Object *effect;
    s32 remaining;
    u8 angle;
    f32 heightOffset;
    f32 distance;
    f32 x, y, z;

    if (origin == NULL) return;
    floor.height = 99999.9f;
    floor.metadata = 0;
    floor.flags = 0;
    floor.state = 0;
    floor.value = 0;
    p.resource = resource;
    p.duration = 300;
    p.flags = 0x9E8;
    p.field58 = 0;
    p.spatialLeaf = NULL;
    p.field60 = 255;
    p.field61 = 1;
    p.field63 = 0;
    p.field64 = 0;
    p.field65 = 0;
    p.field66 = 0;
    p.field67 = 0;
    p.field68 = 0;
    p.field6A = 2;
    p.field6C = 0;
    p.field70 = 0;
    p.field72 = 1;
    p.field74 = 255;
    p.scale.z = p.scale.y = p.scale.x = 1.0f;
    p.angularVelocity.z = 0.0f;
    p.velocity.z = p.velocity.y = p.velocity.x = 0.0f;
    p.field04 = 0.4f;
    p.field4C = -1.3f;

    while (count > 0) {
        angle = func_150ADA20() & 255;
        distance = func_150ADA68() * radius;
        p.field0C = p.field08 = p.field00 = size;
        p.rotation.x = func_150ADA68() * 360.0f;
        p.rotation.y = func_150ADA68() * 360.0f;
        p.rotation.z = func_150ADA68() * 360.0f;
        p.position.x = origin[0] + func_151423D8(angle) * distance;
        p.position.y = origin[1] + radius - func_150ADA68() * 2.0f * radius;
        p.position.z = origin[2] - func_151423D8(angle - 64) * distance;
        p.angularVelocity.x = 25.0f - func_150ADA68() * 50.0f;
        p.angularVelocity.y = 25.0f - func_150ADA68() * 50.0f;
        if (func_15046C80(&p.position.x, 0, -10000.0f, &floor)) {
            p.field62 = 2;
            heightOffset = size * 16.0f;
            effect = func_15132A4C(&p, 3, 255, 4, slot, 0);
            if (effect) effect->unk170 = floor.height;
            remaining = (func_150ADA20() & 3) + 1;
            x = p.position.x;
            y = heightOffset + p.position.y;
            z = p.position.z;
            while (remaining > 0) {
                angle = func_150ADA20() & 255;
                distance = func_150ADA68() * size * 16.0f;
                p.field08 = p.field0C = p.field00 = func_150ADA68() * 0.3f + 0.1f;
                p.rotation.x = func_150ADA68() * 360.0f;
                p.rotation.y = func_150ADA68() * 360.0f;
                p.rotation.z = func_150ADA68() * 360.0f;
                p.position.x = func_151423D8(angle) * distance + x;
                p.position.y = func_150ADA68() * 25.0f + y;
                p.position.z = z - func_151423D8(angle - 64) * distance;
                p.angularVelocity.x = 25.0f - func_150ADA68() * 50.0f;
                p.angularVelocity.y = 25.0f - func_150ADA68() * 50.0f;
                p.field62 = 3;
                effect = func_15132A4C(&p, 3, 255, 4, slot, 0);
                if (effect) effect->unk170 = floor.height;
                remaining--;
            }
        }
        count--;
    }
}
