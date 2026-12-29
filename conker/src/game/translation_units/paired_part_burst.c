#include <ultra64.h>
#include <string.h>
#include "game/actor_parts.h"

s32 func_150ADA20(void);
f32 func_150ADA68(void);
extern f32 D_800A4988, D_800A498C;
extern u8 D_800A42D0[];
extern s32 D_800A42D4[][2], D_800A42E4[][2];
extern Position161520 D_800A42F4[][2];

/* Types 8 and 9 select separate pairs of part IDs and offsets.
 * Keep context on the stack for retail's repeated loads at each submission. */
void func_1513ABB8(struct102 *source, vertex *point, u8 variant, struct ActorEffectSurface *surface,
                   u8 slot, volatile s32 context) {
    /* Stack gaps keep the two independent spawn records at their retail offsets. */
#if defined(__sgi) && !defined(__GNUC__)
    s32 pad;
#endif
    Position161520 axis;
    u8 choice = (u32)func_150ADA20() % 3;

    {
        PointSpawn161520 e;
        u8 i, bit;
#if defined(__sgi) && !defined(__GNUC__)
        u8 pad;
#endif
        u8 tag = 12;
        u8 *created;

        e.size = 1.0f;
        e.drag = 1.0f;
        e.width = e.height = (*(f32 *)((u8 *)source + 0x150) + *(f32 *)((u8 *)source + 0x14C)) * 0.5f;
        e.axis.x = e.axis.y = e.axis.z = 0.0f;
        e.scale.x = 1.0f;
        e.scale.y = 1.0f;
        e.scale.z = 1.0f;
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
        for (i = 0, bit = 1; i < 2; i++, bit <<= 1) {
            if (D_800A42D0[choice] & bit) {
                e.id = D_800A42D4[variant][i];
                created = func_15132A4C(&e, 3, 255, 1, slot, context);
                if (created) memcpy(created + 0x170, &tag, 1);
            }
        }
    }
    if (!*(void **)((u8 *)source + 0x1D4) || (((u8 *)source)[0x74] & 15) == 15) return;
    func_1513A5E0((Position161520 *)point, slot, context);
    {
#if defined(__sgi) && !defined(__GNUC__)
        u32 pad;
#endif
        Position161520 a, b;
        u8 i, bit;
        PointSpawn161520 e;
        f32 minAngle;
#if defined(__sgi) && !defined(__GNUC__)
        s32 tail;
#endif

        func_1503F404(*(u8 **)((u8 *)source + 0x1D4) + 0x300, &a.x, &a.y, &a.z, &axis.x, &axis.y,
                      &axis.z, &b.x, &b.y, &b.z);
        e.size = 1.0f;
#if defined(__sgi) && !defined(__GNUC__)
        e.drag = 0.64900005f;
#else
        e.drag = D_800A4988;
#endif
        e.width = e.height = (*(f32 *)((u8 *)source + 0x150) + *(f32 *)((u8 *)source + 0x14C)) * 0.5f;
        e.axis = axis;
        e.scale.x = 1.0f;
        e.scale.y = 0.0f;
        e.scale.z = 1.0f;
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
#if defined(__sgi) && !defined(__GNUC__)
        minAngle = -0.708f;
#else
        minAngle = D_800A498C;
#endif
        for (i = 0, bit = 1; i < 2; i++, bit <<= 1) {
            if (!(D_800A42D0[choice] & bit)) {
                e.id = D_800A42E4[variant][i];
                func_15143134(&D_800A42F4[variant][i].x, &e.position.x, *(u8 **)((u8 *)source + 0x1D4) + 0x300);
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
                e.spin.x = func_150ADA68() * 30.7460022f + (-15.3730011f);
                e.spin.z = func_150ADA68() * 30.7460022f + (-15.3730011f);
                e.angle = func_150ADA68() * 0.208f + minAngle;
                e.life = (u32)func_150ADA20() % 101 + 60;
                func_1513264C(&e, 3, 255, surface, 0, slot, context);
            }
        }
    }
}
