#include <ultra64.h>
#include "structs.h"

void func_151B01B8(u8 *actor, u8 *source);
u8 *func_151B09BC(u8 *owner, u8 *source, s16 duration, u8 channel, s32 context);
void *func_151AF270(u8 *owner, u8 selector, s32 category);

/* Read the source type after both setup calls, which may change the record. */
void func_15194794(struct127 *owner, struct127 *source, void *unusedContext) {
    func_151B01B8((u8 *)owner, (u8 *)source);
    func_151B09BC((u8 *)owner, (u8 *)source, 0x3E8, 0xFF, 0);

    switch (source->id) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
        func_151AF270((u8 *)source, 0xFF, 1);
        break;
    }
}
