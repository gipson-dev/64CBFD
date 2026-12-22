#include <ultra64.h>
#include "structs.h"

/* Paired actor effects from asm/128D70.s. */

#pragma GLOBAL_ASM("asm/nonmatchings/generated_128D70/func_150FB8C0.s")

void func_151C3B0C(void *, f32, f32, f32, f32, s32, s32, s32);

/* Exclude the linked actor's camera only while its identity is still valid. */
void func_150FC368(u8 *effect) {
    struct127 *actor = *(struct127 **)(effect + 0x1A0);
    u8 mask;

    /* Read the unique ID as a byte to preserve the comparison load order. */
    if (!actor || !actor->interaction_state || actor->id == 0xFF ||
        effect[0x1A4] != ((u8 *)actor)[0x3B] || !actor->unk31C ||
        actor->unk31C->unk84 || actor->unk127 == 0xFF || !actor->camera) {
        mask = 0xFF;
    } else {
        mask = 0xFF & ~(1U << actor->camera->unk23D);
    }
    func_151C3B0C(effect, 1.0f, 1.0f, 0.6f, 0.0f, 0xFF, 0xFF, mask);
}

typedef struct {
    struct127 *owner;
    u8 ownerId;
    f32 delay;
    u8 side, mode;
    void *child;
    s16 timer;
    s8 player;
    struct127 *linked;
    u8 linkedId, state;
} PairedEffectPayload;

typedef struct {
    u8 kind, context, pad02[10], slot, flags;
    s16 lifetime;
    u8 pad10[24];
    PairedEffectPayload payload;
} PairedEffect;

typedef struct {
    u8 kind;
    s8 first, second;
    u8 pad03;
    s16 duration;
    u8 player, pad07;
    f32 values[12];
} PlayerEffectDescriptor;

extern const f32 D_800A1EB0, D_800A1EB4, D_800A1EB8, D_800A1EBC, D_800A1EC0;
extern const f32 D_800A1EC4, D_800A1EC8, D_800A1ECC, D_800A1ED0;
void *func_15149130(s16, s8, s8, s8, u8, u8, s32, u8, s32);
void *memcpy(void *, const void *, u32);
void *func_15164780(u8 *, s32, u8, s32);

/* Update callback 0x27 and event callback 0x25 share this payload.
 * Retail copies all 32 bytes, including untouched alignment gaps. */
void func_150FC438(void *owner, struct127 *linked, u8 mode, u8 state) {
    PairedEffectPayload payload;
    PairedEffect *effect;
    PairedEffectPayload *stored;
    PlayerEffectDescriptor descriptor;

    payload.owner = owner;
    payload.ownerId = ((struct127 *)owner)->unique_id;
    payload.delay = 0.0f;
    payload.side = 0;
    payload.mode = mode;
    payload.child = NULL;
    payload.timer = 0;
    payload.state = state;
    if (linked && linked->camera) {
        payload.player = linked->camera->unk23D;
    } else {
        payload.player = -1;
    }
    payload.linked = linked;
    if (linked) {
        payload.linkedId = linked->unique_id;
    } else {
        payload.linkedId = 255;
    }
    effect = func_15149130(300, -1, 0x27, -1, 0, 0x25, sizeof(payload), 255, 1);
    if (effect) {
        stored = &effect->payload;
        memcpy(stored, &payload, sizeof(payload));
        if (linked && linked->camera) {
            descriptor.kind = 4;
            descriptor.first = -1;
            descriptor.second = -1;
            descriptor.duration = 300;
            descriptor.player = linked->camera->unk23D;
            descriptor.values[0] = 12.0f;
            descriptor.values[1] = 20.0f;
            descriptor.values[2] = 19.0f;
            descriptor.values[3] = D_800A1EB0;
            descriptor.values[4] = D_800A1EB4;
            descriptor.values[5] = D_800A1EB8;
            descriptor.values[6] = D_800A1EBC;
            descriptor.values[7] = D_800A1EC0;
            descriptor.values[8] = D_800A1EC4;
            descriptor.values[9] = D_800A1EC8;
            descriptor.values[10] = D_800A1ECC;
            descriptor.values[11] = D_800A1ED0;
            stored->child = func_15164780((u8 *)&descriptor, 0, 255, 1);
        }
    }
}

extern u8 D_800C35EA;
extern f32 D_800BE9A4;
extern s32 D_800BE9E4;
void func_150FB8C0(struct127 *, u8, f32, u8, u8, s32);
f32 func_150ADA68(void);
s32 func_150ADA20(void);
u8 *func_151D8868(u8 *, s32, u8, s32);

/* Catch up missed emissions in alternating order. The timed player
 * request has a separate countdown and consumes three random draws. */
void func_150FC614(PairedEffect *effect) {
    PairedEffectPayload *payload = &effect->payload;
    struct127 *owner = payload->owner;
    struct {
        u8 kind, pad1;
        u16 duration;
        u8 strength, mask;
        s8 index;
        u8 pad7;
    } request;

    if (!owner->interaction_state || owner->id == 255 ||
        owner->unique_id != payload->ownerId || D_800C35EA == 1) {
        effect->lifetime = -1;
        return;
    }
    if (owner->unk84.uh != payload->state) {
        effect->lifetime = -1;
        return;
    }
    payload->delay -= D_800BE9A4;
    while (payload->delay < 0.0f) {
        func_150FB8C0(owner, payload->side, -payload->delay, payload->mode,
                      effect->slot, effect->context);
        payload->side ^= 1;
        if (payload->linked && payload->linked->unk31C) {
            payload->linked->unk31C->unk1AA++;
        }
        payload->delay += 4.0f + func_150ADA68() * 4.0f;
    }
    if (payload->player != -1) {
        payload->timer -= D_800BE9E4;
        if (payload->timer < 0) {
            request.kind = 1;
            func_150ADA20();
            request.duration = 30;
            request.mask = 1 << payload->player;
            request.strength = (u32)func_150ADA20() % 6 + 3;
            request.index = -1;
            func_151D8868((u8 *)&request, 0, effect->slot, effect->context);
            func_150ADA20();
            payload->timer = 250;
        }
    }
}

typedef union {
    struct { struct127 *actor; u8 id; } removed;
    struct { struct127 *first, *second; u8 firstId, secondId; } swap;
} PairedEffectEvent;

void func_1516972C(struct102 *);

/* Removal accepts a pointer or ID match. A swap updates only the first
 * matching reference, giving the owner priority over the linked actor. */
void func_150FC818(PairedEffect *effect, PairedEffectEvent *event, u8 kind) {
    PairedEffectPayload *payload = &effect->payload;

    if (kind == 0) {
        struct127 *removed = event->removed.actor;
        struct127 *owner = payload->owner;
        if (owner == removed || payload->ownerId == event->removed.id) {
            func_1516972C((struct102 *)effect);
        } else if (payload->linked &&
                   (removed == payload->linked || payload->linkedId == event->removed.id)) {
            func_1516972C((struct102 *)effect);
        }
    } else if (kind == 0x2D) {
        if (payload->owner == event->swap.first) {
            payload->owner = event->swap.second;
            payload->ownerId = event->swap.secondId;
        } else if (payload->owner == event->swap.second) {
            payload->owner = event->swap.first;
            payload->ownerId = event->swap.firstId;
        } else if (payload->linked) {
            if (payload->linked == event->swap.first) {
                payload->linked = event->swap.second;
                payload->linkedId = event->swap.secondId;
            } else if (payload->linked == event->swap.second) {
                payload->linked = event->swap.first;
                payload->linkedId = event->swap.firstId;
            }
        }
    }
}

s32 func_150FC930(u8 *arg0, u8 arg1, u8 arg2) {
    u8 temp_v0 = *(arg0 + 4);

    if ((temp_v0 == 0x12) || (temp_v0 == 0x23) || (temp_v0 == 0x73) || (temp_v0 == 0x8A)) {
        return 0;
    }
    return 1;
}

s32 func_150FC974(u8 *arg0) {
    u8 *temp_a1 = arg0;

    if (*(s32 volatile *)(temp_a1 + 0x38) != 0) {
        func_1516972C(*(struct102 *volatile *)(temp_a1 + 0x38));
    }
}

s32 func_150FC9A4(s32 arg0) {
    func_150FC974((u8 *)arg0);
    func_1514933C(arg0);
}

s32 func_150FC9D0(s32 arg0) {
    func_150FC974((u8 *)arg0);
    func_15149368(arg0);
}
