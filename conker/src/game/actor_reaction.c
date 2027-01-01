#include <ultra64.h>
#include "structs.h"

extern struct127 D_800CC2D0[];
void func_15136C3C(u8 *, u8, u8, u8, u8, u8, u8, s32);
void func_15145A50(struct127 *);
void func_1507CD64(struct127 *, s32);
void func_15063B64(struct127 *);

/* Dispatch the actor reaction and detach the linked actor for types 22 and 124. */
void func_15194BF0(void *context, struct127 *actor, u8 *state) {
    struct127 *linked;
    s32 index;

    switch (actor->id) {
        case 22:
            func_15136C3C((u8 *)actor, 1, 1, 1, 1, 0, 255, 1);
            func_15145A50(actor);
            /* fall through */
        case 124:
            if (actor->unk65 != 0) {
                index = actor->unk65 - 1;
                linked = &D_800CC2D0[index];
                linked->unk232 = 10;
                linked->unk218 = NULL;
                actor->unk65 = 0;
                /* IDO reloads ra in the exit branch delay slot. */
                goto detached;
detached:
                return;
            }
            break;
        case 0:
        case 1:
        case 2:
        case 3:
        case 4:
        case 17:
        case 20:
        case 59:
        case 88:
        case 90:
        case 91:
        case 95:
        case 116:
        case 117:
        case 122:
        case 128:
        case 135:
        case 136:
        case 144:
        case 150:
        case 152:
        case 156:
        case 157:
        case 159:
        case 160:
        case 176:
        case 177:
        case 178:
        case 180:
            func_15136C3C((u8 *)actor, 1, 1, 1, 1, 0, 255, 1);
            func_15145A50(actor);
            func_1507CD64(actor, 6);
            if (actor->unk31C != NULL && actor->unk31C->unk19B != 0) {
                func_15063B64(actor);
            }
            break;
    }
}
