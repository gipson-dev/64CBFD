#include <ultra64.h>

s32 func_150AD9A0(s32, s32, s32);
u16 func_1000FA64(u16, s16, s16, s16, s32, u16, s16, s32, void *, s32, s32, s32);
s32 func_150E3020(s32, s32, s32, s32, s32, s32, s32, f32,
                 s32, f32, f32, f32, s32, s16);

#include "structs.h"
extern f32 D_800BE9A4;
extern f32 D_800A1050;
extern f32 D_800A1054;

typedef struct {
    u8 type;
    u8 pad1[0xF];
    f32 x;
    f32 y;
    f32 z;
} Generated1104D0Actor;

extern Generated1104D0Actor *D_800D99D0[8];

void func_151C3B0C(void *, f32, f32, f32, f32, s32, s32, s32);
f32 func_150484A0(f32, f32);
s32 func_1505D1C4(f32, f32, f32, s32, s32, u16, s32, s32);

/* Restored functions and remaining placeholders for asm/1104D0.s. */

typedef struct {
    Generated1104D0Actor header;
    f32 target[3];
    f32 soundPosition[3];
    f32 step;
    f32 initialY;
    s32 context;
    s32 kind;
    s32 timer;
    u8 slot;
    u8 reserved49;
    u16 soundHandle;
    f32 field4C;
    f32 field50;
    f32 field54;
    u8 reserved58[0x14];
    s32 field6C;
    u8 field70;
    u8 field71;
    u8 reserved72[2];
    s32 field74;
    s32 field78;
    s16 selector;
    u8 reserved7E[2];
} SlotEffect150E3020;

void *func_15167A68(s32, s32, s32, s32, u8, u8);
extern f32 D_800A1030;

/* Initialize an effect and use its first free slot, retaining the full-table fallback. */
s32 func_150E3020(s32 x, s32 y, s32 z, s32 targetX, s32 targetY, s32 targetZ,
                  s32 kind, f32 step, s32 context, f32 soundX, f32 soundY,
                  f32 soundZ, s32 field78, s16 selector) {
    SlotEffect150E3020 *effect;
    s32 i;

    effect = func_15167A68(0x27, 0, 0x80, 1, 255, 1);
    if (effect == NULL) {
        return 0;
    }
    effect->field4C = 0.0f;
    effect->field50 = 0.0f;
    effect->field54 = D_800A1030;
    effect->field6C = 0;
    effect->field70 = 0;
    effect->field71 = 0;
    effect->field74 = 0;
    effect->selector = selector;
    effect->field78 = field78;
    effect->header.x = (f32)x;
    effect->header.y = (f32)y;
    effect->header.z = (f32)z;
    effect->target[0] = (f32)targetX;
    effect->target[1] = (f32)targetY;
    effect->target[2] = (f32)targetZ;
    effect->soundPosition[0] = soundX;
    effect->soundPosition[1] = soundY;
    effect->soundPosition[2] = soundZ;
    effect->step = step;
    effect->initialY = (f32)y;
    effect->context = context;
    effect->kind = kind;
    effect->timer = 0;
    effect->soundHandle = 0;
    for (i = 0; i < 8; i++) {
        if (D_800D99D0[i] == NULL) {
            D_800D99D0[i] = &effect->header;
            effect->slot = i;
            return (s32)effect;
        }
    }
    effect->slot = 0;
    return (s32)effect;
}

/* Create a distance-scaled effect and return its one-based slot handle. */
s32 func_150E3208(s32 x, s32 y, s32 z, s32 targetX, s32 targetY,
                  s32 targetZ, s32 kind, s32 duration) {
    u8 *effect;
    f32 step;

    step = (f32)func_150AD9A0((s32)((u32)x - (u32)targetX),
                            (s32)((u32)y - (u32)targetY),
                            (s32)((u32)z - (u32)targetZ)) / (f32)duration;
    effect = (u8 *)func_150E3020(x, y, z, targetX, targetY, targetZ,
                               kind, step, 0, 0.0f, 0.0f, 0.0f, 0, -99);
    if (effect != NULL) {
        return effect[0x48] + 1;
    }
    return 0;
}

s32 func_150E32D0(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, f32 arg5) {
    s32 temp_v0;

    temp_v0 = func_150E3020(arg0, arg1, arg2, 0, 0, 0, arg4, arg5, arg3,
                            0.0f, 0.0f, 0.0f, 0, -99);
    if (temp_v0 != 0) {
        return *(u8 *) (temp_v0 + 0x48) + 1;
    }
    return 0;
}

void func_150E3340(f32 *arg0, s32 *arg1, s32 arg2, s16 arg3) {
    func_150E3020(arg1[0], arg1[1], arg1[2], arg1[0], arg1[1], arg1[2],
                  0x1A, 10.0f, 0, arg0[0], arg0[1], arg0[2], arg2, arg3);
}

s32 func_150E33CC(s32 arg0, s32 arg1, s32 *arg2, s32 arg3) {
    s32 temp_v0 = *arg2;

    if (temp_v0 == 0) {
        return 1;
    }
    func_1000E7A0(2, temp_v0);
    return 0;
}

/* Create an effect with an attached positional sound and return its slot. */
s32 func_150E3414(s32 soundX, s32 soundY, s32 soundZ,
                  s32 x, s32 y, s32 z, s32 context, s32 kind, f32 step) {
    s32 effect;

    effect = func_150E3020(x, y, z, 0, 0, 0, kind, step, context,
                           (f32)soundX, (f32)soundY, (f32)soundZ, 0, -99);
    if (effect != 0) {
        *(u16 *)(effect + 0x4A) = func_1000FA64(
            0x2D0, (s16)soundX, (s16)soundY, (s16)soundZ,
            0x5DC0, 0x1770, 0x3E8, (s32)func_150E33CC,
            NULL, 0, 0, 0);
        return *(u8 *)(effect + 0x48) + 1;
    }
    return 0;
}

void func_100111C8(u16 handle);
u16 func_10010F88(s32, u16, s16, u8, s32, s16, s16, s16, s16, s16);
void func_1516972C(struct102 *actor);

/* Clear the matching actor slot, replace an active sound, then release the actor. */
void func_150E3514(u8 *actor) {
    s32 slot;
    slot = *(u8 *)(actor + 0x48);
    if (slot >= 0 && (u8 *)D_800D99D0[slot] == actor) {
        D_800D99D0[slot] = NULL;
    }
    if (*(u16 *)(actor + 0x4A) != 0) {
        func_100111C8(*(u16 *)(actor + 0x4A));
        *(u16 *)(actor + 0x4A) = 0;
        func_10010F88(0x2D7, 0x5DC0, 0, 0, 0,
                     (s32)*(f32 *)(actor + 0x28),
                     (s32)*(f32 *)(actor + 0x2C),
                     (s32)*(f32 *)(actor + 0x30), 1000, 6000);
    }
    func_1516972C((struct102 *)actor);
}

extern u8 D_800DCE50[0x340];
extern s8 D_800DD190;
extern void *D_800DD198[];

/* Release matching effect slots while preserving the nested list iterator. */
void func_150E35DC(s32 handle) {
    u8 *row;
    u8 *node;
    handle = (s32)((u32)handle - 1u);
    row = D_800DCE50;
    do {
        node = *(u8 **)(row + 0x9C);
        D_800DD190++;
        while (node != NULL) {
            D_800DD198[D_800DD190] = *(void **)(node + 8);
            if (handle == -1 || handle == node[0x48]) {
                func_150E3514(node);
            }
            node = D_800DD198[D_800DD190];
        }
        D_800DD190--;
        row += 0x1A0;
    } while ((u32)row != (u32)&D_800DD190);
}

void func_150E36BC(s32 arg0, s32 *arg1, s32 *arg2, s32 *arg3) {
    Generated1104D0Actor *actor;

    arg0--;
    if ((arg0 >= 0) && (arg0 < 8)) {
        actor = D_800D99D0[arg0];
        if ((actor != NULL) && (actor->type == 0x27)) {
            *arg1 = actor->x;
            *arg2 = actor->y;
            *arg3 = actor->z;
        }
    }
}

s32 func_150E3738() {
    return 0;
}

/* Submit this actor's position and direction as object slot 25. */
void func_150E4010(u8 *actor) {
    u8 *extension;

    extension = actor + 0x110;
    if (*(s32 *)(actor + 0x1B4) != 0) {
        func_1505D1C4(*(f32 *)(extension + 0x30),
                      *(f32 *)(extension + 0x34),
                      *(f32 *)(extension + 0x38),
                      *(s32 *)(extension + 0xA4) | 0x60000,
                      -1,
                      (((u32)(func_150484A0(*(f32 *)(extension + 0x60),
                                            *(f32 *)(extension + 0x64)) *
                                D_800A1050) & 0xFFFF) - 0x4000) | 1,
                      0, 0);
    }
}

void func_150E411C(void *arg0) {
    func_151C3B0C(arg0, 0.352000028f, 0.701000035f, 0.566000044f, D_800A1054,
                  0xFF, 0xFF, 0xFF);
}

s32 func_150E4174(u8 *arg0) {
    *(f32 *) (arg0 + 0x2C) = *(f32 *) (arg0 + 0x4C) * D_800BE9A4 + *(f32 *) (arg0 + 0x2C);
    *(f32 *) (arg0 + 0x30) = *(f32 *) (arg0 + 0x54) * D_800BE9A4 + *(f32 *) (arg0 + 0x30);
    return 1;
}
