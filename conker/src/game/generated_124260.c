#include <ultra64.h>
#include "structs.h"

void func_1516972C(struct102 *object);
void func_15149514(s32 owner, u8 event, s32 target, s32 identity, s32 object);

/* Non-matching placeholders for the text-only asm slice asm/124260.s. */

s32 func_150F6DB0(u8 *arg0) {
    struct { u8 *ptr; u8 value; } temp;

    temp.ptr = arg0;
    temp.value = *(u8 *)(arg0 + 0x3B);
    func_151494E0(&temp, 0x3E);
}

typedef struct { f32 x, y, z; } EffectRayVector;

typedef struct {
    u32 flags;
    s32 field04;
    s16 mode08, lifetime;
    s32 field0C, field10;
    u8 color14, color15, color16, color17, color18;
    u8 color19, color1A, color1B, color1C, mode1D;
    s16 enabled1E, opacity20, enabled22;
    f32 scale, width, height;
    EffectRayVector position, velocity, acceleration;
    f32 field54;
    u32 renderFlags;
    s32 field5C;
    s8 startCallback, transformCallback, updateCallback, callback63;
    s8 callback64, callback65;
    u8 callback66;
    u8 retained67;
    s16 field68;
    u8 retained6A[2];
    f32 field6C;
} AttachedEffectDescriptor150F6DE4;

typedef struct {
    u8 retained00[0x40];
    EffectRayVector position;
    u8 retained4C[0x28];
    s8 callback;
} AttachmentChild;

typedef struct {
    u8 *target;
    u8 retained04[4];
    EffectRayVector point;
    u8 retained14[0x45];
    u8 hit;
    u8 retained5A[10];
} AttachmentTrace;

typedef struct {
    u8 *owner;
    u8 identity;
    u8 retained05[3];
    AttachmentChild *children[2];
    AttachmentTrace trace;
    u8 state;
    u8 retained75[3];
} AttachedEffectPayload150F6DE4;

extern EffectRayVector D_800A5480;
void *func_15130280(void *, u8, void *, s32, u8, s32);
void *func_15149130(s16, s8, s8, s8, u8, u8, s32, u8, s32);
void *memcpy(void *, const void *, u32);

/* Allocate an owner attachment and record its blue and red child effects. */
void *func_150F6DE4(u8 *owner) {
    AttachedEffectPayload150F6DE4 payload;
    u8 i;
    AttachedEffectPayload150F6DE4 *stored;
    u8 *effect;

    /* Retail copies the entire payload, including bytes it leaves untouched. */
    payload.owner = owner;
    payload.identity = owner[0x3B];
    for (i = 0; i < 2; i++) {
        payload.children[i] = NULL;
    }
    payload.state = 0;

    effect = func_15149130(300, -1, 0x43, -1, 0, 0x37, sizeof(payload), 255, 1);
    if (effect != NULL) {
        stored = (AttachedEffectPayload150F6DE4 *)(effect + 0x28);
        memcpy(stored, &payload, sizeof(payload));

        {
            AttachedEffectDescriptor150F6DE4 descriptor;

            descriptor.mode08 = 0x4417;
            descriptor.flags = 0x200004;
            descriptor.field04 = 0;
            descriptor.lifetime = 300;
            descriptor.field0C = 0;
            descriptor.field10 = 0;
            descriptor.color14 = 255;
            descriptor.color15 = 255;
            descriptor.color16 = 255;
            descriptor.color17 = 255;
            descriptor.color1C = 255;
            descriptor.width = descriptor.height = 1511.0f;
            descriptor.position = D_800A5480;
            descriptor.velocity = D_800A5480;
            descriptor.acceleration = D_800A5480;
            descriptor.enabled1E = 1;
            descriptor.opacity20 = 255;
            descriptor.enabled22 = 1;
            descriptor.field54 = 0.0f;
            descriptor.scale = 1.0f;
            descriptor.renderFlags = 0x64C000;
            descriptor.startCallback = 8;
            descriptor.transformCallback = 6;
            descriptor.updateCallback = -1;
            descriptor.callback63 = -1;
            descriptor.callback64 = 3;
            descriptor.callback65 = 0;
            descriptor.field5C = 0;
            descriptor.callback66 = 255;
            descriptor.field68 = 10;
            descriptor.mode1D = 100;
            descriptor.field6C = 20.0f;
            descriptor.color18 = 0;
            descriptor.color19 = 0;
            descriptor.color1A = 255;
            descriptor.color1B = 255;
            stored->children[0] = func_15130280(&descriptor, 1, NULL, 0, effect[0xC], effect[1]);

            descriptor.color18 = 255;
            descriptor.color19 = 0;
            descriptor.color1A = 0;
            descriptor.color1B = 255;
            stored->children[1] = func_15130280(&descriptor, 1, NULL, 0, effect[0xC], effect[1]);
        }
    }
    return effect;
}

extern u8 D_800C35EA;
extern EffectRayVector D_800D9A50;
void func_15145740(u8 *, EffectRayVector *, EffectRayVector *, EffectRayVector *, f32);
void func_15081690(u8 *, f32, f32, f32, f32, f32, f32,
                   AttachmentTrace *, f32, s32, s32, s32, s32, s32, s32);
s32 func_1506196C(u8 *, s32);
void func_1502EA98(u8 *, u32, u32, u32, u32, s32, s32);

/* Callback 0x43 traces from the owner and selects the blue or red child. */
void func_150F706C(u8 *effect) {
    AttachedEffectPayload150F6DE4 *payload = (AttachedEffectPayload150F6DE4 *)(effect + 0x28);
    u8 *owner = payload->owner;
    EffectRayVector origin;
    EffectRayVector point;

    if (*(s32 *)owner == 0 || payload->identity != owner[0x3B]) {
        *(s16 *)(effect + 0xE) = -1;
        return;
    }
    if (D_800C35EA == 1) {
        if (payload->children[0] != NULL && payload->children[1] != NULL) {
            payload->children[0]->callback = 3;
            payload->children[1]->callback = 3;
        }
        return;
    }

    origin.x = *(f32 *)(owner + 0x14);
    origin.y = *(f32 *)(owner + 0x18) + 46.0f;
    origin.z = *(f32 *)(owner + 0x1C);
    func_15145740(owner, &D_800D9A50, NULL, NULL, 0.0f);
    D_800D9A50.x *= 0.001f;
    D_800D9A50.y *= 0.001f;
    D_800D9A50.z *= 0.001f;
    func_15081690(owner, origin.x, origin.y, origin.z,
                  D_800D9A50.x, D_800D9A50.y, D_800D9A50.z,
                  &payload->trace, 5000.0f, 0, 0, 1, -1, 0, 0);
    payload->state |= 1;

    if (payload->children[0] != NULL && payload->children[1] != NULL) {
        if (payload->trace.hit == 0) {
            payload->children[0]->callback = payload->children[1]->callback = 3;
            return;
        }
        point = payload->trace.point;
        payload->children[1]->position = point;
        payload->children[0]->position = point;
        if (payload->trace.hit == 1) {
            payload->children[0]->callback = -1;
            payload->children[1]->callback = 3;
        } else if (func_1506196C(payload->trace.target, 0) < 255) {
            payload->children[0]->callback = -1;
            payload->children[1]->callback = 3;
        } else {
            func_1502EA98(payload->trace.target, 255, 0, 0, 127, 0, 16);
            payload->children[0]->callback = 3;
            payload->children[1]->callback = -1;
        }
    }
}

void func_150F7310(struct260 *object, s32 owner, volatile u8 event) {
    u8 *target = (u8 *)object + 0x28;

    if (event == 0x3E) {
        /* Index the argument slot to reload the packet address. A word match skips the ID read. */
        if (*(s32 *)target == *(s32 *)owner || target[4] == ((u8 *)(&owner)[0])[4]) {
            func_1516972C((struct102 *)object);
        }
    } else {
        func_15149514(owner, event, (s32)target, (s32)(target + 4), (s32)object);
    }
}

void func_150F739C(u8 *owner) {
    u8 *resources = owner + 0x28;
    s32 i;

    /* Retail narrows the increment before the signed bounds check. */
    for (i = 0; i < 2; i = (u8)(i + 1)) {
        void *entry = *(void **)(resources + 8 + i * 4);

        if (entry != NULL) {
            func_1516972C(entry);
        }
    }
    func_1514EDF0(owner, *(s32 *)resources);
}

void func_150F740C(u8 *arg0) {
    func_150F739C(arg0);
    func_1514933C(arg0);
}

void func_150F7438(u8 *arg0) {
    func_150F739C(arg0);
    func_15149368(arg0);
}
