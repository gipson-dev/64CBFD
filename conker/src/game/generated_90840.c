#include <ultra64.h>
#include "structs.h"

extern struct127 D_800CC2D0[];
void func_150836CC(struct127 *arg0, s32 arg1);
u8 *func_15083568(u8 *, s32, f32, s32);
void func_1505E650(u8 *, u16, f32, f32, f32, f32, s32);

/* Non-matching placeholders for the text-only asm slice asm/90840.s. */

#pragma GLOBAL_ASM("asm/nonmatchings/generated_90840/func_15063390.s")

/* Set nested state 9, start requests 0x1D/0x1E, and reset its counters. */
void func_15063404(struct127 *actor) {
    struct127 *entry = &D_800CC2D0[(u32)(((s32)actor -
        (s32)D_800CC2D0) / (s32)sizeof(struct127))];

    entry->unk31C->unk78 = 9;
    func_15083568((u8 *)actor, 0x1D, 1.0f, 0);
    func_15083568((u8 *)actor, 0x1E, 1.0f, 0);
    actor->disable_jump = 20;
    actor->disable_run = 0;
    actor->unk83 = 0;
    *(s16 *)((u8 *)entry->unk31C + 0x24) = 60;
    entry->unk31C->unk11A = 2;
    func_1505E650((u8 *)actor, 0x7F, 1.0f, 0.0f, 0.0f, 0.0f, 0);
}

void func_150634E4(struct127 *arg0) {
    s32 index = ((s32)arg0 - (s32)D_800CC2D0) / (s32)sizeof(struct127);
    struct127 *entry = &D_800CC2D0[(u32)index];

    entry->unk31C->unk78 = 0;
    entry->unk31C->unk11A = 0;
    func_150836CC(arg0, 0x1D);
    func_150836CC(arg0, 0x1E);
    arg0->disable_jump = 0;
    arg0->disable_run = 0;
    arg0->unk83 = 0;
}

/* Start the actor's transition state and its animation providers. */
void func_15063570(struct127 *actor) {
    s32 index = ((s32)actor - (s32)D_800CC2D0) / (s32)sizeof(struct127);
    struct127 *entry = &D_800CC2D0[(u32)index];

    entry->unk31C->unk78 = 0x3B;
    entry->unk31C->unk11A = 2;
    func_15083568((u8 *)actor, 0x89, 1.0f, 0);
    actor->disable_jump = 20;
    actor->disable_run = 0;
    actor->unk83 = 0;
    func_1505E650((u8 *)actor, 0x221, 1.0f, 0.0f, 0.0f, 0.0f, 0);
}

#pragma GLOBAL_ASM("asm/nonmatchings/generated_90840/func_15063628.s")

// Matched with guarded nested-pointer register normalization.
void func_150636A4(u8 *arg0) {
    u8 *temp_v0 = *(u8 **) (*(u32 *) (arg0 + 0x31C) + 0xB0);

    if (temp_v0 != 0) {
        u8 *temp_a1 = *(u8 **) (temp_v0 + 0x31C);

        if (temp_a1 != 0) {
            *(temp_a1 + 0x195) = 0x1E;
            *(u8 *) (*(u32 *) (temp_v0 + 0x31C) + 0x196) =
                (arg0 - (u8 *)D_800CC2D0) / 0x32C;
        }
    }
}

#pragma GLOBAL_ASM("asm/nonmatchings/generated_90840/func_150636F0.s")

#pragma GLOBAL_ASM("asm/nonmatchings/generated_90840/func_150639BC.s")

#pragma GLOBAL_ASM("asm/nonmatchings/generated_90840/func_15063A38.s")

#pragma GLOBAL_ASM("asm/nonmatchings/game_90840/func_15063B64.s")

#pragma GLOBAL_ASM("asm/nonmatchings/generated_90840/func_15063C60.s")

#pragma GLOBAL_ASM("asm/nonmatchings/game_90840/func_15063E84.s")

#pragma GLOBAL_ASM("asm/nonmatchings/generated_90840/func_15063FA0.s")

#pragma GLOBAL_ASM("asm/nonmatchings/generated_90840/func_150641D8.s")

/* Unrecovered body; preserve its typed actor-state dispatch arguments. */
extern u32 D_800CC28C;
extern s32 D_800D1580, D_800BE9F0, D_800E9D00;
extern u8 D_800BE616;
extern f32 D_800997D0, D_800997D4, D_800997D8, D_800997DC, D_800997E0, D_800997E4;
void func_15074664(void);
struct127 *func_1505F0AC(s32);
void func_15060A30(s32, struct127 *);
u16 func_1505A630(f32, f32, s32);
void func_1505A184(u16, f32, f32, f32 *, f32 *, f32 *);
void func_1505A250(f32, f32, f32, f32 *, f32 *);
#define PLAYER(t, o) (*(t *)((u8 *)actor->unk31C + (o)))

/* Consume the pending player action and select its animation. */
void func_150642AC(struct127 *actor, u32 flags, f32 height, s32 force, s32 result) {
    s32 clip = 0;
    f32 rate = 1.0f;
    f32 blend = 4.0f;
    s16 targetX, targetZ;
    s32 packed;
    struct127 *other;
    f32 dx, distance, dz;
    u8 *bone;
    f32 x, z, y;

    if (result) {
        flags &= ~0x4000;
        D_800CC28C &= ~0x4000;
    }
    if (PLAYER(u8, 0x7B)) {
        switch (PLAYER(u8, 0x7B)) {
        case 1:
            /* Sign-extend the two packed target coordinates separately. */
            packed = actor->unk2E4;
            actor->unk83 = 255;
            actor->disable_run = 255;
            targetX = packed >> 16;
            targetZ = packed;
            actor->unk84.uh = 0;
            PLAYER(u8, 0x30) = 13;
            clip = 150;
            PLAYER(f32, 0x28) = targetX;
            PLAYER(f32, 0x2C) = targetZ;
            actor->unk76 = actor->unk2E8;
            break;
        case 2:
            rate = D_800997D0;
            clip = 221;
            actor->disable_run = 255;
            actor->unk83 = 255;
            break;
        case 3:
            D_800D1580 = 1;
            func_15074664();
            if (actor->in_water || (s32)actor->unk28) {
                func_15083568((u8 *)actor, 23, 1.0f, 0);
                PLAYER(u8, 0x11A) = 2;
            } else {
                actor->disable_run = 255;
                actor->disable_jump = 255;
                actor->unk83 = 255;
                rate = 3.0f;
                clip = 337;
                PLAYER(u8, 0x11A) = 1;
            }
            break;
        case 4:
            D_800D1580 = 0;
            func_15074664();
            if (actor->in_water || (s32)actor->unk28) {
                func_150836CC(actor, 23);
                PLAYER(u8, 0x11A) = 0;
            } else {
                actor->disable_run = 255;
                actor->disable_jump = 255;
                actor->unk83 = 255;
                rate = 3.0f;
                clip = 334;
                PLAYER(u8, 0x11A) = 3;
            }
            break;
        case 5:
            other = func_1505F0AC(108);
            actor->unk81 = 1;
            if (!other->unk2E4) {
                clip = 56;
                actor->unk1CC = actor->y_position;
                other->unk2E4 = 100;
            }
            if (other->unk2E4 >= 100 && other->unk1D4) {
                bone = (u8 *)other->unk1D4 + 0x140;
                actor->y_position = *(s16 *)(bone + 0x1A) + 20;
            }
            if ((flags & 0x8000) && other->unk2E4 == 100) {
                other->unk2E4 = 122;
                other->unk2E8 = 122;
                clip = 22;
                func_15060A30(910, actor);
            }
            break;
        case 6:
        case 8:
            if ((flags & 0x4000) && height <= 0.0f) {
                rate = 2.0f;
                actor->unk83 = 255;
                actor->disable_run = 255;
                clip = 51;
            }
            break;
        case 9:
            clip = 557;
            actor->disable_run = 255;
            actor->unk83 = 255;
            break;
        case 10:
            if (actor->unk28 <= 1.0f) {
                clip = 410;
                actor->unk83 = 255;
            }
            actor->disable_run = 200;
            actor->disable_jump = 200;
            break;
        case 12:
            if (actor->unk28 <= 1.0f) {
                clip = 743;
                actor->unk83 = 255;
            }
            actor->disable_run = 200;
            actor->disable_jump = 200;
            break;
        case 11:
            /* Scale the horizontal impulse by the distance to the fixed point. */
            dx = actor->x_position - D_800997D4;
            dz = actor->z_position - 100.0f;
            distance = sqrtf(dx * dx + dz * dz);
            if (distance < 1000.0f) {
                func_1505A184(func_1505A630(-dx, dz, 0), 20.0f, 0.0f, &x, &z, &y);
                func_1505A250(x, z, (1200.0f - distance) * D_800997D8, &actor->unk16C, &actor->unk170);
            }
            break;
        default:
            break;
        }
        PLAYER(u8, 0x7B) = 0;
    }

    /* Fall back to the button action only when no clip was selected. */
    if (!PLAYER(u8, 0x198) && !clip && (flags & 0x4000)) {
        if ((PLAYER(u8, 0x4E) & 15) != 1 && height <= 0 && actor->disable_run != 255) {
            if (actor->unk13C >= 100) {
                if (!(actor->unk25C & 0x20)) {
                    clip = 214;
                    rate = D_800997DC;
                    if (D_800BE616) {
                        clip = 280;
                        rate = 1.0f;
                    }
                    if (D_800BE9F0 == 48) clip = 653;
                    actor->unk83 = 255;
                    actor->disable_run = 255;
                }
            } else if ((!PLAYER(u8, 0x75) && !PLAYER(u8, 0x7C)) || PLAYER(u8, 0x4E) == 2) {
                if (D_800BE9F0 != 45 && D_800BE9F0 != 43 && D_800BE9F0 != 48 && D_800BE9F0 != 52) {
                    clip = 51;
                    if (PLAYER(s16, 8)) {
                        actor->unk83 = 255;
                        actor->disable_run = 255;
                        rate = D_800997E0;
                    } else {
                        actor->unk83 = 255;
                        if (!D_800BE616) clip = 476;
                        else if (D_800E9D00 & 0x400) clip = 853;
                        else if (D_800E9D00 & 0x800) clip = 476;
                        else clip = 852;
                        rate = D_800997E4;
                        if (!PLAYER(u8, 0x84) && !PLAYER(u8, 0x4E)) {
                            actor->disable_run = 255;
                            actor->y_velocity = -4.0f;
                            rate = 1.0;
                            clip = 70;
                            actor->unk76 = PLAYER(u16, 0x4C);
                        }
                        actor->unk80 = 1;
                        blend = 0.0f;
                    }
                }
            }
        }
    }

    /* Forced movement still consumes the request and applies its side effects. */
    if (clip && clip != 999 && !force) {
        func_1505E650((u8 *)actor, clip, rate, blend, 0.0f, 0.0f, 0);
    }
}
#undef PLAYER

#pragma GLOBAL_ASM("asm/nonmatchings/generated_90840/func_150649A0.s")

#pragma GLOBAL_ASM("asm/nonmatchings/generated_90840/func_15064A14.s")

#pragma GLOBAL_ASM("asm/nonmatchings/generated_90840/func_15064B94.s")

/* Unrecovered body; preserve its typed actor-state dispatch arguments. */
s32 func_15065A5C(struct127 *actor, u32 buttons, u32 flags, f32 height, s32 secondary, s32 command, s32 stunned, s32 expired, s32 force) {
    return 0;
}
