#include <ultra64.h>
#include "structs.h"

extern Vtx *func_1513FA70(struct210 *actor, s16 view);

/* Linked effect requests and actor rendering. */

#pragma GLOBAL_ASM("asm/nonmatchings/generated_1E58B0/func_151B8400.s")

#pragma GLOBAL_ASM("asm/nonmatchings/generated_1E58B0/func_151B85AC.s")

/* Forward the alternate strip and preserve the first vertex for the caller. */
Vtx *func_151B863C(struct210 *actor, s16 view) {
    return func_1513FA70(actor, view);
}

extern f32 D_800AA4C8, D_800DCA24;
void *func_15134908(void *, s32, u8, s32);

/* Link the request to the three live coordinates. */
void func_151B8668(u8 *owner, u8 priority, s32 context) {
    u32 pad; /* Keep the request at sp + 0x18. */
    struct {
        f32 *x, *y, *z;
        f32 radius, scale;
        s16 lifetime;
        u8 field16, field17, field18;
    } request;

    request.x = (f32 *)(owner + 0x38);
    request.y = (f32 *)(owner + 0x3C);
    request.z = (f32 *)(owner + 0x40);
    request.radius = 10.0f;
    request.scale = D_800AA4C8 * D_800DCA24;
    request.lifetime = 300;
    request.field16 = 0;
    request.field17 = 3;
    request.field18 = 0;
    func_15134908(&request, 0, priority, context);
}

#pragma GLOBAL_ASM("asm/nonmatchings/generated_1E58B0/func_151B86F4.s")

#pragma GLOBAL_ASM("asm/nonmatchings/generated_1E58B0/func_151B8908.s")
