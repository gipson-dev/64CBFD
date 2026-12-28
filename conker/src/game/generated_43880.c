#include <ultra64.h>

/* The resource contains eight-byte boundary groups followed by a null entry. */

#include "game/actor_boundary.h"

u32 func_1502B7F0(void **output, u32 depth, ...);

/* Load the zero-terminated offset table and relocate each entry in place. */
void func_150163D0(u32 resource) {
    s32 count, i;

    if ((s32)func_1502B7F0((void **)&D_800D18B0, 3, 12, resource, 9) > 0) {
        /* Count the terminator but leave it and each group's count and ID intact. */
        count = 1;
        for (i = 0; D_800D18B0[i].entries != NULL; count++) {
            i++;
        }
        for (i = 0; i < count - 1; i++) {
            D_800D18B0[i].entries = (ActorBoundary *)((u32)D_800D18B0[i].entries + (u32)D_800D18B0);
        }
    } else {
        D_800D18B0 = NULL;
    }
}
