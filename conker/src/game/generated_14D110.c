#include <ultra64.h>
#include "structs.h"
void func_1506160C(struct127 *, u8, u8, u8, u8);
void func_151C9ED4(void *);

/* Restored functions and remaining placeholders for asm/14D110.s. */

extern u8 D_800D1940;
extern f32 D_800A3380, D_800A3384, D_800A3388;
void func_151C9BA0(struct108 *, s32);
void func_151216F8(u8 *);
void func_15048758(f32 *);
f32 sqrtf(f32);

typedef struct {
    u8 pad[32];
    f32 yaw, distance, height, mode, targetY;
    f32 targetYaw, pitch, pitchStart, unused, targetDistance, limit;
    u8 override, follow;
    s8 direction;
    u8 pad4F;
    f32 pitchOverride, yawOffset, distanceOverride;
    u8 pad5C[8];
    s32 timer;
} CameraEntry;

/* Set the camera transition targets for the active actor type. */
void func_1511FC60(struct108 *camera) {
    s32 type = camera->unk23E;
    CameraEntry *state = (CameraEntry *)((u8 *)camera + 0x740);

    *(s16 *)((u8 *)camera + 0x84A) = 60;
    if ((camera->unk5F0 & 2) || camera->unk23E == 9 || camera->unk23E == 56 ||
            camera->unk23E == 57 || camera->unk23E == 55 || camera->unk23E == 59) {
        /* Retail writes both values on this path. */
        ((volatile CameraEntry *)state)->follow = 0;
        state->follow = 1;
    } else {
        state->follow = 1;
    }
    ((u8 *)camera)[0x84C] = 0;
    if (*(s32 *)((u8 *)camera + 0x34) == 64) {
        state->targetYaw = camera->unk37C;
    } else if (state->follow) {
        if (camera->unk23E == 9 || camera->unk23E == 56 ||
            camera->unk23E == 57 || camera->unk23E == 55 || camera->unk23E == 59 ||
            camera->unk23E == 21 || camera->unk23E == 38 || camera->unk23E == 58) {
            state->targetYaw = (*(u16 *)((u8 *)camera->unk3D0 + 0x7A) -
                                *(s16 *)((u8 *)camera->unk3D4 + 0x12) + 0xC000) * (360.0f / 65536.0f);
        } else if (D_800D1940 == 66 && type == 26) {
            state->targetYaw = *(f32 *)((u8 *)camera->unk3D0 + 64);
        } else {
            state->targetYaw = *(f32 *)((u8 *)camera->unk3D0 + 64) - 180.0f;
        }
    } else {
        state->targetYaw = camera->unk37C;
        *(s32 *)((u8 *)camera + 0x84) &= ~0x280;
    }
    if (type == 9 || type == 56 || type == 57 || type == 55 ||
        type == 59 || type == 21 || type == 38 || type == 58) {
        state->pitch = 0.0f;
        state->pitchStart = 0.0f;
        func_151C9BA0(camera, type);
        ((u8 *)camera)[0x84C] = 1;
    } else if (type == 2 || type == 19) {
        state->pitch = 0.0f;
        state->pitchStart = 0.0f;
    } else if (type != 28) {
        if (type == 52) {
            state->pitch = 0.0f;
            state->pitchStart = 0.0f;
        } else if (type == 15) {
            state->pitch = 27.0f;
            state->pitchStart = 27.0f;
            state->targetYaw = *(f32 *)((u8 *)camera->unk3D0 + 64) + 225.0f;
        } else {
            state->pitch = 0.0f;
            state->pitchStart = 0.0f;
        }
    }
    func_151216F8(((u8 *)camera));
    func_15048758(&state->targetYaw);
    if (state->override) {
        state->pitch = state->pitchOverride;
        state->pitchStart = state->pitchOverride;
        state->targetDistance = state->distanceOverride;
        state->targetYaw += state->yawOffset;
    }
    state->yaw = camera->unk37C;
    state->mode = camera->unk134;
    if (((u8 *)camera)[0x92C]) {
        state->distance = sqrtf((camera->unk2BC - camera->unk2F8) *
                               (camera->unk2BC - camera->unk2F8) +
                               (camera->unk2C4 - camera->unk300) *
                               (camera->unk2C4 - camera->unk300));
        state->height = *(f32 *)((u8 *)camera + 0x344);
        state->targetY = camera->unk354;
    } else {
        state->distance = camera->unk374;
        state->height = camera->unk348;
        state->targetY = camera->unk354;
    }
    camera->unk35C = camera->unk2C0;
    camera->unk354 = camera->unk2C0;
    state->targetDistance = 110.0f;
    camera->unk348 = 30.0f;
    *(f32 *)((u8 *)camera->unk3D4 + 364) = state->targetYaw;
    if (type == 0 || type == 12 || type == 9 || type == 56 || type == 57 || type == 55 ||
        type == 59 || type == 21 || type == 38 || type == 58) {
        camera->unk348 += 30.0f;
    }
    state->timer = 0;
    camera->unk73C = 1;
    if (camera->unk23C) {
        state->targetYaw = *(f32 *)((u8 *)camera->unk3D0 + 64) - 180.0f;
        camera->unk37C = state->targetYaw;
        camera->unk39C = camera->unk37C * D_800A3380;
        camera->unk194 = *(f32 *)((u8 *)camera + 0x198);
        camera->unk18C = camera->unk190;
    }
    if (state->targetDistance < *(f32 *)((u8 *)camera + 0x370)) {
        state->limit = state->targetDistance * D_800A3384;
        state->direction = -1;
    } else {
        state->limit = state->targetDistance * D_800A3388;
        state->direction = 1;
    }
    if (type == 10 || type == 2 || type == 18 || type == 3 || type == 52) {
        state->limit = camera->unk374;
        state->direction = -1;
    }
    *(s32 *)((u8 *)camera + 0x84) &= ~0x280;
    camera->unk374 = state->targetDistance;
}

s32 func_15120158() {
    return 0;
}

#pragma GLOBAL_ASM("asm/nonmatchings/generated_14D110/func_15121490.s")

extern s32 D_800BE9F0;

/* Select the actor type's default motion parameters and optional flag. */
void func_151216F8(u8 *actor) {
    s32 type = actor[0x23E];

    if (type != 0) {
        if (type == 0x34) {
            *(f32 *)(actor + 0x190) = 80.0f;
            *(f32 *)(actor + 0x784) = 350.0f;
        } else if (type == 0x3B && (D_800BE9F0 == 0x41 || D_800BE9F0 == 0x3C)) {
            *(f32 *)(actor + 0x190) = -12.0f;
            *(f32 *)(actor + 0x99C) = -28.0f;
            *(f32 *)(actor + 0x784) = 106.0f;
        } else if (type == 2 || type == 0xA || type == 0x13) {
            *(u32 *)(actor + 0x84) |= 0x80;
            *(f32 *)(actor + 0x190) = 10.0f;
            *(f32 *)(actor + 0x784) = 135.0f;
            *(f32 *)(actor + 0x99C) = 0.0f;
        } else if (type == 0x12 && D_800BE9F0 == 0x3C) {
            *(f32 *)(actor + 0x190) = 10.0f;
            *(f32 *)(actor + 0x784) = 180.0f;
            *(f32 *)(actor + 0x99C) = 0.0f;
        } else if (type == 0xF) {
            *(f32 *)(actor + 0x190) = 10.0f;
            *(f32 *)(actor + 0x784) = 480.0f;
            *(f32 *)(actor + 0x99C) = 0.0f;
        } else if (type == 0x38) {
            *(f32 *)(actor + 0x784) = 110.0f;
            *(f32 *)(actor + 0x190) = 5.0f;
            *(f32 *)(actor + 0x99C) = 0.0f;
        } else if (type == 0x15) {
            *(f32 *)(actor + 0x784) = 110.0f;
            *(f32 *)(actor + 0x190) = 25.0f;
            *(f32 *)(actor + 0x99C) = 0.0f;
        } else {
            *(f32 *)(actor + 0x190) = 5.0f;
            *(f32 *)(actor + 0x784) = 75.0f;
            *(f32 *)(actor + 0x99C) = 0.0f;
        }
    } else {
        *(f32 *)(actor + 0x784) = 90.0f;
        *(f32 *)(actor + 0x190) = 25.0f;
        *(f32 *)(actor + 0x99C) = 0.0f;
    }
}

typedef struct {
    u8 pad0[0x2C];
    f32 angle;
    u8 pad30[0x1C];
    u8 active;
} ResetView151218C4;

typedef struct {
    u8 pad0[0x34];
    s32 kind;
    u8 pad38[0xFC];
    s32 angleInteger;
    u8 pad138[0x58];
    f32 reset190;
    u8 pad194[0x4];
    f32 reset198;
    u8 pad19C[0xA1];
    u8 commandByte;
    u8 pad23E[0x10A];
    f32 distance348;
    u8 pad34C[0x20];
    u16 *resourceFlags;
    u8 pad370[0x4];
    f32 distance374;
    u8 pad378[0x58];
    struct127 *commandTarget;
    struct127 *target;
    u8 pad3D8[0x324];
    s32 mode;
    u8 pad700[0x3C];
    s16 state;
    u8 pad73E[0x2];
    ResetView151218C4 view;
    u8 pad790[0xBA];
    s16 timer;
    u8 cleanupPending;
    u8 pad84D[0x4B];
    f32 reset898;
    f32 reset89C;
    u8 pad8A0[0xFC];
    f32 reset99C;
} ResetActor151218C4;

/* Reset the actor's view state unless its resource blocks the reset. */
void func_151218C4(volatile ResetActor151218C4 *actor) {
    volatile ResetView151218C4 *view;

    if ((*actor->resourceFlags & 0x10) == 0) {
        if (actor->kind == 0x40) {
            if (actor->mode == 0xF) {
                actor->reset898 = 0.0f;
                actor->reset89C = 0.0f;
            }
            actor->target->unk198 = 0;
            actor->state = 0;
            actor->timer = 0x3C;
            view = &actor->view;
        } else {
            actor->timer = 0x3C;
            actor->state = 3;
            view = &actor->view;
        }
        actor->distance374 = 200.0f;
        actor->distance348 = 100.0f;
        actor->angleInteger = (s32)view->angle;
        view->active = 0;
        ((ResetActor151218C4 *)actor)->reset190 = 0.0f;
        ((ResetActor151218C4 *)actor)->reset99C = 0.0f;
        ((ResetActor151218C4 *)actor)->reset198 = 0.0f;
        func_1506160C(actor->commandTarget, 2, 0xFF, 0x20,
                      ((ResetActor151218C4 *)actor)->commandByte);
        if (actor->cleanupPending != 0) {
            func_151C9ED4((void *)actor);
            actor->cleanupPending = 0;
        }
    }
}
