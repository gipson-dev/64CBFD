#include <ultra64.h>
#include "structs.h"
void func_15145740(s32, f32 *, f32 *, s32, f32);
extern f32 D_800A0B44;
extern f32 D_800A0B40;
extern u8 D_800BE616;

/* Non-matching placeholders for the text-only asm slice asm/105FC0.s. */

s32 func_15131828();
void func_100111C8(u16 arg0);
s32 func_15131958();

void func_150D8B10(f32 *arg0, f32 *arg1) {
    arg1[0] = arg0[5];
    arg1[1] = arg0[6] + 20.0f;
    arg1[2] = arg0[7];
}

void func_150D8B3C(s32 arg0, s32 arg1) {
    f32 spA[3];
    f32 spB[3];
    func_15145740(arg0, spA, spB, arg1, (D_800BE616 != 0) ? D_800A0B40 : D_800A0B44);
}

#pragma GLOBAL_ASM("asm/nonmatchings/generated_105FC0/func_150D8B88.s")

typedef struct {
    f32 x, y, z;
} MotionVector150D8D84;

extern f32 D_800A0B4C, D_800A0B50;

/* Integrate position from the velocity at the start of this step. */
void func_150D8D84(MotionVector150D8D84 *position, MotionVector150D8D84 *velocity, f32 dt) {
    MotionVector150D8D84 initial = *velocity;

    velocity->y += D_800A0B4C * dt;
    position->x += initial.x * dt;
    position->y += initial.y * dt + D_800A0B50 * dt * dt;
    position->z += initial.z * dt;
}

void func_150D8E1C(u8 *arg0) {
    *(u16 *) (arg0 + 0x1E) &= 0xFFFD;
    *(arg0 + 0x30) = 0;
    *(u16 *) (arg0 + 0x1E) |= 8;
    *(u16 *) (arg0 + 0x1E) |= 1;
    *(s16 *) (arg0 + 0x1C) = 0x28;
}

typedef struct {
    MotionVector150D8D84 position, velocity;
    u8 reserved18[12];
} MotionSample150D8E4C;

typedef struct {
    u8 *owner;
    u8 reserved04[0x49];
    s8 ticks;
} MotionTimer150D8E4C;

extern f32 D_800BE9A4;
extern s32 D_800BE9E4;

/* Integrate the active samples backwards through the ring, including the head. */
s32 func_150D8E4C(u8 *actor) {
    MotionTimer150D8E4C *timer = *(MotionTimer150D8E4C **)(actor + 0x98);
    MotionSample150D8E4C *samples = *(MotionSample150D8E4C **)(actor + 0x94);
    s32 index;
    u8 *owner;
    u8 *state;

    if (*(s8 *)(actor + 0x2C) < 2 && (*(u16 *)(actor + 0x1E) & 8)) {
        return 0;
    }
    index = *(s8 *)(actor + 0x2E);
    while (index != *(s8 *)(actor + 0x2D)) {
        if (--index < 0) {
            index = actor[0x25] - 1;
        }
        func_150D8D84(&samples[index].position, &samples[index].velocity, D_800BE9A4);
    }
    if (*(s8 *)(actor + 0x2C) > 0) {
        *(MotionVector150D8D84 *)(actor + 0x54) = samples[*(s8 *)(actor + 0x2D)].position;
    } else {
        *(f32 *)(actor + 0x54) = 0.0f;
        *(f32 *)(actor + 0x58) = 0.0f;
        *(f32 *)(actor + 0x5C) = 0.0f;
    }
    timer->ticks += D_800BE9E4;
    if (timer->ticks > 60) {
        owner = timer->owner;
        if (owner && (state = *(u8 **)(owner + 0x31C))) {
            (*(s16 *)(state + 0x1AA))++;
        }
        timer->ticks = 0;
    }
    return 1;
}

#pragma GLOBAL_ASM("asm/nonmatchings/generated_105FC0/func_150D8FAC.s")

#pragma GLOBAL_ASM("asm/nonmatchings/generated_105FC0/func_150D942C.s")

#pragma GLOBAL_ASM("asm/nonmatchings/generated_105FC0/func_150D9C7C.s")

void func_150DA484(arg0, arg1)
u8 *arg0;
s32 arg1;
{
    u8 *temp_v0 = *(u8 **) (arg0 + 0x98);

    arg1 = *(u16 *) (temp_v0 + 0x30);
    if (arg1 != 0) {
        func_100111C8(arg1);
    }
}

s32 func_150DA4B4(s32 arg0) {
    func_150DA484(arg0);
    func_151478F4(arg0);
}

s32 func_150DA4E0(s32 arg0) {
    func_150DA484(arg0);
    func_15147928(arg0);
}

void func_1516972C(struct102 *owner);

/* Slot 2 of D_8008A390. Match the current reference or swap its endpoints. */
void func_150DA50C(u8 *owner, s32 payload, u8 command) {
    u8 *state = *(u8 **)(owner + 0x98);
    u8 *event = (u8 *)payload;

    if (command == 0x44) {
        if (*(s32 *)state == *(s32 *)event || state[4] == event[4]) {
            *(f32 *)(state + 0x3C) = *(f32 *)(event + 8);
        }
        return;
    }
    if (command == 0) {
        s32 key = *(s32 *)event;
        if (key == *(s32 *)state || event[4] == state[4]) {
            func_1516972C((struct102 *)owner);
        }
        return;
    }
    if (command == 0x2D) {
        if (*(s32 *)event == *(s32 *)state) {
            *(s32 *)state = *(s32 *)(event + 4);
            state[4] = event[9];
        } else if (*(s32 *)(event + 4) == *(s32 *)state) {
            *(s32 *)state = *(s32 *)event;
            state[4] = event[8];
        }
    }
}

void func_150DA5EC(u8 *arg0, f32 arg1) {
    struct {
        u8 *target;
        u8 code;
        f32 value;
    } rec;

    rec.target = arg0;
    rec.code = *(arg0 + 0x3B);
    rec.value = arg1;
    func_15147D64(&rec, 0x44);
}

s32 func_150DA628(u8 *arg0, s32 arg1) {
    u8 *temp_a2 = arg0 + 0xA8;

    func_15131828(arg0, arg0 + 0xAC, temp_a2, arg0 + 0xAA);
    func_15131958(arg0 + 0x58, *(s32 *) (temp_a2 + 0xC));
    return 1;
}

#pragma GLOBAL_ASM("asm/nonmatchings/generated_105FC0/func_150DA67C.s")
