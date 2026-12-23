#include <ultra64.h>
#include "structs.h"

extern struct127 D_800CC2D0[];
void func_150836CC(struct127 *arg0, s32 arg1);
u8 *func_15083568(u8 *, s32, f32, s32);
void func_1505E650(u8 *, u16, f32, f32, f32, f32, s32);

/* Actor actions and command dispatch from asm/90840.s. */

u16 func_1505A630(f32, f32, s32);

/* Return the signed heading toward the target selected by the actor. */
s32 func_15063390(struct127 *actor) {
    struct127 *target = &D_800CC2D0[actor->unk222];

    return (s16)func_1505A630(target->x_position - actor->x_position,
                             actor->z_position - target->z_position, 0);
}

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

void func_150636A4(u8 *);
void func_15081690(u8 *, f32, f32, f32, f32, f32, f32, void *, f32, s32, s32, s32, s32, s32, s32);

/* Trace the stored segment and mark any actor it hits. */
void func_15063628(struct127 *actor, f32 radius) {
    u8 *state = (u8 *)actor->unk31C;
    struct17 *end = (struct17 *)(state + 0x130);
    struct17 *start = (struct17 *)(state + 0x13C);

    func_15081690((u8 *)actor, start->unk0, start->unk4, start->unk8,
                  end->unk0, end->unk4, end->unk8, state + 0xB0, radius,
                  0, 0, 0, -1, 0, 0);
    func_150636A4((u8 *)actor);
}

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

extern s16 D_800CC2B2;

/* Wrap the heading difference to a signed halfword before limiting the turn. */
s32 func_150639BC(struct127 *actor) {
    D_800CC2B2 = actor->unk7A - actor->unk31C->unk12 - func_15063390(actor);
    if (D_800CC2B2 > 16000) {
        D_800CC2B2 = 16000;
    }
    if (D_800CC2B2 < -16000) {
        D_800CC2B2 = -16000;
    }
    return D_800CC2B2;
}

typedef struct {u16 buttons; s8 stickX; s8 stickY; u16 tail;} Input90840;
extern Input90840 *D_800CC284;
extern s16 D_800CC264;
extern f32 D_800CC2B4;

/* Apply stick or target steering, transferring excess turn to the actor. */
s32 func_15063A38(struct127 *actor, u32 buttons, u32 mask) {
    if (buttons & mask) {
        D_800CC2B2 = D_800CC284->stickX * 200;
        if (actor->unk31C->unk84) {
            D_800CC2B2 = func_150639BC(actor);
        }
        D_800CC2B4 = 12.0f;
        D_800CC2B2 = actor->unk31C->unk12 + D_800CC2B2 * D_800CC264 / 2000;
        if (D_800CC2B2 < -9000) {
            actor->unk76 = actor->unk7A = actor->unk7A - D_800CC2B2 - 9000;
            D_800CC2B2 = -9000;
        }
        if (D_800CC2B2 > 9000) {
            actor->unk76 = actor->unk7A = actor->unk7A - D_800CC2B2 + 9000;
            D_800CC2B2 = 9000;
        }
        actor->unk31C->unk12 = D_800CC2B2;
        return 1;
    }
    return 0;
}

s32 func_1503195C(u8 *actor, s32 key, u32 ordinal);
void func_1506AC8C(struct127 *, s32, void *);
void func_15143134(f32 *, f32 *, u8 *);

typedef struct {
    struct127 *owner;
    f32 position[3];
    s32 slot;
} GrenadeRequest15063B64;

/* Release the held grenade at joint four, falling back to the actor position. */
void func_15063B64(struct127 *actor) {
    s32 key;
    GrenadeRequest15063B64 request;

    if (actor->id == 0x75 || actor->id == 0xB1) {
        key = 100;
    } else {
        key = 44;
    }
    if (func_1503195C((u8 *)actor, key, 0)) {
        if (actor->unk1D4 != NULL) {
            func_15143134(NULL, request.position, (u8 *)actor->unk1D4 + 0x100);
        } else {
            request.position[0] = actor->x_position;
            request.position[1] = actor->y_position;
            request.position[2] = actor->z_position;
        }
        request.slot = (actor - D_800CC2D0) + 1;
        request.owner = actor;
        func_1506AC8C(actor, 11, &request);
        func_150836CC(actor, key);
        if (actor->unk31C->grenade_count != 0) {
            actor->unk31C->grenade_count--;
        }
        actor->unk31C->unk11A = 0;
    }
}

/* Find the first active object of the requested type owned by this actor. */
struct127 *func_15063C60(struct127 *actor, s32 type) {
    s32 i;

    for (i = 0; i < 25; i++) {
        if (D_800CC2D0[i].interaction_state && D_800CC2D0[i].id == type &&
            D_800CC2D0[i].unk65 == (actor - D_800CC2D0) + 1) {
            return &D_800CC2D0[i];
        }
    }
    return NULL;
}

/* Request a grounded animation clip, returning 999 when the transition is blocked. */
s32 func_15063E84(struct127 *actor, u16 clip, u16 options, s32 command, u32 flags) {
    if ((flags & 0x4000) && actor->unk28 == 0.0f && actor->y_velocity <= 0.0f &&
        (u8)actor->unk31C->unk95 == 0 && actor->unk84.uh != clip &&
        (actor->unk31C->unk11A == 0 || actor->unk31C->unk11A == 2) &&
        actor->unk31C->unk27 == 0) {
        if (command && actor->disable_jump) {
            return 999;
        }
        /* Mode 2 can reject the command after the jump lock has started. */
        if (options & 1) {
            actor->disable_jump = 20;
        }
        if (command) {
            if (actor->unk31C->unk11A == 2) {
                return 999;
            }
            actor->unk31C->unk11A = 1;
        } else {
            actor->unk31C->unk11A = 3;
        }
        actor->unk31C->unk78 = command;
        actor->disable_run = 255;
        actor->unk83 = 255;
        return clip;
    }
    return 999;
}

extern f32 D_80099790, D_80099794, D_80099798, D_8009979C;
f32 func_150484A0(f32, f32);
void func_1506C460(f32, f32, f32, f32, s32, s32, f32, f32, s32, s32, s32);
void func_1505A184(u16, f32, f32, f32 *, f32 *, f32 *);

#define AIM_FIELD(offset) (*(f32 *)((u8 *)actor->unk31C + (offset)))

/* Offset the launch point for this mode and aim at the stored trace hit if present. */
void func_15063FA0(struct127 *actor, s32 mode) {
    f32 vx, vz, vy;
    f32 speed;
    struct17 origin;
    f32 offsetXZ[2];
    f32 height, reach;
    f32 angle;
    f32 pitch, yaw;
    f32 dx, dy, dz;
    f32 length;

    speed = 300.0f;
    reach = height = 0.0f;
    switch (mode) {
        case 2:
            reach = 27.0f;
            break;
        case 3:
        case 6:
            height = -11.0f;
            speed = 500.0f;
            break;
    }
    angle = AIM_FIELD(0x16C) * D_80099790;
    offsetXZ[0] = sinf(angle) * reach;
    offsetXZ[1] = cosf(angle) * reach;
    origin.unk0 = AIM_FIELD(0x13C) + offsetXZ[0];
    origin.unk4 = AIM_FIELD(0x140) + height;
    origin.unk8 = AIM_FIELD(0x144) + offsetXZ[1];
    if (((u8 *)actor->unk31C)[0x109] == 0) {
        pitch = -AIM_FIELD(0x170);
        yaw = AIM_FIELD(0x16C) + 90.0f;
    } else {
        dx = AIM_FIELD(0xB8) - origin.unk0;
        dy = AIM_FIELD(0xBC) - origin.unk4;
        dz = AIM_FIELD(0xC0) - origin.unk8;
        length = sqrtf(dx * dx + dz * dz);
        pitch = func_150484A0(dy, length) * D_80099794;
        yaw = func_150484A0(dx, dz) * D_80099798;
    }
    func_1505A184((s16)(pitch * D_8009979C), speed, 0.0f, &vx, &vz, &vy);
    vz = -vz;
    func_1506C460(yaw, vx, vz, 0.0f, 100, mode, 0.0f, 0.5f, (s32)&origin, 1, 1);
}

#undef AIM_FIELD

s32 func_150ADA20(void);
s32 func_1505DADC(struct127 *, u16 *, s32, u8, u8);

/* Choose a clip, suppress early repeats, and update heading if a target was found. */
s32 func_150641D8(struct127 *actor, u16 first, u16 second, u16 followUp) {
    u16 clip = first;
    u8 category;
    s32 range;
    u16 heading = 0;

    if (func_150ADA20() & 1) {
        clip = second;
    }
    category = 0xFE;
    range = 64;
    if (actor->unk84.uh == first || actor->unk84.uh == second) {
        clip = followUp;
        if (actor->unk107 < 40) {
            return 999;
        }
    }
    if (actor->unk84.uh == followUp) {
        clip = 999;
    }
    if (func_1505DADC(actor, &heading, 0, category, range) != 0xFF) {
        actor->unk76 = heading;
    }
    /* Reset even when the target search fails. */
    actor->unk83 = 0xFF;
    return clip;
}

/* Shared actor action globals and helper declarations. */
extern u32 D_800CC28C;
extern s32 D_800D1580, D_800BE9F0, D_800E9D00;
extern u8 D_800BE616;
extern f32 D_800997D0, D_800997D4, D_800997D8, D_800997DC, D_800997E0, D_800997E4;
void func_15074664(void);
struct127 *func_1505F0AC(s32);
void func_15060A30(s32, struct127 *);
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

/* Copy the animation frame, clamping it to the destination sequence. */
void func_150649A0(s32 from, s32 to) {
    struct197 *dst = D_800CC2D0[to].unk2D0;
    struct197 *src = D_800CC2D0[from].unk2D0;

    if (dst != NULL && src != NULL) {
        dst->unk8 = src->unk8;
        if (dst->unk8 >= dst->unk18) {
            dst->unk8 = dst->unk18 - 1.0f;
        }
    }
}

extern u8 D_800C3E78;

/* Select the carried actor's clip and synchronize its frame with the owner. */
void func_15064A14(struct127 *actor) {
    struct127 *owner = &D_800CC2D0[actor->unk65 - 1];
    s32 clip = 15;

    if (owner->id == 0x0C) {
        clip = 90;
        if (owner->unk84.uh == 12) {
            clip = 91;
        } else if (owner->unk84.uh == 13) {
            clip = 92;
        }
    } else if (owner->id == 0x53) {
        clip = 140;
        if (owner->unk84.uh == 11) {
            clip = 162;
        } else if (owner->unk84.uh == 13) {
            clip = 163;
        }
    } else if (owner->id == 0x21) {
        clip = 361;
    } else if (owner->id == 0x8A) {
        s32 alternate = actor->unk31C && ((u8 *)actor->unk31C)[0x1B2] ? 1 : 0;

        if (owner->unk232 == 4) {
            clip = alternate ? 848 : 420;
        } else {
            clip = alternate ? 847 : 417;
        }
    }
    func_1505E650((u8 *)actor, clip, 1.0f, 6.0f, 0.0f, 0.0f, 0);
    func_150649A0(actor->unk65 - 1, D_800C3E78);
}

s32 func_1504C078(void);
s32 func_1504C0B8(void);
void func_1506E5FC(void);
extern struct127 *D_800D154C;
extern u8 D_800B85A4[];
extern f32 D_800997E8, D_800997EC, D_800997F0, D_800997F4;
extern f32 D_800997F8, D_800997FC, D_80099800, D_80099804;
extern f32 D_80099808, D_8009980C, D_80099810, D_80099814;
extern f32 D_80099818, D_8009981C, D_80099820, D_80099824;
extern f32 D_80099828, D_8009982C, D_80099830, D_80099834;
extern f32 D_80099838, D_8009983C, D_80099840, D_80099844;
extern f32 D_80099848, D_8009984C, D_80099850, D_80099854;
extern f32 D_80099858, D_8009985C, D_80099860, D_80099864;
extern f32 D_80099868, D_8009986C, D_80099870, D_80099874;
extern f32 D_80099878, D_8009987C;

/* Select the movement clip and playback rate for the active interaction. */
s32 func_15064B94(struct127 *actor, f32 speed, f32 movement, s32 special, f32 inputSpeed) {
    s32 clip = 0;
    f32 blend = 4.0f;
    f32 rate = 1.0f;
    struct126 *state = actor->unk31C;
    f32 velocity;
    u16 current;

    if ((*(s16 *)((u8 *)state + 0x46)) > 0) {
        clip = 0x4C;
        rate = speed / 24.0f;
    } else if (state->unk4E == 2) {
        clip = 5;
        if ((*(s8 *)((u8 *)state + 0x50)) > 0) {
            clip = 0x54;
        }
        blend = 2.0f;
    } else if ((s32) actor->unk13C >= 0x64) {
        velocity = actor->xz_velocity;
        if (velocity < 1.0f) {
            clip = func_1504C078();
        } else {
            /* Linked actor ids are biased by 100 in this field. */
#if defined(__sgi) && !defined(__GNUC__)
            switch (D_800B85A4[D_800D154C->unk13C * 0x32C]) {
#else
            switch (D_800CC2D0[D_800D154C->unk13C - 100].id) {
#endif
            case 0x8C:
                actor->unkAA = 0x5A;
                clip = 0x1A6;
                rate = (speed / 6.0f) + D_800997E8;
                if (velocity > 14.0f) {
                    clip = 0x1A7;
                    rate = (speed / 26.0f) + 0.5f;
                }
                break;
            case 0x57:
                actor->unkAA = 0x5A;
                clip = 0x116;
                rate = (speed / 6.0f) + D_800997EC;
                if (velocity > 14.0f) {
                    clip = 0x117;
                    rate = (speed / 26.0f) + 0.5f;
                }
                break;
            case 0xA8:
            case 0xA9:
                if (velocity > 14.0f) {
                    clip = 0x1B1;
                    rate = (speed / 22.0f) + D_800997F0;
                } else {
                    clip = 0x1B0;
                    rate = (speed * 0.0625f) + D_800997F4;
                }
                break;
            case 0x13:
                clip = 0x14C;
                rate = speed / 6.0f;
                break;
            case 0x89:
                clip = 0x1FB;
                rate = speed / 6.0f;
                break;
            default:
                if (velocity > 14.0f) {
                    clip = 0x2E4;
                    rate = (speed * 0.0625f) + 0.5f;
                } else {
                    clip = 0xD7;
                    rate = (speed / 6.0f) + D_800997F8;
                }
                break;
            }
        }
    } else if ((special != 0) && (state->unk78 == 0)) {
        clip = special;
        rate = (speed / 15.0f) + D_800997FC;
    } else {
        if ((D_80099800 < actor->unk44) && ((*(u16 *)((u8 *)state + 0x32)) & 1)) {
            actor->unkAA = 0x28;
            blend = 5.0f;
            rate = (actor->unk44 / 15.0f) + 0.5f;
            clip = func_1504C0B8();
        } else {
            /* Each interaction selects its own moving and idle clips. */
            if (state->unk78 == 0x16) {
                if (actor->unk44 >= 1.0f) {
                    clip = ((u8 *)state)[0x1B2] ? 0x2C6 : 0xE8;
                    actor->unkAA = 0x1E;
                    rate = (speed * 0.0625f) + D_80099804;
                } else {
                    clip = func_1504C078();
                }
            } else if (state->unk78 == 9) {
                if (actor->unk44 >= 1.0f) {
                    if (D_800BE616 == 0) {
                        actor->unkAA = 0x37;
                    }
                    clip = 0x7E;
                    if (D_800BE616 == 0) {
                        rate = (speed * 0.0625f) + D_80099808;
                    } else if (actor->unk44 >= 20.0f) {
                        clip = 0x22C;
                        rate = (speed / 22.0f) + D_8009980C;
                    }
                } else {
                    clip = func_1504C078();
                }
            } else if (state->unk78 == 0x38) {
                if (actor->unk44 >= 1.0f) {
                    clip = 0x1E1;
                    if (actor->unk44 >= 20.0f) {
                        clip = 0x1E2;
                        rate = (speed / 22.0f) + D_80099810;
                    }
                } else {
                    clip = func_1504C078();
                }
            } else if (state->unk78 == 0x39) {
                if (actor->unk84.uh != 0x1EB) {
                    if (actor->unk44 >= 1.0f) {
                        clip = 0x1EC;
                        if (actor->unk44 >= 20.0f) {
                            clip = 0x1ED;
                            rate = (speed / 22.0f) + D_80099814;
                        }
                    } else {
                        clip = func_1504C078();
                    }
                } else {
                    clip = 0x3E7;
                }
            } else if (state->unk78 == 0x37) {
                if (actor->unk84.uh != 0x1F4) {
                    if (actor->unk44 >= 1.0f) {
                        clip = 0x1F5;
                        if (actor->unk44 >= 20.0f) {
                            clip = 0x1F6;
                            rate = (speed / 22.0f) + D_80099818;
                        }
                    } else {
                        clip = func_1504C078();
                    }
                } else {
                    clip = 0x3E7;
                }
            } else if (state->unk78 == 0x3B) {
                current = actor->unk84.uh;
                if ((current != 0x222) && (current != 0x236)) {
                    if ((actor->unk44 >= 1.0f) || ((s8)state->pad20[3] > 0)) {
                        clip = 0x223;
                        actor->unkAA = 0x37;
                        if (actor->unk44 >= 20.0f) {
                            clip = 0x224;
                            rate = (speed / 22.0f) + D_8009981C;
                        }
                    } else {
                        clip = func_1504C078();
                    }
                } else {
                    clip = 0x3E7;
                }
            } else if ((state->unk78 == 0x12) || (state->unk78 == 0x18) || (state->unk78 == 0x41)) {
                if (actor->unk44 >= 1.0f) {
                    actor->unkAA = 0x50;
                    clip = 0xEC;
                    rate = (speed * 0.0625f) + D_80099820;
                    if (actor->unk44 >= 20.0f) {
                        clip = 0xF8;
                        rate = (speed / 22.0f) + D_80099824;
                    }
                } else {
                    clip = func_1504C078();
                }
            } else if (state->unk78 == 0x24) {
                if (actor->unk44 >= 1.0f) {
                    actor->unkAA = 0x50;
                    clip = 0x158;
                    rate = (speed * 0.0625f) + D_80099828;
                    if (actor->unk44 >= 20.0f) {
                        clip = 0x159;
                        rate = (speed / 22.0f) + D_8009982C;
                    }
                } else {
                    clip = func_1504C078();
                }
            } else if (state->unk78 == 0x22) {
                if (actor->unk44 >= 1.0f) {
                    actor->unkAA = 0x50;
                    clip = 0x15B;
                    rate = (speed * 0.0625f) + D_80099830;
                    if (actor->unk44 >= 20.0f) {
                        clip = 0x15C;
                        rate = (speed / 22.0f) + D_80099834;
                    }
                } else {
                    clip = func_1504C078();
                }
            } else if (state->unk78 == 0x21) {
                if (actor->unk44 >= 1.0f) {
                    actor->unkAA = 0x6E;
                    clip = 0x123;
                    rate = (speed * 0.0625f) + D_80099838;
                    if (actor->unk44 >= 15.0f) {
                        clip = 0x124;
                        rate = speed / 27.0f;
                    }
                } else {
                    clip = func_1504C078();
                }
            } else if (state->unk78 == 0x26) {
                if (actor->unk44 >= 1.0f) {
                    actor->unkAA = 0x50;
                    clip = 0x178;
                    rate = (speed * 0.0625f) + D_8009983C;
                    if (actor->unk44 >= 20.0f) {
                        clip = 0x179;
                        rate = (speed / 22.0f) + D_80099840;
                    }
                } else {
                    clip = func_1504C078();
                }
            } else if (state->unk78 == 0x3A) {
                if (actor->unk44 >= 1.0f) {
                    actor->unkAA = 0x50;
                    clip = 0x1FB;
                    rate = (speed * 0.0625f) + D_80099844;
                } else {
                    clip = func_1504C078();
                }
            } else if (state->unk78 == 0x25) {
                if (actor->unk44 >= 1.0f) {
                    actor->unkAA = 0x50;
                    clip = 0xD7;
                    rate = (speed * 0.0625f) + D_80099848;
                    if (actor->unk44 >= 20.0f) {
                        rate = (speed / 22.0f) + D_8009984C;
                    }
                } else {
                    clip = func_1504C078();
                }
            } else if ((state->unk78 == 0x2D) || (state->unk78 == 0x2E)) {
                if (actor->unk44 >= 1.0f) {
                    clip = 0x1B0;
                    rate = (speed * 0.0625f) + D_80099850;
                    if (actor->unk44 >= 20.0f) {
                        clip = 0x1B1;
                        rate = (speed / 22.0f) + D_80099854;
                    }
                } else {
                    clip = func_1504C078();
                }
            } else if (state->unk78 == 0x23) {
                if (actor->unk44 >= 1.0f) {
                    actor->unkAA = 0x50;
                    clip = 0x161;
                    rate = (speed * 0.0625f) + D_80099858;
                    if (actor->unk44 >= 20.0f) {
                        clip = 0x162;
                        rate = (speed / 22.0f) + D_8009985C;
                    }
                } else {
                    clip = func_1504C078();
                }
            } else if (state->unk78 == 0x15) {
                if (actor->unk44 >= 1.0f) {
                    actor->unkAA = 0x50;
                    clip = 0xED;
                    rate = (speed * 0.0625f) + D_80099860;
                    if (actor->unk44 >= 20.0f) {
                        rate = (speed / 22.0f) + D_80099864;
                    }
                } else {
                    clip = func_1504C078();
                }
            } else if ((state->unk78 == 0x19) || (state->unk78 == 0x40)) {
                velocity = actor->xz_velocity;
                if (velocity >= 1.0f) {
                    clip = 0x112;
                    blend = 8.0f;
                    rate = (speed * 0.125f) + D_80099868;
                    if (velocity >= 18.0f) {
                        clip = 0x111;
                        rate = (speed / 20.0f) + D_80099868;
                    }
                } else {
                    clip = func_1504C078();
                }
            } else if ((state->pad1A[0] != 0) && (movement > 1.0f)) {
                actor->unkAA = 0x28;
                clip = 0x6D;
                blend = 8.0f;
                rate = (speed / 6.5f) + D_8009986C;
            } else if ((s16)state->unk8 > 0) {
                if (movement < 1.0f) {
                    clip = func_1504C078();
                } else {
                    clip = (s32) state->unkE;
                    blend = 16.0f;
                    rate = (speed / 6.0f) + D_80099870;
                }
            } else if (state->pad17[0] != 0) {
                blend = 5.0f;
                if (D_800CC284->buttons & 0x2000) {
                    if (actor->unk84.uh != 0x283) {
                        actor->xz_velocity = (f32) (actor->xz_velocity * D_80099874);
                        D_800D1580 = 0xFF010604;
                        func_1506E5FC();
                    }
                    clip = 0x283;
                    actor->disable_run = 3U;
                    actor->disable_jump = 3;
                } else {
                    if (actor->unk84.uh == 0x283) {
                        D_800D1580 = 0xFF010604;
                        func_1506E5FC();
                    }
                    if (actor->unk44 >= 1.0f && !actor->disable_run) {
                        clip = 0x4E;
                        actor->unkAA = 0x2D;
                        rate = actor->xz_velocity / 9.0f;
                    } else {
                        clip = func_1504C078();
                    }
                }
            } else if (((*(u16 *)((u8 *)state + 0x32)) & 2) && (actor->unk44 >= 1.0f)) {
                state->pad3C[0] = 0x1C;
                actor->unkAA = 0xF;
                blend = 8.0f;
                rate = (inputSpeed / 5.0f) + D_80099878;
                clip = 0x64;
                if ((u32)func_150ADA20() % 1000U >= 988U) {
                    clip = ((u32)func_150ADA20() & 1) + 0x65;
                    rate = D_8009987C;
                    actor->disable_run = 0xFFU;
                    actor->unk83 = 0xFF;
                }
            }
        }
    }
    if ((clip != 0) && (clip != 0x3E7)) {
        func_1505E650((u8 *)actor, clip, rate, blend, 0.0f, 0.0f, 0);
    }
    return clip;
}

s32 func_1000F568(s32 arg0, u32 arg1);
u16 func_1000FA64(u16 arg0, s16 arg1, s16 arg2, s16 arg3, s32 arg4, u16 arg5, s16 arg6, s32 arg7, void *arg8, s32 arg9, s32 argA, s32 argB);
void func_1000FD38(s32 arg0, s32 arg1, s32 arg2);
s32 func_1000FF90(s32 arg0, s32 arg1, u32 arg2);
void func_10010558(u16 arg0, struct127 *arg1, s32 arg2, s16 arg3, u16 arg4, s32 arg5);
void func_10010630(u16 arg0, struct127 *arg1, s32 arg2, s16 arg3, u16 arg4);
void func_10010720(u16 arg0, struct127 *arg1, s32 arg2, s16 arg3, u16 arg4, s32 arg5);
s32 func_10010894(struct127 *arg0);
void func_100109D0(struct127 *arg0);
void func_10010A3C(struct127 *arg0);
f32 func_15048A70(f32 arg0, f32 arg1);
void func_15062BDC(struct127 *arg0, f32 arg1, f32 arg2);
void func_15071D38(void);
s32 func_1507BB28(s32 unused, s32 id);
void func_1507E7E4(u8 *actor, u8 channel, u8 priority, u16 duration, s32 amount);
void func_1507EABC(u8 *actor);
void func_1507EB4C(u8 *arg0, s32 arg1);
void func_15080828(s32 special);
void func_15080BE8(void);
s32 func_15080CF4(void);
u8 *func_15083E90(u8 selector);
u8 *func_150DBD70(u8 selector);
void func_1512D2E4(u8 *arg0, s32 arg1);
s32 func_1514F568(s32 arg0);
s32 func_151D4668(u8 *arg0);
void func_151D4D58(u8 *arg0);
s32 func_151F2CDC(void);

void func_15073FA0(void);
void func_150D8B88(struct127 *);
void func_150FC438(void *,struct127 *,u8,u8);
void func_151D469C(struct127 *,s32,s32,s32,s32);
extern u16 D_800BE710[];
extern u8 D_800D2E60[];
extern u8 D_80086100[], D_800996A0[], D_800996A6[], D_800996C0[], D_800996C8[], D_800996D0[];
void func_1000EC24(void);
void func_1000EFB4(void);
void func_151037DC(void);
extern u8 *D_800D3098;


extern f32 fabsf(f32);
#ifdef __sgi
#pragma intrinsic (fabsf)
#endif

extern f32 D_80099988;
extern f32 D_8009998C;
extern f32 D_80099990;
extern f32 D_80099994;
extern f32 D_80099998;
extern f32 D_8009999C;
extern f32 D_800999A0;
extern f32 D_800999A4;
extern f32 D_800999A8;
extern f32 D_800999AC;
extern f32 D_800999B0;
extern f32 D_800999B4;
extern f32 D_800999B8;
extern f32 D_800999BC;
extern f32 D_800999C0;
extern f32 D_800999C4;
extern f32 D_800999C8;
extern f32 D_800999CC;
extern f32 D_800999D0;
extern f32 D_800999D4;
extern f32 D_800999D8;
extern f32 D_800999DC;
extern f32 D_800999E0;
extern f32 D_800999E4;
extern f32 D_800999E8;
extern f32 D_800999EC;
extern f32 D_800999F0;
extern f32 D_800999F4;
extern f32 D_800999F8;
extern f32 D_800999FC;
extern f32 D_80099A00;
extern u8 D_800BE9A0;
extern u8 D_800BE9B4;
extern s32 D_800BE9E4;
extern u8 D_800C3A58;
extern s32 D_800CC280;
extern s32 D_800CC290;
extern s8 D_800CC2B0;
extern struct126 *D_800CC5EC;
extern u8 D_800D1940;
extern s32 D_800D1958;
extern u8 D_800D2E68;


typedef struct { u32 data[2]; } SoundList;

/* Dispatch the current actor command and apply its shared cleanup.
 * Most paths return the requested animation clip or 1000 for a handled action.
 * The retail caller supplies the final five arguments on the stack. */
s32 func_15065A5C(struct127 *actor, u32 buttons, u32 flags, f32 height, s32 secondary, s32 command, s32 stunned, s32 expired, s32 force) {
    s32 requestedClip;
    f32 clipRate;
    f32 clipBlend;
    f32 clipStart;
    s32 clearCommandOnStun;
    s32 markAction;
    u8 returnHandled;
    s32 deferredEvent;
    s32 clipSetIndex;
    s32 initialClip;
    s32 heldClip;
    s32 transitionClip;
    s32 slowClip;
    s32 fastClip;
    s32 effectId;
    u8 *soundTable;
    struct127 *relatedActor;
    f32 throwSpeed;
    u8 actionPending[4];
    struct108 *temp_a0_7;
    u8 releasedButton;
    s32 movementSoundId;
    struct126 *temp_v1;
    s32 clearAction;
    struct126 *activeState;
    s32 pointIndex;
    s32 clipPair[2];
    struct126 *commandState;
    struct126 *timerState;
    s32 alternateClip;
    u16 temp_a0;
    f32 temp_f0;
    /* The N64 sound API passes callback addresses as 32-bit arguments. */
    s32 interactionSoundCallback;
    u16 actionValue;
    s32 callbackOrSoundRoll;
    s16 temp_v0;
    s16 headingOffset;
    s16 turnRateOrThrowAngle;
    s16 var_v0_3;
    s32 var_a1;
    s32 var_a2;
    SoundList sounds;
    struct127 *linkedActor;
    s32 interactionFallback;
    s32 exitInteractionState;
    s32 var_t1;
    u8 soundBusy;
    s32 interactionState;
    s32 nextInteractionState;
    s32 primaryClip;
    struct126 *temp_v1_5;
    s32 grenadeEventId;
    s32 grenadeObjectType;
    struct127 *throwObject;
    s32 releaseClipOrObjectType;
    u16 headingOrTimer;
    u16 temp_a0_8;
    f32 throwHorizontal;
    f32 throwVertical;
    f32 throwDepth;
    u8 var_a0;
    s32 var_v0;
    u8 *temp_v1_56;
    u16 *commandClips;

    clearCommandOnStun = 1;
    markAction = 0;
    returnHandled = 0;
    deferredEvent = 0;
    clipRate = 1.0f;
    clipBlend = 4.0f;
    clipStart = 0.0f;
    requestedClip = 0;
    if ((actor->unk31C->unk11A == 3) || (actor->stunned != 0) || (secondary != 0)) {
        flags &= ~0x4000;
        D_800CC28C &= ~0x4000;
        if (secondary != 0) {
            if (actor->stunned == 0) {
                actor->pad1C4 = 0;
            }
            flags = (s32)flags & ~0x2000;
            D_800CC28C &= ~0x2000;
        }
    }
    if (actor->y_velocity > 0.0f) {
        height += 50.0f;
    }
    /* The 66-entry table starts at command 1. Out-of-range values use the shared cleanup. */
    switch (command) {
    /* These four commands share a row of four clip IDs per action. */
    case 0x2:
    case 0xA:
    case 0x13:
    case 0x34:
        returnHandled = 1;
        if (command == 2) {
            clipSetIndex = 0;
        } else if (command == 0x13) {
            clipSetIndex = 1;
        } else if (command == 0xA) {
            clipSetIndex = 2;
        } else {
            clipSetIndex = 3;
        }
        if (stunned != 0) {
            if (command != 0xA) {
                if (command == 0x34) {
                    func_150836CC(actor, 0x3D);

                    actor->unk31C->unk11A = 0;
                }
            } else {
                func_150836CC(actor, 0x28);
                func_150836CC(actor, 0x29);

                actor->unk31C->unk11A = 0;
            }
        }
        var_a0 = actor->unk31C->unk78;
        if (command == var_a0) {
            actor->xz_velocity = 0.0f;
            var_a0 = actor->unk31C->unk78;
        }
        if ((actor->in_water != 0) && ((command == var_a0) || (actor->unk31C->unk11A != 0))) {
            actor->unk31C->unk78 = 0;
            actor->disable_run = 0;
            actor->unk83 = 0;
            if (command == 0xA) {
                func_150836CC(actor, 0x28);
                func_150836CC(actor, 0x29);
                actor->unk31C->unk11A = 0;
            }
            var_a0 = actor->unk31C->unk78;
        } else if (((height <= 0.0f) && (flags & 0x4000)) || (secondary != 0)) {
            if ((var_a0 != 0) || (secondary != 0)) {
                if (((*(u16 *)((u8 *)actor->unk31C + 0x72)) == 0) || (secondary != 0)) {
                    actor->disable_run = 0xFF;
                    actor->disable_jump = 0xFF;
                    actor->unk83 = 0xFF;
                    requestedClip = *(u16 *)(D_800996A6 + (clipSetIndex * 8));
                    actor->unk31C->unk11A = 3;
                    (*(u16 *)((u8 *)actor->unk31C + 0x72)) = 0x5AU;
                    markAction = 1;
                    var_a0 = actor->unk31C->unk78;
                }
            } else if ((*(u16 *)((u8 *)actor->unk31C + 0x72)) == 0) {
                temp_v0 = actor->camera->unk73C;
                if ((temp_v0 != 1) && (temp_v0 != 3)) {
                    actor->unk31C->pad1A[1] = 0;
                    actor->unk31C->unk11A = 1;
                    requestedClip = *(u16 *)(D_800996A0 + (clipSetIndex * 8));
                    actor->unk83 = 0xFF;
                    actor->disable_run = 0xFF;
                    (*(u16 *)((u8 *)actor->unk31C + 0x72)) = 0x5AU;
                    var_a0 = actor->unk31C->unk78;
                }
            }
            flags &= ~0x4000;
        }
        commandClips = (u16 *)(D_800996A0 + clipSetIndex * 8);
        if ((var_a0 != 0) && (flags & 0x2000) && (requestedClip == 0) && (actor->unk84.uh == commandClips[1])) {
            requestedClip = commandClips[2];
            actor->unk31C->pad1A[1] += 1;
        }
        temp_a0_8 = actor->unk84.uh;
        if (((temp_a0_8 == commandClips[1]) || (temp_a0_8 == commandClips[0]) || (temp_a0_8 == commandClips[2]) || (requestedClip != 0)) && (requestedClip != commandClips[3])) {
            actor->unk31C->unk78 = (u8) command;
            D_800CC284->buttons &= 0xDFFF;
            markAction = 1;
        } else {
            actor->unk31C->unk78 = 0;
        }
        if (D_800C3A58 != 0) {
            temp_v1 = actor->unk31C;
            var_a0 = temp_v1->unk11A;
            if ((var_a0 == 1) || (var_a0 == 2)) {
                requestedClip = commandClips[1];
                actor->unk83 = 0xFF;
                temp_v1->unk78 = (u8) command;
                actor->unk31C->unk11A = 2;
                switch (command) {
                case 10:
                    func_15083568((u8 *) actor, 0x28, 1.0f, 0);
                    func_15083568((u8 *) actor, 0x29, 1.0f, 0);
                    break;
                case 2:
                case 19:
                    func_15083568((u8 *) actor, 8, 1.0f, 0);
                    break;
                }
            } else {
                temp_v1->unk11A = 0;
                actor->unk31C->unk78 = 0;
                switch (command) {
                case 0x34:
                    func_150836CC(actor, 0x3D);
                    break;
                case 0xA:
                    func_150836CC(actor, 0x28);
                    func_150836CC(actor, 0x29);
                    break;
                case 2:
                case 0x13:
                    func_150836CC(actor, 8);
                    break;
                }
            }
        }
        break;
    case 0x14:
    case 0x3F:
        if (command == 0x14) {
            initialClip = 0x102;
            heldClip = 0x103;
            effectId = 0x28;
            transitionClip = 0x12B;
            slowClip = 0xF7;
            fastClip = 0xC3;
        } else {
            initialClip = 0x2CA;
            heldClip = 0x2CB;
            effectId = 0x2F;
            transitionClip = 0x2CE;
            slowClip = 0x2CC;
            fastClip = 0x2CD;
        }
        requestedClip = 0x3E7;
        if ((expired != 0) && (actor->unk31C->unk78 != 0)) {
            func_15083568((u8 *) actor, effectId, 1.0f, 0);

        }
        if ((flags & 0x4000) && (height <= 0.0f)) {
            activeState = actor->unk31C;
            if (activeState->unk78 != 0) {
                actor->disable_run = 0xFF;
                actor->unk83 = 0xFF;
                actor->disable_jump = 0xFF;
                activeState->unk11A = 3;
                clipRate = 2.0f;
                requestedClip = heldClip;
                actor->unk31C->unk78 = 0;
            } else {
                actor->disable_run = 0x10;
                actor->unk83 = 0x10;
                actor->disable_jump = 0x10;
                clipRate = 2.0f;
                activeState->unk11A = 1;
                requestedClip = initialClip;
                actor->unk31C->unk78 = (u8) command;
            }
        }
        if (requestedClip != 0x3E7) {
            clipRate = 2.0f;
        } else if ((secondary != 0) && (actor->unk65 != 0)) {
            func_150836CC(actor, effectId);
            actor->unk31C->unk11A = 0;
        } else if (command == actor->unk31C->unk78) {
            actor->unkAA = 0x4B;
            if (stunned != 0) {
                clearCommandOnStun = 0;
            } else {
                activeState = actor->unk31C;
                if (activeState->pad196[1] != 0) {
                    actor->disable_jump = 0xA;
                    actor->disable_run = 0;
                    if (flags & 0x2000) {
                        temp_v1_5 = actor->unk31C;
                        if ((*(u16 *)((u8 *)temp_v1_5 + 0x72)) == 0) {
                            actor->unk83 = 0xF;
                            (*(u8 *)((u8 *)temp_v1_5 + 0x1B4)) = (u8) ((*(u8 *)((u8 *)temp_v1_5 + 0x1B4)) | 3);
                            D_800CC2B0 = 1;
                            requestedClip = transitionClip;
                            clipStart = 6.0f;
                            (*(u16 *)((u8 *)actor->unk31C + 0x72)) = 0x28U;
                        }
                    }
                } else if (((flags & 0x2000) == 0x2000) && (height <= 0.0f) && (actor->disable_run == 0) && ((*(u16 *)((u8 *)activeState + 0x72)) == 0)) {
                    (*(u16 *)((u8 *)activeState + 0x72)) = 0x28U;
                    requestedClip = actor->xz_velocity > 2.0f ? fastClip : slowClip;
                    actor->disable_run = 0xF;
                    actor->unk83 = 0xF;
                    actor->disable_jump = 0xF;
                }
            }
        }
        goto finish_command;
    case 0x3:
        returnHandled = 1;
        if ((secondary != 0) || (stunned != 0)) {
            if (D_800BE9F0 != 0xA) {
                actor->unk31C->unk78 = 0;
                actor->unk31C->padD = 0;
                actor->unk83 = 0;
            }
            if (stunned != 0) {
                clearCommandOnStun = 0;
            }
        } else {
            if (actor->unk31C->unk16 == 0) {
                temp_v0 = (s16) actor->unk31C->unk8;
                if (temp_v0 != 0) {
                    actor->unk31C->unk8 = temp_v0 - D_800BE9A0;

                    if ((s16) actor->unk31C->unk8 < 0x64) {
                        actor->unk31C->unkE = 0xAD;
                        actor->unk31C->unk16 = 0xC8;

                        func_1507EB4C((u8 *) actor, 0x2A);

                        clipRate = D_80099988;
                        actor->disable_run = 0xFF;
                        actor->unk83 = 0xFF;
                        actor->unk31C->unk78 = 0;
                        requestedClip = 0x2D;
                    }
                }
                if (actor->unk31C->unk16 == 0) {
                    if ((height <= 0.0f) && (flags & 0x4000)) {
                        actor->disable_run = 0xFF;
                        actor->unk83 = 0xFF;
                        if (actor->unk31C->unk78 != 0) {
                            requestedClip = 0x2D;
                            clipRate = D_8009998C;
                            actor->unk31C->unk78 = 0;
                        } else {
                            actor->unk31C->unk78 = 3;
                            requestedClip = 0x2E;
                            actor->unk31C->padD = 0;
                            clipRate = D_80099990;
                        }
                    } else if ((actor->unk31C->unk78 == 3) && (actor->disable_run != 0xFF)) {
                        actor->unk31C->unk78 = 3;
                        requestedClip = 0x2C;
                        if (D_800BE616 != 0) {
                            actor->disable_jump = 0xA;
                        }
                        D_800CC2B2 = D_800CC284->stickX * 0x96;
                        commandState = actor->unk31C;
                        if (commandState->unk84 != 0) {
                            commandState->unk12 = 0;
                        } else if ((D_800CC2B2 < -0x1F40) && (commandState->unk12 < -0x1B58)) {
                            temp_a0 = actor->unk76 + (D_800CC264 * 7);
                            actor->unk7A = temp_a0;
                            actor->unk76 = temp_a0;
                            requestedClip = 0xE0;
                            clipRate = 3.0f;
                        } else if ((D_800CC2B2 >= 0x1F41) && (commandState->unk12 >= 0x1B59)) {
                            temp_a0 = actor->unk76 - (D_800CC264 * 7);
                            actor->unk7A = temp_a0;
                            actor->unk76 = temp_a0;
                            requestedClip = 0xE0;
                            clipRate = 3.0f;
                        }
                        D_800CC2B4 = 10.0f;
                        clipBlend = 8.0f;
                        commandState = actor->unk31C;
                        actor->disable_run = 0x10;
                        actor->unk83 = 0x10;
                        if (commandState->padD == 0) {
                            commandState->padD = 1;
                            func_150D8B88(actor);
                        }
                    }
                }
            }
        }
        goto finish_command;
    case 0x1:
    case 0x35:
        if ((flags & 0x4000) && ((height <= 0.0f) || (command == 0x35)) && (D_800CC5EC->unk4E != 1) && ((s32) actor->unk13C < 0x64) && (actor->unkA9 == 0)) {
            actor->unk81 = 1;
            actor->unkA9 = 2;
            actor->disable_run = 0x78;
            actor->gravity = 6.0f;
            actor->unk1CC = D_80099994;
            requestedClip = 0x4A;
            actor->xz_velocity *= 0.5f;
            clipRate = D_80099998;
            actor->y_velocity = 80.0f;
            actor->unk31C->unk31 = 0;
        }
        goto finish_command;
    case 0x4:
        commandState = actor->unk31C;
        if (flags & 0x4000) {
            commandState->unk78 = (u8) command;
            return 0;
        }
        commandState->unk78 = 0;
        return 0;
    case 0x42:
        if (!(D_800D2E68 & 4)) {
            commandState = actor->unk31C;
            if (flags & 0x4000) {
                commandState->unk78 = (u8) command;
                return 0;
            }
            commandState->unk78 = 0;
            goto block_146;
        }
block_146:
        return 0;
    case 0x5:
        if ((flags & 0x4000) && (height <= 0.0f)) {
            if (actor->unk84.uh == 0x2F) {
                requestedClip = 0x3E7;
            } else {
                actor->unk31C->unk30 = 0x12;
                requestedClip = 0x2F;
                /* The contact records store signed halfwords. Movement interpolates these targets as floats. */
                if (D_800BE9F0 == 0x31) {
                    *(f32 *)((u8 *)actor->unk31C + 0x28) = (f32)*(s16 *)(D_800D3098 + 0x270);
                    *(f32 *)((u8 *)actor->unk31C + 0x2C) = (f32)*(s16 *)(D_800D3098 + 0x274);
                    func_150DBD70(5U);
                } else {
                    *(f32 *)((u8 *)actor->unk31C + 0x28) = (f32)*(s16 *)(D_800D3098 + 0x68);
                    *(f32 *)((u8 *)actor->unk31C + 0x2C) = (f32)*(s16 *)(D_800D3098 + 0x6C);
                    func_150DBD70(0U);
                }
                actor->unk76 = 0xC000;
                clipRate = D_8009999C;
                clipBlend = 6.0f;
                actor->disable_run = 0xFF;
                actor->unk83 = actor->disable_run;
                deferredEvent = 0x143;
            }
        }
        goto finish_command;
    case 0x6:
        commandState = actor->unk31C;
        if (commandState->unk78 == 0) {
            if ((flags & 0x4000) && (height <= 0.0f) && ((*(u16 *)((u8 *)commandState + 0x72)) == 0)) {
                actor->disable_run = 0xFF;
                actor->unk83 = actor->disable_run;
                requestedClip = 0x44;
                commandState->unk78 = 6;
            }
        } else if (actor->unk84.uh != 0x44) {
            actor->disable_run = 0;
            actor->unk83 = 0;
            commandState->unk78 = 0;
        } else {
            requestedClip = 0x3E7;
        }
        goto finish_command;
    case 0x36:
        if ((flags & 0x4000) && (height <= 0.0f)) {
            var_a2 = func_1503195C((u8 *) actor, 0x3C, 0U);
            if ((var_a2 != 0) && ((*(s32 *)((u8 *)var_a2 + 0x38)) < 0x12C)) {
                requestedClip = 0x240;
                actor->disable_run = 0xFF;
                actor->disable_jump = 0xFF;
                *(s8 *)&actor->unk83 = -1;
            }
        }
        goto finish_command;
    case 0x7:
        commandState = actor->unk31C;
        if (commandState->unk78 == 0) {
            if ((flags & 0x4000) && (height <= 0.0f) && ((*(u16 *)((u8 *)commandState + 0x72)) == 0)) {
                actor->disable_run = 0xFF;
                actor->unk83 = actor->disable_run;
                requestedClip = 0x45;
                commandState->unk78 = 7;
            }
        } else if (actor->unk84.uh != 0x45) {
            actor->disable_run = 0;
            actor->unk83 = 0;
            commandState->unk78 = 0;
        } else {
            requestedClip = 0x3E7;
        }
        goto finish_command;
    case 0x8:
        relatedActor = &D_800CC2D0[actor->unk65 - 1];
        actor->disable_jump = 0x14;
        if (flags & 0xC000) {
            primaryClip = relatedActor->unk84.uh;
            if ((primaryClip == 0) || ((u16) relatedActor->unk22E != 0) || (primaryClip == 0xC) || (primaryClip == 0xD)) {
                /* Run the selected event with the linked actor as the current actor. */
                D_800D154C = relatedActor;
                /* When both bits are set, event 14 takes priority. */
                if (flags & 0x4000) {
                    actionValue = 0xE;
                } else {
                    actionValue = 0x10;
                    relatedActor->unk84.uh = 0;
                }

                relatedActor->unk218 = (struct216 *)func_1507BB28(1, actionValue);
                relatedActor->unk21C = 0;
                D_800D154C = actor;
                relatedActor->unk22E = relatedActor->unk21C;
            }
            requestedClip = 0x3E7;
        }
        goto finish_command;
    case 0x27:
        commandState = actor->unk31C;
        if (command != commandState->unk78) {
            commandState->unk78 = 0x27;
            actor->unk1C9 = 6;
            actor->unk31C->pad17[0] = 1;
        }
        goto finish_command;
    case 0x9:
        if (D_800C3A58 != 0) {
            var_a0 = actor->unk31C->unk11A;
            if ((var_a0 == 1) || (var_a0 == 2)) {
                func_15063404(actor);
            } else {
                func_150634E4(actor);
            }
        }
        if (command == actor->unk31C->unk78) {
            temp_v0 = actor->unk31C->unk80;
            var_v0_3 = (D_800CC284->stickX * -0x64) - temp_v0;
            if (var_v0_3 >= 0x259) {
                var_v0_3 = 0x258;
            }
            if (var_v0_3 < -0x258) {
                var_v0_3 = -0x258;
            }
            actor->unk31C->unk80 = temp_v0 + var_v0_3;
            temp_v1 = actor->unk31C;
            temp_v0 = temp_v1->unk82;
            var_v0_3 = ((D_800CC284->stickY << 5) - temp_v0) + 0x240;
            if (var_v0_3 >= 0x12D) {
                var_v0_3 = 0x12C;
            }
            if (var_v0_3 < -0x12C) {
                var_v0_3 = -0x12C;
            }
            temp_v1->unk82 = temp_v0 + var_v0_3;
            if (((secondary != 0) && ((actor->unk65 != 0) || (actor->stunned != 0) || (actor->unk28 != 0.0f))) || (actor->in_water != 0)) {
                func_150634E4(actor);
            } else if (secondary != 0) {
                clipRate = D_800999A0;
                var_a2 = func_15063E84(actor, 0x7DU, 1U, 0, flags | 0x4000);
                requestedClip = var_a2;
                if (var_a2 == 0x3E7) {
                    func_150634E4(actor);
                }
            } else if (stunned != 0) {
                clearCommandOnStun = 0;
            } else {
                temp_v1 = actor->unk31C;
                actor->disable_jump = 0xA;
                if (temp_v1->matrix_physics != 0) {
                    if ((buttons & 0x2000) && (actor->unk48 < D_800999A4)) {
                        temp_a0 = (*(u16 *)((u8 *)temp_v1 + 0x7E));
                        (*(u16 *)((u8 *)temp_v1 + 0x7E)) = (u16) (temp_a0 + ((s32) (D_800CC264 * 4) / 3));
                        if ((temp_a0 ^ (*(u16 *)((u8 *)actor->unk31C + 0x7E))) & 0x100) {
                            D_800D1580 = 0x13;
                            if ((*(u16 *)((u8 *)actor->unk31C + 0x7E)) & 0x200) {
                                D_800D1580 = 0x14;
                            }
                            func_15071D38();
                            D_800D1580 = 0xFF0306E0;
                            func_1506E5FC();
                            func_10010630(((func_150ADA20() & 1) + 0x2F5), actor, 0x7D00, 0x1F4, 0x3E8U);
                            if (!(func_150ADA20() & 7)) {
                                func_10010720(0x5CDU, actor, 0x5DC0, 0x1F4, 0x3E8U, 0x3C);
                            }
                        }
                    } else {
                        temp_a0 = (*(u16 *)((u8 *)temp_v1 + 0x7E));
                        (*(u16 *)((u8 *)temp_v1 + 0x7E)) = (u16) (((temp_a0 >> 8) << 8) | ((u8)((u8)temp_a0 << 1) | 1));
                    }
                } else {
                    func_15063A38(actor, buttons, 0x2010U);
                    temp_a0 = actor->unk84.uh;
                    if ((temp_a0 != 0x11A) && (temp_a0 != 0x7B)) {
                        actionPending[0] = 0;
                        var_a2 = buttons & 0x2000;
                        if ((var_a2 == 0) && ((u16) actor->unk31C->unk88 & 0x2000)) {
                            actionPending[0] = 1;
                        }
                        temp_v1 = actor->unk31C;
                        if (((*(s16 *)((u8 *)temp_v1 + 0x24)) == 0) || (flags & 0x8000)) {
                            requestedClip = 0x11A;
                            if (!(flags & 0x8000)) {
                                actionPending[0] = 1;
                            }
                            (*(s16 *)((u8 *)temp_v1 + 0x24)) = 0x3C;
                            actor->disable_run = 0xFF;
                            actor->unk83 = actor->disable_run;
                        } else if ((var_a2 != 0) && (actor->disable_run == 0)) {
                            temp_f0 = actor->xz_velocity;
                            if (temp_f0 != 0.0f) {
                                requestedClip = 0x20D;
                                if (actor->unk44 >= 20.0f) {
                                    requestedClip = 0x238;
                                    clipRate = (temp_f0 / 22.0f) + D_800999A8;
                                }
                                if ((buttons & 0x10) != 0x10) {
                                    temp_v1->unk12 = 0;
                                    actor->unk31C->pad3C[0] = 3;
                                } else {
                                    temp_v1->pad3C[0] = 0;
                                }
                                if (D_800BE616 == 0) {
                                    actor->unkAA = 0x37;
                                }
                            } else {
                                requestedClip = 0x7C;
                            }
                            actor->unk83 = 8;
                            if ((actor->unk84.uh != 0x7C) && (actor->unk84.uh != 0x20D) && (actor->unk84.uh != 0x238)) {
                                func_151D4668((u8 *) actor);
                                soundTable = D_800996C0;
                                func_1000FA64(0x2CFU, (s16) (s32) actor->x_position, (s16) (s32) actor->y_position, (s16) (s32) actor->z_position, 0x7FFF, 0x3E8U, 0x1F4, (s32) func_1000EFB4, actor, (s32)soundTable, 0, 0);
                                var_a0 = actor->id;
                                if (((var_a0 == 0x3B) || (var_a0 == 0x80)) && !(func_150ADA20() & 3)) {
                                    if (actor->id == 0x3BU) {
                                        movementSoundId = func_1000F568(0x543, 4U);
                                    } else {
                                        movementSoundId = func_1000F568(0x57C, 6U);
                                    }
                                    func_1000FA64(movementSoundId, (s16) (s32) actor->x_position, (s16) (s32) actor->y_position, (s16) (s32) actor->z_position, 0x7FFF, 0x3E8U, 0x1F4, (s32) func_1000EFB4, actor, (s32)soundTable, 0, 0);
                                }
                            }
                        } else {
                            var_a2 = actor->unk2EC;
                            if ((var_a2 != 0) && (D_800BE9F0 == 0x36)) {
                                if ((flags & 0x4000) && (var_a2 == 1) && (actor->unk28 == 0.0f)) {
                                    clipBlend = 16.0f;
                                    clipRate = D_800999AC;
                                    requestedClip = 0x20F;
                                    actor->unk76 = 0;
                                    if (actor->x_position > 0.0f) {
                                        actor->unk76 = 0x8000;
                                        requestedClip = 0x20E;
                                    }
                                    actor->xz_velocity = 0.0f;
                                    actor->disable_run = 0xFF;
                                    actor->unk83 = actor->disable_run;
                                    actor->unk81 = 1;
                                }
                            } else {
                                clipRate = D_800999B0;
                                requestedClip = func_15063E84(actor, 0x7DU, 1U, 0, flags);
                            }
                        }
                        if (actionPending[0] != 0) {
                            func_151D4D58((u8 *) actor);
                        }
                    }
                }
            }
        } else {
            clipRate = D_800999B4;
            var_a2 = func_15063E84(actor, 0x7BU, 1U, command, flags);
            requestedClip = var_a2;
            if (var_a2 != 0x3E7) {
                (*(s16 *)((u8 *)actor->unk31C + 0x24)) = 0x3C;
            }
        }
        goto finish_command;
    case 0x38:
        if (command == actor->unk31C->unk78) {
            if ((secondary != 0) && (actor->unk65 != 0)) {
                func_150836CC(actor, 0x7B);
                actor->unk31C->unk11A = 0;
            } else if (stunned != 0) {
                clearCommandOnStun = 0;
            } else {
                actor->disable_jump = 0xA;
                func_15063A38(actor, buttons, 0x2010U);
                var_a2 = buttons & 0x2000;
                if (actor->unk84.uh != 0x1DD) {
                    releasedButton = 0;
                    if ((var_a2 == 0) && ((u16) actor->unk31C->unk88 & 0x2000)) {
                        releasedButton = 1;
                    }
                    if (var_a2 != 0) {
                        temp_f0 = actor->xz_velocity;
                        requestedClip = 0x1E0;
                        if (temp_f0 != 0.0f) {
                            if (actor->unk44 >= 20.0f) {
                                requestedClip = 0x254;
                                clipRate = (temp_f0 / 22.0f) + D_800999B8;
                            } else {
                                requestedClip = 0x253;
                            }
                            if ((buttons & 0x10) != 0x10) {
                                actor->unk31C->pad3C[0] = 3;
                                actor->unk31C->unk12 = 0;
                            }
                        }
                        clipBlend = 0.0f;
                        actor->unk83 = 8;
                        if ((actor->unk84.uh != 0x1E0) && (actor->unk84.uh != 0x253) && (actor->unk84.uh != 0x254)) {
                            func_151D4668((u8 *) actor);
                            soundTable = D_800996C8;
                            func_1000FA64(0x2CFU, (s16) (s32) actor->x_position, (s16) (s32) actor->y_position, (s16) (s32) actor->z_position, 0x7FFF, 0x3E8U, 0x1F4, (s32) func_1000EFB4, actor, (s32)soundTable, 0, 0);
                            var_a0 = actor->id;
                            if (((var_a0 == 0x3B) || (var_a0 == 0x80)) && !(func_150ADA20() & 3)) {
                                if (actor->id == 0x3BU) {
                                    movementSoundId = func_1000F568(0x543, 4U);
                                } else {
                                    movementSoundId = func_1000F568(0x57C, 6U);
                                }
                                func_1000FA64(movementSoundId, (s16) (s32) actor->x_position, (s16) (s32) actor->y_position, (s16) (s32) actor->z_position, 0x7FFF, 0x3E8U, 0x1F4, (s32) func_1000EFB4, actor, (s32)soundTable, 0, 0);
                            }
                        }

                        (*(u16 *)((u8 *)actor->unk31C + 0x1A4)) = (u16) ((*(u16 *)((u8 *)actor->unk31C + 0x1A4)) + (D_800BE9E4 * 0xA));

                        temp_a0 = (u16) actor->unk31C->unk1A2;
                        if ((s32) temp_a0 >= 0xB0) {
                            actor->unk31C->unk1A2 = 0xAF;
                            temp_a0 = (u16) actor->unk31C->unk1A2;
                        }
                        actor->unk31C->unk1A2 = temp_a0 + ((*(u16 *)((u8 *)actor->unk31C + 0x1A4)) * D_800BE9E4);

                        if ((s32) (u16) actor->unk31C->unk1A2 >= 0x1E01) {
                            actor->unk31C->unk1A2 = 0x1E00;
                        }
                    } else {
                        clipRate = D_800999BC;
                        requestedClip = func_15063E84(actor, 0x1DEU, 1U, 0, flags);
                        actor->unk31C->unk1A2 = 0;
                        (*(u16 *)((u8 *)actor->unk31C + 0x1A4)) = 0U;
                    }
                    if (releasedButton != 0) {
                        func_151D469C(actor, 5, 0x78, 0xFF, 1);
                    }
                }
            }
        } else {
            clipRate = D_800999C0;
            requestedClip = func_15063E84(actor, 0x1DDU, 1U, command, flags);
        }
        goto finish_command;
    case 0x39:
        if (command == actor->unk31C->unk78) {
            if ((secondary != 0) && (actor->unk65 != 0)) {
                func_150836CC(actor, 0x82);
                actor->unk31C->unk11A = 0;
            } else if (stunned != 0) {
                clearCommandOnStun = 0;
            } else {
                actor->disable_jump = 0xA;
                func_15063A38(actor, buttons, 0x2010U);
                temp_a0 = actor->unk84.uh;
                if (temp_a0 != 0x1EE) {
                    if (temp_a0 == 0x21E) {
                        actor->disable_run = 0xFF;
                    }
                    commandState = actor->unk31C;
                    if (((*(s16 *)((u8 *)commandState + 0x24)) == 0) || ((flags & 0x8000) && (actor->unk84.uh != 0x21E))) {
                        if (actor->unk28 == 0.0f) {
                            (*(s16 *)((u8 *)commandState + 0x24)) = 0x1E;
                            actor->disable_run = 0xFF;
                            actor->unk83 = 0xFF;
                            requestedClip = 0x21E;
                        }
                    } else if ((flags & 0x2000) && (temp_a0 = actor->unk84.uh, (temp_a0 != 0x1EE)) && (temp_a0 != 0x21E)) {
                        requestedClip = 0x3E7;
                        if (actor->xz_velocity == 0.0f) {
                            requestedClip = 0x1EB;
                        } else {
                            D_800D1580 = 0x53;
                            func_15071D38();
                        }
                        callbackOrSoundRoll = (s32) func_151037DC;
                        func_1000FD38(callbackOrSoundRoll, (s32) actor, (s32) actor->unique_id);
                        func_1000FA64(((func_150ADA20() & 1) + 0x2F3), (s16) (s32) actor->x_position, (s16) (s32) actor->y_position, (s16) (s32) actor->z_position, 0x7D00, 0x5DCU, 0x1F4, callbackOrSoundRoll, actor, (s32) actor->unique_id, 0, 0);
                        if (actor->camera != NULL) {
                            func_10010558((func_150ADA20() % 3U) + 0x2EB, actor, 0x7D00, 0x64, 0x78U, 0x1E);
                        }
                    } else {
                        clipRate = D_800999C4;
                        requestedClip = func_15063E84(actor, 0x1EFU, 1U, 0, flags);
                    }
                }
            }
        } else {
            clipRate = D_800999C8;
            var_a2 = func_15063E84(actor, 0x1EEU, 1U, command, flags);
            requestedClip = var_a2;
            if (var_a2 != 0x3E7) {
                (*(s16 *)((u8 *)actor->unk31C + 0x24)) = 0x1E;
            }
        }
        goto finish_command;
    case 0x37:
        if (command == actor->unk31C->unk78) {
            if ((secondary != 0) && (actor->unk65 != 0)) {
                func_150836CC(actor, 0x85);
                actor->unk31C->unk11A = 0;
            } else if (stunned != 0) {
                clearCommandOnStun = 0;
            } else {
                actor->disable_jump = 0xA;
                func_15063A38(actor, buttons, 0x2010U);
                if ((flags & 0x2000) && (actor->unk84.uh != 0x1F7) && (actor->unk31C->unk19E == 0)) {
                    requestedClip = (func_150ADA20() & 3) ? 0x1F4 : 0x235;
                    clipBlend = 0.0f;
                    actor->unk31C->unk19E = 0x78;
                    actor->disable_run = 0xFF;
                    actor->unk83 = 0xFF;
                } else if (flags & 0x4000) {
                    clipRate = D_800999CC;
                    requestedClip = func_15063E84(actor, 0x1F8U, 1U, 0, flags);
                }
            }
        } else {
            clipRate = D_800999D0;
            requestedClip = func_15063E84(actor, 0x1F7U, 1U, command, flags);
        }
        goto finish_command;
    case 0xB:
        if (actor->unk84.uh == 0x68) {
            if ((actor->unk2D0->unk8 < 68.0f) && (actor->unk222 != 0)) {
                D_800CC2B2 = (actor->unk7A - func_15063390(actor)) - 0x2000;
            }
            requestedClip = 0x3E7;
            D_800CC2B4 = 4.0f;
        } else if ((flags & 0x4000) && (height <= 0.0f)) {
            clipRate = D_800999D4;
            requestedClip = 0x68;
            clipBlend = 6.0f;
            actor->disable_run = 0xFF;
            actor->unk83 = 0xFF;
        }
        goto finish_command;
    case 0xC:
    case 0x16:
        requestedClip = 0x3E7;
        commandState = actor->unk31C;
        if ((secondary != 0) && (command == 0x16)) {
            if (command == commandState->unk78) {
                clearAction = 1;
                if ((s32) actor->unk28 == 0) {
                    var_t1 = func_15063E84(actor, 0x78U, 1U, 0, flags | 0x4000);
                    requestedClip = var_t1;
                    if (var_t1 != 0x3E7) {
                        clearAction = 0;
                    }
                }
                if (clearAction != 0) {
                    func_150836CC(actor, 0x24);
                    commandState = actor->unk31C;
                    commandState->unk11A = 0;
                    actor->unk83 = 0;
                    actor->disable_run = commandState->unk11A;
                }
            }
        } else if (command == commandState->unk78) {
            actor->disable_jump = 0xA;
            if ((secondary != 0) && ((actor->unk65 != 0) || ((s32) actor->unk28 != 0))) {
                func_150836CC(actor, 0x24);
                actor->unk31C->unk11A = 0;
            } else if (stunned != 0) {
                if ((command == 0x16) || ((command == 0xC) && (actor->unk28 == 0.0f) && (actor->health != 0))) {
                    clearCommandOnStun = 0;
                } else {
                    func_150836CC(actor, 0x24);
                    actor->unk31C->unk11A = 0;
                }
            } else if ((flags & 0x4000) || (secondary != 0)) {
                var_a2 = func_15063E84(actor, 0x78U, 1U, 0, flags | 0x4000);
                requestedClip = var_a2;
                if ((var_a2 == 0x3E7) && (secondary != 0)) {
                    func_150836CC(actor, 0x24);
                    actor->unk31C->unk11A = 0;
                    actor->unk83 = 0;
                }
            } else if ((flags & 0x2000) && (actor->unk84.uh != 0x76) && (commandState = actor->unk31C, (commandState->unk19E == 0))) {
                if ((*(u8 *)((u8 *)commandState + 0x1B2)) != 0) {
                    requestedClip = 0x2C7;
                } else {
                    requestedClip = ((command == 0xC) || (D_800BE9F0 == 0x2B) || (D_800BE616 == 0)) ? 0x207 : 0x77;
                }
                clipBlend = 0.0f;
                actor->disable_run = 0xFF;
                actor->unk83 = 0xFF;
                if (commandState->pad196[1] != 0) {
                    temp_a0_7 = actor->camera;
                    if (temp_a0_7 != NULL) {
                        func_1512D2E4((u8 *) temp_a0_7, 0);
                    }
                }
                actor->unk31C->unk19E = 0x78;
            } else if ((actor->unk31C->pad196[1] != 0) && (actor->camera != NULL) && (actor->id == 0x80) && (func_10010894(actor) == 0) && !(func_150ADA20() & 0x7F)) {
                func_15060A30(func_1000F568(0x568, 4U), actor);
            }
        } else {
            requestedClip = func_15063E84(actor, 0x76U, 1U, command, flags);
        }
        if ((command == 0xC) && ((commandState = actor->unk31C, (command == commandState->unk78)) || (commandState->unk11A != 0))) {
            actor->xz_velocity = 0.0f;
            if ((s32) actor->unk28 != 0) {
                func_150836CC(actor, 0x24);
                actor->unk31C->unk11A = 0;
                actor->unk31C->unk78 = 0;
            }
        }
        goto finish_command;
    case 0x19:
    case 0x40:
        if (command == 0x19) {
            alternateClip = 0x10E;
            primaryClip = 0x110;
        } else {
            alternateClip = 0x2C2;
            primaryClip = 0x2C3;
        }
        if (stunned != 0) {
            clearCommandOnStun = 0;
        } else {
            commandState = actor->unk31C;
            if (command == commandState->unk78) {
                if (commandState->unk11A == 2) {
                    if (flags & 0x2000) {
                        requestedClip = func_150641D8(actor, 0x113, 0x113, 0x119);
                        actor->disable_run = 0xFF;
                    } else {
                        requestedClip = func_15063E84(actor, primaryClip, 1U, 0, flags);
                    }
                }
            } else {
                requestedClip = func_15063E84(actor, alternateClip & 0xFFFF, 1U, command, flags);
            }
        }
        goto finish_command;
    case 0xE:
        actor->disable_jump = 0x14;
        requestedClip = 0x3E7;
        goto finish_command;
    case 0xF:
        temp_v1 = actor->unk31C;
        requestedClip = 0x3E7;
        var_a0 = temp_v1->unk78;
        if ((command == var_a0) && ((stunned != 0) || (actor->unk65 != 0) || (secondary != 0))) {
            func_150836CC(actor, 0x3A);
            actor->unk31C->unk11A = 0;
            actor->disable_run = 0;
            actor->unk83 = 0;
            var_a0 = actor->unk31C->unk78;
        } else if ((flags & 0x4000) && (height <= 0.0f)) {
            requestedClip = 0xB4;
            if (command == var_a0) {
                requestedClip = 0xB6;
            }
            actor->disable_run = 0xFF;
            actor->unk83 = 0xFF;
            temp_v1->unk78 = (u8) command;
            var_a0 = actor->unk31C->unk78;
        }
        if (command == var_a0) {
            actor->disable_jump = 0xA;
            actor->xz_velocity = 0.0f;
        }
        goto finish_command;
    case 0x10:
        clipRate = D_800999D8;
        if (command == actor->unk31C->unk78) {
            D_800CC2B2 = D_800CC284->stickX * 0xC8;
            actor->disable_jump = 0xA;
            if ((buttons & 0x2000) && (requestedClip = 0xC1, (actor->unk84.uh != 0xBE))) {
                clipRate = 1.0f;
            } else {
                requestedClip = func_15063E84(actor, 0xC0U, 1U, 0, flags);
            }
        } else {
            requestedClip = func_15063E84(actor, 0xBEU, 1U, command, flags);
        }
        goto finish_command;
    case 0x15:
        if (command == actor->unk31C->unk78) {
            if ((secondary != 0) && (actor->unk65 != 0)) {
                func_150836CC(actor, 0x4B);
                actor->unk31C->unk11A = 0;
            } else if (stunned != 0) {
                clearCommandOnStun = 0;
            } else {
                actor->disable_jump = 0xA;
                func_15063A38(actor, buttons, 0x2010U);
                if ((buttons & 0x2000) && (actor->unk84.uh != 0x168)) {
                    if (actor->xz_velocity != 0.0f) {
                        actor->unkAA = 0x50;
                        actor->unk31C->pad3C[0] = 3;
                        actor->unk31C->unk12 = 0;
                        temp_f0 = actor->xz_velocity;
                        requestedClip = 0x22B;
                        clipRate = (temp_f0 * 0.0625f) + D_800999DC;
                        if (actor->unk44 >= 20.0f) {
                            clipRate = (temp_f0 / 22.0f) + D_800999E0;
                        }
                    } else {
                        requestedClip = 0xE7;
                    }
                    actor->disable_run = 0;
                    actor->unk83 = 8;
                    if ((actor->unk84.uh != 0xE7) && (actor->unk84.uh != 0x22B)) {
                        clipPair[0] = 0xE7;
                        clipPair[1] = 0x22B;
                        commandState = actor->unk31C;
                        commandState->unk1AA += 1;
                        func_1506AC8C(actor, 9, clipPair);
                    }
                } else {
                    requestedClip = func_15063E84(actor, 0xE4U, 1U, 0, flags);
                }
            }
        } else {
            requestedClip = func_15063E84(actor, 0x168U, 1U, command, flags);
        }
        goto finish_command;
    case 0x18:
    case 0x41:
        commandState = actor->unk31C;
        /* Commands 0x18 and 0x41 each select a pair of consecutive clips. */
        if (command == 0x18) {
            primaryClip = 0xFB;
            actionValue = 0xFC;
        } else {
            primaryClip = 0x2C8;
            actionValue = 0x2C9;
        }
        if (command == commandState->unk78) {
            if (stunned != 0) {
                clearCommandOnStun = 0;
            } else if ((commandState->pad196[1] != 0) && (commandState->unk11A == 2)) {
                actor->disable_jump = 0xA;
                actor->disable_run = 0;
                actor->unk83 = 0xA;
                if ((D_800CC284->buttons & 0x2000) || ((u16) actor->unk31C->unk88 & 0x2000)) {
                    commandState = actor->unk31C;
                    (*(u8 *)((u8 *)commandState + 0x1B4)) = (u8) ((*(u8 *)((u8 *)commandState + 0x1B4)) | 1);
                    D_800CC2B0 = 1;
                }
                temp_a0_8 = actor->unk84.uh;
                if (primaryClip != temp_a0_8) {
                    if (!(D_800CC284->buttons & 0x2000) && (commandState = actor->unk31C, (((u16) commandState->unk88 & 0x2000) != 0)) && (commandState->unk19E == 0)) {
                        (*(u8 *)((u8 *)commandState + 0x1B4)) = (u8) ((*(u8 *)((u8 *)commandState + 0x1B4)) | 2);
                        D_800CC2B0 = 1;
                        clipBlend = 0.0f;
                        actor->disable_run = 0xFF;
                        actor->unk83 = 0xFF;
                        requestedClip = 0x10C;
                        actor->unk31C->unk19E = 0x3C;
                    } else if (temp_a0_8 != 0x10C) {
                        requestedClip = 0x10A;
                    }
                }
            } else {
                actor->disable_jump = 0x14;
                if (((flags & 0x2000) == 0x2000) && (primaryClip != actor->unk84.uh) && (commandState = actor->unk31C, (commandState->unk19E == 0))) {
                    requestedClip = actionValue;
                    clipBlend = 0.0f;
                    actor->disable_run = 0xFF;
                    actor->unk83 = actor->disable_run;
                    commandState->unk19E = 0x3C;
                } else {
                    requestedClip = func_15063E84(actor, 0xC6U, 1U, 0, flags);
                }
            }
        } else {
            requestedClip = func_15063E84(actor, primaryClip, 1U, command, flags);
        }
        goto finish_command;
    case 0x11:
        if (flags & 0x4000) {
            ((struct127 *)func_15083E90(7U))->unk2E4 = (flags & 0x4000) >> 14;
        }
        goto finish_command;
    case 0x25:
    case 0x2D:
    case 0x2E:
        actor->unk31C->unk78 = (u8) command;
        actor->disable_jump = 0x14;
        goto finish_command;
    case 0x28:
        if (secondary != 0) {
            actor->unk31C->unk78 = 0;
        } else if ((height <= 0.0f) && (flags & 0x4000)) {
            commandState = actor->unk31C;
            if (command != commandState->unk78) {
                commandState->unk78 = (u8) command;
            }
        }
        goto finish_command;
    case 0x3C:
        var_a2 = (D_800CC280 - actor->unk7A) & 0xFFFF;
        requestedClip = 0x3E7;
        actor->unk239 = 0x2F;
        if (actor->unk13C != 0) {
            commandState = actor->unk31C;
            /* Keep the original rate so the 20-unit step stops at zero on a sign change. */
            turnRateOrThrowAngle = (s16) commandState->unk18;
            actor->unk83 = 0xFF;
            actor->disable_run = actor->unk83;
            temp_v0 = (s16) commandState->unk18;
            if (temp_v0 >= 0) {
                commandState->unk18 = temp_v0 - 0x14;
            } else {
                commandState->unk18 = temp_v0 + 0x14;
            }
            commandState = actor->unk31C;
            temp_v0 = (s16) commandState->unk18;
            if ((turnRateOrThrowAngle ^ temp_v0) & 0x8000) {
                commandState->unk18 = 0;
                temp_v0 = (s16) actor->unk31C->unk18;
            }
            if (actor->unk44 > 10.0f) {
                var_v0_3 = actor->unk31C->unk4C - (*(u16 *)((u8 *)actor->unk31C + 0x7E));
                if ((var_v0_3 < 0x2000) && (var_v0_3 >= -0x1FFF) && ((var_v0_3 >= 0x101) || (var_v0_3 < -0x100))) {
                    if (var_v0_3 & 0x8000) {
                        actor->unk31C->unk18 = temp_v0 - 0x28;
                    } else {
                        actor->unk31C->unk18 = temp_v0 + 0x28;
                    }
                    commandState = actor->unk31C;
                    temp_v0 = (s16) commandState->unk18;
                    if (temp_v0 >= 0x1001) {
                        commandState->unk18 = 0x1000;
                        temp_v0 = (s16) actor->unk31C->unk18;
                    }
                    if (temp_v0 < -0x1000) {
                        actor->unk31C->unk18 = (u16)-0x1000;
                        temp_v0 = (s16) actor->unk31C->unk18;
                    }
                }
            }
            actionValue = actor->unk7A + ((s32) (temp_v0 * D_800CC264) / 100);
            actor->unk7A = actionValue;
            actor->unk76 = actionValue;
            temp_v0 = actor->unk31C->unk18;
            if (((temp_v0 >= 0x201) || (temp_v0 < -0x200)) && ((((temp_a0_8 = (D_800CC280 - actor->unk7A) & 0xFFFF, ((var_a2 < 0x1000) != 0)) || (var_a2 >= 0xF001)) && (temp_a0_8 >= 0x1000) && (temp_a0_8 < 0x7000) && (temp_v0 < 0)) || ((var_a2 >= 0x7001) && (temp_a0_8 < 0x7001) && (temp_v0 > 0)))) {
                D_800D1580 = 0xFF0105B6;
                func_1506E5FC();
            }
            (*(u16 *)((u8 *)actor->unk31C + 0x7E)) = (u16) actor->unk31C->unk4C;
            requestedClip = 0x288;
            temp_f0 = fabsf((f32) (s16) actor->unk31C->unk18);
            if (temp_f0 > 200.0f) {
                requestedClip = 0x286;
            }
            if (temp_f0 > 2000.0f) {
                requestedClip = 0x27E;
            }
            clipBlend = 16.0f;
            if (D_800BE9B4 != 0) {
                clipBlend = 0.0f;
            }
            if (flags & 0x4000) {
                relatedActor = (struct127 *)func_15083E90(6U);
                relatedActor->xz_velocity = 80.0f;
                if (temp_f0 > 2000.0f) {
                    relatedActor->xz_velocity = (f32) ((temp_f0 + 1000.0f) / 36.0f);
                } else {
                    relatedActor->xz_velocity = (f32) ((temp_f0 + 2000.0f) / 80.0f);
                }
                (*(u8 *)((u8 *)relatedActor + 0x104)) = 0;
                relatedActor->unk13D = 0;
                relatedActor->unk218 = 0;
                relatedActor->unk232 = 2;
                actor->unk13C = 0;
                actor->unk83 = 0;
                actor->disable_run = 0xA;
            }
        } else if (((flags & 0x4000) == 0x4000) && (height <= 0.0f) && (actor->disable_jump == 0)) {
            actionValue = actor->unk84.uh;
            if (actionValue != 0x27D) {
                if ((actor->disable_run == 0) || ((s32) actionValue < 0x27A) || ((s32) actionValue >= 0x27E)) {
                    requestedClip = 0x27A;
                } else if ((actor->unk103 != 0) || (actor->unk107 != 0)) {
                    requestedClip = actionValue + 1;
                }
                if ((u16)requestedClip != 0x3E7) {
                    actor->unk107 = 0;
                    actor->unk83 = 0xFF;
                    actor->disable_run = 0xFF;
                }
            }
        }
        goto finish_command;
    case 0x21:
        if ((secondary != 0) && (actor->unk65 != 0)) {
            func_150836CC(actor, 0x58);
            actor->unk31C->unk11A = 0;
        } else if (stunned != 0) {
            clearCommandOnStun = 0;
        } else if (height <= 0.0f) {
            commandState = actor->unk31C;
            if (command == commandState->unk78) {
                if (commandState->unk11A == 2) {
                    if (flags & 0x2000) {
                        requestedClip = func_150641D8(actor, 0x129, 0x12A, 0x128);
                        clipRate = D_800999E4;
                        actor->disable_run = 0xFF;
                    } else {
                        requestedClip = func_15063E84(actor, 0x121U, 1U, 0, flags);
                        clipRate = D_800999E8;
                    }
                }
            } else {
                requestedClip = func_15063E84(actor, 0x120U, 1U, command, flags);
                clipRate = D_800999EC;
            }
        }
        goto finish_command;
    case 0x22:
        clipRate = D_800999F0;
        if ((secondary != 0) && (actor->unk65 != 0)) {
            func_150836CC(actor, 0x56);
            actor->unk31C->unk11A = 0;
        } else if (stunned != 0) {
            clearCommandOnStun = 0;
        } else {
            commandState = actor->unk31C;
            if ((command == commandState->unk78) && (height <= 0.0f)) {
                if (commandState->unk11A == 2) {
                    if (flags & 0x2000) {
                        requestedClip = func_150641D8(actor, 0x15F, 0x15F, 0x15F);
                        clipRate = D_800999F4;
                        actor->disable_run = 0xFF;
                    } else {
                        requestedClip = func_15063E84(actor, 0x15EU, 1U, 0, flags);
                    }
                }
            } else {
                requestedClip = func_15063E84(actor, 0x15DU, 1U, command, flags);
            }
        }
        goto finish_command;
    case 0x24:
        commandState = actor->unk31C;
        if (secondary != 0) {
            if (command == commandState->unk78) {
                var_v0 = 1;
                if (((s32) actor->unk28 == 0) && (commandState->unk11A == 2)) {
                    var_t1 = func_15063E84(actor, 0x155U, 1U, 0, flags | 0x4000);
                    requestedClip = var_t1;
                    if (var_t1 != 0x3E7) {
                        var_v0 = 0;
                    }
                }
                if (var_v0 != 0) {
                    func_150836CC(actor, 0x63);
                    actor->unk31C->unk11A = 0;
                    actor->unk83 = 0;
                    actor->disable_run = 0;
                }
            }
        } else if (command == commandState->unk78) {
            /* Actor slots are one-based. Slot zero means no linked actor. */
            if ((secondary != 0) && (((actionValue = actor->unk65) - 1) >= 0)) {
                func_150836CC(actor, 0x63);
                actor->unk31C->unk11A = 0;
            } else if (stunned != 0) {
                clearCommandOnStun = 0;
            } else if ((commandState->pad196[1] != 0) && (commandState->unk11A == 2) && (secondary == 0)) {
                actor->disable_jump = 0xA;
                actor->disable_run = 0;
                actor->unk83 = 0xA;
                if ((commandState->unk19E == 0) && ((D_800CC284->buttons & 0x2000) || ((u16) commandState->unk88 & 0x2000))) {
                    (*(u8 *)((u8 *)commandState + 0x1B4)) = (u8) ((*(u8 *)((u8 *)commandState + 0x1B4)) | 1);
                    D_800CC2B0 = 1;
                }
                temp_a0 = actor->unk84.uh;
                if (temp_a0 != 0x152) {
                    if (!(D_800CC284->buttons & 0x2000) && (commandState = actor->unk31C, (((u16) commandState->unk88 & 0x2000) != 0)) && (temp_a0 == 0x157) && (commandState->unk19E == 0)) {
                        (*(u8 *)((u8 *)commandState + 0x1B4)) = (u8) ((*(u8 *)((u8 *)commandState + 0x1B4)) | 2);
                        D_800CC2B0 = 1;
                        clipBlend = 0.0f;
                        actor->disable_run = 0xFF;
                        actor->unk83 = 0xFF;
                        actor->unk31C->unk19E = 0x78;
                        requestedClip = 0x156;
                        if ((actor->camera != NULL) && ((var_a2 = actor->unk184 & 0x1F, (var_a2 == 5)) || (var_a2 == 3) || (var_a2 == 6) || (var_a2 == 9))) {
                            func_10010558((func_150ADA20() % 3U) + 0x2EB, actor, 0x7D00, 0x64, 0x78U, 0x6E);
                        }
                    } else if (temp_a0 != 0x156) {
                        requestedClip = 0x157;
                    }
                }
            } else {
                actor->disable_jump = 0x14;
                if (secondary != 0) {
                    actor->disable_run = 0xFF;
                    actor->unk83 = 0xFF;
                    requestedClip = 0x155;
                    if ((s32) actor->unk28 != 0) {
                        func_150836CC(actor, 0x63);
                        actor->unk31C->unk11A = 0;
                    }
                } else if ((flags & 0x2000) && ((actionValue = actor->unk84.uh) != 0x152) && (commandState = actor->unk31C, (commandState->unk19E == 0))) {
                    requestedClip = 0x154;
                    clipBlend = 0.0f;
                    actor->disable_run = 0xFF;
                    actor->unk83 = actor->disable_run;
                    commandState->unk19E = 0x78;
                } else {
                    requestedClip = func_15063E84(actor, 0x155U, 1U, 0, flags);
                }
            }
        } else {
            requestedClip = func_15063E84(actor, 0x152U, 1U, command, flags);
        }
        goto finish_command;
    case 0x3B:
        if (D_800C3A58 != 0) {
            if (command == actor->unk31C->unk78) {
                func_15083568((u8 *) actor, 0x89, 1.0f, 0);
                actor->unk31C->unk11A = 2;
            } else {
                func_150836CC(actor, 0x89);
                actor->unk31C->unk11A = 0;
            }
        }
        var_a0 = actor->unk31C->unk78;
        if (((command == var_a0) || (actor->unk31C->unk11A != 0)) && (actor->in_water != 0)) {
            actor->unk31C->unk78 = 0;
            actor->disable_run = 0;
            actor->unk83 = 0;
            func_150836CC(actor, 0x89);
            actor->unk31C->unk11A = 0;
        } else if (command == var_a0) {
            if ((secondary != 0) && ((actor->unk65 != 0) || (actor->stunned != 0) || (actor->unk13C != 0))) {
                func_150836CC(actor, 0x89);
                actor->unk31C->unk11A = 0;
                actor->unk31C->unk78 = 0;
            } else if (secondary != 0) {
                var_a2 = func_15063E84(actor, 0x226U, 1U, 0, flags | 0x4000);
                requestedClip = var_a2;
                if (var_a2 == 0x3E7) {
                    func_150836CC(actor, 0x89);
                    actor->unk31C->unk11A = 0;
                    actor->unk31C->unk78 = 0;
                    actor->unk83 = 0;
                }
            } else if (stunned != 0) {
                clearCommandOnStun = 0;
            } else {
                actor->disable_jump = 0x14;
                func_15063A38(actor, buttons, 0x2010U);
                temp_v1 = actor->unk31C;
                if ((temp_v1->unk19E == 0) && ((D_800CC290 & 0x2000) || ((u16) temp_v1->unk88 & 0x2000))) {
                    if (temp_v1->unk198 == 2) {
                        (*(u8 *)((u8 *)temp_v1 + 0x1B4)) = (u8) ((*(u8 *)((u8 *)temp_v1 + 0x1B4)) | 4);
                        D_800CC2B0 = 1;
                    } else {
                        (*(u8 *)((u8 *)temp_v1 + 0x1B4)) = (u8) ((*(u8 *)((u8 *)temp_v1 + 0x1B4)) | 1);
                        D_800CC2B0 = 1;
                    }
                }
                if (secondary != 0) {
                    actor->disable_run = 0xFF;
                    actor->unk83 = 0xFF;
                    requestedClip = 0x226;
                    if ((s32) actor->unk28 != 0) {
                        func_150836CC(actor, 0x89);
                        actor->unk31C->unk11A = 0;
                    }
                } else {
                    var_a2 = D_800CC290 & 0x10;
                    if ((((var_a2 != 0) && !(D_800CC290 & 0x2000) && ((u16) actor->unk31C->unk88 & 0x2000)) || ((var_a2 == 0) && (D_800CC28C & 0x2000))) && (actionValue = actor->unk84.uh, (actionValue != 0x225)) && (actionValue != 0x222) && (actionValue != 0x236) && (actionValue != 0x227) && (actionValue != 0x237) && (actor->unk31C->unk19E == 0)) {
                        if (D_800CC284->buttons & 0x10) {
                            requestedClip = (func_150ADA20() & 3) ? 0x227 : 0x237;
                            temp_v1 = actor->unk31C;
                            (*(u8 *)((u8 *)temp_v1 + 0x1B4)) = (u8) ((*(u8 *)((u8 *)temp_v1 + 0x1B4)) | 2);
                            D_800CC2B0 = 1;
                        } else {
                            requestedClip = (func_150ADA20() & 3) ? 0x222 : 0x236;
                        }
                        clipBlend = 0.0f;
                        actor->disable_run = 0xFF;
                        actor->unk83 = 0xFF;
                        actor->unk31C->unk19E = 0x3C;
                    } else if ((var_a2 != 0) && (D_800CC290 & 0x2000) && (actionValue = actor->unk84.uh, (actionValue != 0x225))) {
                        actor->disable_run = 0;
                        actor->disable_jump = 8;
                        actor->unk83 = 8;
                        if ((actionValue != 0x222) && (actionValue != 0x236) && (actionValue != 0x227) && (actionValue != 0x237)) {
                            temp_f0 = actor->unk44;
                            if ((temp_f0 >= 1.0f) || ((s8) actor->unk31C->pad20[3] > 0)) {
                                requestedClip = 0x223;
                                if (temp_f0 >= 20.0f) {
                                    requestedClip = 0x31B;
                                    clipRate = (actor->xz_velocity / 22.0f) + D_800999F8;
                                }
                            } else {
                                requestedClip = 0x221;
                            }
                        }
                    } else {
                        requestedClip = func_15063E84(actor, 0x226U, 1U, 0, flags);
                    }
                }
            }
        } else {
            requestedClip = func_15063E84(actor, 0x225U, 1U, command, flags);
        }
        goto finish_command;
    case 0x12:
        temp_v1 = actor->unk31C;
        var_a0 = temp_v1->unk78;
        if (((command == var_a0) || (temp_v1->unk11A != 0)) && (actor->in_water != 0)) {
            temp_v1->unk78 = 0;
            actor->disable_run = 0;
            actor->unk83 = 0;
            actor->unk31C->unk11A = 0;
        } else if (command == var_a0) {
            actor->xz_velocity = 0.0f;
            if ((secondary != 0) && (actor->unk65 != 0)) {
                actor->unk31C->unk11A = 0;
            } else {
                actor->disable_jump = 0x14;
                if ((D_800CC284->buttons & 0x2000) || ((u16) actor->unk31C->unk88 & 0x2000)) {
                    temp_v1 = actor->unk31C;
                    if (temp_v1->unk198 == 2) {
                        (*(u8 *)((u8 *)temp_v1 + 0x1B4)) = (u8) ((*(u8 *)((u8 *)temp_v1 + 0x1B4)) | 8);
                        D_800CC2B0 = 1;
                    } else {
                        (*(u8 *)((u8 *)temp_v1 + 0x1B4)) = (u8) ((*(u8 *)((u8 *)temp_v1 + 0x1B4)) | 1);
                        D_800CC2B0 = 1;
                    }
                }
                if (secondary != 0) {
                    actor->disable_run = 0xFF;
                    actor->unk83 = 0xFF;
                    requestedClip = 0xC6;
                    if ((s32) actor->unk28 != 0) {
                        actor->unk31C->unk11A = 0;
                    }
                } else {
                    var_a2 = D_800CC284->buttons & 0x2000;
                    if ((var_a2 == 0) && (temp_v1 = actor->unk31C, (((u16) temp_v1->unk88 & 0x2000) != 0)) && (actor->unk84.uh != 0xC4) && (temp_v1->unk19E == 0)) {
                        requestedClip = 0xC7;
                        clipBlend = 0.0f;
                        actor->disable_run = 0xFF;
                        actor->unk83 = 0xFF;
                        temp_v1->unk19E = 0x3C;
                    } else if ((var_a2 != 0) && (actionValue = actor->unk84.uh, (actionValue != 0xC4))) {
                        actor->disable_run = 0;
                        actor->disable_jump = 8;
                        actor->unk83 = 8;
                        if (actionValue != 0xC7) {
                            requestedClip = 0x10A;
                        }
                    } else {
                        requestedClip = func_15063E84(actor, 0xC6U, 1U, 0, flags);
                    }
                }
            }
        } else {
            var_a2 = func_15063E84(actor, 0xC4U, 1U, command, flags);
            requestedClip = var_a2;
            if (var_a2 != 0x3E7) {
                actor->xz_velocity = 0.0f;
            }
        }
        goto finish_command;
    case 0x23:
        commandState = actor->unk31C;
        if (command == commandState->unk78) {
            if ((secondary != 0) && (actor->unk65 != 0)) {
                func_150836CC(actor, 0x16);
                actor->unk31C->unk11A = 0;
            } else if (stunned != 0) {
                clearCommandOnStun = 0;
            } else if ((commandState->pad196[1] != 0) && (commandState->unk11A == 2)) {
                actor->disable_jump = 0xA;
                actor->disable_run = 0;
                actor->unk83 = 0xA;
                if ((commandState->unk19E == 0) && ((D_800CC284->buttons & 0x2000) || ((u16) commandState->unk88 & 0x2000))) {
                    (*(u8 *)((u8 *)commandState + 0x1B4)) = (u8) ((*(u8 *)((u8 *)commandState + 0x1B4)) | 1);
                    D_800CC2B0 = 1;
                }
                temp_a0 = actor->unk84.uh;
                if (temp_a0 != 0x163) {
                    commandState = actor->unk31C;
                    if (((s32) commandState->pad199 >= 6) || ((flags & 0x8000) && (temp_a0 != 0x26E))) {
                        if (actor->unk28 == 0.0f) {
                            actor->disable_run = 0xFF;
                            actor->unk83 = 0xFF;
                            commandState->unk19E = 0xB4;
                            requestedClip = 0x26E;
                            actor->unk31C->pad199 = 0;
                        }
                    } else if (!(D_800CC284->buttons & 0x2000) && ((u16) commandState->unk88 & 0x2000) && (temp_a0 == 0x165) && (commandState->unk19E == 0)) {
                        (*(u8 *)((u8 *)commandState + 0x1B4)) = (u8) ((*(u8 *)((u8 *)commandState + 0x1B4)) | 2);
                        D_800CC2B0 = 1;
                        clipBlend = 0.0f;
                        commandState = actor->unk31C;
                        actor->disable_run = 0xFF;
                        actor->unk83 = 0xFF;
                        requestedClip = 0x167;
                        commandState->pad199 += 1;
                        actor->unk31C->unk19E = 0x1E;
                    } else if (temp_a0 != 0x167) {
                        requestedClip = 0x165;
                    }
                }
            } else {
                temp_a0 = actor->unk84.uh;
                actor->disable_jump = 0x14;
                if ((temp_a0 != 0x163) && ((commandState = actor->unk31C, (((s32) commandState->pad199 < 6) == 0)) || ((flags & 0x8000) && (temp_a0 != 0x26E)))) {
                    if (actor->unk28 == 0.0f) {
                        actor->disable_run = 0xFF;
                        actor->unk83 = 0xFF;
                        commandState->unk19E = 0xB4;
                        requestedClip = 0x26E;
                        actor->unk31C->pad199 = 0;
                    }
                } else if ((flags & 0x2000) && (temp_a0 != 0x163) && (temp_a0 != 0x166) && (commandState = actor->unk31C, (commandState->unk19E == 0))) {
                    clipBlend = 0.0f;
                    actor->disable_run = 0xFF;
                    actor->unk83 = 0xFF;
                    requestedClip = 0x166;
                    commandState->pad199 += 1;
                    actor->unk31C->unk19E = 0x1E;
                } else {
                    var_a2 = func_15063E84(actor, 0x164U, 1U, 0, flags);
                    requestedClip = var_a2;
                    if (var_a2 == 0x163) {
                        actor->unk31C->pad199 = 0;
                    }
                }
            }
        } else {
            requestedClip = func_15063E84(actor, 0x163U, 1U, command, flags);
        }
        goto finish_command;
    case 0x17:
        requestedClip = 0x3E7;
        if ((flags & 0x4000) && (height <= 0.0f)) {
            /* The input bits are consumed. Reuse flags as the contact-angle acceptance result. */
            flags = 1;
            pointIndex = actor->unk31C->pad79[1];
            if (pointIndex != 0) {
                temp_f0 = func_15048A70(*(f32 *)(D_800D3098 + pointIndex * 0x34U + 0x10), actor->unk40);
                if ((*(s32 *)(D_800D3098 + actor->unk31C->pad79[1] * 0x34U + 0x18) != 0) && ((temp_f0 < -90.0f) || (temp_f0 > 90.0f))) {
                    flags = 0;
                }
            }
            if (flags == 1) {
                actor->disable_run = 0xFF;
                actor->unk83 = actor->disable_run;
                actor->unk31C->unk78 = 0x17;
                requestedClip = 0x8E;
                /* Convert the contact angle to a heading before subtracting a quarter turn. */
#ifdef __sgi
                actor->unk76 = (u32) (*(f32 *)(D_800D3098 + actor->unk31C->pad79[1] * 0x34U + 0x10) * D_800999FC) - 0x4000;
#else
                {
                    /* IDO returns all ones for invalid unsigned conversions. */
                    f32 scaled = (*(f32 *)(D_800D3098 + actor->unk31C->pad79[1] * 0x34U + 0x10) * D_800999FC);
                    u32 heading = (scaled > -1.0f && scaled < 4294967296.0f) ? (u32)scaled : ~0U;
                    actor->unk76 = (u16)(heading - 0x4000U);
                }
#endif
            }
        }
        goto finish_command;
    case 0x1A:
        returnHandled = 1;
        commandState = actor->unk31C;
        requestedClip = 0x3E7;
        if (command != commandState->unk78) {
            if ((flags & 0x4000) && (height <= 0.0f)) {
                actor->disable_run = 0xFF;
                actor->disable_jump = 0xFF;
                actor->unk83 = 0xFF;
                actor->xz_velocity = 0.0f;
                requestedClip = 0x12C;
                commandState->unk78 = (u8) command;
                func_15080828(0);
            }
        } else if (stunned != 0) {
            func_15080BE8();
            actor->unk31C->unk78 = 0;
        } else if (func_15080CF4() != 0) {
            if (D_800D1940 == 0x42) {
                actor->unk31C->unk78 = 0;
                requestedClip = 0x358;
                temp_v1_56 = &D_800D2E60[(s32) D_800D1940 >> 3];
                *temp_v1_56 |= 1 << (D_800D1940 & 7);
            } else {
                requestedClip = 0x12E;
            }
            actor->disable_run = 0xFF;
            actor->unk83 = actor->disable_run;
        } else if ((actor->unk84.uh != 0x12C) && (D_800BE710[D_800C3E78] & 0x8000) && (!(D_800D1958 & 0x20) || (func_151F2CDC() == 0))) {
            requestedClip = 0x142;
        }
        goto finish_command;
    case 0x2A:
        returnHandled = 1;
        commandState = actor->unk31C;
        requestedClip = 0x3E7;
        if (command != commandState->unk78) {
            if ((height <= 0.0f) && (actor->unk110 == 0) && (actor->disable_jump == 0)) {
                actor->disable_run = 0xFF;
                actor->disable_jump = 0xFF;
                actor->unk83 = 0xFF;
                actor->xz_velocity = 0.0f;
                commandState->unk78 = (u8) command;
                requestedClip = 0x26F;
                actor->unk276 = 6;
                actor->unk282 = 0x64;
                actor->unk278 = 0;
                actor->unk284 = 0;
                func_15080828(1);
            }
        } else if (stunned != 0) {
            func_15080BE8();
            actor->unk31C->unk78 = 0;
        } else if (func_15080CF4() != 0) {
            actor->unk31C->unk78 = 0;
            actor->disable_run = 0xFF;
            actor->unk83 = 0;
            func_1507EABC((u8 *) actor);
        } else {
            sounds = *(SoundList *)D_80086100;
            soundBusy = actor->unk284;
            actor->unk282 = 0x64;
            if (soundBusy == 0) {
                actor->unk278 = (u16) actor->unk278 + D_800BE9E4;
                if ((u32) ((func_150ADA20() % 120U) + 0xB4) < (u16) actor->unk278) {
                    callbackOrSoundRoll = func_150ADA20();
                    func_1507E7E4((u8 *) actor, (u8) sounds.data[callbackOrSoundRoll & 1], 1U, (func_150ADA20() % 180U) + 0x1A4, 0);
                    actor->unk278 = 0;
                    actor->unk284 = 1;
                }
            } else if (((s8)soundBusy != 0) && ((*(u8 *)((u8 *)actor + 0x70)) == (u8) actor->pad6F)) {
                actor->unk284 = 0;
            }
            actor->disable_run = 0xA;
            actor->disable_jump = 0xA;
            actor->unk83 = 0xA;
        }
        goto finish_command;
    case 0x1B:
        linkedActor = &D_800CC2D0[actor->unk65 - 1];
        actor->unk31C->unk78 = 0x1B;
        actor->disable_jump = 0x14;
        if ((D_800BE616 == 0) || (actor->unk65 != 0)) {
            clearCommandOnStun = 0;
        }
        temp_v1 = actor->unk31C;
        if (temp_v1->unk19E == 0) {
            nextInteractionState = 0;
            interactionState = 4;
            var_t1 = 0xC;
            if (linkedActor->id == 0x23) {
                interactionState = 0xD;
                exitInteractionState = 0x10;
                var_t1 = 0x15;
                var_a1 = 0xA;
                interactionFallback = 0xC;
            } else {
                exitInteractionState = 0xB;
                var_a1 = 1;
                interactionFallback = 0;
            }
            if (D_800CC284->buttons & 0x2000) {
                if (interactionState != linkedActor->unk232) {
                    func_10010A3C(linkedActor);
                    func_100109D0(linkedActor);
                }
                linkedActor->unk232 = (u8) interactionState;
                linkedActor->unk218 = NULL;
                actor->unk31C->pad199 = 1;
                if ((var_a1 != linkedActor->unk84.uh) || ((D_800C3A58 != 0) && (interactionFallback != 0))) {
                    func_150FC438(linkedActor, actor, 0U, var_a1);
                    func_10010A3C(linkedActor);
                    if ((actor->id == 0x80) && !(func_150ADA20() & 3)) {
                        func_1000FA64(func_1000F568(0x57C, 6U), (s16) (s32) actor->x_position, (s16) (s32) actor->y_position, (s16) (s32) actor->z_position, 0x7FFF, 0x3E8U, 0x1F4, (s32) func_1000EFB4, actor, (s32) D_800996D0, 0, 0);
                    }
                }
                temp_v1_5 = actor->unk31C;
                temp_v0 = (*(s16 *)((u8 *)temp_v1_5 + 0x24));
                if (D_800BE9E4 < temp_v0) {
                    (*(s16 *)((u8 *)temp_v1_5 + 0x24)) = (s16) (temp_v0 - D_800BE9E4);
                } else {
                    nextInteractionState = var_t1;
                    func_100109D0(linkedActor);
                }
            } else if ((D_800C3A58 != 0) && (interactionFallback != linkedActor->unk232) && (interactionFallback != 0)) {
                linkedActor->unk232 = (u8) interactionFallback;
                linkedActor->unk218 = NULL;
            } else if (temp_v1->pad199 == 1) {
                temp_v1->pad199 = 0;
                interactionSoundCallback = (s32) func_1000EC24;
                if (func_1000FF90(interactionSoundCallback, -1, -1U) == -1) {
                    func_1000FA64(((func_150ADA20() % 3U) + 0x618), (s16) (s32) actor->x_position, (s16) (s32) actor->y_position, (s16) (s32) actor->z_position, 0x7D00, 0x1F4U, 0xC8, interactionSoundCallback, (void *)0x1E, 0, 0x300, 0);
                }
            }
            if (flags & 0x4000) {
                nextInteractionState = exitInteractionState;
                func_10010A3C(linkedActor);
                func_100109D0(linkedActor);
            }
            if (nextInteractionState != 0) {
                (*(s16 *)((u8 *)actor->unk31C + 0x24)) = 0x258;
                actor->unk31C->unk19E = 0x96;
                interactionSoundCallback = (s32) func_1000EC24;
                func_1000FA64(((func_150ADA20() % 3U) + 0x618), (s16) (s32) actor->x_position, (s16) (s32) actor->y_position, (s16) (s32) actor->z_position, 0x7D00, 0x1F4U, 0xC8, interactionSoundCallback, (void *)0x1E, 0, 0x300, 0);
                nextInteractionState = (u8) nextInteractionState;
                linkedActor->unk232 = (u8) nextInteractionState;
                linkedActor->unk218 = NULL;
            }
        }
        requestedClip = 0x3E7;
        goto finish_command;
    case 0x26:
        /* The two actor groups use distinct clips, object types and event IDs. */
        var_a0 = actor->id;
        primaryClip = 0x176;
        if ((var_a0 == 0x75) || (releaseClipOrObjectType = 0x16C, (var_a0 == 0xB1))) {
            releaseClipOrObjectType = 0x16B;
            grenadeObjectType = 0x64;
            grenadeEventId = 0x11;
        } else {
            primaryClip = 0x175;
            grenadeObjectType = 0x2C;
            grenadeEventId = 0x12;
        }
        if (stunned != 0) {
            temp_v1 = actor->unk31C;
            if ((command == temp_v1->unk78) || (temp_v1->unk19B == 4)) {
                if ((func_1503195C((u8 *) actor, grenadeObjectType, 0U) != 0) || (actor->unk31C->unk19B == 4)) {
                    func_150836CC(actor, grenadeObjectType);
                    D_800D1580 = (grenadeEventId & 0xFFFF) | 0x10000;
                    func_15073FA0();

                    var_a0 = actor->unk31C->grenade_count;
                    if (var_a0 != 0) {
                        actor->unk31C->grenade_count = var_a0 - 1;
                    }
                }
                actor->unk31C->unk19B = 0;
                actor->unk31C->unk11A = 0;
            }
        } else {
            func_15063A38(actor, buttons, 0x10U);

            temp_v1 = actor->unk31C;
            var_a0 = temp_v1->unk19B;
            if (var_a0 == 1) {
                if (command != actor->unk31C->unk78) {
                    actor->unk31C->unk78 = (u8) command;
                    actor->unk31C->unk11A = 1;
                    actor->disable_run = 0x1E;
                    actor->disable_jump = actor->disable_run;
                    actor->unk83 = actor->disable_run;
                    actor->unk31C->unk19B = 2;
                    requestedClip = primaryClip;
                    (*(u16 *)((u8 *)actor->unk31C + 0x19C)) = 0xF0;

                    actor->unk31C->unk1AA += 1;
                }
            } else if (var_a0 == 2) {
                if (!(D_800CC290 & 4) && !(actor->unk2F8 & 0x10)) {
                    actor->unk31C->unk19B = 3;
                }
                temp_a0_8 = (*(u16 *)((u8 *)actor->unk31C + 0x19C));
                if (D_800BE9E4 < (s32) temp_a0_8) {
                    (*(u16 *)((u8 *)actor->unk31C + 0x19C)) = (u16) (temp_a0_8 - D_800BE9E4);
                } else {
                    actor->unk31C->unk19B = 0;
                    actor->unk31C->unk78 = 0;
                    actor->immune = 0;
                    func_15063B64(actor);
                }
            } else if ((var_a0 == 3) && (height <= 0.0f) && (primaryClip != actor->unk84.uh)) {
                actor->disable_run = 0xFF;
                actor->unk83 = actor->disable_run;
                actor->unk31C->unk19B = 4;
                requestedClip = releaseClipOrObjectType;
                actor->unk31C->unk78 = 0;
                actor->unk31C->unk11A = 3;

                var_a0 = actor->unk31C->grenade_count;
                if (var_a0 != 0) {
                    actor->unk31C->grenade_count = var_a0 - 1;
                }
            }
        }
        goto finish_command;
    case 0x3A:
        if (D_800BE9F0 == 0x3F) {
            releaseClipOrObjectType = 0xBA;
        } else {
            releaseClipOrObjectType = 0x89;
        }
        if (stunned != 0) {
            if (command == actor->unk31C->unk78) {
                throwObject = func_15063C60(actor, releaseClipOrObjectType);
                if (throwObject != NULL) {
                    throwObject->unk65 = 0;
                    throwObject->gravity = 4.0f;
                    throwObject->y_velocity = 0.0f;
                    throwObject->xz_velocity = 0.0f;
                }
                actor->unk31C->unk19B = 0;
                actor->unk31C->unk78 = 0;
                actor->unk31C->unk11A = 0;
            }
        } else {
            func_15063A38(actor, buttons, 0x10U);

            var_a0 = actor->unk31C->unk19B;
            if (var_a0 == 5) {
                if (command != actor->unk31C->unk78) {
                    if (releaseClipOrObjectType == 0x89) {
                        throwObject = (struct127 *) func_15083568((u8 *) actor, 0x86, 1.0f, 0);
                    } else {
                        throwObject = (struct127 *) func_15083568((u8 *) actor, 0x9F, 1.0f, 0);
                    }
                    if (throwObject != NULL) {
                        actor->unk31C->unk78 = (u8) command;
                        requestedClip = 0x1F9;
                        actor->unk31C->unk11A = 1;
                        actor->disable_run = 0x1E;
                        actor->disable_jump = 0xFF;
                        actor->unk83 = 0xFF;
                        actor->unk31C->unk19B = 6;
                        throwObject->immune = 0xFF;
                        func_15062BDC(throwObject, 1.0f, 1.0f);
                        throwObject->unk2E4 = 0xF0;
                        throwObject->unk2E8 = 0xF0;
                        throwObject->unk124 = D_800C3E78 + 1;
                        throwObject->unkF8 = 0x401807;
                        func_1505E650((u8 *) throwObject, 2U, 0.0f, 0.0f, 0.0f, 0.0f, 0);
                        func_1514F568((s32) throwObject);
                    } else {
                        actor->unk31C->unk19B = 0;
                    }
                }
            } else if (var_a0 == 6) {
                if (!(D_800CC290 & 4)) {
                    actor->unk31C->unk19B = 7;
                }
            } else if ((var_a0 == 7) && (height <= 0.0f) && (actor->unk84.uh != 0x1F9)) {
                actor->disable_run = 0xFF;
                actor->unk83 = actor->disable_run;
                actor->unk31C->unk19B = 0;
                requestedClip = 0x1FC;
                commandState = actor->unk31C;
                commandState->unk78 = 0;
                commandState->unk11A = 0;

                if (actor->unk31C->grenade_count != 0) {
                    actor->unk31C->grenade_count--;
                }
                actor->unk31C->unk1AA += 1;
                throwObject = func_15063C60(actor, releaseClipOrObjectType);

                if (throwObject != NULL) {
                    /* Scale throw speed by the remaining timer before calculating the angle. */
                    throwSpeed = (((f32) (0xF0 - throwObject->unk2E4) * 210.0f) / 240.0f) + 40.0f;
                    throwObject->unk65 = 0;
                    commandState = actor->unk31C;
                    turnRateOrThrowAngle = commandState->unk198 != 0
                        ? (s16) (s32) ((30.0f - (*(f32 *)((u8 *)commandState + 0x170))) * D_80099A00)
                        : 0x1555;
                    func_1505A184(turnRateOrThrowAngle, throwSpeed, 0.0f, &throwHorizontal, &throwVertical, &throwDepth);
                    throwObject->y_velocity = -throwVertical;
                    throwObject->gravity = 4.0f;
                    throwObject->xz_velocity = throwHorizontal;
                    /* Read both angles after the velocity helper. Both object headings
                     * wrap to 16 bits. IDO emits separate subtracts here while the
                     * original reuses one result for both stores. */
                    headingOrTimer = actor->unk7A;
                    headingOffset = actor->unk31C->unk12;
                    throwObject->unk7A = headingOrTimer - headingOffset;
                    throwObject->unk76 = headingOrTimer + (-headingOffset);
                }
            }
        }
        goto finish_command;
    case 0x3E:
        if ((*(u8 *)((u8 *)actor + 0x128)) == 0) {
            if (actor->unk83 == 0) {
                actor->unk83 = 1;
            }
            timerState = actor->unk31C;
            headingOrTimer = (*(u16 *)((u8 *)timerState + 0x12C));
            if ((s32) headingOrTimer >= D_800BE9E4) {
                (*(u16 *)((u8 *)timerState + 0x12C)) = (u16) (headingOrTimer - D_800BE9E4);
                actor->unkAA = 0x96;
            } else {
                actor->unkAA = 0x4B;
                (*(u16 *)((u8 *)timerState + 0x12C)) = 0U;
            }
        }
        goto finish_command;
    default:
        break;
    }
finish_command:
    /* A stun cancels the pending clip. Secondary actions preserve mode 3. */
    if ((secondary != 0) || (stunned != 0)) {
        (*(u16 *)((u8 *)actor->unk31C + 0x72)) = 0U;
        if (stunned != 0) {
            requestedClip = 0;
            returnHandled = 1;
            if (clearCommandOnStun != 0) {
                actor->unk31C->unk78 = 0;
            }
        } else {
            actor->unk31C->unk75 = 0;
            actor->unk31C->unk78 = 0;
            activeState = actor->unk31C;
            if (activeState->unk11A != 3) {
                activeState->unk11A = 0;
            }
        }
    }
    /* 999 suppresses playback but remains a valid return value. */
    if ((requestedClip != 0) && (requestedClip != 0x3E7) && (force == 0)) {
        func_1505E650((u8 *) actor, requestedClip, clipRate, clipBlend, clipStart, 0.0f, 0);
    }
    if (markAction != 0) {
        actor->unk31C->unk58 = 1;
    }
    if (deferredEvent != 0) {
        func_15060A30(deferredEvent, actor);
    }
    if (returnHandled != 0) return 0x3E8;
    return requestedClip;
}

void func_151D57F8(struct127 *, u8);
s32 func_15081E78(u8 *, void *, s32);
s32 func_150FFCC8(struct127 *, vertex *, struct17 *, struct17 *, struct17 *);
void func_150FFD84(vertex *, struct17 *, u8, s32);

#define PENDING_ACTIONS(actor) (((u8 *)(actor)->unk31C)[0x1B4])

/* Each handler can update the pending bits before the next test. */
void func_150636F0(void) {
    struct127 *actor;
    s32 i;
    s32 action;
    vertex pos;
    struct17 dir;
    struct17 up;
    struct17 right;
    /* Preserve retail frame space below the four output vectors. */
    u8 reserved[8];

    D_800CC2B0 = 0;
    for (i = 0, actor = D_800CC2D0; i < 25; i++, actor++) {
        if (actor->interaction_state && actor->unk31C && PENDING_ACTIONS(actor)) {
            D_800C3E78 = i;
            D_800D154C = actor;
            if (PENDING_ACTIONS(actor) & 1) {
                func_15063628(actor, 0.0f);
            }
            if (PENDING_ACTIONS(actor) & 4) {
                func_151D57F8(actor, 0);
            }
            if (PENDING_ACTIONS(actor) & 8) {
                func_151D57F8(actor, 1);
            }
            if (PENDING_ACTIONS(actor) & 2) {
                action = actor->unk31C->unk78 & ~0x80;
                switch (action) {
                    case 0x18:
                    case 0x41:
                        func_15063FA0(actor, 6);
                        actor->unk31C->unk1AA++;
                        if (actor->camera) func_1512D2E4((u8 *)actor->camera, 1);
                        break;
                    case 0x14:
                    case 0x3F:
                        if (action == 0x14) func_15063FA0(actor, 2);
                        else func_15063FA0(actor, 18);
                        actor->unk31C->unk1AA++;
                        if (actor->camera) func_1512D2E4((u8 *)actor->camera, 1);
                        break;
                    case 0x24:
                        if (func_15081E78((u8 *)actor, (u8 *)actor->unk31C + 0xB0, 7) != 2 &&
                            ((u8 *)actor->unk31C)[0xAF]) {
                            ((u8 *)actor->unk31C)[0xAF] = 0;
                            if (!func_10010894(actor)) {
                                func_10010558(func_150ADA20() % 3U + 0x53B, actor, 32000, 800, 3000, 30);
                            }
                        }
                        if (actor->camera) func_1512D2E4((u8 *)actor->camera, 1);
                        break;
                    case 0x3B:
                        func_15081E78((u8 *)actor, (u8 *)actor->unk31C + 0xB0, 16);
                        func_150FFCC8(actor, &pos, &dir, &up, &right);
                        func_150FFD84(&pos, &dir, 255, 1);
                        break;
                    case 0x23:
                        func_15081E78((u8 *)actor, (u8 *)actor->unk31C + 0xB0, 8);
                        if (actor->camera) func_1512D2E4((u8 *)actor->camera, 0);
                        break;
                }
            }
            PENDING_ACTIONS(actor) = 0;
        }
    }
}

#undef PENDING_ACTIONS
