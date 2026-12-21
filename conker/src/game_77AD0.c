#include <ultra64.h>

#include "functions.h"
#include "variables.h"

/* Generated placeholder declarations. */
void func_1504A730(void);
f32 func_1504B0FC(struct127 *, f32);
void func_1504C0E8(struct127 *, s32, f32);
s32 func_1504CB98();
void func_150511E8(struct127 *actor);
void func_1510F820(void *, void *, f32 *, f32 *, f32 *, f32 *, f32 *);
void func_15051558(struct127 *actor, f32 x, f32 z, u16 angle);
s32 func_15052260();
void func_15052590(struct127 *);
void func_15052760(struct127 *, s16);
void func_150528C8(struct127 *);
void func_15053750(struct127 *);
s32 func_150538CC();
void func_15054A94(struct127 *);
void func_15054F74(struct127 *);
/* End generated placeholder declarations. */

/* The effect constructor receives the three adjacent actor coordinates. */
void *func_1514AD9C(struct17 *, u8, s32);

void func_151669A0(s32, s32, s32, f32, u8, s32);
s32 func_1507D754(struct127 *);
void func_15055B0C(struct127 *, s32);


extern f32 D_80099344;
void func_150AFC68(s32, s32, s32, s32, u8, s32);
s32 func_150229E4(struct127 *);
void func_1504BB88(struct127 *);
s32 func_15056B08(s32);
void func_150585F0(struct127 *, f32);
void func_150597FC(struct127 *);
s32 func_150562FC(struct127 *);
s32 func_150535F4(struct127 *);
void func_1502178C(void *, s32, s32);


void func_15052F9C(struct127 *arg0, f32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7, s32 arg8, s32 arg9);
void func_1505327C(struct127 *arg0, f32 arg1, f32 arg2, s32 arg3, s32 arg4);

// MATCHING: semantic natural-logarithm approximation; retail allocation and scheduling use checked guards.
f32 func_1504A620(f32 arg0) {
    f32 mantissa;
    f32 exponent;
    f32 term;
    f32 ratio;
    f32 ratioSq;
    s32 i;
    f32 result;

    if (arg0 < 0.0f) {
        return 0.0f;
    }
    if (arg0 == 0.0f) {
        return 0.0f;
    }

    mantissa = arg0;
    exponent = 0.0f;

    while (mantissa >= 2.0f) {
        mantissa *= 0.5f;
        exponent += D_800990B0;
    }

    while (mantissa < 1.0f) {
        mantissa *= 2.0f;
        exponent -= D_800990B4;
    }

    ratio = (mantissa - 1.0f) / (mantissa + 1.0f);
    ratioSq = ratio * ratio;
    term = 2.0f * ratio;
    i = 1;

    do {
        result = exponent;
        exponent += term / (f32) i;
        term *= ratioSq;
        i += 2;
    } while (exponent != result);

    return exponent;
}
// NON-MATCHING: work-in-progress...
// f32 func_1504A620(f32 arg0) {
//     f32 temp_f14;
//     f32 temp_f2;
//     f32 phi_f2;
//     f32 phi_f0;
//     s32 phi_v0;
//     f32 tmp0;
//
//     if (arg0 < 0.0f) {
//         return 0.0f;
//     }
//     if (arg0 == 0.0f) {
//         return 0.0f;
//     }
//
//     phi_f2 = 0.0f;
//
//     while (arg0 >= 2.0f ) {
//         arg0 = arg0 * 0.5f;
//         phi_f2 += D_800990B0;
//     }
//
//     tmp0 = D_800990B4;
//     while (arg0 < 1.0f) {
//         arg0 = arg0 * 2.0f;
//         phi_f2 -= tmp0;
//     }
//
//     temp_f14 = (phi_f2 - 1.0f) / (phi_f2 + 1.0f);
//     phi_f0 = 2.0f * temp_f14;
//     phi_v0 = 1;
//
//     do {
//         temp_f2 = phi_f2 + (phi_f0 / (f32) phi_v0);
//         phi_f2 = temp_f2;
//         phi_f0 = phi_f0 * (temp_f14 * temp_f14);
//         phi_v0 = phi_v0 + 2;
//     }
//     while (temp_f2 != phi_f2);
//
//     return temp_f2;
// }

extern u16 D_800CBDA0[];
extern u32 *D_800DBF94;
s32 func_1508295C(s32, u8 *, s32);
void func_1507D4F8(s32);
s32 func_1504C8BC(struct127 *);
void func_150A11C4(struct127 *);
void func_150A278C(struct127 *);
void func_1507E73C(struct127 *);
void func_1504AF10(struct127 *, s32, s32);
void func_15061B4C(void);
void func_15080C64(void);

/* Update the 25 actor slots, then refresh player record visibility. */
void func_1504A730(void) {
    s32 i;
    struct127 *actor;
    s32 result;
    /* Slots beyond the four controller inputs share a cleared state. */
    u8 fallback[6];
    f32 delta, limit;
    u8 callback;
    struct127 *current;
    s32 player;

    D_800BE9EC = 0;
    D_800D1548++;
    D_800CC250 += D_800BE9A0;
    D_800C3E78 = 0;
    D_800CC2BC = 0;
    func_1508295C(D_800BE9F0, NULL, 0);
    D_800CC2B8 ^= 1;

    for (i = 0; i != 25; i++) {
        actor = &D_800CC2D0[i];
        if (!actor->interaction_state) continue;
        actor->unk274 = 0;
        actor->unk300 = 0;
        actor->unkF4 &= 0xFFEE5FFF;
        D_800C3E78 = i;
        if (actor->y_position <= *(s16 *)&actor->unk38) {
            if (actor->unk127 == 0xFF) {
                func_15060F28(actor, 0);
                continue;
            }
            if (!D_800BE616) {
                func_1507D4F8(i);
                continue;
            }
        }
        if (!actor->unk2FA) continue;

        D_800D154C = actor;
        (*(u16 *)&actor->unk12)++;
        /* The active slot is one-based and occupies only the first byte. */
        *(u8 *)&D_800D35DC = i + 1;
        D_800CC2BA = 0;
        result = 0;
        if (D_800BE616) {
            result = func_1504C8BC(actor);
            if (!result) continue;
        }

        if (i < D_8008FD8C) {
            *(s8 *)&actor->unk31C->unk195 -= D_800BE9E4;
            if (*(s8 *)&actor->unk31C->unk195 < 0) actor->unk31C->unk195 = 0;
            actor->unk31C->unk57 = 0;
            if (i < 4) {
                D_800CC284 = (*(s32 **)D_800BE728)[i];
            } else {
                bzero(fallback, 6);
                D_800CC284 = (s32)fallback;
            }
        }
        if (actor->camera) {
            if (D_800991A8 == actor->camera->unk384) {
                D_800CC280 = actor->camera->unk37C * D_800991AC;
            } else {
                D_800CC280 = actor->camera->unk384 * D_800991B0;
            }
        } else {
            D_800CC280 = 0;
        }
        if (actor->unk127 != 0xFF) {
            func_150A11C4(actor);
        } else if (actor->unkF8 & 0x400000) {
            func_150A278C(actor);
        }
        actor->old_x_position = actor->x_position;
        actor->old_y_position = actor->y_position;
        actor->old_z_position = actor->z_position;
        D_800CC27C = ((u32)actor->unk184 >> 28) & 7;
        delta = D_800BE9A4;
        limit = 2.0f;
        if (D_800BE616 && (D_8008FDBC & 0x100)) limit = 5.0f;
        if (limit < delta) delta = limit;
        D_800D1550[0] = actor->unk48 * delta;
        D_800CC264 = (s32)(D_800D1550[0] * 100.0f);
        if (D_800CC27C >= 6) D_800CC27C = 0;

        callback = D_800B0DF0->unk49;
        if (callback) D_80086004[callback]((s32)actor);
        if (!(actor->unk25C & 0x200) && D_80086014[actor->interaction_state]) {
            D_80086014[actor->interaction_state]((s32)actor);
        }
        /* A callback can remove the actor before the attachment update. */
        if (actor->interaction_state) {
            func_1507E73C(actor);
            func_1504AF10(actor, 0, 0);
            if (i < D_8008FD8C && !D_800D18A8) {
                func_15085710(actor->unk127, 5, ((u8 *)actor)[0x1CA]);
            }
        }
        actor->unk2FF = 1;
        if (result == 2) {
            D_800BE9E4 = (u16)D_800CC2BA;
            D_800BE9A4 = D_800BE9E4 * 0.5f;
            if (D_800BE9A4 != 0.0f) {
                D_800BE9A8 = 1.0f / D_800BE9A4;
            } else {
                D_800BE9A8 = 0.0f;
            }
        }
        if (actor->old_x_position != actor->x_position ||
            actor->old_y_position != actor->y_position ||
            actor->old_z_position != actor->z_position) {
            actor->unk300 = 1;
        }
        callback = D_800B0DF0->unk4A;
        if (callback) D_8008600C[callback]((s32)actor);
    }

    /* Player record IDs are one-based. Hold the indicator for five ticks. */
    for (player = 0; player < D_8008FD8C; player++) {
        current = &D_800CC2D0[player];
        if (current->interaction_state && current->unk31C) {
            if (current->unk137) {
                if (D_800CBDA0[player]) {
                    ((u8 *)D_800DBEF4)[D_800CBDA0[player] * 0xA0 - 0x51] |= 0x84;
                    D_800DBF94[D_800CBDA0[player] - 1] |= 1U << player;
                }
                current->unk31C->pad56 = 5;
            } else if (current->unk31C->pad56) {
                current->unk31C->pad56--;
            }
        }
    }
    func_15061B4C();
    func_15080C64();
    D_800D154C = D_800CC2D0;
    D_800C3E78 = 0;
    *(u8 *)&D_800D35DC = 0;
}

void func_150ED578(struct127 *actor);
/* Refresh the active actor context and dispatch the selected actor kinds. */
void func_1504ADD0(void) {
    s32 slot;
    struct127 *actor;
    u8 fallback[6];

    slot = 0;
    if (D_800C35EA != 1) {

        do {
            actor = &D_800CC2D0[slot];
            if (actor->interaction_state != 0) {
                D_800C3E78 = slot;
                D_800D154C = actor;
                if (slot < D_8008FD8C) {
                    if (slot < 4) D_800CC284 = (*(s32 **)D_800BE728)[slot];
                    else {
                        bzero(fallback, 6);
                        D_800CC284 = (s32)fallback;
                    }
                }
                if (actor->id == 0x28 || actor->id == 0x77) func_150ED578(actor);
            }
            slot++;

        } while (slot != 25);
    }
}
// NON-MATCHING: whats up with sp48
// void func_1504ADD0(void) {
//     struct127 *tmp;
//     s32 i;
//     u8 *ptr;
//     u8 *sp48;
//
//     if (D_800C35EA != 1) {
//         for (i = 0; i < 25; i++) {
//             tmp = &D_800CC2D0[i];
//             if (tmp->unk0 != 0) {
//                 D_800C3E78 = i;
//                 D_800D154C = tmp;
//                 if (i < D_8008FD8C) {
//                     if (i < 4) {
//                         D_800CC284 = D_800BE728[i];
//                     } else {
//                         bzero(sp48, 6);
//                         D_800CC284 = sp48;
//                     }
//                 }
//                 if ((tmp->id == 0x28) || (tmp->id == 0x77)) {
//                     func_150ED578(tmp);
//                 }
//             }
//         }
//     }
// }

s32 func_1504AEF4(s32 arg0, s32 arg1) {
    if (arg0 == 0) {
        return 0;
    }
    return 0;
}

/* Refresh the packed actor attachment, keeping each record flag update ordered. */
void func_1504AF10(struct127 *actor, s32 force, s32 release) {
    s32 flags = actor->unk92;
    s32 slot;
    u32 kind;
    struct131 *record;

    if ((flags != 0) && ((force != 0) || (((s32) flags >> 0xF) == 0))) {
        kind = (flags >> 0xC) & 7;
        if (kind == 0) {
            kind = func_1504AEF4(flags & 0x7FFF, (s32) &slot);
            if (kind != 0) {
                actor->unk92 = (kind << 0xC) | slot;
            }
        }
        slot = actor->unk92 & 0xFFF;
        if (kind == 3) {
            if (release != 0) {
                D_800DBEF4[slot].unk4E = 0;
                actor->unk92 = 0;
                return;
            }
            D_800DBEF4[slot].unk4E = (actor - D_800CC2D0) + 0x64;
            if (force != 0) {
                D_800DBEF4[slot].unk4E = 0;
                return;
            }
            record = &D_800DBEF4[slot];
            record->unk4F = (u8)record->unk4F & 0xFF9F;
            record = &D_800DBEF4[slot];
            record->unk4F = (u8)record->unk4F | 0x20;
            D_800DBEF4[slot].unk10 = (s32) actor->x_position;
            D_800DBEF4[slot].unk12 = (s32) (actor->y_position + (s16) actor->unk90);
            D_800DBEF4[slot].unk14 = (s32) actor->z_position;
        }
    }
}

void func_15060A30(s32, struct127 *);
s32 func_1507CD64(struct127 *, s32);

/* Update swimming input, buoyancy, air supply and pitch. Return the movement speed. */
f32 func_1504B0FC(struct127 *actor, f32 scale) {
    s32 value;
    f32 targetPitch;
    f32 heightDelta;
    f32 speed = 0.0f;
    s8 stickX;
    f32 rise;
    s8 stickY = 0;

#ifdef __GNUC__
    /* Retail only sets this for state 1. Keep the current pitch for other states on hosts. */
    targetPitch = actor->unkB8;
#endif
    actor->unk31C->unk68 = 0;
    actor->unk110 = 0;
    if ((actor->stunned == 0) && (actor->health != 0) && (actor->unk31C->unk198 == 0)) {
        stickX = ((s8 *) D_800CC284)[2];
        stickY = ((s8 *) D_800CC284)[3];
    } else {
        stickX = 0;
    }
    if ((s8)actor->unk31C->pad20[2] >= 0x65) {
        stickY = 0x50;
    }
    heightDelta = 2.0f * (actor->y_position - ((actor->unk118 - 60.0f) - 170.0f));
    if ((actor->unk31C->pad20[0] & 1) || (actor->unk31C->pad20[1] != 0)) {
        actor->unkB2 = 0;
        if (heightDelta < 400.0f) {
            rise = *D_800D1550 * 8.0f;
            if (stickY >= 0xB) {
                stickY = 0xA;
            }
            if ((heightDelta + rise) > 400.0f) {
                rise = 400.0f - heightDelta;
            }
            actor->y_position += rise;
        }
    }
    if (actor->in_water == 1) {
        actor->unk1CC = actor->y_position;
        if (D_800991B4 == actor->unk118) {
            func_15052408(actor);
            return 0.0f;
        }
        if ((stickY != 0) || (((actor->unk118 - 60.0f) - 175.0f) < actor->y_position)) {
            targetPitch = (f32) stickY * 2.25f;
        } else {
            targetPitch = actor->unkB8;
        }
        if (actor->unk31C->pad20[1] != 0) {
            targetPitch = 0.0f;
        }
        func_15059444(actor);
        if (((actor->stunned != 0) && ((actor->health != 0) || (actor->y_velocity >= 60.0f))) || (actor->unk84.uh == 0x262)) {
            return 0.0f;
        }
        if ((heightDelta > 0.0f) && (actor->unk84.uh != 0x22)) {
            if (heightDelta > 300.0f) {
                heightDelta = 300.0f;
            }
            actor->y_position += heightDelta * scale * D_800991B8;
        }
    } else {
        if (((actor->gravity < 0.0f) && (actor->y_velocity > 0.0f)) || ((actor->gravity > 0.0f) && (actor->y_velocity < 0.0f))) {
            actor->gravity = 0.0f;
            actor->y_velocity = 0.0f;
        }
    }
    if ((actor->in_water != 1) || (actor->unk28 >= 10.0f) || (actor->y_position < ((actor->unk118 - 60.0f) + 20.0f))) {
        if (actor->in_water == 1) {
            if ((((actor->unk118 - 50.0f) < (f32) actor->unk1A6) || (actor->unk31C->pad20[0] & 1)) && (actor->health != 0)) {
                value = actor->unkB2;
                if (value >= 0x1F) {
                    if (value >= 0x5DD) {
                        func_15060A30(0x1A7, actor);
                    } else if (value >= 0x2D1) {
                        func_15060A30(0x168, actor);
                    }
                }
                actor->unkB2 = 0;
            } else {
                /* Advance the air timer and repeat damage at 60-tick intervals. */
                actor->unkB2 += D_800BE9E4;
                value = actor->unkB2;
                if ((value >= 0x619) || ((actor->health == 0) && (actor->unk31C->unk120 == 0))) {
                    actor->unkB2 = value - 60;
                    if (actor->health >= 2) {
                        if (actor->health == 4) {
                            func_15060A30(0x499, actor);
                        }
                        actor->health -= 1;
                    } else {
                        actor->health = 0;
                        if (actor->stunned != 0) {
                            actor->gravity = 0.0f;
                            func_1507CD64(actor, 4);
                        } else {
                            func_1507CD64(actor, 3);
                        }
                    }
                } else if ((value >= 0x5A1) && (value < 0x5DC)) {
                    actor->unkB2 = value + 0x78;
                    if (actor->health < 4) {
                        func_15060A30(0x499, actor);
                    }
                }
            }
            if (((actor->y_velocity != 0.0f) || (actor->gravity != 0.0f)) && (actor->gravity < 0.0f) && (actor->y_velocity > 0.0f)) {
                actor->gravity = 0.0f;
                actor->y_velocity = 0.0f;
            }
            if (actor->y_position > actor->unk118 - 60.0f - 175.0f && actor->unk84.uh != 0x28) {
                if (actor->unk31C->unk1C < 2.5f) {
                    actor->unk31C->unk1C += D_800991BC;
                }
            } else {
                actor->unk31C->unk1C = 0.0f;
            }
            /* Apply the updated buoyancy on this frame. */
            actor->y_position += actor->unk31C->unk1C * *D_800D1550;
            heightDelta = actor->y_position - (actor->unk118 - 60.0f + 14.0f);
            if (heightDelta > 0.0f) {
                heightDelta *= D_800991C0;
                actor->y_position -= heightDelta;
                actor->unk31C->unk1C = 0.0f;
            }
            if (actor->unk118 - 60.0f - 75.0f < actor->y_position) {
                targetPitch -= 30.0f;
            }
        }
        if ((actor->unk84.uh == 0x22) && (targetPitch < -20.0f)) {
            targetPitch = -20.0f;
        }
        if (actor->unk28 < 40.0f) {
            f32 x;
            f32 y;
            f32 z;
            f32 yaw;
            f32 pitch;

            func_1510F820((void *)actor->pad188, &actor->unk18C, &x, &y, &z, &yaw, &pitch);
            yaw = func_1505210C(actor, yaw, pitch, &pitch, 180.0f);
            if (pitch < actor->unkB8) {
                actor->unkB8 = actor->unkB8 + ((pitch - actor->unkB8) * D_800991C4);
            }
        }
        actor->swimPitchDelta = targetPitch - actor->unkB8;
        if (fabsf(actor->swimPitchDelta) < (*D_800D1550 * D_800991C8)) {
            actor->unkB8 = targetPitch;
        } else {
            if (D_800991C8 < actor->swimPitchDelta) {
                actor->swimPitchDelta = D_800991C8;
            }
            if (actor->swimPitchDelta < D_800991CC) {
                actor->swimPitchDelta = D_800991CC;
            }
            actor->unkB8 += actor->swimPitchDelta * *D_800D1550;
        }
        if (actor->unkB8 < -90.0f) {
            actor->unkB8 = -90.0f;
        }
        if (actor->unkB8 > 90.0f) {
            actor->unkB8 = 90.0f;
        }
        if (actor->unk31C->pad20[1] == 0) {
            value = (stickX + 8) / 18;
            if (value != 0) {
                actor->unk76 -= (value * D_800CC264 * 256) / 100;
                actor->unk7E = 0x17;
            }
            speed = actor->target_speed;
        }
        actor->unk80 = 1;
    } else {
        func_15052408(actor);
        if (actor->xz_velocity > 16.0f) {
            actor->xz_velocity = 16.0f;
        }
        speed = actor->xz_velocity;
    }
    if ((u8)actor->unk31C->unk95 != 0) {
        actor->y_position = actor->old_y_position;
        value = D_800991D0 != actor->unk118;
        if (value) {
            value = actor->y_position < actor->unk118 - 60.0f;
        }
        if (!value) {
            actor->in_water = 0;
        }
    }
    return speed;
}
// NON-MATCHING: ported from ects_proto (ECTS ROM build), not yet byte-verified for us
// NON-MATCHING (logic verified): all 12 remaining diffs are pure register
// renames - retail allocates temp_v1(ptr)->v1, temp_a1->a1, temp_v0->v0,
// while ours coalesces temp_a1/temp_v0 into v1 and puts the pointer in v0.
// Tried: declaration reorder, block-scoping temp_a1, early-return vs
// if/else nesting - allocation identical in every variant. Also tried
// (2026-07-16): reusing an unused 2nd parameter as temp_a1 to bait the a1
// assignment - K&R s8, ANSI s8, and ANSI s32 forms all home a1 to the
// stack at entry (sw a1,4(sp)) that retail lacks; reverted.
void func_1504BA38(struct127 *arg0) {
    s8 temp_v0;
    struct261 *temp_v1;
    s8 temp_a1;

    if (arg0->unk28 > 10.0f) {
        arg0->unkCE = 0;
    } else {
        temp_v1 = &D_80099140[arg0->unk184 & 0x1F];
        temp_a1 = temp_v1->unk2;
        if ((temp_a1 != 0) && (arg0->unkAA == 0)) {
            arg0->unkAA = (u8) temp_a1;
        }
        temp_v0 = temp_v1->unk1;
        if (temp_v0 == 0) {
            arg0->unkCE = (s16) temp_v1->unk0;
        } else {
            arg0->unkCE = (s16) (s32) ((f32) temp_v0 * D_800991D4 * ((f32) temp_v1->unk0 - arg0->xz_velocity));
        }
    }
}
// NON-MATCHING: starts to fall apart towards the end
// void func_1504BA38(struct127 *arg0) {
//     s8 temp_a1;
//     s8 temp_v0;
//     s8 *temp_v1;
//
//     if (arg0->unk28 > 10.0f) {
//         arg0->unkCE = 0;
//     } else {
//         temp_v1 = &D_80099140[(arg0->unk184 & 0x1f) * 3]; // length 3 items
//         temp_a1 = temp_v1[2];
//         if ((temp_a1 != 0) && (arg0->unkAA == 0)) {
//             arg0->unkAA = temp_a1;
//         }
//         temp_v0 = temp_v1[1];
//         if (temp_v0 == 0) {
//             arg0->unkCE = temp_v1[0];
//         } else {
//             arg0->unkCE = (s16) (s32) (temp_v0 * D_800991D4 * ((f32) temp_v1[0] - arg0->unk3C));
//         }
//     }
// }

void func_1504BAF0(struct127 *arg0) {
    s16 temp_t7;
    u8 temp_v0;
    struct127 *temp_v1;

    temp_t7 = arg0->unk13C - 100;
    if (temp_t7 >= 0) {
        temp_v1 = &D_800CC2D0[temp_t7];
        if (temp_v1->unk13D >= 100) {
            temp_v0 = temp_v1->id;
            if ((temp_v0 == 168) || (temp_v0 == 169)) {
                D_800D1580 = 3;
                func_1507490C();
            }
        }
    }
    func_1506EBC0();
}

void func_1504BB88(struct127 *arg0) {
    if ((arg0->unk25C & 0x10)) {
        arg0->unk83 = 0xFF;
        arg0->disable_run = 0xFF;
        if (arg0->interaction_state == 1) {
            func_1505E650(arg0, 0xD6, 1.149999976158142f, 3.0f, 0.0f, 0.0f, 0);
        }
        arg0->unk25C &= ~0x10;
    }

    if ((arg0->unk25C & 2)) {
        if (arg0->unk13C) {
            func_1504BAF0(arg0);
        }
        arg0->unk25C &= ~2;
    }
}

void func_1504BC38(struct127 *arg0) {

    if ((arg0->disable_run != 0) && (arg0->disable_run < 0xFA)) {
        if (arg0->disable_run <= D_800BE9A0) {
            arg0->disable_run = 0U;
        } else {
            arg0->disable_run -= D_800BE9A0;
        }
    }
    if (arg0->unk228) {
        if (arg0->unk228 <= D_800BE9A0) {
            arg0->unk228 = 0U;
        } else {
            arg0->unk228 -= D_800BE9A0;
        }
    }
    if (arg0->unkAE) {
        arg0->unkAE -= 1;
    }
    if (arg0->disable_jump != 0xFF) {
        if (arg0->disable_jump <= D_800BE9A0) {
            arg0->disable_jump = 0U;
        } else {
            arg0->disable_jump -= D_800BE9A0;
        }
    }
    if (arg0->immune != 0xFF) {
        if (arg0->immune <= D_800BE9A0) {
            arg0->immune = 0U;
        } else {
            arg0->immune -= D_800BE9A0;
        }
    }
    if (arg0->unk31C->chased > 0) {
        arg0->unk31C->chased -= D_800BE9A0;
    }
    if (arg0->unk31C->chasing > 0) {
        arg0->unk31C->chasing -= D_800BE9A0;
    }
    if (arg0->unk31C->unk44 > 0) {
        arg0->unk31C->unk44 -= D_800BE9A0;
    }
    if (arg0->unk107 != 0) {
        arg0->unk107 -= 1;
    }
    if (arg0->unk1D0 > 0) {
        arg0->unk1D0 -= D_800BE9A0;
    }
    if (arg0->unk31C->unk54 > 0) {
        arg0->unk31C->unk54 -= D_800BE9A0;
    }
    if (arg0->unk31C->unk55 != 0) {
        arg0->unk31C->unk55 -= 1;
    }

    arg0->unk31C->unk52 >>= 1;

    if (arg0->unk31C->unk19E != 0) {
        if (arg0->unk31C->unk19E > D_800BE9E4) {
            arg0->unk31C->unk19E -= D_800BE9E4;
        } else {
            arg0->unk31C->unk19E = 0U;
        }
    }
    if (arg0->unk31C->unk1A0 != 0) {
        if (arg0->unk31C->unk1A0 > D_800BE9E4) {
            arg0->unk31C->unk1A0 -= D_800BE9E4;
        } else {
            arg0->unk31C->unk1A0 = 0U;
        }
    }
}

/* Update actor phase, response state, damping and the signed control byte. */
void func_1504BE2C(struct127 *actor, u16 *inputValue, f32 *magnitude, s8 *outputByte) {
    u8 modeFlags;
    f32 savedPhase;
    f32 phaseAngle;
    struct126 *phaseState;
    struct126 *state;
    u16 actorType;
    u8 phase;

    phase = actor->unk31C->padA[1];
    phaseAngle = (f32) phase * D_800991D8;
    D_800CC2B4 = 16.0f;
    state = actor->unk31C;
    modeFlags = state->unk16;
    /* Retail retains these mutually exclusive tests and the dead helper block. */
    if ((modeFlags != 0) && (modeFlags == 0)) {
        savedPhase = phaseAngle;
        func_1507EB2C(phaseAngle);
        actor->unk31C->unk8 = 0;
        state = actor->unk31C;
    }
    if (state->unkE == 0) {
        state->unkE = 0xA6;
        state = actor->unk31C;
    }
    state->pad3C[0] = 5;
    if ((*magnitude > 4.0f) && (actor->unk84.uh == 0xAA)) {
        actor->unk31C->pad3C[0] = 1;
        actor->unk31C->unk10 = (s16) *inputValue;
    }
    /* Keep the discarded sine call at its retail boundary. */
    func_150AD78C(phaseAngle);
    phaseState = actor->unk31C;
    phaseState->padA[1] += 2;
    if (actor->unk31C->unk16 != 0) {
        actor->unkAA = 0x19;
    } else if (actor->unk84.uh == 0xA7) {
        actor->unkAA = 0x32;
    } else {
        actor->unkAA = 0x20;
    }
    actorType = actor->unk84.uh;
    actor->pad54 *= 0.5f;
    if ((actorType == 0x2C) || (actorType == 0xE0)) {
        *outputByte = (s8) (((s8 *) D_800CC284)[3] >> 1);
    } else {
        if (!(func_150ADA20() & 0x3F)) {
            actor->unk31C->unk14 = (s16) ((func_150ADA20() % 25000U) - 0x30D4);
        }
        D_800CC2B2 = actor->unk31C->unk14;
        if (actor->unk31C->unk16 != 0) {
            D_800CC2B2 = (s16) (D_800CC2B2 / 3);
        }
    }
    if ((D_800C35EA == 0) && (actor->unk31C->unk16 == 0)) {
        actor->unk282 = 0x1E;
        actor->unk276 = 0;
    }
}

s32 func_1504C078(void) {
    if (D_800D154C->unk31C->unk58 != 1) {
        D_800D154C->unk31C->unk59 = 0;
        func_1507F640();
    }
    return 999;
}

s32 func_1504C0B8(void) {
    if (D_800BE9F0 == 27 || D_800BE9F0 == 30) {
        return 395;
    }
    return 27;
}

extern f32 D_800991DC, D_800991E0, D_800991E4, D_800991E8, D_800991EC;
extern f32 D_800991F0, D_800991F4, D_800991F8, D_800991FC, D_80099200;
extern u8 D_800CC2B1;
void func_15064A14(struct127 *);
s32 func_15064B94(struct127 *, f32, f32, s32, f32);

/* Smooth the turn value before selecting the actor's movement animation. */
void func_1504C0E8(struct127 *actor, s32 special, f32 inputSpeed) {
    f32 blend;
    f32 start;
    f32 speed;
    f32 turnDelta;
    f32 rate;
    s32 animation;

    if (D_800CC2B2 == 0 && actor->unk31C->unk12 >= -29 && actor->unk31C->unk12 < 30) {
        actor->unk31C->unk12 = 0;
    } else {
        turnDelta = D_800CC2B2 - actor->unk31C->unk12;
        turnDelta = (*D_800D1550 / D_800CC2B4) * turnDelta;
        actor->unk31C->unk12 += (s16)turnDelta;
    }
    if (actor->unk31C->unk6B) {
        return;
    }
    animation = 999;
    if (actor->unk65 && !actor->stunned) {
        func_15064A14(actor);
        return;
    }
    if (!actor->unk81 && !actor->stunned && !actor->in_water) {
        if (!actor->unk83 && actor->unk31C->unk11A != 3) {
            actor->unk80 = 1;
            actor->unk100 &= 0xF3;
            D_800CC2BC |= 0x80;
            rate = 1.0f;
            start = 0.0f;
            blend = 4.0f;
            speed = actor->xz_velocity * D_800991DC + inputSpeed * D_800991E0;
            if (*(s16 *)&actor->unk31C->pad45[1] > 0 || actor->unk31C->unk4E ||
                actor->unk13C >= 100 || special || (*(u16 *)actor->unk31C->pad32 & 3) ||
                actor->unk31C->unk78 || actor->unk31C->pad1A[0] ||
                (s16)actor->unk31C->unk8 > 0 || actor->unk31C->pad17[0]) {
                if (func_15064B94(actor, speed, speed, special, inputSpeed)) {
                    return;
                }
            }

            if (!(*(u16 *)D_800CC284 & 0x2000) || D_800CC2B1 || actor->unk31C->unk78 ||
                (actor->unk31C->unk4E & 0xF) == 1) {
                if (actor->xz_velocity > 4.0f) {
                    actor->unk31C->pad37 = 0;
                }
                if ((actor->unk31C->unk4E == 1 || actor->unk31C->unk4E == 0x81) && speed > 1.0f) {
                    inputSpeed = 10.0f;
                    animation = 770;
                    rate = actor->xz_velocity / 7.0f + D_800991E4;
                    if (actor->xz_velocity > 23.0f) {
                        animation = 771;
                        rate = actor->xz_velocity / 23.0f + D_800991E8;
                    }
                } else if (actor->unk31C->chased > 0 && speed >= 5.0f) {
                    animation = 43;
                    rate = speed / 12.0f;
                } else if (actor->unk31C->chasing > 0 && speed >= 5.0f) {
                    animation = 223;
                    rate = speed / 12.0f;
                } else if (D_800991EC != actor->unk118 && actor->y_position < actor->unk118 &&
                           actor->xz_velocity >= 1.0f && !actor->unk31C->unk4E) {
                    animation = 139;
                    rate = speed / 18.0f + D_800991F0;
                    actor->unkAA = 75;
                } else if (speed > 14.0f) {
                    animation = D_800BE9F0 != 4 ? 2 : 434;
                    rate = speed / 23.0f + D_800991F4;
                } else if (speed > 6.0f || (inputSpeed < 1.0f && actor->xz_velocity > 1.0f)) {
                    animation = 1;
                    rate = speed * 0.125f + D_800991F8;
                } else if (speed > 1.0f) {
                    blend = 15.0f;
                    animation = actor->id == 128 ? 1 : 0;
                    rate = speed * 0.125f + D_800991FC;
                } else {
                    animation = func_1504C078();
                }
                if (actor->unk28 > 60.0f && !actor->unk31C->unk4E) {
                    rate = 0.5f;
                    animation = 56;
                    actor->unk100 |= 0x10;
                }
                if (actor->xz_velocity > 18.0f && actor->unk31C->unk11A != 1 &&
                    actor->unk31C->unk11A != 3 && inputSpeed == 0.0f &&
                    actor->unk28 == 0.0f && !D_800CC27C) {
                    rate = 0.5f;
                    blend = 3.0f;
                    actor->disable_run = 8;
                    actor->unk83 = 17;
                    animation = 33;
                }
            } else if (*(u16 *)D_800CC284 & 0x2000) {
                if (actor->xz_velocity < 3.0f) {
                    actor->unk31C->pad37 = 1;
                }
                if (actor->unk44 > D_80099200 && actor->unk31C->pad37) {
                    *(s32 *)&actor->unk31C->pad0[4] = 1;
                    actor->unkAA = 40;
                    blend = 5.0f;
                    rate = actor->unk44 / 15.0f + 0.5f;
                    animation = func_1504C0B8();
                } else {
                    blend = 6.0f;
                    rate = 1.5f;
                    animation = 22;
                }
            }
        }
        if (animation != 999) {
            func_1505E650(actor, animation, rate, blend, start, 0.0f, 0);
        }
    } else if (actor->unk84.uh == 33 && !D_800CC2B1 && actor->unk44 == 0.0f &&
               (*(u16 *)D_800CC284 & 0x2000)) {
        func_1505E650(actor, 22, 1.5f, 6.0f, 0.0f, 0.0f, 0);
    }
}

void func_1504C854(struct127 *arg0) {
    D_800CC288 = arg0->unk31C->unk8C;

    if (arg0->unk31C->unk8E > 0) {
        arg0->unk31C->unk8E -= D_800BE9A0;
    } else {
        arg0->unk31C->unk8A = 0;
    }
    if (arg0->unk31C->unk8F > 0) {
        arg0->unk31C->unk8F -= D_800BE9A0;
    } else {
        arg0->unk31C->unk8C = 0;
    }
}

// Load-bearing shapes (2026-07-16): the second-if store must be spelled
// `temp->unk1A8` (an `arg0->unk31C->` spelling creates a second register
// identity and a `move v1,a1` at entry); D_800CC2BA is s16 (direct sh -
// s32 + (s16) cast emits sll/sra/sw); the unk127 test is written
// `(arg0->unk127 & 1) == D_800CC2B8` because cfe evaluates the RIGHT
// operand of == first (retail numbers D_800CC2B8's temps first); the
// accumulate is `+=` so the reused D_800BE9E4 value lands first in the
// addu. The `arg0->unk31C->` spellings in the third-if body are also
// load-bearing: the sh/swc1 global stores make IDO reload the pointer.
s32 func_1504C8BC(struct127 *arg0) {
    struct126 *temp = arg0->unk31C;

    if (temp == NULL) {
        return 1;
    }
    if ((arg0->unk1D4 != NULL) || (D_800BE9F0 == 0x33) || (arg0->interaction_state == 0x25)) {
        temp->unk1A8 = 0;
        return 1;
    }
    if ((arg0->unk127 & 1) == D_800CC2B8) {
        if (temp->unk1A8 != 0) {
            D_800CC2BA = D_800BE9E4;
            D_800BE9E4 += arg0->unk31C->unk1A8;
            D_800BE9A4 = (f32) D_800BE9E4 * 0.5f;
            if (D_800BE9A4 != 0.0f) {
                D_800BE9A8 = 1.0f / D_800BE9A4;
            } else {
                D_800BE9A8 = 0.0f;
            }
            arg0->unk31C->unk1A8 = 0;
            return 2;
        }
        return 1;
    }
    temp->unk1A8 = temp->unk1A8 + D_800BE9E4;
    return 0;
}

void func_1504C9E4(struct127 *arg0, s8 arg1, u8 arg2) {
    u8 phi_a2;
    s32 tmp0;
    s32 tmp1;

    tmp0 = (u8)(arg0->unk1D1 - arg1);

    if (tmp0) {
        phi_a2 = 3;
        if (arg2 == 16) {
            phi_a2 = 6;
        }

        tmp1 = tmp0;
        if (tmp0 >= 128) {
            arg0->unk1D1 += phi_a2;
        }
        else {
            arg0->unk1D1 -= phi_a2;
        }

        tmp0 = tmp1;
        tmp0 ^= arg0->unk1D1 - arg1;
        if ((u8)tmp0 & 0x80)
        {
            arg0->unk1D1 = arg1;
        }
    }
}

// NON-MATCHING: ported from ects_proto (ECTS ROM build), not yet byte-verified for us
void func_1504CA60(struct127 *arg0) {
    f32 var_f12 = 18.0f;
    f32 var_f2 = arg0->unk180 + 20.0f;

    arg0->unk1CC = arg0->y_position;
    if (arg0->unk28 > 30.0f) {
        var_f12 = 80.0f;
    }
    if (arg0->unk81 != 0) {
        var_f12 = 80.0f;
        var_f2 -= 30.0f;
        if ((arg0->unk28 < 5.0f) && (arg0->y_velocity < 0.0f)) {
            arg0->unk81 = 0;
            arg0->y_velocity = 45.0f;
        }
    } else if (arg0->unk28 < 20.0f) {
        if (!(func_150ADA20() & 0x3F)) {
            arg0->y_velocity = 25.0f;
        }
    }
    func_15058EA4(arg0, var_f2, 3.8f, var_f2, -3.5f, 80.0f, -var_f12);
    arg0->unk80 = 1;
}
/* Non-matching C placeholders for asm/nonmatchings/game_77AD0/func_1504CB98.s. */
s32 func_1504CB98() {
    return 0;
}
extern f32 D_800992D8, D_800992DC, D_800992E0, D_800992E4, D_800992E8, D_800992EC;
extern f32 D_800992F0, D_800992F4, D_800992F8, D_800992FC, D_80099300;
void func_1505A250(f32, f32, f32, f32 *, f32 *);

void func_150511E8(struct127 *actor) {
    f32 x, z, directionX, directionZ, rate;
    s32 clamped;
    f32 turnScale, blend, scale, stepScale;
    f32 primary, secondary, magnitude;


    /* The direction query leaves the rate output untouched. Set it on every path to the final step. */
    if (actor->unk28 <= 0.0f) {
        turnScale = D_800992D8;
        blend = D_800992DC;
        scale = 35.0f;
        stepScale = D_800992E0;
        if (actor->id == 40 || actor->id == 119) {
            turnScale = D_800992E4;
            blend = D_800992E8;
            scale = 7.0f;
            stepScale = D_800992EC;
        }
        func_1510F820((void *)actor->pad188, &actor->unk18C, &directionX, &directionZ, &rate, &x, &z);
        if (actor->unkF8 & 0x100000) {
            func_1510F820((void *)actor->pad188, &actor->unk18C, &directionX, &directionZ, &rate, &x, &z);
            primary = func_1505210C(actor, x, z, &secondary, 50.0f);
            secondary *= turnScale;
            actor->unkB8 += (secondary - actor->unkB8) * blend;
            actor->unkC4 += (primary * turnScale - actor->unkC4) * blend;
        }
        if (!(actor->unkF8 & 0x80000)) return;
        if (actor->unk226) scale = (u32)actor->unk226;
        if (fabsf(x) < D_800992F0 && fabsf(z) < D_800992F0) {
            x = 0.0f; z = 0.0f;
            rate = D_800992F4;
        } else {
            /* Limit each raw component independently before measuring the step. */
            directionZ = z;
            clamped = 0;
            if (fabsf(x) > 1.0f) {
                x = x < 0 ? -1.0f : 1.0f;
                clamped = 1;
            }
            if (fabsf(directionZ) > 1.0f) {
                directionZ = directionZ < 0 ? -1.0f : 1.0f;
                clamped = 1;
            }
            z = directionZ;
            directionX = x;
            if (clamped && actor->id == 119) {
                if (actor->xz_velocity > 15.0f) actor->xz_velocity *= D_800992F8;
                if (actor->disable_run < 8) actor->disable_run = 6;
            }
            x = directionX;
            rate = sqrtf(x*x + z*z) * stepScale + D_800992FC;
            x *= scale;
            z *= scale;
        }
    } else {
        x = 0.0f; z = 0.0f;
        rate = D_80099300;
    }
    func_1505A250(-x, -z, rate, &actor->unk164, &actor->unk168);
}
extern f32 D_80099304, D_80099308, D_8009930C, D_80099310;
extern f32 D_80099314, D_80099318, D_8009931C, D_80099320;
extern f32 D_80099324, D_80099328, D_8009932C;
extern f32 D_800990C0[], D_800990E0[];
extern u8 D_800CBFA8[];
void func_15087EF0(s32, u8 *);

/* The movement latch is the first byte of the field at 0x162.
 * Other packed values occupy gaps in the shared actor and movement views. */
#define MOTION_LATCH(a) (*(u8 *)&(a)->unk162)
#define MOTION_ANGLE(a) (*(u16 *)&(a)->pad111[1])
#define MOTION_HEADING(a) (*(u16 *)&(a)->unk31C->pad3C[2])
#define MOTION_SPEED(a) (*(f32 *)&(a)->unk31C->pad0[0])
#define MOTION_FLAGS(a) (*(u32 *)&(a)->unk31C->pad0[4])
#define MOTION_SOUND(a) (*(s16 *)&(a)->unk31C->pad20[4])

/* Update movement transitions and smooth the actor's pitch and roll. */
void func_15051558(struct127 *actor, f32 x, f32 z, u16 angle) {
    /* The zero literal spellings control IDO floating-register reuse. */
    f32 roll = 0.0f;
    f32 pitch = 0.0f;
    f32 blend = D_80099304;
    f32 height = actor->unk28;
    u8 triggered = 0;
    s32 previous;
    s32 linked;
    f32 dx, dy, dz;
    f32 directionX, directionZ, rate;
    f32 speed;
    f32 animationRate;
    f32 magnitude;
    u16 animation;
    u16 heading;
    f32 tilt;
    s16 shake;
    f32 damping;
    f32 limit;

    if (!actor->in_water) {
        previous = MOTION_LATCH(actor);
        directionX = 0.0f;
        directionZ = 0.0f;
        rate = 3.0f;
        if (actor->unk31C->unk4E == 2) {
            func_1510F820((void *)actor->pad188, &actor->unk18C, &directionX, &directionZ, &rate, &roll, &pitch);
            magnitude = roll * roll + pitch * pitch;
            if (magnitude > D_80099308 && magnitude < 1000.0f) {
                actor->disable_jump = 6;
                if (height < 80.0f && actor->disable_run == 0) {
                    func_15087EF0(D_800C3E78, (u8 *)actor);
                }
            }
            if (height >= 0.000f) {
                directionX = 0.000f;
                directionZ = 0.000f;
                roll = 0.000f;
                pitch = 0.000f;
                rate = 3.0f;
            }
        } else if ((height <= 0.0f || actor->unk110) && !actor->unk31C->pad4F[0]) {
            func_1510F820(NULL, &actor->unk18C, &directionX, &directionZ, &rate, &roll, &pitch);
        }
        if (!actor->unk31C->unk4E && !actor->unk31C->unk84) {
            if ((!D_800CC27C && (roll * roll + pitch * pitch > 1.0f || (((u32)actor->unk184 >> 12) & 15) == 4)) ||
                (D_800CC27C && actor->unk31C->pad17[0])) {
                if ((((u32)actor->unk184 >> 12) & 15) != 3) {
                    D_800CC27C = 1;
                    triggered = 1;
                }
            }
        }
        /* The linked actor can suppress the immediate transition. */
        linked = actor->unk274 ? D_800CBFA8[actor->unk274 * sizeof(struct127)] : -1;
        if (!D_800CC27C) {
            directionX = 0.0f;
            directionZ = 0.0f;
            rate = 3.0f;
        }
        switch (linked) {
            case 8: triggered = 0; break;
            case 0x49: triggered = 0; break;
        }
        if (D_800CC27C && actor->unk28 < 5.0f && actor->unk110) {
            MOTION_LATCH(actor) = 1;
            if (actor->disable_run != 254) actor->disable_run = D_800BE9A0 + 1;
        } else {
            MOTION_LATCH(actor) = 0;
        }
        /* Preserve horizontal motion as the actor enters or leaves the latch. */
        dx = x - actor->old_x_position;
        dy = actor->y_position - actor->old_y_position;
        dz = z - actor->old_z_position;
        speed = sqrtf(dx * dx + dy * dy + dz * dz) * 2.0f * D_800BE9A8;
        if (MOTION_LATCH(actor) != previous) {
            if (MOTION_LATCH(actor)) {
                actor->unk164 = dx * D_800BE9A8;
                actor->unk168 = dz * D_800BE9A8;
                actor->xz_velocity = 0.0f;
            } else {
                actor->xz_velocity = speed;
                if (actor->xz_velocity < 22.0f) actor->xz_velocity = 22.0f;
                if (actor->unk110 == 3) {
                    actor->unk110 = 0;
                    if (actor->disable_run != 254) actor->disable_run = 0;
                    actor->xz_velocity = D_8009930C;
                }
                actor->unk76 = func_1505A630(x - actor->old_x_position, actor->old_z_position - z, 0);
                actor->unk164 = 0.0f;
                actor->unk168 = 0.0f;
                actor->unk16C = 0.0f;
                actor->unk170 = 0.0f;
            }
        }
        if (D_800CC27C && actor->unk28 < 5.0f) {
            animationRate = 1.0f;
            actor->disable_jump = D_800BE9A0 + 8;
            MOTION_ANGLE(actor) = func_1505A630(-directionX, directionZ, 0);
            heading = func_1505A630(actor->x_position - actor->old_x_position, actor->old_z_position - actor->z_position, 0);
            D_800CC27C = 1;
            if (!actor->unk110) {
                rate = D_800990C0[D_800CC27C];
                if ((u8)(((MOTION_ANGLE(actor) - heading) >> 8) + 0x30) < 0x60) {
                    heading = actor->unk44 > 8.0f ? angle : actor->unk7A;
                    if (triggered) {
                        actor->unk110 = 3;
                        animation = 0x28E;
                        animationRate = 2.0f;
                    } else if ((u8)(((MOTION_ANGLE(actor) - heading) >> 8) + 0x58) < 0xB0) {
                        actor->unk110 = 1;
                        animation = 0x101;
                    } else {
                        animation = 0xD0;
                        actor->unk110 = 2;
                    }
                    if (!actor->stunned && !actor->unk13C && actor->disable_run != 255 && actor->unk83 < 250 &&
                        actor->unk31C->unk11A != 1 && actor->unk31C->unk11A != 3 &&
                        !actor->unk31C->unk120 && !actor->unk31C->unk19B) {
                        func_1505E650(actor, animation, animationRate, 6.0f, 0.000f, 0.000f, 0);
                    }
                }
            } else {
                rate = D_800990E0[D_800CC27C];
            }
        }
        func_1505A250(-directionX, -directionZ, rate, &actor->unk164, &actor->unk168);
        damping = D_80099310;
        actor->unk16C += (0.0f - actor->unk16C) * damping;
        actor->unk170 += (0.0f - actor->unk170) * damping;
        if (actor->unk110) {
            MOTION_HEADING(actor) = func_1505A630(actor->x_position - actor->old_x_position, actor->old_z_position - actor->z_position, 0);
            if ((actor->unk84.uh == 0x28E || actor->unk84.uh == 0x101 || actor->unk84.uh == 0xD0) &&
                actor->unk31C->unk11A != 1 && actor->unk31C->unk11A != 3) {
                actor->unk83 = D_800BE9A0 + 1;
            }
            if (!D_800CC27C) {
                if (actor->unk110 == 2) {
                    MOTION_HEADING(actor) = actor->unk76 = MOTION_ANGLE(actor);
                    if (actor->xz_velocity < 2.0f && actor->unk28 == 0.0f) {
                        if (!actor->stunned) {
                            func_1505E650(actor, 0xA5, 1.4f, 5.0f, 0.0f, 0.0f, 0);
                            actor->unk83 = 60;
                            actor->disable_run = 60;
                            actor->disable_jump = 30;
                            actor->unk76 ^= 0x8000;
                            actor->unk7A = actor->unk76;
                            actor->unk100 |= 0x20;
                        }
                        actor->unk110 = 0;
                    }
                } else if (actor->xz_velocity < 12.0f) {
                    actor->unk110 = 0;
                }
            }
        }
        if (height <= 0.0f) {
            roll = func_1505210C(actor, roll, pitch, &pitch, 50.0f);
            if (actor->unk31C->unk4E != 2) {
                if (!MOTION_FLAGS(actor) && !actor->unk110 && (actor->unk31C->unk4E & 15) != 1) {
                    roll *= MOTION_SPEED(actor) * D_80099314 + D_80099318;
                    pitch *= MOTION_SPEED(actor) * D_8009931C + D_80099320;
                } else {
                    roll *= D_80099324;
                    pitch *= D_80099324;
                    if ((actor->unk31C->unk4E & 15) == 1) {
                        roll *= 0.5f;
                        pitch = 0.0f;
                    }
                }
            }
        }
        if (actor->unk31C->unk4E == 2) {
            tilt = actor->pad54 * 6.0f;
            limit = actor->y_velocity;
            if (limit < -30.0f) pitch -= -30.0f;
            else pitch -= limit;
            blend = D_80099328;
            if (actor->unk31C->unk44 > 0) {
                shake = (D_800CC250 & 4) - 2;
                shake *= (s32)(actor->unk31C->unk44 << 1);
                blend = 0.25f;
                tilt += shake;
            }
            if (fabsf(actor->unkC4) > 70.0f && !D_800BE616 && actor->health && !MOTION_SOUND(actor)) {
                D_800D1580 = 0xFF020146;
                func_1506E8D8();
                MOTION_SOUND(actor) = 1;
            }
            if (fabsf(actor->unkC4) < 20.0f) MOTION_SOUND(actor) = 0;
            roll += tilt;
        }
        actor->unkB8 += (pitch - actor->unkB8) * blend;
    } else {
        /* Water uses surface height and forward speed instead of ground tilt. */
        tilt = actor->unk118 - 30.0f - actor->y_position;
        tilt += actor->xz_velocity * 6.0f;
        if (tilt > 250.0f) tilt = 2.5f;
        else tilt *= D_8009932C;
        if (fabsf(actor->unkB8) < 35.0f && tilt > 0.0f) roll += actor->pad54 * tilt;
        func_1505A250(0.00f, 0.00f, 0.3f, &actor->unk164, &actor->unk168);
    }
    actor->unkC4 += (roll - actor->unkC4) * blend;
}
#undef MOTION_LATCH
#undef MOTION_ANGLE
#undef MOTION_HEADING
#undef MOTION_SPEED
#undef MOTION_FLAGS
#undef MOTION_SOUND


/* Rotate the input pair by actor heading, then wrap and clamp both angles. */
f32 func_1505210C(struct127 *actor, f32 x, f32 z, f32 *secondary, f32 limit) {
    f32 cosine;
    f32 sine;
    f32 radians = actor->unk40 * D_80099330;
    f32 primary;
    f32 second;
    f32 negativeLimit = -limit;

    z = -z;
    cosine = func_150AD780(radians);
    sine = func_150AD78C(radians);
    primary = (x * cosine) + (z * sine);
    z = (-x * sine) + (z * cosine);
    x = func_150484A0(primary, 1.0f) * D_80099334;
    second = func_150484A0(z, 1.0f) * D_80099338;

    z = second;
    if (x >= 180.0f) x -= 360.0f;
    if (second >= 180.0f) z = second - 360.0f;

    if (limit < x) x = limit;
    if (x < negativeLimit) x = negativeLimit;
    if (limit < z) z = limit;
    if (z < negativeLimit) z = negativeLimit;
    *secondary = z;
    return x;
}
/* Retail handle attachment/release physics. The former return-only placeholder
 * left Conker suspended after the Training lever opened the door. */
#pragma GLOBAL_ASM("asm/nonmatchings/game_77AD0/func_15052260.s")

void func_15052408(struct127 *arg0) {
    arg0->unkB2 = 0;
    arg0->unk31C->unk95 = 0;
    if (arg0->health != 0) { // if health not zero
        arg0->unk81 = 0;
        arg0->unk83 = 0;
        arg0->disable_run = 6;
    }
    arg0->in_water = 0;
    arg0->gravity = 4.0f;
    arg0->unkB8 = 0.0f;
    arg0->xz_velocity = 15.0f;
}

void func_15052458(s32 arg0) {
}

void func_15052464(struct127 *arg0) {
    if (arg0->health == 0) {
        func_15060F28(arg0, 1);
    }
}

void func_15052490(struct127 *arg0, u16 arg1, f32 arg2, f32 arg3) {
    arg3 *= D_800D1550[0];

    arg0->unk40 = (arg0->unk7A + 16384) * 0.005493164f;

    if (((arg1 - arg0->unk7A + 16384) & 0x8000) != 0) {
        arg0->unkB8 -= arg2 * arg3;
    } else {
        arg0->unkB8 += arg2 * arg3;
    }
}

void func_1505250C(struct127 *arg0, s32 arg1) {
    s16 temp_v0 = arg0->unkCE;
    s16 temp_v1 = arg0->unkCC;

    if (temp_v0 != temp_v1) {
        if (temp_v1 < temp_v0) {
            arg0->unkCC = temp_v1 + ((temp_v0 - temp_v1) / 0xC) + 1;
            if (temp_v0 < arg0->unkCC) {
                arg0->unkCC = temp_v0;
            }
        } else {
            arg0->unkCC = (temp_v1 + ((temp_v0 - temp_v1) / 0xC)) - 1;
            if (arg0->unkCC < temp_v0) {
                arg0->unkCC = temp_v0;
            }
        }
    }
}

/* Non-matching C placeholders for asm/nonmatchings/game_77AD0/func_15052590.s. */
/* Advance actor effects, movement, health gating and final state transitions. */
void func_15052590(struct127 *actor) {
    if (actor->unk25C & 0x80) {
        actor->unk25C &= ~0x80;
        func_150AFC68(D_800C3E78, 3, 0x3FC, 6, 255, 0);
        func_150AFC68(D_800C3E78, 2, 0x3FC, 6, 255, 0);
    }

    if (D_800C35EA == 1) {
        /* Retail reads the first byte of this legacy word declaration. */
        if (((u8 *)&D_800C3654)[0] == 0) {
            return;
        }
        if (func_150229E4(actor) != 0) {
            return;
        }
    }

    func_15053750(actor);
    func_1504BB88(actor);
    actor->unk80 = 10;
    if (actor->stunned == 0) {
        /* The unfinished callee retains its integer address parameter. */
        func_15056B08((s32)actor);
    } else if (actor->unk13D == 0) {
        func_150585F0(actor, 0.05f);
    }

    actor->unk40 = (s16)(actor->unk7A + 0x4000) * 0.005493164f;
    func_15059140(actor);
    if ((0.0f == actor->unk28) && ((actor->unk184 & 0x1F) == 0xE)) {
        actor->health = 0;
    }

    func_150597FC(actor);
    if (actor->unk13D != 0) {
        func_150562FC(actor);
    } else {
        actor->unkC4 += (0.0f - actor->unkC4) * D_80099344;
    }

    func_15054F74(actor);
    if (func_150535F4(actor) == 0) {
        func_1502178C(actor, 0, -1);
    }
}
/* Non-matching C placeholders for asm/nonmatchings/game_77AD0/func_15052760.s. */
#pragma GLOBAL_ASM("asm/nonmatchings/game_77AD0/func_15052760.s")
extern f32 D_80099350, D_80099354, D_80099358, D_8009935C, D_80099360, D_80099364;
void func_150D7790(struct127 *, s32);

/* Actor update slot 12. Follow a path height or another actor, then
 * use the saved heading and process the actor's channel state. */
void func_150528C8(struct127 *actor) {
    f32 target;
    /* The path speed and height override are signed in this callback. */
    f32 speed = (s8)actor->unk22B;
    f32 rate;
    s16 heading = actor->unk76;
    f32 ceiling = ((s16 *)D_800D2104[actor->unk13F])[1];
    s32 adjust = 1;
    s32 settle = 0;
    f32 difference;
    f32 tolerance;
    f32 tilt;

    if (actor->id == 79 && actor->unk65 && actor->unk1D4) {
        actor->y_position = D_800CC2D0[actor->unk65].y_position
                          + D_800CC2D0[actor->unk65 - 1].y_scale * 284.0f;
    }
    actor->unkF8 |= 0x10000;
    actor->unk80 = 10;
    if (actor->id == 10) {
        target = D_800CC2D0[actor->unk222].y_position + 80.0f;
    } else {
        target = ((s16 (*)[4])D_800D2104[actor->unk13F])[actor->unk21E + 1][1];
    }
    if ((s16)actor->unk224) target = (s16)actor->unk224;
    if (actor->unk223 == 14 || actor->unk223 == 3) {
        target = D_800CC2D0[actor->unk222].y_position - 40.0f;
    }
    if (actor->id == 79 || actor->id == 131) {
        if (actor->unk251 == 1) {
            adjust = 0;
            actor->unkB8 = (u32)func_1505A630(actor->xz_velocity, actor->y_velocity, 0) * -0.005493164f;
        } else {
            settle = 1;
            if (D_800CC2D0[actor->unk124 - 1].unk127 == 255) {
                actor->unkB8 *= D_80099350;
            }
        }
    }
    if (actor->id == 8) {
        target = D_800CC2D0[actor->unk222].y_position - 40.0f;
        if ((s16)actor->unk224) target = (s16)actor->unk224;
        if (ceiling < actor->y_position && actor->y_velocity > 0.0f) {
            actor->y_velocity *= D_80099354;
        }
        if (actor->unk223 != 3) settle = 1;
    }
    if (ceiling < target) target = ceiling;
    if (settle) {
        tolerance = speed * D_800BE9A4;
        difference = target - actor->y_position;
        if (difference < tolerance && -tolerance < difference) {
            actor->y_position += difference * D_80099358;
            actor->y_velocity = 0.0f;
            actor->gravity = 0.0f;
            settle = 2;
        }
    }
    if (actor->unk226 == 255) {
        struct126 *statePtr = actor->unk31C;
        if (statePtr) {
            /* This counter lies within struct126's pad129. */
            struct TimerView { u8 pad[0x12C]; u16 ticks; } *timer = (void *)statePtr;
            if (timer->ticks > D_800BE9E4) {
                timer->ticks -= D_800BE9E4;
                if (actor->health > 0) actor->xz_velocity = 254.0f;
            } else {
                timer->ticks = 0;
            }
            if ((actor->unk31C->unk8C & 0x2000) && actor->health) {
                func_150D7790(actor, actor->unk31C->unk75 & 0x7F);
            }
        }
        func_1504CA60(actor);
        tilt = -actor->y_velocity;
        if (tilt > 30.0f) tilt = 30.0f;
        actor->unkB8 += (tilt - actor->unkB8) * D_8009935C;
    } else {
        if (settle != 2 && actor->unk226) {
            rate = (u32)actor->unk226 * D_80099360;
            func_15058EA4(actor, target, rate, target, -rate, speed, -speed);
        }
        if (adjust && actor->id != 73 && !(actor->unk22C & 8)) {
            actor->unkB8 += (actor->y_velocity * -2.5f - actor->unkB8) * D_80099364;
        }
    }
    if (actor->stunned) func_150585F0(actor, 0.05f);
    else func_15056B08((s32)actor);
    actor->unk40 = (s16)(actor->unk7A + 0x4000) * 0.005493164f;
    func_15059140(actor);
    if (adjust) func_15052760(actor, heading);
    if (actor->id == 158) actor->unk2E4 = 0;
    /* The first condition bypasses the channel predicate. */
    if ((D_800BE616 && D_800C3E78 < D_8008FD90) || func_150535F4(actor) == 0) {
        func_1502178C(actor, 0, -1);
    }
}

void func_15052EF0(struct127 *arg0) {
    arg0->immune = 100;
    arg0->unk40 =  ((s16) (arg0->unk7A + 16384)) * 0.005493164f;
    func_1505E650(arg0, 0, 1.0f, 0.0f, 0.0f, 0.0f, 0);
}

struct127 *func_15052F58(s32 arg0, s32 arg1) {
    struct127 *temp_v0;

    temp_v0 = &D_800CC2D0[arg0];
    temp_v0->unk13C = (u8)0;
    temp_v0->unk218 = 0;
    temp_v0->unk232 = arg1;
    return temp_v0;
}

s32 func_15033E84(u8 *);

/* Apply contact to the linked actor, optionally bypassing the falling-height test. */
void func_15052F9C(struct127 *actor, f32 height, s32 response,
                   s32 flags, s32 applyEffect, s32 action, s32 immunity,
                   s32 linkedAction, s32 force, s32 event) {
    struct127 *other;
    s32 type;
    s32 followUp;
    u8 *node;
    u16 yaw;
    s32 mode;

    followUp = 0;
    type = -1;
    if (actor->id == 0x48) {
        node = (u8 *)func_15033E84((u8 *)actor);
        if (node != 0) {
            type = node[6];
        }
    }
    other = &D_800CC2D0[actor->unk124];
    if (force != 0 || (other->y_position < actor->y_position + height * actor->y_scale &&
                  other->y_velocity < 0.0f)) {
        actor->unk13C = actor->unk124 + 100;
        if (event != 0) {
            D_800D1580 = event;
            func_1506E5FC();
        }
        other->unk1CC = other->y_position;
        other->unk76 = actor->unk7A;
        other->unk31C->unk30 = 0;
        if (actor->interaction_state == 0x20) {
            other->y_velocity = 0.0f;
            actor->y_velocity = 0.0f;
            mode = 2;
            if (actor->id == 0x48) {
                if (type == 0x7A) {
                    actor->unk65 = (actor->unk124 + 1);
                    actor->unk5C = response;
                    actor->unk101 = (actor->unk101 | flags);
                    func_1505E650(other, 5, 1.0f, 0.0f, 0.0f, 0.0f, 0);
                    func_15083568(other, 0x79, 1.0f, 0);
                    followUp = 1;
                }
            } else {
                actor->y_scale = 0.75f;
                other->y_position = actor->y_position;
                mode = 1;
                if (D_800BE9F0 == 6) {
                    mode = 0x81;
                }
            }
            /* The linked actor inherits the heading with a signed quarter-turn offset for unk40. */
            yaw = actor->unk7A;
            other->unk76 = yaw;
            other->unk78 = yaw;
            other->unk7A = yaw;
            other->unk40 = (s16) (yaw + 0x4000) * 0.0054931640625f;
            other->unk31C->unk4E = mode;
            other->unk83 = 0;
            other->disable_run = 0;
        } else {
            other->unk65 = D_800C3E78 + 1;
            other->unk5C = response;
            other->disable_run = 0;
            other->unk101 |= flags;
        }
        other->immune = immunity;
        other->unk239 = linkedAction;
        other->unk31C->unk27 = 0;
        actor->unk218 = 0;
        actor->unk232 = action;
        if (applyEffect != 0) {
            func_1506160C(other, 1, 0, 0, 0);
            other->unk101 = (u8) (other->unk101 | 0x40);
        }
    }
    if (followUp != 0) {
        func_15060F28(actor, 0);
    }
}

/* Non-matching C placeholders for asm/nonmatchings/game_77AD0/func_1505327C.s. */
#pragma GLOBAL_ASM("asm/nonmatchings/game_77AD0/func_1505327C.s")
// NON-MATCHING: plenty still to do here
// void func_1505327C(struct127 *arg0, f32 arg1, f32 arg2, s32 arg3, s32 arg4) {
//     // s32 sp44;
//     f32 sp3C;
//     struct127 *temp_s0;
//     struct126 *temp_v0;
//
//     temp_s0 = &D_800CC2D0[arg0->unk124];
//     if ((temp_s0->disable_run == 0) && (temp_s0->stunned == 0)) {
//         temp_v0 = temp_s0->unk31C;
//         if ((temp_v0 == 0) || (temp_v0->unk6B == 0)) {
//             temp_s0->immune = 0xFFU;
//             temp_s0->y_velocity = arg1;
//             temp_s0->gravity = arg2;
//             temp_s0->unk83 = 0xFFU;
//             temp_s0->disable_run = 0xFFU;
//             temp_s0->unk76 = arg0->unk7A;
//             arg0->unk218 = 0;
//             arg0->unk232 = arg3;
//             // func_1505E650(arg1, arg2, temp_s0, 0x32, 1.2999999523162842f, 4.0f, 0.0f, 0.0f, 0);
//             func_1505E650(arg0, 50, 0x3FA66666, 4.0f, 0.0f, 0.0f, 0);
//             D_800CC2D0[arg0->unk124].unk31C->unk30 = 70;
//             D_800CC2D0[arg0->unk124].unk31C->unk28 = arg0->unk14;
//             D_800CC2D0[arg0->unk124].unk31C->unk2C = arg0->unk1C;
//             if ((arg0->unk1D4 != 0) && (arg4 != -1)) {
//                 func_15043FF0(&sp3C, arg0->unk1D4 + (arg4 << 6));
//                 D_800CC2D0[arg0->unk124].unk31C->unk28 = sp3C;
//                 // D_800CC2D0[arg0->unk124].unk31C->unk2C = sp44;
//             }
//             D_800CC2D0[arg0->unk124].unk31C->unk27 = 1;
//         }
//     }
// }

s32 func_15053430(struct127 *arg0);
/* Original assembly: asm/nonmatchings/game_77AD0/func_15053430.s. */
/* Choose the actor death transition from the captured actor-definition flags. */
s32 func_15053430(struct127 *actor) {
    u8 flags;
    s32 result;

    if (actor->id == 0xFF) {
        func_15060F28(actor, 1);
        return 1;
    } else {
        flags = D_800D1C90[actor->id]->data.i.unk0;
        if ((actor->unk10E != 0) && (actor->unk10E < 0xF0)) {
            func_1505D2B8(actor, 9);
            return 0;
        }

        result = 0;
        if ((actor->unk10E < 0xF0) && (flags & 0x20)) {
            func_151669A0((s32)actor->x_position,
                         (s32)(actor->y_position + 50.0f),
                         (s32)actor->z_position, 0.5f, 255, 0);
        }
        if (flags & 4) {
            result = func_1507D754(actor);
        }
        if (flags & 2) {
            actor->interaction_state = 42;
            return 1;
        }
        if (flags & 0x80) {
            func_15055B0C(actor, 1200);
            return 1;
        }
        if (flags & 1) {
            func_15053694(actor);
            return 1;
        }
        if (flags & 0x40) {
            D_800D2110[actor->unk13F] = 1250;
            func_15060F28(actor, 1);
            return 1;
        }
        if (result == 1) {
            func_150536D0(actor);
            return 1;
        }
        if (result == 0) {
            func_15060F28(actor, 1);
        }
        return 1;
    }
    return 0;
}

s32 func_150535F4(struct127 *arg0) {
    u8 tmp;

    if (arg0->health == 0) {
        if (arg0->id == 0xFF) {
            func_15060F28(arg0, 1);
            return 1;
        }
        tmp = D_800D1C90[arg0->id]->data.i.unk0;
        if (((tmp & 0x10) != 0) ||
            (((tmp & 8) != 0) && (arg0->unk28 == 0.0f)) ||
            (arg0->unk10F == 0)) {
            return func_15053430(arg0);
        }
    }
    return 0;
}


void func_15053694(struct127 *arg0) {
    arg0->interaction_state = 8;
    arg0->unkE4 = 0;
    arg0->unkE6 = 0;
    func_1506160C(arg0, 6, 0, 0, 0);
}

void func_150536D0(struct127 *arg0) {
    arg0->interaction_state = 13;
    arg0->unkE4 = 0;
    arg0->unkE6 = 0;
}

void func_150536E8(struct127 *arg0) {
    arg0->unk40 = ((s16) (arg0->unk7A + 16384)) * 0.005493164f;
}

void func_1505371C(struct127 *arg0) {
    arg0->unk40 = ((s16) (arg0->unk7A + 16384)) * 0.005493164f;
}

/* Step actor scales toward their targets using bounded increments. */
void func_15053750(struct127 *actor) {
    f32 difference;
    s32 direction;
    difference = actor->unk154 - actor->xz_scale;
    if (difference != 0.0f) {
        if (fabsf(difference) < actor->unk15C) {
            func_15062BDC(actor, actor->unk154, actor->y_scale);
        } else {
            direction = difference < 0.0f ? -1 : 1;
            func_15062BDC(actor, (f32)direction * actor->unk15C + actor->xz_scale, actor->y_scale);
        }
    }
    difference = actor->unk158 - actor->y_scale;
    if (difference != 0.0f) {
        if (fabsf(difference) < actor->unk15C) {
            func_15062BDC(actor, actor->xz_scale, actor->unk158);
        } else {
            direction = difference < 0.0f ? -1 : 1;
            func_15062BDC(actor, actor->xz_scale, (f32)direction * actor->unk15C + actor->y_scale);
        }
    }
}

void func_15053894(struct127 *arg0) {
    arg0->unk7F += 1;
    if (arg0->unk7F >= 0x1F) {
        func_15060F28(arg0, 1);
    }
}

#pragma GLOBAL_ASM("asm/nonmatchings/game_77AD0/func_150538CC.s")

void func_150548D8(s32 arg0) {
}

void func_150548E4(struct127 *arg0) {
    struct127 *temp_s0;
    struct127 *phi_s2;
    s32 phi_v0;
    s32 i;

    temp_s0 = &D_800CC2D0[arg0->unk65 - 1];

    for (i = 0; i < D_8008FD8C; i++) {
        phi_s2 = &D_800CC2D0[i];

        if ((phi_s2->unk274 == (((s32) ((s32)arg0 - (s32)D_800CC2D0) / (s32)sizeof(struct127)) + 1)) && (temp_s0->unk232 == 1)) {
            temp_s0->unk218 = 0;
            if ((func_150ADA20() & 1) != 0) {
                temp_s0->unk232 = (u8)2U;
                phi_v0 = 0x1DB;
            } else {
                temp_s0->unk232 = (u8)3U;
                phi_v0 = 0x1DC;
            }
            func_10010344(phi_v0, temp_s0, 0x7D00, 0x1F4, 0x9C4);
        }
    }
}

void func_15054A0C(struct127 *arg0) {
    if (arg0->unk2D0 != 0) {
        if ((arg0->unk2D0->unk18 - 1.0f) <= arg0->unk2D0->unk8) {
            func_15060F28(arg0, 0);
        }
    }
}

void func_15054A5C(struct127 *arg0, struct127 *arg1) {
    arg1->unk31C->unk11A = 0;
    func_151027E8(arg1);
    func_15060F28(arg0, 0);
}

void func_15188810(u8 *, s32, s32);
void func_150836CC(u8 *, s32);
void func_1507C324(struct127 *, struct127 *);
s32 func_151026BC(u8 *, int, int, int, int, s32);

/* Synchronize an attached actor with its owner's animation and action state. */
void func_15054A94(struct127 *actor) {
    struct197 *animation;
    struct127 *owner;
    struct197 *ownerAnimation;
    s32 state;
    s32 follow;
    struct126 *player;
    s32 active;
    s32 idle;
    s32 trigger;
    s32 effect;

    animation = actor->unk2D0;
    if (animation == NULL || actor->unk65 == 0) {
        return;
    }
    owner = &D_800CC2D0[actor->unk65 - 1];
    ownerAnimation = owner->unk2D0;
    if (ownerAnimation == NULL) {
        return;
    }
    if (actor->id == 0x41) {
        if (owner->unk84.uh != 0x48 && owner->unk84.uh != 0x4B) {
            func_15060F28(actor, 0);
            return;
        }
        if (actor->unk84.uh == 0 && animation->unk8 == 0.0f) {
            func_15188810((u8 *)actor, 100, 0);
        }
        if (actor->unk84.uh == 0 && owner->unk84.uh == 0x4B) {
            func_1505E650(actor, 1, 1.0f, 3.0f, 0.0f, 0.0f, 0);
        }
        if (actor->unk84.uh == 1 && animation->unk8 >= animation->unk18 - 1.0f) {
            func_15060F28(actor, 0);
        }
    } else if (actor->id == 0x1D || actor->id == 0x6E || actor->id == 0x2F) {
        if (actor->unk65 == 0 || owner->unk65 != 0 || owner->health == 0) {
            func_15054A5C(actor, owner);
            return;
        }
        player = owner->unk31C;
        if (player->unk78 != 0x12 && player->unk78 != 0x18 && player->unk78 != 0x41 && player->unk11A != 3) {
            func_15054A5C(actor, owner);
            return;
        }
        if (actor->id == 0x1D) {
            idle = 0xC4;
            trigger = 0xC7;
            effect = 0x39;
        } else if (actor->id == 0x6E) {
            idle = 0xFB;
            trigger = 0xFC;
            effect = 0x51;
        } else {
            idle = 0x2C8;
            trigger = 0x2C9;
            effect = 0x51;
        }
        if (owner->unk13C != 0) {
            func_15054A5C(actor, owner);
            return;
        }
        if (actor->id == 0x1D && owner->stunned != 0) {
            func_15054A5C(actor, owner);
            return;
        }
        /* Start once in [6, 11) and clear the latch on exit. */
        follow = 1;
        if (owner->unk84.uh == trigger) {
            state = 2;
            if (actor->unk2E4 == 0) {
                if (ownerAnimation->unk8 >= 6.0f && ownerAnimation->unk8 < 11.0f) {
                    actor->unk2E4 = 1;
                    func_15083568(actor, effect, 1.0f, 0);
                }
            } else if (ownerAnimation->unk8 >= 11.0f) {
                actor->unk2E4 = 0;
                func_150836CC((u8 *)actor, effect);
            }
        } else {
            if (actor->unk2E4 == 1) {
                actor->unk2E4 = 0;
                func_150836CC((u8 *)actor, effect);
            }
            if (owner->unk84.uh == idle) {
                state = 0;
            } else if (owner->unk84.uh == 0xC6) {
                state = 3;
            } else {
                state = 1;
                follow = 0;
            }
        }
        func_1505E650(actor, state, 1.0f, 0.0f, 0.0f, 0.0f, 0);
        if (follow) {
            func_1507C324(actor, owner);
        }
        /* The animation and follow callbacks may replace the player state. */
        player = owner->unk31C;
        if (player->unk78 == 0x12) {
            active = 1;
        } else {
            active = player->pad196[1];
            if (!player->unk84 && owner - D_800CC2D0 < 4 &&
                !(*(*(u16 ***)D_800BE728)[owner - D_800CC2D0] & 0x10)) {
                active = 0;
            }
        }
        if (owner->unk84.uh == 0x10A && ownerAnimation->unk3C <= 0 && active && (*(u16 *)&player->unk8A & 0x2000)) {
            if (actor->unk2E8 == 0) {
                func_151026BC((u8 *)owner, -1, 3, 1, 255, 1);
                actor->unk2E8 = 1;
            }
        } else if (actor->unk2E8 == 1) {
            actor->unk2E8 = 0;
            func_151027E8(owner);
        }
    }
}

void func_1508B20C(f32, f32, f32, f32);

/* Update the actor-specific response, projected point or countdown. */
void func_15054F74(struct127 *actor) {
    s16 heading;

    f32 offsetX;
    f32 offsetY;
    f32 offsetZ;

    f32 z;
    f32 x;

    if (actor->id == 12) {
        if ((D_800C3E78 + 1) != D_800CC2D0[actor->unk124].unk65) {
            if (actor->unk232 == 18) {
                func_15052F9C(actor, 50.0f, 0, 4, 0, 12, 0, 8, 0, 0);
            } else if ((D_800CC268 & 1) != 0) {
                if ((actor->unk25C & 0x400) != 0) {
                    actor->unk124 = 0;
                    func_1505327C(actor, 39.0f, 3.0f, 18, 0);
                }
            }
        }
    } else {
        if (actor->id == 0x4B) {
            func_1505A184(actor->unk7A ^ 0x8000, 500.0f, 0, &offsetX, &offsetZ, &offsetY);
            x = actor->x_position;
            z = actor->z_position;
            /* Pack the projected X and Z coordinates into the high and low halves. */
            actor->unk2EC = (((u32)(s32) ((f32) (s16) (s32) x + offsetX) << 0x10) |
                              ((s32) ((f32) (s16) (s32) z + offsetZ) & 0xFFFF));
            if (actor->unk84.uh != 0xF) {
                heading = func_1505A630(D_800CC2D0->x_position - x, z - D_800CC2D0->z_position, 0);
            } else {
                heading = (s16) (actor->unk7A - 0x800);
            }
            actor->unk7A += (s16) (heading - actor->unk7A) / 3;
            actor->xz_scale = 2.0f;
            actor->y_scale = 2.0f;
            actor->unk40 = 90.0f;
        } else if (((actor->id == 0x1B) || ((actor->id == 0x7E))) && (actor->unk2E4 != 0)) {
            if (D_800BE616 != 0) {
                func_1508B20C(actor->x_position, actor->y_position, actor->z_position, 900.0f);
            }
            if (actor->unk2E4 > D_800BE9E4) {
                /* Play the sound only on the tick that crosses 120. */
                if (actor->unk2E4 >= 120 && actor->unk2E4 < D_800BE9E4 + 120) {
                    func_10010154(0x3A1, actor, 0x7D00, 0x1F4, 0x3E8);
                }
                actor->unk2E4 -= D_800BE9E4;
            } else {
                actor->unk232 = 6U;
                actor->unk218 = 0;
            }
        }
    }
}

void func_15055260(struct127 *arg0, s32 arg1, s32 arg2) {
    func_150335C8(arg0, arg1, 0x4D, arg2, 0, 0);
}

/* Update projectile motion, handle impacts and fade near expiry. */
void func_1505528C(struct127 *arg0) {
    f32 beforeX, beforeY, beforeZ;
    f32 scalar; /* Plane height, vertical travel, then target X offset. */
    s32 actorType;
    f32 clearance;
    s32 contactFlags;
    f32 componentA;
    s32 hitId;
    f32 componentB, fraction;
    s32 count; /* Hit result, then remaining lifetime. */
    struct17 effectPosition;
    struct108 *target;
    s32 opacity;

    actorType = (u16)arg0->unk278;
    contactFlags = 0;
    clearance = 0.0f;

    switch (actorType) {
        case 0x1F:
            arg0->unkB8 = (arg0->unkB8 + (arg0->xz_velocity * (f32) D_800BE9E4));
            if (arg0->unk2E4 == 1) {
                func_10010344(0x230, arg0, 0x7D00, 0x1F4, 0x9C4);
                arg0->unk2E4 = 0;
            }
            break;
        case 0x42:
            clearance = 25.0f;
            if (arg0->gravity) {
                componentB = arg0->y_velocity;
                if ((componentB > 0.0f) || (arg0->unk28 > clearance)) {
                    arg0->unkB8 = (-func_150484A0(componentB, arg0->xz_velocity) * D_80099408);
                }
            }
            count = func_15081574(arg0, 40.0f, 10.0f, &hitId, 0xF, 0x53);
            if (count != 0) {
                func_15055260(arg0, hitId, count - 1);
                func_15060F28(arg0, 1);
                return;
            }
            break;
        case 0x4E:
            clearance = 25.0f;
            if (arg0->unk28 > clearance) {
                arg0->unkB8 = (arg0->unkB8 + (f32) (D_800BE9E4 * 3));
            }
            break;
        case 0x35:
            arg0->unkB8 = (arg0->unkB8 + (f32) (D_800BE9E4 * 0x10));
            break;
        case 0x88:
            arg0->unkB8 = -func_150484A0(arg0->y_velocity, arg0->xz_velocity) * D_8009940C;
            arg0->unkD0 = 0x10;
            if (func_1505C7D8(arg0, D_800C3E78) != 0) {
                func_15060F28(arg0, 1);
                return;
            }
    }
    func_15059C84(arg0);
    arg0->stunned = 1;
    func_1505A770(arg0);
    beforeX = arg0->x_position;
    beforeY = arg0->y_position;
    beforeZ = arg0->z_position;
    func_15058898(arg0, arg0->old_y_position);
    scalar = arg0->unk118;
    if ((D_80099410 != scalar) && (arg0->y_position <= scalar) && (scalar <= arg0->old_y_position)) {
        arg0->xz_velocity *= D_80099414;
        arg0->gravity = 0.0f;
        arg0->y_velocity = -3.0f;
        arg0->unk2E4 = 2;
    } else if ((beforeX != arg0->x_position) || (beforeY != arg0->y_position) || (beforeZ != arg0->z_position)) {
        contactFlags = 1;
        if ((actorType == 0x1F) && (arg0->unk2E4 != 2)) {
            func_10010344(((func_150ADA20() % 5U) + 0x3A4), arg0, 0x7D00, 0x1F4, 0x9C4);
        }
    }
    func_1505B5F8(arg0, arg0->unk180);
    if (arg0->unk28 <= clearance) {

        arg0->unk7F = (u8) (arg0->unk7F + 1);
        contactFlags = contactFlags | 2;
        if ((arg0->unk184 & 0x1F) == 0xE) {
            func_1514AD9C((struct17 *)&arg0->x_position, 0xFF, 0);
            func_15060F28(arg0, 1);
            return;
        }
        if (actorType == 0x42) {
            /* Interpolate the impact point along the last movement segment. */
            D_800D1580 = 0xFF0100B0;
            if (arg0->gravity) {
                func_1506E5FC();
            }
            arg0->gravity = 0.0f;
            componentB = arg0->old_y_position;
            scalar = arg0->y_position - componentB;
            arg0->y_velocity = 0.0f;
            arg0->xz_velocity = 0.0f;
            arg0->y_position = (arg0->unk180 + clearance);
            if (scalar != 0.0f) {
                fraction = (arg0->y_position - componentB) / scalar;
            } else {
                fraction = 0.0f;
            }
            componentA = arg0->old_x_position;
            componentB = arg0->old_z_position;
            arg0->x_position = componentA + ((arg0->x_position - componentA) * fraction);
            arg0->z_position = componentB + ((arg0->z_position - componentB) * fraction);
        } else if (arg0->y_position < arg0->unk118) {
            arg0->gravity = 0.0f;
            arg0->y_velocity = 0.0f;
            arg0->xz_velocity = 0.0f;
        } else if ((arg0->y_velocity > 5.0f) && (actorType == 0x1F) && (arg0->unk2E4 != 2)) {
            func_10010344(0x39E, arg0, 0x7D00, 0x1F4, 0x9C4);
            arg0->unk2E4 = 2;
        }
    }
    arg0->unk40 = ((arg0->unk76 + 0x4000) * 0.005493164f);
    if ((contactFlags != 0) && (actorType == 0x35)) {
        func_10010630(0x360, arg0, 0x4E20, 0x1F4, 0x9C4);
        if (arg0->unk118 < arg0->y_position) {
            effectPosition.unk0 = arg0->x_position;
            effectPosition.unk4 = arg0->y_position + 20.0f;
            effectPosition.unk8 = arg0->z_position;
            func_151DCDE0(&effectPosition, 0xFF, 1);
        }
        func_15060F28(arg0, 1);
        return;
    }
    count = --arg0->unk83;
    if ((count == 0) || (arg0->unk7F >= 0x1F)) {
        func_15060F28(arg0, 1);
        return;
    }

    if (count < 0xA) {
        opacity = (s32) (count * 0xFF) / 0xA;
    } else {
        if (arg0->unk7F >= 0x15) {
            opacity = (s32) ((-(s32) arg0->unk7F * 0xFF) + 0x1DE2) / 0xA;
        } else {
            opacity = 255;
        }
    }
    func_1503192C(arg0, actorType, opacity, 0);
    if (actorType == 0x1F) {
        target = D_800DBFF0;
        scalar = target->unk2F8 - arg0->x_position;
        componentA = target->unk2FC - arg0->y_position;
        componentB = target->unk300 - arg0->z_position;
        if (((scalar * scalar) + (componentA * componentA) + (componentB * componentB)) < 900.0f) {
            func_1512D748(target, 8, 0);
            func_10010F88(0x2E1, 0x6D60, 0, 0, 0, arg0->x_position, arg0->y_position, arg0->z_position, 0x1F4, 0x3E8);
            func_10010A3C(arg0);
            func_15060F28(arg0, 1);
        }
    }
}

void func_15055A2C(s32 arg0, f32 arg1, f32 arg2, f32 arg3, s32 arg4) {
    s32 phi_a0 = 1549;
    s32 phi_v1 = 1000;

    if (arg4 == 1) {
        phi_a0 = 1549;
        phi_v1 = 100;
    } else {
        phi_a0 = D_8009919C[func_150ADA20() % 6U];
    }
    func_10010F88(phi_a0, 32700, func_150ADA20() % 500U, 0, 0, arg1,  arg2, arg3, phi_v1, 3000);
}

void func_15055B0C(struct127 *arg0, s32 arg1) {
    arg0->interaction_state = 39;
    func_1505E650(arg0, arg0->unk84.uh, 0, 0.0f, 0.0f, 0.0f, 0);
    arg0->unkE4 = 0;
    arg0->unkE6 = 0;
    arg0->unk21C = arg1;
}

void func_15055B64(struct127 *arg0) {
    arg0->unk40 = (s16)(arg0->unk7A + 16384) * 0.005493164f;
    arg0->unkF8 |= 0x1000000;

    if (D_800BE9A0 < arg0->unk21C) {
        arg0->unk21C -= D_800BE9E4;
    } else {
        arg0->unk21C = 0;
        if (arg0->unk1D4 == 0) {
            func_15060F28(arg0, 1);
        }
    }
}

void func_15055BF8(struct127 *arg0) {
    arg0->unk40 = (s16)(arg0->unk7A + 16384) * 0.005493164f;
    arg0->unkF8 |= 0x1000000;
    arg0->y_position -= D_800BE9A4;

    if (arg0->y_position < (arg0->unk180 - 100.0f)) {
        func_15060F28(arg0, 0);
    }
}

void func_15055C88(struct127 *arg0) {
    s32 sp2C = 2099172; // 0x2007E4;
    if (((arg0->unk9C & 0x1000) == 0) && func_1506E46C(arg0, &sp2C, 1)) {
        func_15060A30(sp2C, arg0);
    }
    arg0->unk31C->unk36 = 100;
    func_1506160C(arg0, 2, 0, 6, 0);
    if (0) {};
    arg0->disable_run = 200;
    arg0->unk83 = 200;
    arg0->unk1CC = D_80099418;
    arg0->interaction_state = 41;
    arg0->gravity = 0.0f;
    arg0->y_velocity = 0.0f;
    arg0->xz_velocity = 0.0f;
    func_1507CD64(arg0, 9);
}

void func_15055D48(struct127 *arg0) {
    f32 temp_f0;

    arg0->unk31C->unk36 += D_800BE9A0;
    if (arg0->unk31C->unk36 >= 0x8D) {
        D_800D18A0 |= (1 << (((s32)arg0 - (s32)D_800CC2D0) / (s32)sizeof(struct127)));
        if (D_800D18A0 != 0) {
            arg0->immune = 0xFF;
            arg0->stunned = 0xFF;
            arg0->disable_run = 0xFF;
            arg0->unkF8 |= 0x200;
            arg0->unkE4 = 0;
            arg0->unkE6 = 0;
            arg0->unk7 = 0;
            arg0->health = 0;
            arg0->interaction_state = 5;
            arg0->xz_velocity = 0.0f;
            arg0->y_velocity = 0.0f;
            arg0->gravity = 0.0f;
            return;
        }
        func_1506D538();
    }
    temp_f0 = D_8009941C;
    arg0->health = 0;
    arg0->xz_scale *= temp_f0;
    arg0->y_scale *= temp_f0;
    arg0->xz_velocity *= temp_f0;
}
