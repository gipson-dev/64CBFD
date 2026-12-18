#include <ultra64.h>
#include "functions.h"
#include "variables.h"

s32 func_1509BE40(s32, ...);

/* Project the actor onto the reference segment and submit the selected script coordinates. */
void func_150F6B00(struct108 *actor) {
    f32 upperBound;
    struct17 unit;
    struct17 delta;
    struct17 span;
    f32 fraction;
    f32 invLength;
    f32 height;

    f32 projection, lateral;

    if ((func_1509BE40(1, 0x4003, 6, 0x2000) != 0) && (((u8 *)actor->unk3D0)[0x1CA] != 0)) {
        actor->unk84 |= 0xC0001000;
        func_15048F90((struct17 *)&D_800A1B80, (struct17 *)&actor->unk2A4, &delta);
        func_15048F90((struct17 *)&D_800A1B80, (struct17 *)&D_800A1B8C, &span);
        invLength = 1.0f / func_150AD930((f32 *)&span);
        func_1504917C(&span, &unit);
        projection = func_150AD900((f32 *)&unit, (f32 *)&delta) * invLength * 0.75f;
        if (projection < 0.0f) {
            fraction = 0.0f;
        } else {
            if (projection > 1.0f) {
                upperBound = 1.0f;
            } else {
                upperBound = projection;
            }
            fraction = upperBound;
        }

        /* The lateral endpoints coincide. Keep the floating-point interpolation. */
        if (func_1509BE40(4, 0x2000, 0xAC, 0x4040, 0x4041, 0x4042, 0x4043) != 0) {
            lateral = ((-900.0f - -900.0f) * fraction) + -900.0f;
            actor->unk374 = 220.0f;
        } else {
            if (func_1509BE40(4, 0x2000, 0xAC, 0x4047, 0x4046, 0x4045, 0x4044) != 0) {
                lateral = ((900.0f - 900.0f) * fraction) + 900.0f;
                actor->unk374 = 220.0f;
            } else {
                actor->unk374 = 294.0f;
                lateral = (0.0f - 0.0f) * fraction;
            }
        }

        height = -20.0f;
        func_1509BFB0(3, 0x4003, 3, (s32)lateral, (s32)height, (s32)(D_800A1B98 * fraction + D_800A1B9C));
        func_15049688(&actor->unk37C, func_15048FC8((struct17 *)&D_800D9A50) - 180.0f, (f32 *)&actor->unk7C8, 8.0f, 10.0f, actor->unk7B4);
        actor->unk39C = actor->unk37C * D_800A1BA0;
    } else {
        actor->unk84 = actor->unk84 & 0x3FFFEFFF;
    }
}
