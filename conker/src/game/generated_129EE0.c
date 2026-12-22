#include <ultra64.h>
#include "structs.h"

/* Timed scene requests and particle effects. */

s32 func_15103828();
f32 func_15165BB0(u8 *, f32 *, f32, f32, f32);
extern s16 *D_800D9AA0[3];
extern f32 D_800A1F2C;

typedef struct {
    u8 flags;
    u8 unused1;
    s16 lifetime;
    u8 level;
    u8 players;
    s8 callback;
    u8 unused7;
} TimedViewRequest150FCA30;
/* This callback is passed as an opaque SDK32 code-address word. */
s32 func_1000EC24();
void func_150FCBC0(u8 index);
u16 func_1000FA64(u16, s16, s16, s16, s32, u16, s16, s32, void *, s32, s32, s32);
void func_15164F0C(u8, u8, s32, u8, s32);
u8 *func_151D8868(u8 *, s32, u8, s32);
extern s32 D_80082FA0;

/* Initialize scene views, three sound emitters and the timed view request. */
void func_150FCA30(void) {
    u32 index;
    TimedViewRequest150FCA30 request;

    func_150FCBC0(0);
    func_150FCBC0(1);
    func_150FCBC0(2);
    func_1000FA64(0x2B8, -2038, 1560, -2631, 28000, 9000, 7000,
        (s32)(u32)func_1000EC24, (void *)45, 0, 0, 0);
    func_1000FA64(0x2B7, -319, -273, -3419, 28000, 9000, 7000,
        (s32)(u32)func_1000EC24, NULL, 0, 0, 0);
    func_1000FA64(0x2B6, 1519, 947, -2633, 28000, 9000, 7000,
        (s32)(u32)func_1000EC24, (void *)90, 0, 0, 0);
    index = 0;
    if ((s32)((u32)D_80082FA0 + 1U) > 0) {
        do {
            func_15164F0C(4, (u8)index, 0, 0xFF, 1);
            index++;
        } while ((s32)index <= D_80082FA0);
    }
    request.flags = 1;
    request.lifetime = 100;
    request.players = 15;
    request.level = 8;
    request.callback = -1;
    func_151D8868((u8 *)&request, 0, 0xFF, 0);
}


typedef struct {
    s16 angle, spread, pitch, pitchRange;
    s32 count, countRange;
    f32 x, y, z;
    f32 field1C, field20, field24, field28, field2C, field30;
    s32 field34, field38;
    f32 field3C, field40, field44, field48;
    s16 field4C, field4E, field50, field52, field54, field56;
    s8 flag;
    u8 reserved[7];
} Burst150FCBC0;
typedef struct { s16 start, range; } Arc150FCBC0;
extern Arc150FCBC0 D_800A1EE0[];
extern f32 D_800A1F14, D_800A1F18, D_800A1F1C, D_800A1F20, D_800A1F24, D_800A1F28;
s32 func_150ADA20(void);
f32 func_150ADA68(void);
void func_15143874(s16, f32, f32 *, f32 *);
void func_1514FCE8(Burst150FCBC0 *, u8, s32);
u8 *func_151541B8(f32 *, f32, f32, f32, f32, u8, s32);

/* Emit a midpoint flash, then place three or four bursts along the selected arc. */
void func_150FCBC0(u8 index) {
    s16 count;
    f32 position[3];
    Burst150FCBC0 burst;
    s16 *point;
    u8 angle;
    f32 sample;

    if (index >= 3) return;
    point = D_800D9AA0[index];
    if (!point) return;
    position[0] = point[0];
    position[1] = point[4] * 0.5f + point[1];
    position[2] = point[2];
    /* Draw the radius first, before the integer draw for intensity. */
    sample = func_150ADA68();
    func_151541B8(position, sample * 4.0f + 12.0f, 6.6943097f,
                  (u32)func_150ADA20() % 56 + 200, D_800A1F14, 255, 1);
    count = (func_150ADA20() & 1) + 3;
    if (count > 0) {
        burst.spread = 80;
        burst.pitch = -32;
        burst.pitchRange = 43;
        burst.count = 1;
        burst.countRange = 8;
        burst.field1C = 249.0f;
        burst.field20 = D_800A1F18;
        burst.field24 = 506.0f;
        burst.field28 = 100.0f;
        burst.field2C = D_800A1F1C;
        burst.field30 = D_800A1F20;
        burst.field34 = 3;
        burst.field38 = 2;
        burst.field3C = 90.0f;
        burst.field40 = D_800A1F24;
        burst.field44 = -2.0f;
        burst.field48 = D_800A1F28;
        burst.field4C = 12;
        burst.field4E = 50;
        burst.field50 = 100;
        burst.field52 = 100;
        burst.field54 = 12;
        burst.field56 = 12;
        burst.flag = -1;
        do {
            /* Conversion to u8 wraps the signed start angle. */
            angle = D_800A1EE0[index].start + (u32)func_150ADA20() % (D_800A1EE0[index].range + 1);
            burst.angle = angle - 40;
            func_15143874(angle, point[3], &burst.x, &burst.z);
            burst.x += point[0];
            burst.z += point[2];
            burst.y = point[1] + point[4] * func_150ADA68();
            func_1514FCE8(&burst, 255, 1);
            count--;
        } while (count > 0);
    }
}

f32 func_150FCF1C(u8 *arg0) {
    f32 position[3];

    if (D_800D9AA0[0] == NULL) {
        return 1.0f;
    }
    position[0] = D_800D9AA0[0][0];
    position[1] = D_800D9AA0[0][1];
    position[2] = D_800D9AA0[0][2];
    return func_15165BB0(arg0, position, 2007.0f, 9005.0f, D_800A1F2C);
}

void func_150FCFB0(s32 arg0) {
    func_15103828();
}

#pragma GLOBAL_ASM("asm/nonmatchings/generated_129EE0/func_150FCFD4.s")

#pragma GLOBAL_ASM("asm/nonmatchings/generated_129EE0/func_150FD514.s")

typedef struct {
    void *target;
    u8 index;
} EffectLink;
typedef struct {
    void *first, *second;
    u8 firstIndex, secondIndex;
} EffectLinkSwap;

/* Swap linked endpoints on 0x2D or detach a matching target on removal. */
void func_150FDB0C(void *actor, s32 eventAddress, u8 command) {
    EffectLinkSwap *event = (EffectLinkSwap *)eventAddress;
    EffectLink *link = (EffectLink *)((u8 *)actor + 0x110);

    if (command == 0x2D) {
        void *first;

        if ((first = event->first) == link->target) {
            link->target = event->second;
            link->index = event->secondIndex;
        } else if (link->target == event->second) {
            link->target = first;
            link->index = event->firstIndex;
        }
    } else if (command == 0) {
        EffectLink *removal = (EffectLink *)eventAddress;
        void *removed = removal->target;

        if (link->target == removed || removal->index == link->index) {
            link->target = NULL;
        }
    }
}

Vtx *func_1513EDE4(u8 *actor, s16 view);

/* Set the two texture column coordinates on the projected quad. */
Vtx *func_150FDBA0(u8 *actor, s16 view) {
    Vtx *vertices = func_1513EDE4(actor, view);

    if (vertices != NULL) {
        vertices[0].v.tc[0] = *(f32 *)(actor + 0x124);
        vertices[1].v.tc[0] = *(f32 *)(actor + 0x128);
        vertices[2].v.tc[0] = *(f32 *)(actor + 0x128);
        vertices[3].v.tc[0] = *(f32 *)(actor + 0x124);
    }
    return vertices;
}

void func_1516972C(struct102 *);
void func_100111C8(u16);
typedef struct {
    u8 reserved[0x24];
    struct102 *objects[2];
    u8 pad2C[0x28];
    u16 handles[2];
} LinkedEffects150FDC2C;

/* Release the linked objects and sound handles before the owner is removed. */
void func_150FDC2C(u8 *owner) {
    LinkedEffects150FDC2C *links = (LinkedEffects150FDC2C *)(owner + 0x110);

    if (links->objects[0] != NULL) {
        func_1516972C(links->objects[0]);
    }
    if (links->objects[1] != NULL) {
        func_1516972C(links->objects[1]);
    }
    if (links->handles[0] != 0) {
        func_100111C8(links->handles[0]);
    }
    if (links->handles[1] != 0) {
        func_100111C8(links->handles[1]);
    }
}

s32 func_150FDCAC(s32 arg0) {
    func_150FDC2C((u8 *)arg0);
    func_1513CA6C(arg0);
}

s32 func_150FDCD8(s32 arg0) {
    func_150FDC2C((u8 *)arg0);
    func_1513CAA0(arg0);
}
