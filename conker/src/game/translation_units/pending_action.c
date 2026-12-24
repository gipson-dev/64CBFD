#include <ultra64.h>
#include "structs.h"

extern struct127 D_800CC2D0[];
void func_15063628(struct127 *actor, f32 radius);
void func_15063FA0(struct127 *actor, s32 mode);
s32 func_150ADA20(void);
extern u8 D_800C3E78;
extern struct127 *D_800D154C;
void func_10010558(u16 arg0, struct127 *arg1, s32 arg2, s16 arg3, u16 arg4, s32 arg5);
s32 func_10010894(struct127 *arg0);
void func_1512D2E4(u8 *arg0, s32 arg1);
extern s8 D_800CC2B0;
void func_151D57F8(struct127 *, u8);
s32 func_15081E78(u8 *, void *, s32);
s32 func_150FFCC8(struct127 *, vertex *, struct17 *, struct17 *, struct17 *);
void func_150FFD84(vertex *, struct17 *, u8, s32);

#define PENDING_ACTIONS(actor) (((u8 *)(actor)->unk31C)[0x1B4])

/* Each handler can update the pending bits before the next test. */
void func_150636F0(void) {
    struct127 *actor;
    s32 i;
    s32 action;
    vertex pos;
    struct17 dir;
    struct17 up;
    struct17 right;
    /* Preserve retail frame space below the four output vectors. */
    u8 reserved[8];

    D_800CC2B0 = 0;
    for (i = 0, actor = D_800CC2D0; i < 25; i++, actor++) {
        if (actor->interaction_state && actor->unk31C && PENDING_ACTIONS(actor)) {
            D_800C3E78 = i;
            D_800D154C = actor;
            if (PENDING_ACTIONS(actor) & 1) {
                func_15063628(actor, 0.0f);
            }
            if (PENDING_ACTIONS(actor) & 4) {
                func_151D57F8(actor, 0);
            }
            if (PENDING_ACTIONS(actor) & 8) {
                func_151D57F8(actor, 1);
            }
            if (PENDING_ACTIONS(actor) & 2) {
                action = actor->unk31C->unk78 & ~0x80;
                switch (action) {
                    case 0x18:
                    case 0x41:
                        func_15063FA0(actor, 6);
                        actor->unk31C->unk1AA++;
                        if (actor->camera) func_1512D2E4((u8 *)actor->camera, 1);
                        break;
                    case 0x14:
                    case 0x3F:
                        if (action == 0x14) func_15063FA0(actor, 2);
                        else func_15063FA0(actor, 18);
                        actor->unk31C->unk1AA++;
                        if (actor->camera) func_1512D2E4((u8 *)actor->camera, 1);
                        break;
                    case 0x24:
                        if (func_15081E78((u8 *)actor, (u8 *)actor->unk31C + 0xB0, 7) != 2 &&
                            ((u8 *)actor->unk31C)[0xAF]) {
                            ((u8 *)actor->unk31C)[0xAF] = 0;
                            if (!func_10010894(actor)) {
                                func_10010558(func_150ADA20() % 3U + 0x53B, actor, 32000, 800, 3000, 30);
                            }
                        }
                        if (actor->camera) func_1512D2E4((u8 *)actor->camera, 1);
                        break;
                    case 0x3B:
                        func_15081E78((u8 *)actor, (u8 *)actor->unk31C + 0xB0, 16);
                        func_150FFCC8(actor, &pos, &dir, &up, &right);
                        func_150FFD84(&pos, &dir, 255, 1);
                        break;
                    case 0x23:
                        func_15081E78((u8 *)actor, (u8 *)actor->unk31C + 0xB0, 8);
                        if (actor->camera) func_1512D2E4((u8 *)actor->camera, 0);
                        break;
                }
            }
            PENDING_ACTIONS(actor) = 0;
        }
    }
}

#undef PENDING_ACTIONS
