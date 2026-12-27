#include <ultra64.h>
#include "functions.h"
#include "structs.h"

extern f32 D_800A0F60;
extern f32 D_800A0F64;

void func_150DF820(struct108 *actor) {
    /* Keep the flag updates separate. IDO emits each intermediate store. */
    actor->unk84 &= ~0x4000;
    actor->unk84 |= 4;
    actor->unk84 &= ~0x1010;

    if (actor->unk3D0->in_water != 0) {
        actor->unk84 |= 0x1010;
        actor->unk84 &= ~4;
        actor->unk374 = D_800A0F60;
    } else if (actor->unk374 == D_800A0F64) {
        actor->unk1B4 = 3;
        func_15124B18(actor);
    }
}
