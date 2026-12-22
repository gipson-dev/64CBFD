#include <ultra64.h>
#include "structs.h"

void *func_151B4FE0(struct127 *actor, u8 slot, s32 context);

/* Only this owner and carried actor pair requests the attachment effect. */
void func_151B5BA0(struct127 *owner, struct127 *carried) {
    if (owner->id == 0x53 && carried->id == 0x16) {
        func_151B4FE0(carried, 0xFF, 1);
    }
}
