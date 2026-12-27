#include <ultra64.h>
#include "functions.h"
#include "game/height_result_71820.h"

struct HeightActor71820;
void func_1504715C(HeightResult71820 *, struct HeightActor71820 *);
s32 func_15046C80(f32 *, u16, f32, HeightResult71820 *);
f32 func_150ADA68(void);
void func_15143874(s16, f32, f32 *, f32 *);
extern f32 D_800A460C, D_800A4610, D_800A4614;

/* Scatter splashes over the ground around the actor, skipping surface state 3. */
void func_15136404(u8 *actor, f32 radius, u8 channel, s32 context) {
    f32 count;
    s16 *vertices;
    HeightResult71820 ground;
    f32 probe[3];
    struct17 point;

    if (actor == NULL) return;
    count = D_800A460C * radius * radius;
    count = (func_150ADA68() * D_800A4610 + 108.0f) * D_800A4614 * count;
    func_1504715C(&ground, (struct HeightActor71820 *)actor);
    vertices = ground.vertices;
    while (count > 1.0f) {
        /* IDO evaluates these arguments left to right. Sequence native draws explicitly. */
#if defined(__sgi) && !defined(__GNUC__)
        func_15143874((s16)(func_150ADA20() & 255), func_150ADA68() * radius, &probe[0], &probe[2]);
#else
        u32 angle = (u32)func_150ADA20();
        func_15143874((s16)(angle & 255), func_150ADA68() * radius, &probe[0], &probe[2]);
#endif
        probe[0] += *(f32 *)(actor + 0x14);
        probe[2] += *(f32 *)(actor + 0x1C);
        probe[1] = *(f32 *)(actor + 0x18) + 500.0f;
        if (func_15046C80(probe, 0, *(f32 *)(actor + 0x18) - 5000.0f, &ground) &&
            ground.state != 3) {
            point.unk0 = probe[0];
            point.unk4 = ground.height;
            point.unk8 = probe[2];
#if defined(__sgi) && !defined(__GNUC__)
            func_151D9B8C(0, func_150ADA68() * 20.0f + 10.0f, (u32)func_150ADA20() % 101U + 100U,
                          (s32)vertices, &point, (u32)func_150ADA20() % 201U + 400U,
                          1, 1, 0, channel, context);
#else
            {
                f32 size = func_150ADA68();
                u32 alpha = (u32)func_150ADA20();
                u32 lifetime = (u32)func_150ADA20();
                func_151D9B8C(0, size * 20.0f + 10.0f, alpha % 101U + 100U,
                              (s32)vertices, &point, lifetime % 201U + 400U,
                              1, 1, 0, channel, context);
            }
#endif
        }
        count -= 1.0f;
    }
}
