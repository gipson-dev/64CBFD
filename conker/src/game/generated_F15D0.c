#include <ultra64.h>
#include "structs.h"

typedef struct { f32 x, y, z; } BindingVector150C4120;
typedef struct { s32 values[4]; } BindingPalette150C4120;
typedef struct {
    u8 *actor;
    u8 identity;
    u8 pad05[3];
    f32 primaryTimer;
    u8 *effect;
    f32 secondaryTimer;
    s16 selector;
    u8 state;
    u8 pad17;
    s32 soundHandle;
} BindingPayload150C4120;
typedef struct {
    u8 first, second, width, height;
    f32 scale, horizontal, vertical;
} BindingRandom150C4120;
typedef struct {
    u32 flags00, zero04;
    s16 code08, lifetime;
    u32 zero0C, zero10;
    u8 rgba14[4], rgba18[4];
    u8 value1C, paletteIndex;
    s16 value1E, value20, value22;
    f32 scale, extentX, extentY;
    BindingVector150C4120 first, second, third;
    f32 zero54;
    u32 flags58, zero5C;
    u8 value60, value61, value62;
    s8 value63, value64, value65;
    u8 value66, pad67;
    s16 zero68;
    u8 pad6A[2];
    f32 coefficient;
} BindingDefinition150C4120;
extern BindingPalette150C4120 D_800A0340;
extern BindingVector150C4120 D_800A5480;
extern f32 D_800A03AC, D_800A03B0, D_800A03B4;
u8 *func_15149130(s16, s8, s8, s8, u8, u8, s32, u8, s32);
u8 *func_15130280(BindingDefinition150C4120 *, u8, void *, s32, u8, s32);
s32 func_150ADA20(void);
f32 func_150ADA68(void);
void *memcpy(void *, const void *, u32);


/* Bind the actor record to its randomized effect; either allocation may fail. */
void func_150C4120(u8 *actor, s16 requestedLifetime, u8 priority, s32 context) {
    BindingPayload150C4120 binding;
    s32 lifetime;
    s32 active;
    BindingDefinition150C4120 definition;
    BindingRandom150C4120 random;
    BindingPalette150C4120 palette;
    BindingPayload150C4120 *destination;
    u32 firstFlag;

    binding.actor = actor;
    binding.identity = actor[0x3B];
    binding.primaryTimer = 0.0f;
    binding.effect = 0;
    binding.secondaryTimer = 0.0f;
    binding.selector = -1;
    binding.state = 0;
    binding.soundHandle = 0;
    if (actor[4] == 0x34) {
        binding.selector = 0x54;
        binding.state = 1;
    }
    lifetime = requestedLifetime == -1 ? 300 : requestedLifetime;
    active = requestedLifetime == -1 ? 0 : 1;
    destination = (BindingPayload150C4120 *)func_15149130(lifetime, -1, 0x53, -1, active, 0x40,
                          sizeof(binding), priority, context);
    if (destination != 0) {
        destination = (BindingPayload150C4120 *)((u8 *)destination + 0x28);
        memcpy(destination, &binding, sizeof(binding));
        palette = D_800A0340;
        random.first = func_150ADA20();
        random.second = func_150ADA20();
        definition.extentY = 700.0f;
        definition.extentX = 700.0f;
        random.scale = 700.0f;
        random.width = (u32)func_150ADA20() % 6U + 5;
        random.height = (u32)func_150ADA20() % 6U + 5;
        random.horizontal = (func_150ADA68() * 0.25f + D_800A03AC) * random.scale;
        random.vertical = (func_150ADA68() * 0.25f + D_800A03B0) * random.scale;
        definition.paletteIndex = palette.values[(u32)func_150ADA20() & 3];
        definition.code08 = 0x2203;
        definition.flags00 = 0x200005;
        definition.zero04 = 0;
        definition.zero0C = 0;
        definition.zero10 = 0;
        definition.rgba14[0] = 0;
        definition.rgba14[1] = 0;
        definition.rgba14[2] = 0;
        definition.rgba14[3] = 255;
        definition.rgba18[0] = 0;
        definition.rgba18[1] = 0;
        definition.rgba18[2] = 0;
        definition.rgba18[3] = 255;
        definition.value1C = 255;
        definition.first = D_800A5480;
        definition.second = D_800A5480;
        definition.third = D_800A5480;
        definition.value22 = 1;
        definition.zero54 = 0.0f;
        definition.scale = 1.0f;
        firstFlag = ((u32)func_150ADA20() & 1) ? 0x40 : 0;
        definition.flags58 = (((u32)func_150ADA20() & 1) ? 0x80 : 0) | firstFlag | 0xC000;
        definition.lifetime = 300;
        definition.value1E = 1;
        definition.value20 = 255;
        definition.value60 = 6;
        definition.value61 = 8;
        definition.value64 = -1;
        definition.value62 = 0x26;
        definition.value63 = -1;
        definition.value65 = 0;
        definition.zero5C = 0;
        definition.value66 = 255;
        definition.zero68 = 0;
        definition.coefficient = D_800A03B4;
        if ((destination->effect = func_15130280(&definition, 1, 0, sizeof(random), priority, context)) != 0) {
            memcpy(destination->effect + 0xA8, &random, sizeof(random));
        }
    }
}

typedef struct {
    f32 height;
    s16 vertices[9], pad16;
    u32 metadata;
    u8 flags, state;
    u16 pad1E;
    s32 value;
} BindingGround;

extern struct127 D_800CC2D0[];
extern struct17 D_800A0350[], D_800A0378[];
extern u8 D_800A0374[], D_800A03A8[];
extern s32 D_800BE9F0;
extern f32 D_800BE9A4, D_800A03B8, D_800A03BC, D_800A03C0, D_800A03C4, D_800A03C8;
extern f32 D_800A03D0, D_800A03D4, D_800A03D8, D_800A03DC, D_800A03E0;
void func_1504715C(BindingGround *, struct127 *);
s32 func_10010154(u16, void *, u16, s16, u16);
s32 func_1503195C(u8 *, s32, u32);
s32 func_1514654C(struct127 *, u8 *, s32, struct17 **, struct17 **, s32);
void func_15143134(f32 *, f32 *, u8 *);
s32 func_150A29C8(u32, u32);
void func_151C36D8(struct17 *, u8, s32);
s32 func_1515C0F8(void *, f32 **);
void func_15143794(s16, s16, f32, vertex *);
void *func_151D9014(void *, f32 *, u8, f32, s16, u8, f32, u8,
                    f32, f32, u8, BindingGround *, u8, u8, u8, s32);

/* Callback 83 follows an actor attachment and advances two independent emission timers. */
void func_150C44A4(struct260 *record) {
    BindingPayload150C4120 *binding;
    struct127 *actor;
    struct17 position, offset;
    f32 progress, fraction;
    s32 index;
    BindingGround ground;
    struct17 *input, *output;
    u8 *descriptor;
    s32 enabled;
    f32 *motion;
    vertex velocity;

    binding = (BindingPayload150C4120 *)((u8 *)record + 0x28);
    actor = (struct127 *)binding->actor;
    if (!actor->interaction_state || actor->unique_id != binding->identity) {
        record->unkE = -1;
        return;
    }
    if (!actor->unk1D4 || (binding->state & 2)) {
        if (binding->effect) {
            binding->effect[0x74] = 3;
        }
        return;
    }
    func_1504715C(&ground, actor);
    if (!binding->soundHandle) {
        binding->soundHandle = func_10010154(0x96, actor, 0x36B0, 400, 0x4268);
    }
    if (binding->state & 1) {
        descriptor = (u8 *)func_1503195C((u8 *)actor, binding->selector, 0);
        if (!descriptor) {
            return;
        }
        progress = actor->unk2EC ? actor->unk2DC * actor->unk2D8 : 0.0f;
        index = progress * 4.0f;
        if (index >= 4) index = 3;
        fraction = (progress - index * 0.25f) * 4.0f;
        offset.unk0 = D_800A0378[index].unk0 * fraction;
        offset.unk4 = D_800A0378[index].unk4 * fraction;
        offset.unk8 = D_800A0378[index].unk8 * fraction;
        input = &offset;
        output = &position;
        if (!func_1514654C(actor, descriptor, D_800A03A8[index], &input, &output, 1)) {
            position.unk0 = actor->x_position;
            position.unk4 = actor->y_position + 800.0f;
            position.unk8 = actor->z_position;
        }
    } else {
        progress = actor->unk2E8 ? (f32)actor->unk2E4 / actor->unk2E8 : 1.0f;
        index = progress * 3.0f;
        if (index >= 3) index = 2;
        fraction = (progress - index * D_800A03B8) * 3.0f;
        offset.unk0 = D_800A0350[index].unk0 * fraction;
        offset.unk4 = D_800A0350[index].unk4 * fraction;
        offset.unk8 = D_800A0350[index].unk8 * fraction;
        func_15143134(&offset.unk0, &position.unk0, (u8 *)actor->unk1D4 + D_800A0374[index] * 64);
    }
    if (binding->effect) {
        ((s8 *)binding->effect)[0x74] = -1;
        *(struct17 *)(binding->effect + 0x40) = position;
    }
    enabled = 1;
    if (D_800BE9F0 == 2 && !func_150A29C8(actor - D_800CC2D0, 0x4065)) {
        enabled = 0;
    }
    if (enabled) {
        binding->primaryTimer += (D_800A03BC + func_150ADA68() * D_800A03C0) * D_800BE9A4;
        while (binding->primaryTimer > 1.0f) {
            func_151C36D8(&position, record->pad0[12], record->pad0[1]);
            binding->primaryTimer -= 1.0f;
        }
    }
    binding->secondaryTimer += (D_800A03C4 + func_150ADA68() * D_800A03C8) * D_800BE9A4;
    if (binding->secondaryTimer > 1.0f) {
        if (!func_1515C0F8(actor, &motion)) {
            motion = &D_800A5480.x;
        }
        do {
            /* Preserve IDO's left-to-right draws on other compilers. */
#if !defined(__sgi) || defined(__GNUC__)
            s16 yaw = func_150ADA20() & 255;
            s16 pitch = (s32)((u32)func_150ADA20() % 25U) - 64;
            f32 speed = func_150ADA68() * D_800A03D0 + D_800A03D4;
            f32 angle, scale;
            s16 lifetime;
            u8 alpha, variant;

            func_15143794(yaw, pitch, speed, &velocity);
#else
            func_15143794(func_150ADA20() & 255, (u32)func_150ADA20() % 25U - 64,
                          func_150ADA68() * D_800A03D0 + D_800A03D4, &velocity);
#endif
            velocity.x -= motion[0] * 0.6f;
            velocity.z -= motion[2] * 0.6f;
#if !defined(__sgi) || defined(__GNUC__)
            angle = func_150ADA68() * D_800A03D8 + D_800A03DC;
            lifetime = (u32)func_150ADA20() % 41U + 60;
            alpha = (u32)func_150ADA20() % 56U + 200;
            scale = func_150ADA68() * 160.0f + 121.0f;
            variant = func_150ADA68() < D_800A03E0;
            func_151D9014(&position, &velocity.x, 12, angle, lifetime, alpha, scale, variant,
                          1.0f, 1.0f, 0, &ground, 1, 1, record->pad0[12], record->pad0[1]);
#else
            func_151D9014(&position, &velocity.x, 12, func_150ADA68() * D_800A03D8 + D_800A03DC,
                          (u32)func_150ADA20() % 41U + 60, (u32)func_150ADA20() % 56U + 200,
                          func_150ADA68() * 160.0f + 121.0f, func_150ADA68() < D_800A03E0,
                          1.0f, 1.0f, 0, &ground, 1, 1, record->pad0[12], record->pad0[1]);
#endif
            binding->secondaryTimer -= 1.0f;
        } while (binding->secondaryTimer > 1.0f);
    }
}

s32 func_150C4AD8(u8 *arg0) {
    u8 *temp_a1 = arg0;

    if (*(s32 volatile *)(temp_a1 + 0x34) != 0) {
        func_1516972C(*(s32 volatile *)(temp_a1 + 0x34));
    }
}

s32 func_150C4B08(s32 arg0) {
    func_150C4AD8((u8 *)arg0);
    func_1514933C(arg0);
}

s32 func_150C4B34(s32 arg0) {
    func_150C4AD8((u8 *)arg0);
    func_15149368(arg0);
}

void func_15149514(s32, u8, s32, s32, s32);

/* Toggle the binding state bit or forward the event to the owner handler. */
void func_150C4B60(struct260 *effect, s32 source, u8 event) {
    BindingPayload150C4120 *binding = (BindingPayload150C4120 *)((u8 *)effect + 0x28);

    if (event == 0x55) {
        binding->state &= ~2;
    } else if (event == 0x56) {
        binding->state |= 2;
    } else {
        func_15149514(source, event, (s32)binding, (s32)&binding->identity, (s32)effect);
    }
}
