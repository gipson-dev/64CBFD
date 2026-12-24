#include <ultra64.h>
#include "functions.h"
#include "variables.h"

extern f32 D_800D9C10[][4][4];
s32 func_150229E4(struct127 *);
s32 func_150A6360(u8 *, f32 [4][4], f32, f32, f32, f32, f32, f32);

/* Keep actors with a nearby spawn point or a visible bounding volume active. */
s32 func_150623F4(struct127 *actor) {
    u8 id;
    s32 i;
    s32 hidden;
    s32 count;
    f32 radius, height;
    f32 dx, dz;

    radius = actor->unk144 ? *(u16 *)((u8 *)actor->unk144 + 0x2A) : 0U;
    if (radius == 0.0f) return 1;
    if (actor->unk127 != 255) return 1;
    if (D_800C3638 && func_150229E4(actor)) return 1;
    count = 0;
    if (D_80082FA0 >= 0) {
        u8 *p = (u8 *)actor;
        do {
            count += p[0xB];
        } while (++p <= D_80082FA0 + (u8 *)actor);
    }
    /* A nonzero sum also guarantees the view loop below runs. */
    if (!count) return 0;
    if ((actor->unk74 & 15) != 15) return 1;
    /* The spawn point stores signed coordinates and an unsigned radius.
     * The distance test compares against the signed low word of its square. */
#define SPAWN_FIELD(n) (((u16 *)D_800D2104[actor->unk13F])[n])
    if (D_800D2108[actor->unk13F]) {
        hidden = 1;
        for (i = 0; i < D_8008FD8C; i++) {
            dx = (s16)SPAWN_FIELD(0) - D_800CC2D0[i].x_position;
            dz = (s16)SPAWN_FIELD(2) - D_800CC2D0[i].z_position;
            if (dx * dx + dz * dz < (s32)((u32)SPAWN_FIELD(3) * SPAWN_FIELD(3))) {
                hidden = 0;
                break;
            }
        }
        if (!hidden) return 1;
    }
#undef SPAWN_FIELD

    id = actor->id;
    height = *(s16 *)((u8 *)D_800D1C90[id] + 0x10) * actor->y_scale;
    for (i = 0; i <= D_80082FA0; i++) {
        hidden = 1;
        if (func_150A6360(i * 0x180 + (u8 *)D_800BE628, D_800D9C10[i],
                          actor->x_position, actor->y_position + height, actor->z_position,
                          radius, radius, 20000.0f)) {
            hidden = 0;
            break;
        }
    }
    if (!hidden) return 1;
    return 0;
}
