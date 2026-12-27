#include <ultra64.h>
#include "functions.h"
#include "variables.h"

void *func_151DB5D0(u8, const struct17 *, const struct17 *, f32, f32, f32, f32,
                    s16, u8, s16, s16, u8, u8, s32);
u8 *func_151DA6F8(void *, void *, f32, s16, u8, f32, s32, u8,
                  f32, f32, u8, u8, s32, s16, s16, s32, u8, s32);

f32 func_150ADA68(void);
void func_15143874(s16, f32, f32 *, f32 *);
extern f32 D_800A464C;
s32 func_15137C64(struct17 *, struct17 *, struct17 *, struct17 *, struct17 *,
                  struct17 *, struct17 *, struct17 *);
void func_151DC034(void *, f32, u8, s16, u8, u8, s32);
s32 func_150AC9C0(f32, f32, f32, f32, f32, f32, s32, void *,
                  f32 *, f32 *, f32 *, f32 *, s32 *, s32, f32);
u8 func_15145C90(s32);

/* A degenerate basis still produces the primary burst, but skips the two extras. */
void func_15136F50(f32 *from, f32 *to, f32 *overrideDirection, u8 kind, u8 slot, s32 context) {
    struct17 start, end, direction, first, second;
#if defined(__sgi) && !defined(__GNUC__)
    u8 reserved;
#endif
    u8 scatter = 1;
    u8 marks = 1;
    s32 result;

#if !defined(__sgi) || defined(__GNUC__)
    /* Retail reads the prior stack contents if a zero override leaves the axes unwritten. */
    first.unk0 = first.unk4 = first.unk8 = 0.0f;
    second = first;
#endif
    result = func_15137C64(&start, &end, &direction, &first, &second,
                           (struct17 *)from, (struct17 *)to, (struct17 *)overrideDirection);
    if (!result) return;
    if (result == 2) {
        scatter = 0;
        marks = 0;
    }
    /* Preserve IDO argument evaluation order on hosts that draw right to left. */
#if defined(__sgi) && !defined(__GNUC__)
    func_151DC034(&start, func_150ADA68() * 192.0f + 192.0f,
                   (u32)func_150ADA20() % 101U + 155, (func_150ADA20() & 7) + 15,
                   kind, slot, context);
#else
    {
        f32 size = func_150ADA68();
        u32 alpha = (u32)func_150ADA20();
        u32 life = func_150ADA20();
        func_151DC034(&start, size * 192.0f + 192.0f,
                       alpha % 101U + 155, (life & 7) + 15,
                       kind, slot, context);
    }
#endif
    {
        f32 y, x;
        struct17 velocity;
        s32 count;
        count = (func_150ADA20() & 3) + 4;
        while (count > 0) {
            f32 scale = func_150ADA68() * 0.0929f + 0.0643f;
#if defined(__sgi) && !defined(__GNUC__)
            func_15143874(func_150ADA20() & 255, func_150ADA68() * 50.0f, &x, &y);
#else
            {
                u32 angle = func_150ADA20();
                f32 radius = func_150ADA68();
                func_15143874(angle & 255, radius * 50.0f, &x, &y);
            }
#endif
            velocity.unk0 = (direction.unk0 * 100.0f + first.unk0 * x + second.unk0 * y) * scale;
            velocity.unk4 = (direction.unk4 * 100.0f + first.unk4 * x + second.unk4 * y) * scale;
            velocity.unk8 = (direction.unk8 * 100.0f + first.unk8 * x + second.unk8 * y) * scale;
            /* Keep the zero-width draw and the radius range below in endpoint form. */
#if defined(__sgi) && !defined(__GNUC__)
            func_151DB5D0(kind, &end, &velocity, func_150ADA68() * 80.0f + 120.0f,
                           1.033617973f, 0.959544003f, func_150ADA68() * (1.0f - 1.0f),
                           (u32)func_150ADA20() % 31U + 30, (u32)func_150ADA20() % 156U + 100,
                           46, 5, 0, slot, context);
#else
            {
                f32 size = func_150ADA68();
                f32 drift = func_150ADA68();
                u32 life = (u32)func_150ADA20();
                u32 alpha = (u32)func_150ADA20();
                func_151DB5D0(kind, &end, &velocity, size * 80.0f + 120.0f,
                               1.033617973f, 0.959544003f, drift * (1.0f - 1.0f),
                               life % 31U + 30, alpha % 156U + 100,
                               46, 5, 0, slot, context);
            }
#endif
            count--;
        }
    }
    if (scatter) {
        f32 y, x;
        struct17 offset;
        s16 count;
        count = (func_150ADA20() & 3) + 4;
        while (count) {
#if defined(__sgi) && !defined(__GNUC__)
            func_15143874(func_150ADA20() & 255, func_150ADA68() * (8.0f - 6.0f) + 6.0f, &x, &y);
#else
            {
                u32 angle = func_150ADA20();
                f32 radius = func_150ADA68();
                func_15143874(angle & 255, radius * (8.0f - 6.0f) + 6.0f, &x, &y);
            }
#endif
            offset.unk0 = first.unk0 * x + second.unk0 * y;
            offset.unk4 = first.unk4 * x + second.unk4 * y;
            offset.unk8 = first.unk8 * x + second.unk8 * y;
#if defined(__sgi) && !defined(__GNUC__)
            func_151DA6F8(&start, &offset, 0.0f, (u32)func_150ADA20() % 6U + 8, 255,
                           func_150ADA68() * 1.30000007f + 1.9f,
                           (u32)func_150ADA20() % 3U + 4, 0, 1.0f, 1.0f, 1, kind,
                           0, 16, 15, 0, slot, context);
#else
            {
                u32 life = (u32)func_150ADA20();
                f32 scale = func_150ADA68();
                u32 type = (u32)func_150ADA20();
                func_151DA6F8(&start, &offset, 0.0f, life % 6U + 8, 255,
                               scale * 1.30000007f + 1.9f,
                               type % 3U + 4, 0, 1.0f, 1.0f, 1, kind,
                               0, 16, 15, 0, slot, context);
            }
#endif
            count--;
        }
    }
    if (marks && D_800BE616) {
        s32 count;
#if defined(__sgi) && !defined(__GNUC__)
        u32 pad;
#endif
        void *surfaceAddress;
        f32 y, x;
        u32 surface[5];
        struct17 point;
        f32 distance;
        s32 material;
        surfaceAddress = surface;
        count = (func_150ADA20() & 3) + 3;
        while (count) {
#if defined(__sgi) && !defined(__GNUC__)
            func_15143874(func_150ADA20() & 255, func_150ADA68() * 140.0f, &x, &y);
#else
            {
                u32 angle = func_150ADA20();
                f32 radius = func_150ADA68();
                func_15143874(angle & 255, radius * 140.0f, &x, &y);
            }
#endif
            if (func_150AC9C0(end.unk0, end.unk4, end.unk8,
                              direction.unk0 * 100.0f + first.unk0 * x + second.unk0 * y,
                              direction.unk4 * 100.0f + first.unk4 * x + second.unk4 * y,
                              direction.unk8 * 100.0f + first.unk8 * x + second.unk8 * y,
                              0, surfaceAddress, &point.unk0, &point.unk4, &point.unk8,
                              &distance, &material, 0, 0.0f) &&
                func_15145C90(material) && distance < D_800A464C) {
#if defined(__sgi) && !defined(__GNUC__)
                func_151D9B8C(kind, func_150ADA68() * 16.0f + 25.0f,
                               (u32)func_150ADA20() % 156U + 100, (s32)surfaceAddress, &point,
                               (u32)func_150ADA20() % 101U + 100, 1, 1, 1, slot, context);
#else
                {
                    f32 size = func_150ADA68();
                    u32 alpha = (u32)func_150ADA20();
                    u32 life = (u32)func_150ADA20();
                    func_151D9B8C(kind, size * 16.0f + 25.0f,
                                   alpha % 156U + 100, (s32)surfaceAddress, &point,
                                   life % 101U + 100, 1, 1, 1, slot, context);
                }
#endif
            }
            count--;
        }
    }
}
