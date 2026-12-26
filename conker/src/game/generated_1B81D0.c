#include <ultra64.h>
#include "effect_descriptor_1518ca80.h"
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

extern f32 D_800A73D0, D_800A73D4, D_800A73D8, D_800A73DC;

typedef struct {
    u8 pad00, context, pad02[10], slot, pad0D[3];
    f32 size;
    u8 pad14[0x24];
    BurstVector3 position;
    u8 pad44[0x22];
    u16 resource;
    u8 pad68[0x108];
    f32 floor;
} FragmentSource;

/* Scatter fragments at the stored floor height once the source drops below it. */
s32 func_1518AD20(FragmentSource *source) {
    s32 intensity;
    BurstDescriptor124 p;
    EffectDescriptor1518CA80 descriptor;
    s16 count;
    u8 angle, pitch;
    f32 speed, dx, dz, rise, horizontal, size;
    Func1518B1D8Object *child;
    f32 *floor = &source->floor;
    s32 result; /* Holds the palette index until both RGB rows are filled. */
    u8 color;

    if (source->position.y < source->floor) {
        p.resource = source->resource;
        p.duration = 50;
        p.scale.z = p.scale.y = p.scale.x = 1.0f;
        p.flags = 0x9E8;
        p.field04 = D_800A73D0;
        p.angularVelocity.z = 0.0f;
        p.field4C = D_800A73D4;
        p.position.x = source->position.x;
        p.position.y = *floor;
        p.position.z = source->position.z;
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

        count = (func_150ADA20() & 3) + 4;
        while (count > 0) {
            size = func_150ADA68() * (source->size * 0.5f) + D_800A73D8;
            angle = func_150ADA20() & 255;
            pitch = -32 - (func_150ADA20() & 31);
            speed = func_150ADA68() * 10.0f + 5.0f;
            dx = func_151423D8(angle - 64);
            dz = func_151423D8(angle);
            rise = func_151423D8(pitch - 64);
            horizontal = func_151423D8(pitch);
            p.velocity.x = speed * horizontal * dx;
            p.velocity.y = -speed * rise;
            p.velocity.z = speed * horizontal * dz;
            p.field0C = p.field08 = p.field00 = size;
            p.rotation.x = func_150ADA68() * 360.0f;
            p.rotation.y = func_150ADA68() * 360.0f;
            p.rotation.z = func_150ADA68() * 360.0f;
            p.angularVelocity.x = 25.0f - func_150ADA68() * 50.0f;
            p.angularVelocity.y = 25.0f - func_150ADA68() * 50.0f;
            if (size > 0.25f) {
                p.field62 = 2;
            } else {
                p.field62 = 4;
            }
            child = func_15132A4C(&p, 3, 255, 4, source->slot, source->context);
            if (child) {
                child->unk170 = *floor;
            }
            count--;
        }
        switch (source->resource) {
            case 4: color = 1; break;
            case 5: color = 0; break;
            default: color = 0; break;
        }
        result = color;
        descriptor.position.x = source->position.x;
        descriptor.position.y = *floor;
        descriptor.position.z = source->position.z;
        descriptor.value18 = descriptor.value16 = (s32)(source->size * 200.0f);
        descriptor.value1C = descriptor.value1A = (s32)((func_150ADA68() * 10.0f + 20.0f) * source->size);
        descriptor.value1E = 0;
        descriptor.value20 = 0;
        descriptor.value22 = (u32)func_150ADA20() % 201 + 300;
        descriptor.value24 = 0;
        descriptor.value26 = 600;
        func_151429E0(result, &descriptor.firstRGB[0], &descriptor.firstRGB[1], &descriptor.firstRGB[2]);
        func_151429E0(result, &descriptor.secondRGB[0], &descriptor.secondRGB[1], &descriptor.secondRGB[2]);
        descriptor.alpha = 255;
        intensity = (s32)(source->size * D_800A73DC);
        descriptor.value2F = intensity > 255.0f ? 255 : intensity;
        descriptor.value30 = 10;
        descriptor.flags = 0;
        func_1518CA80(&descriptor, 1);
        result = 0;
    } else {
        result = 1;
    }
    return result;
}

s32 func_1518B1AC(u8 *arg0) {
    if (*(f32 *) (arg0 + 0x3C) < *(f32 *) (arg0 + 0x170)) {
        return 0;
    }
    return 1;
}

s32 func_1518B1D8(Func1518B1D8Object *effect) {
    f32 height = effect->unk3C - effect->unk170;
    s32 limit;
    s32 halfHeight;
    s32 selected;

    if (height < 0.0f) {
        return 0;
    }

    limit = effect->unk64 * 4;
    if (limit >= 256) {
        limit = 255;
    }
    halfHeight = (s32)height >> 1;
    if (halfHeight >= 256) {
        halfHeight = 255;
    }

    /* Keep the previous byte when either input produces a negative result. */
    selected = halfHeight < limit ? halfHeight : limit;
    if (selected < 0) {
        return 0;
    }
    effect->unk70 = selected;
    return 1;
}

void func_1518B264(f32 *origin, f32 radius, f32 size, s32 count, u8 slot) {
    func_1518B2A8(origin, radius, size, count, 4, 0xFF, slot);
}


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
