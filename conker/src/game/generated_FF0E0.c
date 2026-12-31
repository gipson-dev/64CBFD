#include <ultra64.h>
#include "structs.h"
typedef struct { f32 x, y, z; } CommandVector;
typedef struct { CommandVector position; f32 value; } ActorCommandPayload;
typedef struct { u8 pad0[0x18]; CommandVector position; u8 pad24[0x18]; f32 value; void *owner; u8 flags; } ActorCommandState;
extern CommandVector D_800A5480;
void func_1516972C(struct102 *actor);


/* Actor commands and six directional samples for asm/FF0E0.s. */

typedef struct {
    u8 pad00[9], hidden, pad0A[4];
    s16 x, y, z;
    u8 pad14[0x1B], intensity;
} ProjectedPoint;
typedef struct {
    u8 pad00[0x14];
    ProjectedPoint *point;
} ProjectedHandle;
typedef struct {
    CommandVector origin, angles, velocity;
    ProjectedHandle *handles[6];
    f32 scale;
    void *owner;
    u8 flags;
} ProjectionState;
extern f32 D_800BE9A4;
extern CommandVector D_800A08F0[];
extern void func_150A8050(f32 [4][4], f32, f32, f32);
extern void func_150A7960(f32 [4][4], f32, f32, f32, f32 *, f32 *, f32 *);
extern s32 func_150AC9C0(f32, f32, f32, f32, f32, f32, s32, void *,
                         f32 *, f32 *, f32 *, f32 *, s32 *, s32, f32);

typedef struct { u8 pad[40]; ProjectionState state; } ProjectionActor;

/* Rotate the six sample directions and update each attached point on a hit.
 * Inactive actors and misses hide the point but retain its last coordinates. */
void func_150D1C30(ProjectionActor *actor) {
    ProjectionState *state = &actor->state;
    ProjectedHandle *inactive;
    f32 matrix[4][4];
    s32 i;
    CommandVector direction;
    CommandVector position;
    f32 factor;
    ProjectedHandle *handle;

    if (state->flags & 1) {
        actor->state.angles.x += actor->state.velocity.x * D_800BE9A4;
        actor->state.angles.y += actor->state.velocity.y * D_800BE9A4;
        actor->state.angles.z += actor->state.velocity.z * D_800BE9A4;
        func_150A8050(matrix, actor->state.angles.x, actor->state.angles.y, actor->state.angles.z);
        for (i = 0; i < 6; i++) {
            handle = state->handles[i];
            if (handle) {
                func_150A7960(matrix, D_800A08F0[i].x, D_800A08F0[i].y, D_800A08F0[i].z,
                              &direction.x, &direction.y, &direction.z);
                if (func_150AC9C0(actor->state.origin.x, actor->state.origin.y, actor->state.origin.z,
                                  direction.x, direction.y, direction.z, 0, 0,
                                  &position.x, &position.y, &position.z, &factor, 0, 0, 0.0f)) {
                    handle->point->hidden = 0;
                    handle->point->x = position.x;
                    handle->point->y = position.y;
                    handle->point->z = position.z;
                    handle->point->intensity = actor->state.scale * factor;
                } else {
                    handle->point->hidden = 1;
                }
            }
        }
    } else {
        for (i = 0; i < 6; i++) {
            inactive = state->handles[i];
            if (inactive) inactive->point->hidden = 1;
        }
    }
}

/* Apply a position payload, owner flag command, reset or actor release. */
void func_150D1F6C(struct260 *actor, s32 payloadAddress, u8 command) {
    void *payload = (void *)payloadAddress;
    ActorCommandState *state;
    state = (ActorCommandState *)((u8 *)actor + 0x28);
    if (command == 0x32) {
        state->position = ((ActorCommandPayload *)payload)->position;
        state->value = ((ActorCommandPayload *)payload)->value;
        /* Separate exits leave the return-address reloads in the branch delay slots. */
        goto positionCopied;
positionCopied:
        return;
    } else if (command == 0x30 || command == 0x31) {
        if (payload == state->owner) {
            if (command == 0x30) {
                state->flags |= 1;
            } else {
                state->flags &= ~1;
                goto flagCleared;
flagCleared:
                return;
            }
        }
    } else if (command == 0x4E) {
        *(CommandVector *)((u8 *)actor + 0x40) = D_800A5480;
    } else if (command == 0x4F) {
        func_1516972C((struct102 *)actor);
    }
}

void func_150D2054(void *arg0) {
    s32 base = (s32) arg0 + 0x28;
    s32 i = 0;

    do {
        void *entry = ((void **) base)[i + 9];

        if (entry != 0) {
            func_1516972C(entry);
        }
    } while ((i = (u8) (i + 1)) < 6);
}

s32 func_150D20B0(s32 arg0) {
    func_150D2054((void *) arg0);
    func_15149368(arg0);
}

s32 func_150D20DC(s32 arg0) {
    func_150D2054((void *) arg0);
    func_1514933C(arg0);
}
