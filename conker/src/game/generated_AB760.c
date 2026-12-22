#include <ultra64.h>
#include "structs.h"
extern u8 D_8009D910[];

/* Actor animation channels and timing. */

void func_1507EB4C();
s32 func_150849A0(u8 *);
s32 func_1507E968(u8 *);
u8 *func_1507E908(u8 *, s32);
u8 *func_1507E9F8(u8 *, s32 *);
void func_150302F0(s32, s32);
void func_1507E5C8(u8 *, s32);

#pragma GLOBAL_ASM("asm/nonmatchings/generated_AB760/func_1507E2B0.s")

#pragma GLOBAL_ASM("asm/nonmatchings/generated_AB760/func_1507E3C0.s")

/* Stop the previous channel's animation before installing the new one. */
void func_1507E500(u8 *actor, s32 channel, s32 amount) {
    u8 *definition;
    u8 *animations;

    if (channel < func_1507E968(actor)) {
        definition = func_1507E908(actor, actor[0x6F]);
        if (definition[4] != 0) {
            animations = func_1507E9F8(actor, NULL);
            if (animations != NULL) {
                func_150302F0((s32)actor, animations[definition[4] - 1]);
            }
        }
        actor[0x6F] = channel;
        func_1507E5C8(actor, amount);
        if (amount != 0) {
            actor[0x135] = amount;
        } else {
            actor[0x135] = func_1507E908(actor, channel)[3];
        }
    }
}

#pragma GLOBAL_ASM("asm/nonmatchings/generated_AB760/func_1507E5C8.s")

/* Check whether the current channel permits an actor update. */
s32 func_1507E6B8(u8 *actor) {
    s32 identity;
    s32 channel;

    if (!actor[0x1CA]) {
        return 0;
    }
    if (actor[0x70] == actor[0x6F]) {
        return 1;
    }
    identity = func_150849A0(actor);
    channel = actor[0x6F];
    if (identity == 0) {
        if (channel == 0x15) {
            return 1;
        }
    } else if (identity == 0x52) {
        return 1;
    }
    return 0;
}

extern s32 D_800BE9E4;
void func_1507E2B0(u8 *);
void func_1507EABC(u8 *);

/* 0xFFFE suspends the channel update. 0xFFFF skips only the countdown. */
void func_1507E73C(struct127 *owner) {
    u8 *actor = (u8 *)owner;
    s32 duration;

    if (actor[5] != 2) {
        if (*(u16 *)(actor + 0x72) != 0) {
            duration = *(u16 *)(actor + 0x72);
            if (duration == 0xFFFE) {
                return;
            }
            if (duration != 0xFFFF) {
                if (duration > D_800BE9E4) {
                    *(u16 *)(actor + 0x72) = duration - D_800BE9E4;
                } else {
                    *(u16 *)(actor + 0x72) = 0;
                }
            }
        }
        if (func_1507E6B8(actor)) {
            func_1507E2B0(actor);
        }
        if (*(u16 *)(actor + 0x72) == 0 && actor[0x70] != actor[0x6F]) {
            func_1507EABC(actor);
        }
    }
}

void func_1507E7E4(u8 *actor, u8 channel, u8 priority, u16 duration, s32 amount) {
    u8 *definition;
    u8 *animations;
    s32 oldChannel = actor[0x6F];

    if (oldChannel == channel && actor[0x71] == priority &&
        *(u16 *)(actor + 0x72) == duration) {
        return;
    }
    if (priority == 3 || actor[0x70] == oldChannel || channel == oldChannel ||
        *(u16 *)(actor + 0x72) == 0 || actor[0x71] < priority) {
        if (channel < func_1507E968(actor)) {
            definition = func_1507E908(actor, actor[0x6F]);
            if (definition[4] != 0) {
                animations = func_1507E9F8(actor, 0);
                if (animations != 0) {
                    func_150302F0((s32)actor, animations[definition[4] - 1]);
                }
            }
            actor[0x6F] = channel;
            *(u16 *)(actor + 0x72) = duration;
            actor[0x71] = priority;
            func_1507E5C8(actor, amount);
        }
    }
}

extern u8 *D_800D1C90[];

u8 *func_1507E908(u8 *actor, s32 index) {
    u8 *archive;
    u8 *records;

    archive = D_800D1C90[func_150849A0(actor)];
    if (archive != 0) {
        archive -= 8;
        records = *(u8 **)archive;
        if (records != 0) {
            return records + (u32)index * 10;
        }
    }
    return 0;
}

s32 func_1507E968(u8 *actor) {
    s32 identity;
    u8 *archive;

    identity = actor[4] != 150 ? func_150849A0(actor) : actor[4];
    if (identity == 255) {
        return 0;
    }
    archive = D_800D1C90[identity];
    if (archive != 0) {
        archive -= 8;
        return *(u32 *)(archive + 4) / 10;
    }
    return 0;
}

void func_1507E9E8(s32 arg0, s32 arg1) {
}

u8 *func_1507E9F8(u8 *arg0, s32 *arg1) {
    if (func_150849A0(arg0) == 0) {
        if (arg1 != 0) {
            *arg1 = 5;
        }
        return D_8009D910;
    }
    if (arg1 != 0) {
        *arg1 = 0;
    }
    return 0;
}

extern f32 D_8009B8A0;
u8 *func_15083568(u8 *, s32, f32, s32);

void func_1507EA44(u8 *actor, s32 index, s32 amount) {
    u8 *animations;

    if (index != 0) {
        animations = func_1507E9F8(actor, 0);
        if (animations != 0) {
            func_15083568(actor, animations[(u32)index - 1], (f32)amount * D_8009B8A0, 0);
        }
    }
}

void func_1507E7E4(u8 *, u8, u8, u16, s32);

void func_1507EABC(u8 *actor) {
    func_1507E7E4(actor, actor[0x70], 3, 0xFFFF, 10);
    actor[0x71] = 0;
    *(u16 *)(actor + 0x72) = 0;
    if (actor[0x6C] >= 10) {
        actor[0x6C] = 0;
        actor[0x6A] = 0;
    }
    if (actor[0x6D] >= 10) {
        actor[0x6D] = 0;
        actor[0x6B] = 0;
    }
}

void func_1507EB2C(register s32 arg0) {
    func_1507EB4C(arg0, 0);
}

void func_1507EB4C(u8 *arg0, s32 arg1) {
    if (arg1 != *(arg0 + 0x70)) {
        *(arg0 + 0x70) = arg1;
        func_1507EABC(arg0);
    }
}
