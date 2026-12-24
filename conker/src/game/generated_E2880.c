#include <ultra64.h>
#include "structs.h"

/* Owner-linked effect creation, emission and lifetime callbacks. */

s32 func_151D2B4C();

typedef struct {
    u8 *owner;
    u8 ownerId;
    f32 value0;
    f32 value1;
} OwnerDefaultLifetimePayload;
void *func_15149130(s16, s8, s8, s8, u8, u8, s32, u8, s32);
void *memcpy(void *, const void *, u32);
void func_151D2AB0(s32);

/* Create the owner-linked record, using 300 for the default lifetime. */
void *func_150B53D0(u8 *owner, s16 lifetime, u8 priority, s32 mode) {
    u8 *created;
    OwnerDefaultLifetimePayload payload;

    if (owner == NULL) {
        return NULL;
    }
    payload.owner = owner;
    payload.ownerId = owner[0x3B];
    payload.value0 = 0.0f;
    payload.value1 = 0.0f;
    created = func_15149130(lifetime == -1 ? 300 : lifetime, -1, 0x24, -1,
                           lifetime == -1 ? 0 : 1, 0x23, sizeof(payload), priority, mode);
    if (created != NULL) {
        memcpy(created + 0x28, &payload, sizeof(payload));
        func_151D2AB0(6);
    }
    return created;
}

extern f32 D_800BE9A4;
s32 func_150ADA20(void);
f32 func_150ADA68(void);
void func_1502EA98(u8 *, u32, u32, u32, u32, s32, s32);
void *func_15107700(struct127 *, s16, s16, s16, s32, f32, f32, s16, s16, u8 *, u8, s32);
void func_15107B78(struct127 *, s16, s16, u8, s32);

/* Refresh the owner's color and advance its two emission rates independently. */
void func_150B54A8(struct260 *record) {
    OwnerDefaultLifetimePayload *state;
    u8 *owner;
    u8 color[4];
    u32 angle0, angle1, duration;
    f32 draw;

    state = (OwnerDefaultLifetimePayload *)((u8 *)record + 0x28);
    owner = state->owner;
    if (*(s32 *)owner == 0 || state->ownerId != owner[0x3B] || owner[4] == 255) {
        record->unkE = -1;
        return;
    }
    func_1502EA98(owner, 255, 255, 255, 30, 0, 10);
    draw = func_150ADA68();
    state->value0 += (0.256f + draw * 0.296f) * D_800BE9A4;
    while (state->value0 > 1.0f) {
        color[0] = 186;
        color[1] = 210;
        color[2] = 255;
        color[3] = func_150ADA20() % 126U + 130;
        angle0 = func_150ADA20();
        angle1 = func_150ADA20();
        duration = func_150ADA20();
        draw = func_150ADA68();
        func_15107700((struct127 *)owner, angle0 & 255, angle1 % 101U - 63, (duration & 15) + 15,
                      4, 129.0f, draw * 75.0f + 35.0f, 0, 1, color, record->pad0[12], record->pad0[1]);
        state->value0 -= 1.0f;
    }
    draw = func_150ADA68();
    state->value1 += (0.209f + draw * 0.18400002f) * D_800BE9A4;
    while (state->value1 > 1.0f) {
        /* The second effect uses the angle temporaries in reverse order. */
        angle1 = func_150ADA20();
        angle0 = func_150ADA20();
        func_15107B78((struct127 *)owner, angle1 & 255, angle0 % 101U - 63, record->pad0[12], record->pad0[1]);
        state->value1 -= 1.0f;
    }
}

void func_150B57C4(s32 arg0) {
    func_151D2B4C(6);
}

s32 func_150B57E8(s32 arg0) {
    func_150B57C4(arg0);
    func_1514933C(arg0);
}

s32 func_150B5814(s32 arg0) {
    func_150B57C4(arg0);
    func_15149368(arg0);
}

typedef struct {
    s32 value;
    u8 tag;
} OwnerReference;

void func_1516972C(struct102 *owner);

typedef struct
#ifdef __GNUC__
__attribute__((__may_alias__))
#endif
{
    s32 first, second;
    u8 firstId, secondId;
} LinkSwap;

/* Event packets use different layouts for removal and link replacement. */
void func_150B5840(struct260 *owner, s32 pairAddress, u8 command) {
    u8 *packet = (u8 *)pairAddress;
    OwnerReference *link;
    s32 first;

    link = (OwnerReference *)((u8 *)owner + 0x28);
    if (command == 0) {
        first = *(s32 *)packet;
        if (first == link->value || link->tag == packet[4]) {
            func_1516972C((struct102 *)owner);
        }
    } else {
        if (command == 0x2D) {
            const LinkSwap *swap = (const LinkSwap *)packet;
            if (link->value == swap->first) {
                link->value = swap->second;
                link->tag = swap->secondId;
            } else if (link->value == swap->second) {
                link->value = swap->first;
                link->tag = swap->firstId;
            }
        }
    }
}
