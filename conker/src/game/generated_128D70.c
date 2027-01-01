#include <ultra64.h>
#include "structs.h"

/* Paired actor effects from asm/128D70.s. */

typedef struct {
    f32 x, y, width, height;
    u8 resource, pad11;
    u16 lifetime, flags, value16, alpha;
    u8 style, red, green, blue, value1E, color[5];
    u32 zero24, mask, mode, value30, value34, value38, value3C;
    u8 zero40, value41, pad42[2], slot, pad45[3];
    f32 scaleX, scaleY, offsetX, offsetY;
} PairedEffectSprite;

typedef struct {
    u8 pad[0x130];
    vertex direction;
    vertex origin;
} PairedEffectAim;

extern u8 D_800A1DD0[], D_800A1E34[], D_800BE616;
extern vertex D_800A1DD4[], D_800A1DEC[], D_800A1E04[], D_800A1E1C[];
extern vertex D_800A1E38[], D_800A1E50[], D_800A1E68[], D_800A1E80[];
extern const f32 D_800A1E98, D_800A1E9C, D_800A1EA0, D_800A1EA4, D_800A1EA8, D_800A1EAC;
extern s32 D_800BE9F0;
struct127 *func_1507515C(struct127 *);
f32 func_150ADA68(void);
s32 func_150ADA20(void);
void func_15145EA4(vertex **, vertex **, u8 *, s32);
void func_151450B4(vertex *, vertex *, vertex *);
void *func_151C229C(void *, vertex *, void *, vertex *, u8, void *,
    f32, f32, f32, f32, f32, u8, s32, u8, u8, u8, u8, u8, u8,
    s8, s32, f32, u8, s8, s32, u8, s32);
void *func_151602C0(void *, void *, s32, s32, s32, s32, u8, u8, s32, u8, s32);
void *func_15102B38(u8 *, u8, void *, void *, f32 *, s32, s32, f32, vertex *, s32, s32, s32, u8, s32);
void *func_1515548C(u8 *, s32, s32 *, s32, s32, u8, s32);
void func_1515572C(void *, u8);

/* Emit from one of the two joints selected by the alternating update.
 * A linked player can aim through the plane of the attachment. */
void func_150FB8C0(struct127 *actor, u8 side, f32 age, u8 mode, u8 slot, s32 context) {
    struct127 *linked;
    u8 aimed;
    vertex origin, direction, hit, ray, edge, other;
    vertex *inputs[3], *outputs[3];
    u8 *matrix;
    vertex offset, normal, delta;
    f32 distance;
    vertex *eye;
    u8 mask;
    s8 variant;
    struct { u8 kind; s8 index; u16 duration; u8 flags; } spark;
    s32 point[3];
    f32 scale[2];
    u8 burstMask;
    PairedEffectSprite sprite;
    struct { u8 side; struct108 *camera; } event;

    /* Keep IDO's argument evaluation order on hosts that evaluate right to left. */
#if !defined(__sgi) || defined(__GNUC__)
    f32 sizeRoll, speedRoll, burstSpeedRoll;
    u32 opacityRoll, burstKindRoll, burstOpacityRoll;
#endif

    if (!actor || (side < 0) != 0 || side >= 2) {
        return;
    }
    if (mode) {
        linked = NULL;
        aimed = 0;
    } else {
        linked = func_1507515C(actor);
        if (!linked || !linked->unk31C) {
            return;
        }
        if (((u8 *)linked->unk31C)[0x197]) {
            aimed = 1;
        } else {
            aimed = 0;
        }
    }
    if (!actor->unk1D4) {
        return;
    }
    if (actor->id == 0x23) {
        inputs[0] = &D_800A1E38[side];
        if (aimed) {
            inputs[1] = &D_800A1E68[side];
        } else {
            inputs[1] = &D_800A1E50[side];
        }
        inputs[2] = &D_800A1E80[side];
        matrix = D_800A1E34[side] * 64 + (u8 *)actor->unk1D4;
    } else {
        offset.x = (13.0f - (1.0f + func_150ADA68() * 6.0f)) * (side ? -1 : 1);
        offset.y = D_800A1DEC[side].y;
        offset.z = D_800A1DEC[side].z;
        inputs[0] = &D_800A1DD4[side];
        if (aimed) {
            inputs[1] = &D_800A1E04[side];
        } else {
            inputs[1] = &offset;
        }
        inputs[2] = &D_800A1E1C[side];
        matrix = D_800A1DD0[side] * 64 + (u8 *)actor->unk1D4;
    }
    outputs[0] = &origin;
    outputs[1] = aimed ? &edge : &direction;
    outputs[2] = &other;
    func_15145EA4(inputs, outputs, matrix, aimed ? 3 : 2);
    if (aimed) {
        eye = &((PairedEffectAim *)linked->unk31C)->origin;
        edge.x -= origin.x;
        edge.y -= origin.y;
        edge.z -= origin.z;
        other.x -= origin.x;
        other.y -= origin.y;
        other.z -= origin.z;
        func_151450B4(&edge, &other, &normal);
        delta.x = origin.x - eye->x;
        delta.y = origin.y - eye->y;
        delta.z = origin.z - eye->z;
        distance = (normal.x * delta.x + normal.y * delta.y + normal.z * delta.z) /
                   (normal.x * ((PairedEffectAim *)linked->unk31C)->direction.x +
                    normal.y * ((PairedEffectAim *)linked->unk31C)->direction.y +
                    normal.z * ((PairedEffectAim *)linked->unk31C)->direction.z);
        hit.x = eye->x + distance * ((PairedEffectAim *)linked->unk31C)->direction.x;
        hit.y = eye->y + distance * ((PairedEffectAim *)linked->unk31C)->direction.y;
        hit.z = eye->z + distance * ((PairedEffectAim *)linked->unk31C)->direction.z;
        ray.x = ((PairedEffectAim *)linked->unk31C)->direction.x;
        ray.y = ((PairedEffectAim *)linked->unk31C)->direction.y;
        /* IDO folds this jump and defers the aim flag reload until ray.z. */
        goto finishAimRay;
finishAimRay:
        ray.z = ((PairedEffectAim *)linked->unk31C)->direction.z;
    } else {
        direction.x -= origin.x;
        direction.y -= origin.y;
        direction.z -= origin.z;
    }
    if (!aimed || !linked->camera) {
        mask = 255;
    } else {
        mask = ~(1U << linked->camera->unk23D);
    }
    variant = D_800BE9F0 == 0x34 || D_800BE9F0 == 0x26 ? 5 : 4;
#if !defined(__sgi) || defined(__GNUC__)
    sizeRoll = func_150ADA68();
    speedRoll = func_150ADA68();
    opacityRoll = func_150ADA20();
#endif
    func_151C229C(&origin, aimed ? NULL : &direction, aimed ? &hit : NULL,
                  aimed ? &ray : NULL, aimed ? 1 : 0, NULL, 252.0f, D_800A1E98,
#if defined(__sgi) && !defined(__GNUC__)
                  func_150ADA68() * 20.0f + 75.0f, func_150ADA68() * 250.0f + 502.0f, 50.0f,
                  (u32)func_150ADA20() % 31 + 225,
#else
                  sizeRoll * 20.0f + 75.0f, speedRoll * 250.0f + 502.0f, 50.0f,
                  opacityRoll % 31 + 225,
#endif
                  (s32)(linked ? linked : actor), 1, 1,
                  D_800BE616 ? 0 : 1, 50, 0, 1, variant, 44, age, mask, 0, 0, slot, context);

    if ((actor->unk74 & 15) != 15) {
        if (!(func_150ADA20() & 7)) {
            spark.kind = 3;
            spark.index = -1;
            spark.duration = (u32)func_150ADA20() % 5 + 4;
            spark.flags = 0;
            point[0] = origin.x;
            point[1] = origin.y;
            point[2] = origin.z;
            func_151602C0(&spark, point, (u32)func_150ADA20() % 31 + 70,
                          255, 255, 255, 255, 0, 0, slot, context);
        }
        if (!(func_150ADA20() & 1)) {
            scale[1] = func_150ADA68() * D_800A1E9C + D_800A1EA0;
            scale[0] = func_150ADA68() * D_800A1EA4 + D_800A1EA8;
            if (!aimed || !linked->camera) {
                burstMask = 255;
            } else {
                burstMask = ~(1U << linked->camera->unk23D);
            }
#if !defined(__sgi) || defined(__GNUC__)
            burstKindRoll = func_150ADA20();
            burstOpacityRoll = func_150ADA20();
            burstSpeedRoll = func_150ADA68();
#endif
            func_15102B38((u8 *)actor, actor->id == 0x23 ? D_800A1E34[side] : D_800A1DD0[side],
                          actor->id == 0x23 ? &D_800A1E38[side] : &D_800A1DD4[side],
                          actor->id == 0x23 ? &D_800A1E50[side] : &D_800A1DEC[side], scale,
#if defined(__sgi) && !defined(__GNUC__)
                          (u32)func_150ADA20() % 3 + 4, (u32)func_150ADA20() % 101 + 155,
                          func_150ADA68() * 1012.0f + D_800A1EAC,
#else
                          burstKindRoll % 3 + 4, burstOpacityRoll % 101 + 155,
                          burstSpeedRoll * 1012.0f + D_800A1EAC,
#endif
                          &origin, burstMask,
                          0, -1, slot, context);
        }
    }
    if (aimed && linked->camera) {
        sprite.x = side ? -59.0f : 59.0f;
        sprite.y = 68.0f;
        sprite.width = func_150ADA68() * 20.0f + 40.0f;
        sprite.height = func_150ADA68() * 20.0f + 80.0f;
        sprite.resource = 128;
        sprite.lifetime = (func_150ADA20() & 3) + 5;
        sprite.flags = (side ? 2 : 0) | 0x39;
        sprite.value16 = 3;
        sprite.alpha = 85;
        sprite.style = 0;
        sprite.red = 255;
        sprite.green = 255;
        sprite.blue = 255;
        sprite.value1E = (u32)func_150ADA20() % 56 + 200;
        sprite.color[0] = 255;
#if defined(__sgi) && !defined(__GNUC__)
        /* Keep the first color byte with the randomized sprite fields. */
fillSpriteColor: ;
#endif
        sprite.color[1] = 255;
        sprite.color[2] = 255;
        sprite.color[3] = 255;
        sprite.mask = 0x200004;
        sprite.color[4] = 255;
        sprite.zero24 = 0;
        sprite.mode = 0x1F0601;
        sprite.value30 = 3;
        sprite.value34 = 34;
        sprite.value38 = 128;
        sprite.value3C = 32;
        sprite.zero40 = 0;
        sprite.value41 = 7;
        sprite.slot = linked->camera->unk23D;
        func_1515548C((u8 *)&sprite, 0, NULL, 0, 0, 0, context);
        event.side = side;
        event.camera = linked->camera;
        func_1515572C(&event, 0x37);
    }
}

void func_151C3B0C(void *, f32, f32, f32, f32, u8, u8, u8);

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

s32 func_150FC930(u8 *arg0, s32 owner, s32 context) {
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
