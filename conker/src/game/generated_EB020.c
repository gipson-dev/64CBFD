#include <ultra64.h>

#include "structs.h"

extern struct127 D_800CC2D0[];
extern u8 D_800BE616;
extern u16 D_800D18A0;
extern u32 D_800CC268;
extern f32 D_8009FFF0;

void func_15052590(struct127 *);
void func_15052F9C(struct127 *, f32, s32, s32, s32, s32, s32, s32, s32, s32);
struct127 *func_15072208(struct127 *, s32);
void func_1505327C(struct127 *, f32, f32, s32, s32);

/* View of the controller fields in struct126's unidentified ranges. */
typedef struct {
    u8 pad0[0x24];
    u16 timer;
    u8 pad26[0x146];
    f32 heading;
    f32 turn;
    u8 pad174[0x23];
    u8 controlling;
} RideControlState;

/* Follow the assigned controller or select the first available player. */
void func_150BDB70(struct127 *actor) {
    s32 idle, active, next, joint;
    s32 i;
    u32 mask;
    f32 turn;
    struct127 *player;

    if (actor->id == 0x23) {
        idle = 10;
        active = 11;
        next = 12;
        joint = 1;
    } else {
        idle = 1;
        active = 2;
        next = 3;
        joint = 3;
    }
    actor->unk2E4 -= actor->unk2E4 >> 3;
    actor->unk2E8 = 0;
    actor->pad2FC[0] = 0;
    if (D_800BE616) {
        actor->pad66 &= ~0x20;
    }
    /* Controller IDs encode the player index plus 100. */
    if (actor->unk13C) {
        {
            struct127 *controller = &D_800CC2D0[actor->unk13C - 100];
            if (controller->camera) {
                actor->pad2FC[0] = 1U << controller->camera->unk23D;
            }
            if (controller->unk31C && ((RideControlState *)controller->unk31C)->controlling) {
                actor->unk7A = (s32)(((RideControlState *)controller->unk31C)->heading * D_8009FFF0);
                actor->unk76 = actor->unk7A;
                turn = ((RideControlState *)controller->unk31C)->turn;
                if (turn > 180.0f) {
                    turn -= 360.0f;
                }
                turn *= 10.0f;
                actor->unk2E4 = (s32)turn;
                actor->unk2E8 = 1;
                actor->pad66 |= 0x20;
            }
        }
    }
    func_15052590(actor);
    if (actor->unk232 == active) {
        func_15052F9C(actor, 100.0f, joint, 4, 0, next, 0, 0, 0, 0);
    } else if (actor->unk232 == idle && (~D_800D18A0 & D_800CC268) &&
               !func_15072208(actor, 0)) {
        /* The query can change both masks. */
        mask = ~D_800D18A0 & D_800CC268;
        for (i = 0; i < 25; i++) {
            while (!((1 << i) & mask) && i < 25) {
                i++;
            }
            if (i >= 25) {
                break;
            }
            player = &D_800CC2D0[i];
            if (player->unk127 != 255 && !player->unk65 && !player->unk31C->unk19B &&
                !((RideControlState *)player->unk31C)->controlling && !player->unk13C) {
                actor->unk124 = i;
                func_1505327C(actor, 44.0f, 3.2f, active, joint);
                ((RideControlState *)player->unk31C)->timer = 600;
                player->unk31C->unk19E = 0;
                break;
            }
        }
    }
}
