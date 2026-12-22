#include <ultra64.h>
#include "structs.h"

/* Actor callbacks and cleanup. */

void func_150D4C2C(u8 *);

#pragma GLOBAL_ASM("asm/nonmatchings/generated_100810/func_150D3360.s")

#pragma GLOBAL_ASM("asm/nonmatchings/generated_100810/func_150D3A68.s")

#pragma GLOBAL_ASM("asm/nonmatchings/generated_100810/func_150D3FD4.s")

#pragma GLOBAL_ASM("asm/nonmatchings/generated_100810/func_150D4300.s")

#pragma GLOBAL_ASM("asm/nonmatchings/generated_100810/func_150D49C0.s")

#pragma GLOBAL_ASM("asm/nonmatchings/generated_100810/func_150D4AE0.s")

s32 func_150D4BD4(s32 arg0) {
    func_150D4C2C((u8 *)arg0);
    func_151478F4(arg0);
}

s32 func_150D4C00(s32 arg0) {
    func_150D4C2C((u8 *)arg0);
    func_15147928(arg0);
}

extern s8 D_8008FD8C;
void func_1000FD38(s32, s32, s32);
void func_1516972C(struct102 *);
s32 func_150D5124();

/* Cancel the callback registrations before releasing the two linked actors. */
void func_150D4C2C(u8 *actor) {
    struct102 **links = *(struct102 ***)(actor + 0x98);

    if (D_8008FD8C < 5) {
        func_1000FD38((s32)func_150D5124, (s32)links, 0x5B3);
    }
    func_1000FD38((s32)func_150D5124, (s32)links, 0x5B4);
    func_1000FD38((s32)func_150D5124, (s32)links, 0x5BC);
    if (links[3] != NULL) {
        func_1516972C(links[3]);
    }
    if (links[4] != NULL) {
        func_1516972C(links[4]);
    }
}

extern s32 D_800BE9E4;
extern s32 D_800A09C0[];
extern f32 D_800A0A14;
s32 func_150ADA20(void);

typedef struct {
    u8 pad00[0x48];
    f32 value;
    u8 pad4C[0x14];
    s16 timer;
    u8 pad62[2];
    f32 target;
} State150D4CC4;

typedef struct {
    u8 pad00[0x18];
    u8 entry;
    u8 pad19[0xF7];
    State150D4CC4 state;
} Actor150D4CC4;

/* D_80089D60[0x27]. Pick a new entry on timer underflow and ease toward the target each tick. */
s32 func_150D4CC4(u8 *record) {
    Actor150D4CC4 *actor = (Actor150D4CC4 *)record;
    State150D4CC4 *state = &actor->state;

    actor->state.timer -= D_800BE9E4;
    if (actor->state.timer < 0) {
        actor->entry = D_800A09C0[func_150ADA20() & 3];
        actor->state.timer = (func_150ADA20() & 7) + 3;
    }
    state->value += (actor->state.target - state->value) * D_800A0A14;
    return 1;
}

#pragma GLOBAL_ASM("asm/nonmatchings/generated_100810/func_150D4D58.s")

#pragma GLOBAL_ASM("asm/nonmatchings/generated_100810/func_150D5124.s")
