#include <ultra64.h>
#include "game/actor_parts.h"

s32 func_150ADA20(void);
f32 func_150ADA68(void);
extern u8 D_800A41C4[];
extern s32 D_800A41C8[], D_800A41D8[];
extern Position161520 D_800A41E8[];
void *func_151C5F44(void *, f32 *, f32, f32, u8, s16, f32, u8, void *, u8, s32);

/* Scale both sets of parts to the actor and scatter particles at the impact point. */
void func_15139768(struct102 *source, vertex *point, f32 scale, struct ActorEffectSurface *surface,
                   u8 slot, s32 context) {
    f32 minSpin;
    Position161520 axis;
    u8 choice = func_150ADA20() & 3;

    {
        PointSpawn161520 e;
        u8 i, bit;
#if defined(__sgi) && !defined(__GNUC__)
        u8 pad;
#endif
        u8 tag = 12;
        u8 *created;

        /* Distinct spellings of unity prevent IDO from pooling the scale loads. */
        e.size = 1.f;
        e.drag = 1.0f;
        e.width = e.height = (*(f32 *)((u8 *)source + 0x150) + *(f32 *)((u8 *)source + 0x14C)) * 0.5f * scale;
        e.axis.x = e.axis.y = e.axis.z = 0.0f;
        e.scale.x = 1.00f;
        e.scale.y = 1.000f;
        e.scale.z = 1.0000f;
        e.position.x = e.position.y = e.position.z = 0.0f;
        e.velocity.x = e.velocity.y = e.velocity.z = 0.0f;
        e.spin.x = e.spin.y = e.spin.z = 0.0f;
        e.angle = 0.0f;
        e.value = 0x101900;
        e.life = 100;
        e.flag = 5;
        e.data = 0;
        e.bytes[0] = 255;
        e.bytes[1] = 0;
        e.bytes[2] = 0;
        e.bytes[3] = 0;
        e.bytes[4] = 0;
        e.bytes[5] = 0;
        e.bytes[6] = 0;
        e.bytes[7] = 0;
        e.bytes[8] = 5;
        e.bytes[10] = 1;
        e.owner = (u8 *)source;
        e.group = ((u8 *)source)[0x3B];
        e.first = 12;
        e.last = 21;
        for (i = 0, bit = 1; i < 4; i++, bit <<= 1) {
            if (D_800A41C4[choice] & bit) {
                e.id = D_800A41C8[i];
                created = func_15132A4C(&e, 3, 255, 1, slot, context);
                if (created) memcpy(created + 0x170, &tag, 1);
            }
        }
    }
    if (!*(void **)((u8 *)source + 0x1D4) || (((u8 *)source)[0x74] & 15) == 15) return;
    {
        s32 count;
#if defined(__sgi) && !defined(__GNUC__)
        u32 pad;
#endif
        Position161520 velocity;

        count = (func_150ADA20() & 3) + 5;
        while (count > 0) {
#if defined(__sgi) && !defined(__GNUC__)
            func_15143794(func_150ADA20() & 255, (u32)func_150ADA20() % 71 - 60,
                          func_150ADA68() * 6.0f + 6.0f, &velocity);
            func_151C5F44(point, &velocity.x, func_150ADA68() * 0.117000006f + (-0.19700001f),
                          0.95086497f, (u32)func_150ADA20() % 66 + 190,
                          (u32)func_150ADA20() % 45 + 44, func_150ADA68() * 20.0f + 50.0f,
                          0, surface, slot, context);
#else
            /* Preserve the order of the seven random draws on other compilers. */
            u32 yaw = func_150ADA20();
            u32 pitch = func_150ADA20();
            f32 speed = func_150ADA68();
            f32 parameter;
            u32 alpha, life;

            func_15143794(yaw & 255, pitch % 71 - 60, speed * 6.0f + 6.0f, &velocity);
            parameter = func_150ADA68();
            alpha = func_150ADA20();
            life = func_150ADA20();
            func_151C5F44(point, &velocity.x, parameter * 0.117000006f + (-0.19700001f),
                          0.95086497f, alpha % 66 + 190, life % 45 + 44,
                          func_150ADA68() * 20.0f + 50.0f, 0, surface, slot, context);
#endif
            count--;
        }
    }
    {
        Position161520 a, b;
        u8 i, bit;
        PointSpawn161520 e;

        func_1503F404(*(u8 **)((u8 *)source + 0x1D4) + 0x300, &a.x, &a.y, &a.z, &axis.x, &axis.y,
                      &axis.z, &b.x, &b.y, &b.z);
        e.size = 1e0f;
        e.drag = 0.64900005f;
        e.width = e.height = (*(f32 *)((u8 *)source + 0x150) + *(f32 *)((u8 *)source + 0x14C)) * 0.5f * scale;
        e.axis = axis;
        e.scale.x = 1.e0f;
        e.scale.y = 1.00e0f;
        e.scale.z = 1.0e0f;
        e.spin.y = 0.0f;
        e.flag = 0;
        e.data = 0;
        e.bytes[0] = 255;
        e.bytes[2] = 0;
        e.bytes[4] = 0;
        e.bytes[5] = 0;
        e.bytes[6] = 0;
        e.bytes[7] = 0;
        e.bytes[10] = 1;
        e.owner = (u8 *)source;
        e.group = ((u8 *)source)[0x3B];
        e.first = 12;
        e.last = 21;
        e.value = 0x1039E9;
        e.bytes[1] = 13;
        e.bytes[8] = 2;
        e.bytes[3] = 9;
        minSpin = (-15.373001f);
        for (i = 0, bit = 1; i < 4; i++, bit <<= 1) {
            if (!(D_800A41C4[choice] & bit)) {
                e.id = D_800A41D8[i];
                func_15143134(&D_800A41E8[i].x, &e.position.x, *(u8 **)((u8 *)source + 0x1D4) + 0x300);
#if defined(__sgi) && !defined(__GNUC__)
                func_15143794(func_150ADA20() & 255, (u32)func_150ADA20() % 35 - 84,
                              func_150ADA68() * 6.12f + 3.0f, &e.velocity);
#else
                {
                    u32 yaw = func_150ADA20();
                    u32 pitch = func_150ADA20();
                    func_15143794(yaw & 255, pitch % 35 - 84,
                                  func_150ADA68() * 6.12f + 3.0f, &e.velocity);
                }
#endif
                e.spin.x = func_150ADA68() * 30.7460022f + minSpin;
                e.spin.z = func_150ADA68() * 30.7460022f + minSpin;
                e.angle = func_150ADA68() * 0.208f + (-0.708f);
                e.life = (u32)func_150ADA20() % 101 + 60;
                func_1513264C(&e, 3, 255, surface, 0, slot, context);
            }
        }
    }
}
