#include <ultra64.h>
#include "structs.h"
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

void func_15142314(u8 *, s32, f32 *);
void func_1514C2F0(f32, f32, f32, f32, u8, s8, s16, u8, s32, f32, s32, u8);
void func_15165F80(s32, s32, s32, s32, s32, s32, s32, u8, s32);
s32 func_150ADA20(void);
f32 func_150ADA68(void);
f32 func_151423D8(u8);

/* Both script entries supply a live actor and choose attachment 13 or 17. */
void func_150C1260(struct127 *actor, u8 side) {
    /* The attachment helper writes XYZ. The ring uses X and Z with ground height. */
    union {
        struct { f32 x, y, z; } axis;
        f32 values[3];
    } point;
    s32 joint;
    f32 scale = (actor->xz_scale + actor->y_scale) * 0.5f;
    BurstDescriptor124 p;
    s32 count;
    u8 angle;
    f32 speed, x, z, size, radius;
    struct127 *effect;

    if (actor && actor->unk1D4) {
        switch (side) {
            case 0: joint = 13; break;
            case 1: joint = 17; break;
        }
        /* IDO keeps the tested model address in v1 until the branch delay slot. */
#if defined(_WIN64) || defined(__LP64__)
        func_15142314((u8 *)actor->unk1D4, joint, point.values);
#else
        func_15142314((u8 *)(u32)actor->unk1D4, joint, point.values);
#endif
        radius = scale * 80.0f;
        func_1514C2F0(point.axis.x, actor->unk180, point.axis.z, radius, 0, 16, 16, 0, 0, radius * 4.0f, 0, 255);
        func_15165F80(-1, (s32)point.axis.x, (s32)actor->unk180 + 2.0f, (s32)point.axis.z, 11, 19, 0, 255, 0);

        /* Prepare the common descriptor before sampling the ring. */
        p.resource = 5;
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
        p.field6A = 1;
        p.field6C = (u32)actor;
        p.scale.z = p.scale.y = p.scale.x = 1.0f;
        p.field04 = 0.4f;
        p.angularVelocity.z = 0.0f;
        p.field4C = -0.9f;
        p.field70 = ((u8 *)actor)[0x3B];
        p.field72 = 16;
        p.field74 = 15;

        count = (func_150ADA20() & 7U) + 5;
        while (count--) {
            angle = func_150ADA20() & 255;
            speed = (func_150ADA68() * 0.9f + 0.1f) * 18.0f * scale;
            x = func_151423D8(angle - 64);
            z = func_151423D8(angle);
            p.duration = (func_150ADA20() & 31) + 15;
            p.position.x = radius * x + point.axis.x;
            p.position.y = actor->unk180 + 2.0f;
            p.position.z = radius * z + point.axis.z;
            p.velocity.x = speed * x;
            p.velocity.y = speed;
            p.velocity.z = speed * z;
            size = (func_150ADA68() * 0.9f + 0.1f) * scale * 2.23f;
            p.field00 = p.field0C = p.field08 = size;
            p.rotation.x = func_150ADA68() * 360.0f;
            p.rotation.y = func_150ADA68() * 360.0f;
            p.rotation.z = func_150ADA68() * 360.0f;
            p.angularVelocity.x = 25.0f - func_150ADA68() * 50.0f;
            p.angularVelocity.y = 25.0f - func_150ADA68() * 50.0f;
            effect = func_15132A4C(&p, 3, 255, 4, 255, 0);
            if (effect) effect->unk170 = actor->unk180;
        }
    }
}
