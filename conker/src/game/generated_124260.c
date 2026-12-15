#include <ultra64.h>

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
    u8 *owner;
    u8 identity;
    u8 retained05[3];
    void *children[2];
    u8 retained10[0x64];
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
    AttachedEffectDescriptor150F6DE4 descriptor;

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
        descriptor.height = 1511.0f;
        descriptor.width = 1511.0f;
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
    return effect;
}

s32 func_150F706C() {
    return 0;
}

void func_150F7310(u8 *arg0, u8 *volatile arg1, volatile u8 arg2) {
    u8 *target = arg0 + 0x28;

    if (arg2 == 0x3E) {
        u8 *word_owner = arg1;
        u8 *byte_owner = arg1;

        if ((*(s32 *)target == *(s32 *)word_owner) ||
            (target[4] == byte_owner[4])) {
            func_1516972C(arg0);
        }
    } else {
        func_15149514((s32)arg1, arg2, (s32)target,
                      (s32)(target + 4), (s32)arg0);
    }
}

void func_150F739C(u8 *arg0) {
    u8 *sub = arg0 + 0x28;
    u8 i;

    for (i = 0; i < 2; i++) {
        void *entry = *(void **) (sub + 8 + i * 4);

        if (entry != NULL) {
            func_1516972C(entry);
        }
    }
    func_1514EDF0(arg0, *(s32 *) sub);
}

void func_150F740C(u8 *arg0) {
    func_150F739C(arg0);
    func_1514933C(arg0);
}

void func_150F7438(u8 *arg0) {
    func_150F739C(arg0);
    func_15149368(arg0);
}
