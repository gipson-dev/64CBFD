#include <ultra64.h>

#include "functions.h"
/* This owner reads the active record table through a pointer. */
#define D_800D3098 D_800D3098_legacy_array
#include "variables.h"
#undef D_800D3098

/* Generated placeholder declarations. */
void func_1504A730(void);
f32 func_1504B0FC(struct127 *, f32);
void func_1504C0E8(struct127 *, s32, f32);
void func_1504CB98(struct127 *actor);
void func_150511E8(struct127 *actor);
void func_1510F820(void *, void *, f32 *, f32 *, f32 *, f32 *, f32 *);
void func_15051558(struct127 *actor, f32 x, f32 z, u16 angle);
void func_15052260(struct127 *actor);
void func_15052590(struct127 *);
void func_15052760(struct127 *, s16);
void func_150528C8(struct127 *);
void func_15053750(struct127 *);
void func_150538CC(struct127 *actor);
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
void func_15056B08(struct127 *);
void func_150585F0(struct127 *, f32);
void func_150597FC(struct127 *);
void func_150562FC(struct127 *);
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

    if (D_800C35EA != 1) {
        slot = 0;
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
void func_1507CD64(struct127 *, s32);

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
                if (!func_15064B94(actor, speed, speed, special, inputSpeed)) {
                    goto selectMovement;
                }
                return;
            }

selectMovement:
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
typedef struct { u16 buttons; s8 stickX; s8 stickY; u16 tail; } Input77AD0;
extern u16 D_8009917C[];
extern u8 D_800B85A4[];
void func_1502178C(void *expectedActor, s32 group, s32 index);
void func_1502EA0C(u8 *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5);
void func_1502EA50(u8 *arg0);
s32 func_15044380(f32 x, f32 y, f32 z, void *actor, s32 mode, s32 secondPass);
void func_1504BA38(struct127 *arg0);
void func_1504BB88(struct127 *arg0);
void func_1504BC38(struct127 *arg0);
void func_1504BE2C(struct127 *actor, u16 *inputValue, f32 *magnitude, s8 *outputByte);
void func_1504C9E4(struct127 *arg0, s8 arg1, u8 arg2);
void func_1504CA60(struct127 *arg0);
void func_1505250C(struct127 *arg0, s32 arg1);
void func_15056B08(struct127 *actor);
void func_150585F0(struct127 *arg0, f32 unused_argument);
void func_15059C84(struct127 *actor);
void func_1505A3A8(f32 target_speed, void *actor_pointer, f32 acceleration, f32 deceleration, u8 magnitude);
void func_1505A770(struct127 *actor);
void func_1505A9AC(struct127 *actor, f32 floorY);
s32 func_1505D024(struct127 *arg0, s32 arg1, u16 arg2, s32 arg3);
void func_1505F298(struct127 *actor, OSContPad *pad);
void func_1506045C(struct127 *actor, u32 buttons, u32 flags, f32 height, s32 secondary);
void func_15060A30(s32 arg0, struct127 *arg1);
void func_15063168(struct127 *object);
s32 func_1506E46C(s32 actorWord, s32 commandWord, s32 mode);
void func_1507FEA0(u8 *actor);
void func_15087E54(s32 recordIndex, u8 *actor);
void func_1510E8BC(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, f32 arg6, f32 arg7, f32 arg8, f32 arg9, u16 arg10, s32 arg11, f32 arg12, f32 arg13, s32 arg14);
void func_15055E50(struct127 *, s32);
u8 func_150599C8(struct127 *, u8, u16);
s32 func_1505C7D8(struct127 *, s32);
void func_1505D6F0(struct127 *, s32);
s32 func_150A3FC4(f32, f32, void *, s16 *, f32 *);
void func_150D5A6C(struct127 *, u8, s32);
void func_150D7790(struct127 *, s32);
void func_15121490(struct127 *, Input77AD0 *);
s32 func_151279A0(struct127 *, Input77AD0 *);
void func_151AE264(struct127 *);
typedef struct {
    s16 x, y, z, radius, heightOffset, halfDepth;
    f32 angle0, parameter10;
    u8 remaining[0x20];
} Record77AD0;
typedef char CheckRecordStride77AD0[(sizeof(Record77AD0) == 0x34) ? 1 : -1];
extern Record77AD0 *D_800D3098;

#define currentInput ((Input77AD0 *)D_800CC284)
extern f32 D_80099204;
extern f32 D_80099208;
extern f32 D_8009920C;
extern f32 D_80099210;
extern f32 D_80099214;
extern f32 D_80099218;
extern f32 D_8009921C;
extern f32 D_80099220;
extern f32 D_80099224;
extern f32 D_80099228;
extern f32 D_8009922C;
extern f32 D_80099230;
extern f32 D_80099234;
extern f32 D_80099238;
extern f32 D_8009923C;
extern f32 D_80099240;
extern f32 D_80099244;
extern f32 D_80099248;
extern f32 D_8009924C;
extern f32 D_80099250;
extern f32 D_80099254;
extern f32 D_80099258;
extern f32 D_8009925C;
extern f32 D_80099260;
extern f32 D_80099264;
extern f32 D_80099268;
extern f32 D_8009926C;
extern f32 D_80099270;
extern f32 D_80099274;
extern f32 D_80099278;
extern f32 D_8009927C;
extern f32 D_80099280;
extern f32 D_80099284;
extern f32 D_80099288;
extern f32 D_8009928C;
extern f32 D_80099290;
extern f32 D_80099294;
extern f32 D_80099298;
extern f32 D_8009929C;
extern f32 D_800992A0;
extern f32 D_800992A4;
extern f32 D_800992A8;
extern f32 D_800992AC;
extern f32 D_800992B0;
extern f32 D_800992B4;
extern f32 D_800992B8;
extern f32 D_800992BC;
extern f32 D_800992C0;
extern f32 D_800992C4;
extern f32 D_800992C8;
extern f32 D_800992CC;
extern f32 D_800992D0;
extern f32 D_800992D4;
extern u8 D_800BEA0C;
extern f32 D_800CBD90;
extern f32 D_800CBD94;
extern f32 D_800CBD98;
extern s8 D_800CBDD3;
extern s8 D_800CBDD4;
extern f32 D_800CBDF4;
extern f32 D_800CBDF8;
extern f32 D_800CBDFC;
extern u8 D_800CC26C;
extern f32 D_800CC270;
extern f32 D_800CC274;
extern f32 D_800CC278;
extern u16 D_800CC27E;
extern s32 D_800CC28C;
extern s32 D_800CC290;
extern u8 D_800CC2B1;
/* State 1 consumes the current controller or recorded input, updates movement,
 * then applies collision, water and fall responses before restoring the pad. */
void func_1504CB98(struct127 *actor) {
    /* IDO assigns stack offsets before eliminating unused locals. Keep
     * the spill slots so the command passed to func_1506E46C stays at sp+0x80. */
    u16 initialHeading;
    u16 inputHeading;
#ifdef __sgi
    u16 reserved_sp1BA;
#endif
    u8 turnStep;
    f32 inputMagnitude;
    f32 *temp_a3;
    f32 temp_f0_17;
    f32 sp1A8;
    f32 temp_f0_18;
#ifdef __sgi
    f32 reservedSpeed;
#endif
    f32 temp_f0_2;
    s32 requestedClip;
    s8 stickAdjustment;
    f32 startX;
    f32 startZ;
    s32 savedButtons;
    Input77AD0 savedInput;
    s32 restoreInput;
    f32 sp178;
    s32 activeCommand;
    f32 temp_f12_4;
    f32 temp_f12_5;
    f32 temp_f14;
    f32 temp_f2_8;
    f32 temp_f2_9;
    f32 var_f0;
#ifdef __sgi
    u32 reserved_sp158;
#endif
    f32 var_f0_4;
    f32 var_f0_8;
    f32 var_f12;
    f32 var_f14;
    f32 var_f16_3;
#ifdef __sgi
    s32 reservedInputFlags;
#endif
    s32 temp_t0_5;
    s32 temp_t6_2;
    s32 temp_t7;
    s32 var_a1;
    s32 var_a2_2;
    s32 var_v0_8;
    struct127 *targetActor;
    s32 var_v0_9;
    struct108 *temp_v0_14;
    f32 sp118;
    f32 sp114;
    f32 sp110;
    f32 targetX;
    f32 targetZ;
    f32 targetY;
#ifdef __sgi
    s32 reserved_sp100;
#endif
#ifdef __sgi
    f32 reserved_spFC;
#endif
#ifdef __sgi
    s16 reserved_spF6;
#endif
    struct126 *temp_t0;
    struct126 *temp_t0_34;
    struct126 *temp_t0_35;
    struct126 *temp_t0_36;
    struct126 *temp_t0_37;
    struct126 *temp_t0_38;
    struct127 *temp_v0_21;
    f32 spD8;
    f32 spD4;
    f32 spD0;
    f32 spCC;
#ifdef __sgi
    u8 reserved_spCB;
#endif
    f32 spC4;
    f32 spC0;
    f32 surfaceHeight;
    f32 surfaceMargin;
    s16 var_v0_2;
    s8 temp_v1_2;
    struct127 *temp_v0_33;
    u16 temp_t3;
    u16 temp_t5;

    u16 temp_t5_4;

    u16 temp_t8;
    u16 temp_v0_3;
    u16 temp_v0_40;
    u16 temp_v0_41;
    u16 temp_v0_46;
    u32 var_v1;

    u8 temp_a2_4;
    u8 temp_t3_2;

    u8 temp_v0;
    u8 temp_v0_18;
    u8 temp_v0_42;
    u8 temp_v0_43;
    u8 temp_v0_44;
    u8 temp_v0_45;

    u8 temp_v0_5;
    u8 temp_v1_10;
    u8 temp_v1_9;
    s16 sp92;
    f32 sp88;
#ifdef __sgi
    f32 reserved_sp84;
#endif
    s32 actionCommand;
    f32 *sp60;
#ifdef __sgi
    s32 reserved_sp58;
#endif
    Record77AD0 *contactRecord;
#ifndef __sgi
    /* State 0x1B skips the stick heading. Retail may reuse the value at
     * sp+0x1BC. Give native builds a deterministic heading when it is unset. */
    inputHeading = 0;
#endif
    inputMagnitude = 0.0f;
    requestedClip = 0;
    stickAdjustment = 0;
    D_800CC28C = (s32) D_800BE710[D_800C3E78];
    D_800CC290 = (s32) currentInput->buttons;
    D_800CC2B1 = 0;
    D_800CC2B2 = 0;
    D_800CC2B4 = 4.0f;
    restoreInput = 0;
    initialHeading = actor->unk76;
    savedInput = *currentInput;
    D_800CC2BC = 1;
    (*(u8 *)((u8 *)actor->unk31C + 0x1B3)) = 0U;
    temp_t0 = actor->unk31C;
    if (temp_t0->unk84 != 0) {
        if (actor->stunned == 0) {
            func_15056B08(actor);
        }
        savedInput = *currentInput;
        currentInput->stickX = *((s8 *)actor->unk31C + 0x85);
        currentInput->stickY = *((s8 *)actor->unk31C + 0x86);
        currentInput->buttons = *(u16 *)((u8 *)actor->unk31C + 0x8A);
        D_800CC288 = (s32) actor->unk31C->unk8C;
        savedButtons = (s32) (u16) actor->unk31C->unk8A;
        if (actor->camera == NULL) {
            func_151279A0(actor, currentInput);
            func_15121490(actor, currentInput);
        }
        func_1504C854(actor);
    } else {
        temp_t0->unk8A = (s16) currentInput->buttons;
        D_800CC288 = (s32) D_800BE710[D_800C3E78];
        savedButtons = (s32) (u16) actor->unk31C->unk8A;
    }
    if ((D_80082FA0 >= (s32) D_800C3E78) && ((&D_800DDE3C)[(s32) D_800C3E78] != 0) && ((&D_800DDDC8)[(s32) D_800C3E78] > 0.75f) && (D_800E0B94 != 2)) {
        currentInput->stickX = 0;
        currentInput->stickY = 0;
        currentInput->buttons = 0;
        D_800CC288 = 0;
        restoreInput = 1;
        D_800CC2BC |= 2;
    }
    if ((actor->stunned != 0) && (actor->health != 0) && (((temp_v0 = (u8) actor->unk31C->unk26, ((temp_v0 & 1) != 0)) && (D_800CC288 & 0x8000)) || ((temp_v0 & 2) && (func_1505A5CC((struct49 *) currentInput) > 15.0f)))) {
        actor->unk10C = 0;
        actor->unk105 = 3;
        func_150585F0(actor, 0.05f);
    }
    if (D_800BE616 != 0) {
        if ((s32) D_800BE9A0 < (s32) (*(u8 *)((u8 *)actor->unk31C + 0x1B1))) {
            (*(u8 *)((u8 *)actor->unk31C + 0x1B1)) = (u8) ((*(u8 *)((u8 *)actor->unk31C + 0x1B1)) - D_800BE9A0);
            if ((*(u8 *)((u8 *)actor + 0xA4)) != 4) {
                func_1502EA0C((u8 *) actor, 0xFF, 0xFF, 0xFF, 0xBF, 4);
            }
        } else if ((*(u8 *)((u8 *)actor + 0xA4)) == 4) {
            (*(u8 *)((u8 *)actor->unk31C + 0x1B1)) = 0U;
            func_1502EA50((u8 *) actor);
        }
        if (((D_800BE9F0 == 0x2D) || (D_800BE9F0 == 0x30) || (D_800BE9F0 == 0x34) || (D_800BE9F0 == 0x1A) || (D_800BE9F0 == 0x3F)) && (D_800CC288 & 4) && !(D_800CC288 & 0xC000) && ((s32) actor->unk28 == 0) && (actor->y_velocity < 0.0f) && (actor->disable_run == 0) && (actor->unk13C == 0) && (actor->unk31C->unk19B == 0) && (actor->unk31C->unk78 == 0) && ((actor->unk31C->unk75 & ~0x80) != 3) && (actor->unk31C->grenade_count != 0)) {
            if ((actor->id == 0x3B) || (D_800BE9F0 == 0x1A) || (D_800BE9F0 == 0x3F)) {
                actor->unk31C->unk19B = 5;
            } else {
                actor->unk31C->unk19B = 1;
            }
        }
    }
    actor->unk31C->unk38 = (s32) currentInput->buttons;
    if (D_800C3638 != 0) {
        currentInput->stickX = 0;
        currentInput->stickY = 0;
        currentInput->buttons = 0;
        D_800CC288 = 0;
        D_800CC2BC |= 4;
    }
    func_1507FEA0((u8 *) actor);
    func_1504BB88(actor);
    func_1504BA38(actor);
    if ((actor->unk228 != 0) || (actor->unk2F8 & 0x10)) {
        currentInput->stickX = 0;
        currentInput->stickY = 0;
        currentInput->buttons = 0;
        D_800CC288 = 0;
        restoreInput = 1;
        D_800CC2BC |= 8;
    }
    if (actor->health == 0) {
        actor->disable_run = 0x14;
        if ((actor->stunned == 0) && (actor->unk31C->unk120 == 0)) {
            temp_t7 = actor->unk184 & 0x1F;
            if (temp_t7 == 0xE) {
                func_1507CD64(actor, 0xD);
            } else if (temp_t7 == 0x13) {
                func_1507CD64(actor, 0xD);
            } else {
                func_1507CD64(actor, 0);
            }
        }
    }
    temp_t0 = actor->unk31C;
    if (temp_t0->unk78 != 0x1B) {
        if (((temp_t0->unk198 == 0) || (temp_t0->unk78 == 3)) && (temp_t0->unk78 != 0x12) && (temp_t0->unk78 != 2) && (temp_t0->unk78 != 0x13) && (temp_t0->unk78 != 0xA) && (temp_t0->unk78 != 0x34)) {
            activeCommand = (s32) temp_t0->unk78;
            D_800CC2BC |= 0x10;
            inputHeading = func_1505A630((f32) currentInput->stickX, (f32) currentInput->stickY, 0);
            inputMagnitude = func_1505A5CC((struct49 *) currentInput);
            temp_v0 = actor->unk31C->unk4E;
            if (temp_v0 == 2) {
                var_f0 = (f32) currentInput->stickY * D_80099204;
                var_v0_2 = currentInput->stickX * D_800CC264;
                if (var_f0 > 45.0f) {
                    var_f0 = 45.0f;
                }
                if (var_f0 < -35.0f) {
                    var_f0 = -35.0f;
                }
                temp_v1_2 = (s8) actor->unk31C->pad4F[1];
                if (temp_v1_2 > 0) {
                    actor->unk31C->pad4F[1] = temp_v1_2 - D_800BE9A0;
                    var_v0_2 = (s16) (var_v0_2 / 3);
                    actor->disable_jump = 6;
                    var_f0 -= 60.0f;
                } else if ((actor->unk28 > 100.0f) || (actor->unk83 != 0)) {
                    var_v0_2 = (s16) (var_v0_2 / 2);
                }
                inputMagnitude = 135.0f + var_f0;
                actor->unk239 = 0x29;
                if (actor->unk31C->unk84 == 0) {
                    if (actor->disable_run == 0) {
                        actor->unk76 -= var_v0_2 / 9;
                    } else {
                        inputMagnitude = 0.0f;
                    }
                    func_15087E54((s32) D_800C3E78, (u8 *) actor);
                    inputHeading = actor->unk76 - D_800CC280;
                }
                temp_v0 = actor->unk31C->unk4E;
            }
            if (temp_v0 == 0x81) {
                temp_t7 = 0x6000;
                var_v0_2 = (s16) (currentInput->stickX * D_800CC264);
                actor->unk76 -= (s16)var_v0_2 / 8;
                if (D_800BE9F0 == 6) {
                    inputMagnitude = 42.0f;
                    temp_t7 = func_1505A630(D_80099208 - actor->x_position, actor->z_position - -160.0f, 0) & 0xFFFF;
                    var_a1 = 0xF000;
                    var_a2_2 = 0x8000;
                } else {
                    var_a1 = 0xB000;
                    var_a2_2 = 0x2000;
                    inputMagnitude = 65.0f;
                }
                temp_t0_5 = (actor->unk76 - temp_t7) & 0xFFFF;
                if (var_a1 < temp_t0_5) {
                    actor->unk76 = temp_t7 + var_a1;
                }
                if (temp_t0_5 < var_a2_2) {
                    actor->unk76 = temp_t7 + var_a2_2;
                }
                inputHeading = actor->unk76 - D_800CC280;
                temp_v0_3 = actor->unk76;
                actor->unk78 = temp_v0_3;
                actor->unk7A = temp_v0_3;
            }
            if (actor->unk31C->pad196[1] != 0) {
                inputMagnitude = D_8009920C;
                temp_t7 = (s32) ((*(f32 *)((u8 *)actor->unk31C + 0x16C)) * D_80099210);
                actor->unk7A = (u16) temp_t7;
                inputHeading = temp_t7 - D_800CC280;
                if (actor->unk31C->unk84 != 0) {
                    actor->unk76 = actor->unk7A;
                }
                var_f0 = (*(f32 *)((u8 *)actor->unk31C + 0x170));
                if (var_f0 > 180.0f) {
                    var_f0 -= 360.0f;
                }
                stickAdjustment = (s8) (s32) (var_f0 * D_80099214);
                if ((D_800BE616 != 0) && ((temp_v0 = actor->id, (temp_v0 == 0x3B)) || (temp_v0 == 0x80)) && ((activeCommand == 0x18) || (activeCommand == 0x41) || (activeCommand == 0x23) || (activeCommand == 0x24)) && (currentInput->buttons & 0x2000) && ((temp_t0 = actor->unk31C, temp_v0_5 = temp_t0->pad98[0x71], (temp_v0_5 == 3)) || (temp_v0_5 == 2))) {
                    var_v1 = 0;
                    if ((s32) temp_t0->pad98[0x17] < 0x3C) {
                        var_v1 = 0x30;
                    }
                    if (func_10010894(actor) == 0) {
                        if (var_v1 >= (u32) (func_150ADA20() & 0x5F)) {
                            if (actor->id == 0x80) {
                                if ((activeCommand == 0x23) && !(func_150ADA20() & 7)) {
                                    func_15060A30(0x586, actor);
                                } else {
                                    var_v1 = activeCommand == 0x23 ? 4 : 5;
                                    func_15060A30(func_1000F568(0x574, var_v1), actor);
                                }
                            } else if ((currentInput->buttons & 8) && !(func_150ADA20() & 1)) {
                                func_15060A30(0x532, actor);
                            } else {
                                temp_t0 = actor->unk31C;
                                if ((temp_t0->pad98[0x71] == 3) && (temp_t0->pad98[0x70] == 0xA) && !(func_150ADA20() & 3)) {
                                    func_15060A30(0x533, actor);
                                } else {
                                    func_15060A30((func_150ADA20() & 3) + 0x534, actor);
                                }
                            }
                        }
                    }
                    actor->unk31C->pad98[0x17] = 0x78;
                }
                temp_t0 = actor->unk31C;
                temp_v0 = temp_t0->pad98[0x17];
                if (temp_v0 != 0) {
                    if (D_800BE9E4 < (s32) temp_v0) {
                        temp_t0->pad98[0x17] = temp_v0 - D_800BE9E4;
                    } else {
                        temp_t0->pad98[0x17] = 0;
                    }
                }
            } else {
                actor->unk31C->pad98[0x17] = 0;
            }
            var_v0_2 = (*(s16 *)((u8 *)actor->unk31C + 0x48));
            if (var_v0_2 > 0) {
                (*(s16 *)((u8 *)actor->unk31C + 0x48)) = (s16) (var_v0_2 - D_800CC264);
                inputHeading = actor->unk76 - D_800CC280;
            }
            var_v0_2 = (*(s16 *)((u8 *)actor->unk31C + 0x46));
            if (var_v0_2 > 0) {
                (*(s16 *)((u8 *)actor->unk31C + 0x46)) = (s16) (var_v0_2 - D_800CC264);
                if (D_800CC288 & 0xC000) {
                    if (actor->unk28 == 0.0f) {
                        D_800D1580 = -0xFCFE90;
                        actor->y_velocity = 10.0f;
                        actor->gravity = 5.0f;
                        actor->xz_velocity *= D_80099218;
                    }
                    temp_t0 = actor->unk31C;
                    (*(s16 *)((u8 *)temp_t0 + 0x46)) = (s16) ((*(s16 *)((u8 *)temp_t0 + 0x46)) - 0x190);
                }
                if (actor->disable_run == 0) {
                    var_f12 = (f32) ((D_800CC250 * 0xC) & 0xFF) * D_8009921C;
                    if (inputMagnitude < 5.0f) {
                        inputHeading = actor->unk76 - D_800CC280;
                    }
                    inputMagnitude = 28.0f;
                    actor->unk31C->pad3C[0] = 4;
                    var_f0 = func_150AD78C(var_f12) * 10240.0f;
                    actor->unk31C->padA[1] += 0x10;
                    actor->unk31C->unk10 = (s16) (s32) var_f0;
                }
            }
            temp_v0_3 = actor->unk84.uh;
            if ((temp_v0_3 == 0xBF) || (temp_v0_3 == 0xC1)) {
                stickAdjustment = (s8) ((s8) currentInput->stickY / 2);
            }
            temp_t0 = actor->unk31C;
            if (temp_t0->unk78 == 0x38) {
                stickAdjustment -= (s32) (u16) temp_t0->unk1A2 >> 8;
            }
        } else {
            inputHeading = 0;
            inputMagnitude = 0.0f;
            D_800CC2BC |= 0x20;
            temp_v0 = actor->unk31C->unk78;
            if ((temp_v0 == 2) || (temp_v0 == 0x12) || (temp_v0 == 0x13) || (temp_v0 == 0x10) || (temp_v0 == 0xA) || (temp_v0 == 0x34) || ((currentInput->buttons & 0x10) && (temp_v0 == 0x16)) || (temp_v0 == 9) || (temp_v0 == 0x38) || (temp_v0 == 0x39) || (temp_v0 == 0x37) || (temp_v0 == 0x3B) || (temp_v0 == 0x15) || (temp_v0 == 0x26) || (temp_v0 == 0x3A)) {
                if ((temp_v0 == 0x10) || (temp_v0 == 0x14) || (temp_v0 == 0x3F)) {
                    stickAdjustment = (s8) ((s8) currentInput->stickY / 2);
                    temp_v0 = actor->unk31C->unk78;
                }
                if ((temp_v0 == 0xC) || (temp_v0 == 0x16) || (temp_v0 == 0x15) || (temp_v0 == 0x38) || (temp_v0 == 0x39) || (temp_v0 == 0x37) || (temp_v0 == 0x3B) || (temp_v0 == 0x12) || (temp_v0 == 9)) {
                    var_f0 = (*(f32 *)((u8 *)actor->unk31C + 0x170));
                    if (var_f0 > 180.0f) {
                        var_f0 -= 360.0f;
                    }
                    stickAdjustment = (s8) (s32) (var_f0 * D_80099220);
                    temp_t0 = actor->unk31C;
                    temp_v0 = temp_t0->unk78;
                    if (temp_v0 == 0x38) {
                        stickAdjustment -= (s32) (u16) temp_t0->unk1A2 >> 8;
                        temp_v0 = actor->unk31C->unk78;
                    }
                }
                if ((temp_v0 != 9) && (temp_v0 != 0x38) && (temp_v0 != 0x39) && (temp_v0 != 0x37) && (temp_v0 != 0x3B) && (temp_v0 != 0x15) && (temp_v0 != 0x26) && (temp_v0 != 0x3A)) {
                    temp_t7 = (s32) (((*(f32 *)((u8 *)actor->unk31C + 0x16C)) + 90.0f) * D_80099224);
                    actor->unk7A = (u16) temp_t7;
                    actor->unk76 = (u16) temp_t7;
                    goto applyMovement;
                }
            } else if ((temp_v0 != 0x14) && (temp_v0 != 0x3F)) {
                D_800CC2BC |= 0x100;
                currentInput->buttons &= 0xDFFF;
                D_800CC288 &= ~0x2000;
applyMovement:
                temp_v0 = actor->unk31C->unk78;
            }
            if (temp_v0 != 9) {
                D_800CC2BC |= 0x200;
                currentInput->buttons &= 0x7FFF;
                D_800CC288 &= 0xFFFF7FFF;
            }
        }
    }
    temp_t0 = actor->unk31C;
    if (!(temp_t0->unk4E & 0xF) && (actor->health != 0) && (actor->stunned == 0) && (actor->unk28 == 0.0f) && ((D_800BE616 != 0) || ((temp_v0 = temp_t0->unk78, (temp_v0 == 9)) && (temp_t0->matrix_physics == 0)) || (temp_v0 == 0x16) || (temp_v0 == 0x3B)) && ((temp_v0_5 = temp_t0->unk11A, (temp_v0_5 == 2)) || (temp_v0_5 == 0))) {
        temp_v0 = temp_t0->unk78;
        if ((temp_v0 != 0) && ((temp_t0->pad196[1] == 0) || (temp_v0 == 0x16)) && (temp_t0->unk19B == 0)) {
            temp_t7 = 0xF;
        } else {
            temp_t7 = 3;
        }
        temp_t7 &= currentInput->buttons;
        if (temp_t7 != 0) {
            if ((temp_t0->pad196[1] == 0) && (temp_t0->unk198 == 0)) {
                temp_v1_2 = currentInput->stickY;
                if (temp_v1_2 >= 6) {
                    temp_t7 |= 8;
                } else if (temp_v1_2 < -5) {
                    temp_t7 |= 4;
                }
            }
            temp_v0_3 = D_8009917C[(s16)temp_t7];
            actor->unk31C->unk52 = 2;
            if (temp_v0_3 != 0xFFFF) {
                temp_v0 = actor->unkAA;
                if ((temp_v0 == 0) || ((s32) temp_v0 >= 0x42)) {
                    actor->unkAA = 0x41;
                }
                if (actor->xz_velocity > 12.0f) {
                    actor->unk31C->pad3C[0] = 4;
                }
                if (actor->unk7A != actor->unk76) {
                    actor->unk31C->pad3C[0] = 0;
                }
                temp_t5 = actor->unk7A - ((s32) (currentInput->stickX * D_800CC264) >> 4);
                actor->unk7A = temp_t5;
                temp_t8 = (((temp_t5 & 0xFFFF) + temp_v0_3) - actor->unk31C->unk12) - D_800CC280;
                inputHeading = temp_t8;
                inputMagnitude = 34.0f;
                if (actor->unk31C->pad196[1] != 0) {
                    actor->unk76 = temp_t8 + D_800CC280;
                }
                (*(u8 *)((u8 *)actor->unk31C + 0x1B3)) = 1;
            } else {
                actor->xz_velocity = 0.0f;
            }
        } else if (actor->unk31C->unk52 != 0) {
            actor->unk76 = actor->unk7A;
            if (actor->unk31C->pad196[1] != 0) {
                actor->xz_velocity = 0.0f;
            }
        }
    }
    if ((s8) actor->unk31C->pad20[3] > 0) {
        actor->disable_run = 0;
        actor->unk83 = 0;
        inputMagnitude = 18.0f;
        inputHeading = actor->unk76 - D_800CC280;
        currentInput->stickX = 0;
        currentInput->stickY = 0;
        currentInput->buttons = 0;
        D_800CC288 = 0;
        restoreInput = 1;
        temp_t0 = actor->unk31C;
        temp_t0->pad20[3] = (s8) temp_t0->pad20[3] - D_800BE9A0;
        D_800CC2BC |= 0x40;
    }
    if (actor->unk31C->unk6B != 0) {
        func_15052260(actor);
    }
    var_f0 = actor->unk118;
    var_f12 = var_f0 - actor->unk11C;
    if (fabsf(var_f12) > 30.0f) {
        var_f12 = 0.0f;
    }
    actor->unk11C = var_f0;
    if (actor->unk31C->unk84 == 0) {
        actor->unk31C->unk8A = currentInput->buttons;
        actor->unk31C->unk8C = (u16) D_800CC288;
    }
    if ((actor->unk84.uh == 0) && (actor->animation_speed == 0.0f)) {
        sp1A8 = var_f12;
        func_1505E650(actor, 0x24U, 1.0f, 1.0f, 0.0f, 0.0f, 0);
    }
    if (currentInput->stickY == 0) {
        actor->unk31C->pad53 = 0;
    }
    if (actor->unk137 == 0xFF) {
        actor->unk137 = 0;
    }
    turnStep = 0xC;
    temp_t0 = actor->unk31C;
    if (((s16) temp_t0->unk8 > 0) || (temp_t0->unk78 == 3)) {
        sp1A8 = var_f12;
        func_1504BE2C(actor, &inputHeading, &inputMagnitude, &stickAdjustment);
        var_f12 = sp1A8;
    }
    sp1A8 = var_f12;
    func_1504C9E4(actor, stickAdjustment, actor->unk31C->unk78);
    if (actor->stunned == 0) {
        temp_t0 = actor->unk31C;
        if (temp_t0->unk84 != 0) {
            inputHeading = actor->unk78;
            inputMagnitude = actor->unk44;
            temp_t0 = actor->unk31C;
        }
        if (inputMagnitude > 0.0f) {
            temp_t0->unk4C = inputHeading + D_800CC280;
            temp_t0 = actor->unk31C;
            if ((*(u16 *)((u8 *)temp_t0 + 0x32)) & 2) {
                temp_v0_3 = (*(u16 *)((u8 *)temp_t0 + 0x34));
                temp_t5 = temp_t0->unk4C;
                temp_t8 = temp_v0_3;
                temp_t7 = (u16)(temp_v0_3 - temp_t5);
                if (!((temp_t7 + 0x2000) & 0xC000)) {
                    temp_t0->unk4C = temp_v0_3;
                    temp_t0 = actor->unk31C;
                    temp_t8 = (*(u16 *)((u8 *)temp_t0 + 0x34));
                    temp_t5 = temp_t0->unk4C;
                    temp_t7 = temp_t8 - temp_t5;
                }
                if (!((temp_t7 + 0xA000) & 0xC000)) {
                    temp_t0->unk4C = temp_t8 + 0x8000;
                }
                inputHeading = actor->unk31C->unk4C - D_800CC280;
            }
        } else {
            temp_t0->unk4C = actor->unk7A;
        }
        if (actor->in_water != 0) {
            var_f0 = func_1504B0FC(actor, var_f12);
            inputHeading = actor->unk31C->unk4C;
            if ((s8) actor->unk31C->pad20[2] >= 0) {
                actor->unk31C->pad20[2] = (s8) actor->unk31C->pad20[2] - D_800BE9A0;
                if (((s8) actor->unk31C->pad20[2] >= 0x5B) && ((s8) actor->unk31C->pad20[2] < 0x64)) {
                    actor->unk31C->pad20[2] = 0;
                }
            }
            if (actor->unk31C->pad20[1] == 0) {
                inputMagnitude = var_f0;
                inputHeading = actor->unk76;
                if (!(currentInput->buttons & 0x4000)) {
                    temp_t0 = actor->unk31C;
                    if (((s8) temp_t0->pad20[2] <= 0) && (((actor->unk118 - 60.0f) - 30.0f) < actor->y_position)) {
                        temp_t0->pad20[1] = 1;
                        actor->disable_run = 0xC;
                    }
                }
            } else {
                if ((D_800CC288 & 0x4000) && (D_800BE616 == 0) && (D_800BE9F0 != 0x29)) {
                    temp_v0_14 = actor->camera;
                    if ((temp_v0_14 != NULL) && (temp_v0_14->unk2C != 0x100) && !(actor->unk31C->pad20[0] & 1)) {
                        actor->unk31C->pad20[1] = 0;
                        actor->unk31C->pad20[2] = 0x76;
                        if (((actor->unk118 - 60.0f) - 30.0f) < actor->y_position) {
                            actor->unkB8 = 20.0f;
                        }
                        func_15060A30(0x66F, actor);
                    }
                }
                actor->unk31C->pad3C[0] = 4;
                actor->unkAA = 0x28;
            }
        } else {
            inputHeading += D_800CC280;
        }
        D_800CC27E = inputHeading;
        temp_v0 = actor->unkAA;
        actor->unk44 = inputMagnitude;
        if (temp_v0 != 0) {
            inputMagnitude *= (f32)temp_v0 * D_80099228;
        }
        if ((s32) actor->unk13C >= 0x64) {
            inputMagnitude *= D_8009922C;
        }
        if ((actor->disable_run != 0) || ((s32) actor->unk81 >= 0x79)) {
            inputMagnitude = 0.0f;
        }
        func_1504BC38(actor);
        var_f0 = 4.0f;
        var_f14 = 0.0f;
        if ((actor->in_water != 0) && (actor->unk31C->pad20[1] == 0)) {
            if ((actor->stunned == 0) && (actor->unk84.uh != 0x262)) {
                var_f14 = (f32) ((s8) currentInput->stickX / 2);
            }
        } else {
            temp_t0 = actor->unk31C;
            temp_v0 = temp_t0->unk78;
            if ((temp_v0 == 2) || (temp_v0 == 0x13) || (temp_v0 == 0xA) || (temp_v0 == 0x34)) {
                if (temp_t0->unk198 != 0) {
                    temp_f0_2 = -(*(f32 *)((u8 *)temp_t0 + 0x170));
                    if ((temp_v0 == 2) || (temp_v0 == 0x13)) {
                        var_f0_4 = temp_f0_2 + 30.0f;
                    } else {
                        var_f0_4 = -temp_f0_2;
                    }
                    var_f14 = (f32) (s8) (s32) var_f0_4;
                } else {
                    var_f14 = (f32) ((s8) currentInput->stickY / 2);
                }
            } else {
                if (actor->disable_run != 0xFF) {
                    temp_f0_2 = actor->unk28;
                    var_v0_2 = inputHeading - initialHeading;
                    if ((temp_f0_2 < 20.0f) && (actor->xz_velocity < 1.5f)) {
                        var_f14 = actor->unk44 * D_80099230;
                    } else {
                        var_f14 = actor->unk44 * 1.75f;
                        var_f0_4 = fabsf((f32) var_v0_2 * 0.00390625f * 5.0f);
                        if (var_f0_4 > 50.0f) {
                            var_f0_4 = 50.0f;
                        }
                        if (var_f0_4 < var_f14) {
                            var_f14 = var_f0_4;
                        }
                        if (temp_f0_2 > 30.0f) {
                            var_f14 *= D_80099234;
                        }
                        if (var_v0_2 >= 0) {
                            var_f14 = 0.0f - var_f14;
                        }
                    }
                }
                if (((actor->unk13C != 0) && (*(D_800B85A4 + (D_800D154C->unk13C * 0x32C)) != 0x57)) || (temp_t0->unk198 != 0) || (currentInput->buttons & 0x2000)) {
                    var_f14 = 0.0f;
                }
            }
        }
        if (actor->unk31C->pad17[0] != 0) {
            if (actor->unk84.uh == 0x279) {
                if (actor->disable_run == 0) {
                    if (currentInput->buttons & 0x8000) {
                        actor->gravity = D_80099238;
                    } else {
                        temp_f0_2 = actor->y_velocity;
                        if (temp_f0_2 > 0.0f) {
                            actor->y_velocity = temp_f0_2 * D_8009923C;
                        }
                        actor->gravity = 2.5f;
                    }
                }
                if (actor->unk28 > 0.0f) {
                    temp_f0_2 = actor->unkC4;
                    actor->unkC4 = temp_f0_2 + (((actor->pad54 * 4.0f) - temp_f0_2) * D_80099240);
                    actor->unkB8 = actor->xz_velocity * 1.5f;
                }
                actor->unkAA = 0x3C;
                actor->unk80 = 1;
                actor->unk83 = 0xFF;
            }
            var_f14 *= D_80099244;
            var_f0 = 12.0f;
        }
        if ((actor->unk110 == 2) || (actor->unk84.uh == 0xCD)) {
            var_f14 = -var_f14;
        }
        temp_f0_2 = (var_f14 - actor->pad54) / (var_f0 / *D_800D1550);
        if ((actor->unk28 < 30.0f) || (actor->unk31C->pad17[0] != 0)) {
            if (((temp_f0_2 > 0.0f) && ((*(f32 *)((u8 *)actor->unk31C + 0x40)) < 0.0f)) || ((var_f0 = (*(f32 *)((u8 *)actor->unk31C + 0x40)), (temp_f0_2 < 0.0f)) && (var_f0 > 0.0f))) {
                temp_f0_2 = 0.0f;
            } else if (fabsf(temp_f0_2 - var_f0) > 2.0f) {
                if (var_f0 < temp_f0_2) {
                    temp_f0_2 = var_f0 + 2.0f;
                } else {
                    temp_f0_2 = var_f0 - 2.0f;
                }
            }
        }
        (*(f32 *)((u8 *)actor->unk31C + 0x40)) = temp_f0_2;
        if ((D_800BEAC0 == 0) && (D_800BEA0C == 0)) {
            actor->pad54 += temp_f0_2;
        }
        if (inputMagnitude != 0.0f) {
            temp_v0_3 = actor->unk76;
            if (temp_v0_3 != inputHeading) {
                var_f0 = actor->xz_velocity;
                if (var_f0 < 5.0f) {
                    temp_v1_2 = 0x19;
                } else {
                    temp_t7 = (s32) ((64.0f - var_f0) * 0.25f);
                    temp_v1_2 = (s8) temp_t7;
                    if ((s32) actor->unk31C->unk31 >= 3) {
                        temp_v1_2 = (s8) temp_t7 + 1;
                    } else if ((s32) actor->unk81 > 0) {
                        temp_v1_2 = (s8) (s32) ((51.0f - var_f0) / 13.0f);
                        if (actor->y_velocity < -10.0f) {
                            temp_v1_2 = 0;
                        }
                    }
                }
                temp_v0 = ((s32) (inputHeading - temp_v0_3) >> 8) & 0xFF;
                temp_v0_5 = temp_v0;
                if (temp_v0 >= 0x80) {
                    temp_v0_5 = -temp_v0 & 0xFF;
                }
                if (actor->unk102 != 0) {
                    temp_v1_2 = 5;
                } else if ((temp_v0_5 >= 0x51) && (actor->in_water == 0)) {
                    temp_t0 = actor->unk31C;
                    if (((*(s16 *)((u8 *)temp_t0 + 0x46)) <= 0) && ((s16) temp_t0->unk8 <= 0)) {
                        if ((temp_t0->unk4E & 0xF) == 1) {
                            if (var_f0 > 7.0f) {
                                temp_v1_2 = 0;
                                actor->xz_velocity = var_f0 - 3.5f;
                            } else {
                                temp_v1_2 = 6;
                            }
                        } else if (var_f0 < 7.0f) {
                            if (var_f0 > 3.0f) {
                                temp_v1_2 = 0xC;
                                actor->xz_velocity = 0.0f;
                                if ((s32) actor->unk83 >= 5) {
                                    temp_v0_18 = actor->unk31C->unk11A;
                                    if ((temp_v0_18 != 1) && (temp_v0_18 != 3)) {
                                        actor->unk83 = 4;
                                    }
                                }
                            }
                        } else {
                            inputMagnitude = 0.0f;
                            temp_v1_2 = 0;
                            if (actor->unkAE == 0) {
                                actor->xz_velocity -= 2.0f;
                            }
                        }
                    }
                }
                temp_v0_3 = actor->unk76;
                temp_t7 = (s32) (temp_v1_2 * D_800CC264) / 100;
                temp_v1_2 = (s8) temp_t7;
                if ((s32) actor->unk13C >= 0x64) {
                    temp_v1_2 = (s8) ((s32) ((s8) temp_t7 * 2) / 3);
                } else if (actor->unk110 != 0) {
                    temp_v1_2 = 2;
                }
                if (actor->in_water != 0) {
                    temp_v1_2 = (s8) (temp_v1_2 / 4);
                }
                temp_v0_18 = actor->unk31C->pad3C[0];
                if (temp_v0_18 != 0) {
                    temp_v1_2 = (s8) ((s32) (temp_v0_18 * D_800CC264) / 100);
                }
                if (temp_v0_5 < temp_v1_2) {
                    temp_v1_2 = temp_v0_5;
                }
                if (temp_v0 & 0x80) {
                    actor->unk76 = temp_v0_3 - (temp_v1_2 * 256);
                } else {
                    actor->unk76 = temp_v0_3 + (temp_v1_2 * 256);
                }
            }
        }
        actor->unk31C->pad3C[0] = 0;
        temp_v0 = actor->unk110;
        if (temp_v0 != 0) {
            turnStep = 0x10;
            if (temp_v0 & 1) {
                inputHeading = (*(u16 *)((u8 *)actor->unk31C + 0x3E));
            } else {
                inputHeading = (*(u16 *)((u8 *)actor->unk31C + 0x3E)) ^ 0x8000;
            }
        } else if ((inputMagnitude == 0.0f) || (actor->in_water != 0) || (actor->unk31C->pad17[0] != 0) || (actor->unk28 < 50.0f)) {
            inputHeading = actor->unk76;
        }
        temp_t7 = 0;
        if (actor->unk31C->matrix_physics != 0) {
            inputHeading = 0x4000;
            turnStep = 0x14;
        } else if ((actor->unk31C->pad17[0] != 0) && (actor->unk13C == 0)) {
            temp_v0_21 = func_15083E90(6);
            temp_t7 = 0;
            if (temp_v0_21 != NULL) {
                targetActor = temp_v0_21;
                temp_t7 = 0;
                if (func_1505A6F8(temp_v0_21, actor) < 600.0f) {
                    temp_t7 = 0;
                    inputHeading = func_1505A630(targetActor->x_position - actor->x_position, actor->z_position - targetActor->z_position, 0);
                } else {
                    actor->unk31C->pad3C[0] = 5;
                }
            }
        }
        if (actor->unk31C->unk52 == 0) {
            temp_t7 = func_150599C8(actor, turnStep, inputHeading) & 0xFF;
        }
        if ((temp_t7 >= 0x5B) && (actor->xz_velocity > 12.0f) && (actor->in_water == 0) && (actor->unk81 == 0)) {
            inputMagnitude = 0.0f;
        }
        if (actor->unk76 == actor->unk7A) {
            actor->unk80 = 0;
        }
        var_f0 = 0.0f;
        if ((actor->unk31C->unk4E & 0xF) == 1) {
            temp_v0_5 = actor->unk31C->matrix_physics;
            if (actor->unk31C->pad4F[0] != 0) {
                var_f0 = D_80099248;
            } else {
                var_f0 = D_8009924C;
                if (actor->unk31C->unk4E == 0x81) {
                    var_f0 = D_80099250;
                }
            }
            var_f14 = D_80099254;
        } else {
            var_f14 = 2.5f;
            if (actor->unk84.uh == 0x16) {
                var_f14 = D_80099258;
                if (currentInput->buttons & 0x2000) {
                    inputMagnitude = 0.0f;
                }
                temp_v0_5 = actor->unk31C->matrix_physics;
            } else if (actor->unk13C != 0) {
                temp_v0_5 = actor->unk31C->matrix_physics;
                if (actor->id == 0x13) {
                    var_f14 = 0.75f;
                }
                var_f0 = 0.75f;
            } else if (actor->unk110 != 0) {
                inputMagnitude = 0.0f;
                var_f14 = 2.0f;
                temp_v0_5 = actor->unk31C->matrix_physics;
            } else {
                temp_v0_5 = actor->unk31C->matrix_physics;
                if ((*(s16 *)((u8 *)actor->unk31C + 0x46)) > 0) {
                    var_f0 = 4.0f;
                } else {
                    var_f0 = 1.0f;
                }
            }
            if ((s16) actor->unk31C->unk8 > 0) {
                var_f0 = 1.0f;
                var_f14 = 2.0f;
            }
        }
        if (temp_v0_5 != 0) {
            var_f14 = 0.0f;
        }
        func_1505A3A8(inputMagnitude, actor, var_f0, var_f14, (u8) temp_t7);
        func_1505F298(actor, (OSContPad *) currentInput);
    } else {
        if (actor->in_water != 0) {
            func_1504B0FC(actor, var_f12);
        }
        if (actor->stunned != 0xFF) {
            func_1506045C(actor, (u32) currentInput->buttons, (u32) D_800CC288, actor->unk28, 0);
            temp_v0_3 = actor->unk84.uh;
            actor->pad54 = 0.0f;
            actor->disable_run = 0;
            actor->unk83 = 0;
            if (((temp_v0_3 == 0xF1) || (temp_v0_3 == 0xF6)) && (actor->unk28 == 0.0f)) {
                actor->y_velocity = 0.0f;
                actor->gravity = 0.0f;
                actor->unkF8 |= 0x01008000;
            }
            if (!(actor->unk10B & 1) && (actor->xz_velocity < 2.0f) && ((s32) actor->stunned < 0xD2) && (actor->unk28 < 10.0f) && (actor->y_velocity < 0.5f)) {
                actor->stunned = 1;
                actor->unk10C = 1;
                actor->unk105 = 3;
            }
            func_150585F0(actor, 0.1f);
            if (actor->unk10B & 0x40) {
                var_f0 = actor->y_position - D_800CC278;
                if (var_f0 < 400.0f) {
                    if (var_f0 < 10.0f) {
                        var_f0 = 10.0f;
                    }
                    actor->unk76 = actor->unk76 + ((s32) (D_800CC264 * 0x1400) / 100);
                    actor->xz_velocity = 3.0f;
                    actor->y_velocity = (var_f0 * D_8009925C) + 6.0f;
                    func_1505A184(actor->unk76, var_f0, 0.0f, &sp118, &sp114, &sp110);
                    *(f32 *)&actor->unk31C->unk28 = (sp118 + D_800CC270);
                    *(f32 *)&actor->unk31C->unk2C = (sp114 + D_800CC274);
                    actor->unk31C->unk30 = 2;
                } else {
                    actor->unk10B = actor->unk10B & 0xFFBF;
                    actor->xz_velocity = 30.0f;
                    actor->y_velocity = 90.0f;
                    actor->gravity = 4.0f;
                }
            }
            if (actor->unk10B & 0x80) {
                actor->unk228 = 0;
                actor->immune = 0x5A;
                if ((actor->unk28 == 0.0f) && (actor->y_velocity < 24.0f)) {
                    actor->unk10C = 0;
                    if (actor->unk10B & 0x20) {
                        (*(s16 *)((u8 *)actor->unk31C + 0x46)) = 0xFA0;
                    }
                }
                if (inputMagnitude > 5.0f) {
                    inputHeading += D_800CC280;
                    actor->unk80 = 1;
                    func_150599C8(actor, 6U, inputHeading);
                    func_1505A184(inputHeading, inputMagnitude, 0.0f, &targetX, &targetZ, &targetY);
                    /* Use the same interpolation weight for both axes. */
                    var_f14 = D_80099260;
                    var_f0 = actor->unk16C;
                    var_f12 = actor->unk170;
                    actor->unk16C = var_f0 + ((targetX - var_f0) * var_f14);
                    actor->unk170 = var_f12 + ((targetZ - var_f12) * var_f14);
                    actor->unk76 = actor->unk7A;
                }
            }
        }
    }
    if ((actor->unk31C->pad98[0] != 0) && (actor->stunned == 0)) {
        var_f0 = (f32) currentInput->stickY;
        temp_v1_2 = currentInput->stickX;
        actor->unk31C->unk31 = 0;
        actor->pad54 = 0.0f;
        actor->disable_run = 0xFF;
        temp_v0_14 = actor->camera;
        actor->y_velocity = 0.0f;
        actor->gravity = 0.0f;
        actor->unk81 = 1;
        actor->xz_velocity *= D_80099264;
        if ((temp_v0_14 != NULL) && (temp_v0_14->unk2C == 0x100)) {
            var_f0 = 0.0f;
            temp_v1_2 = 0;
        }
        var_f12 = var_f0;
        if ((var_f0 == 0.0f) || (var_f0 < -40.0f)) {
            var_f12 = 40.0f;
            temp_t7 = 0xA4;
            if (var_f0 < -40.0f) {
                var_f0 *= 2.0f;
            }
        } else {
            temp_t7 = 0x16A;
            if (var_f0 > 0.0f) {
                temp_t7 = 0x98;
            } else {
                var_f12 = -var_f0;
            }
        }
        temp_t0 = actor->unk31C;
        var_f14 = (D_80099268 / (*(f32 *)(*(u8 **)((u8 *)temp_t0 + 0x9C) + 0x2C)));
        (*(f32 *)((u8 *)temp_t0 + 0xA0)) = (f32) ((*(f32 *)((u8 *)temp_t0 + 0xA0)) + (var_f0 * var_f14 * *D_800D1550));
        var_f0 = (*(f32 *)((u8 *)actor->unk31C + 0xA0));
        if (var_f0 > 1.0f) {
            (*(f32 *)((u8 *)actor->unk31C + 0xA0)) = 1.0f;
        } else if (var_f0 < 0.0f) {
            func_151AE264(actor);
            actor->gravity = 5.0f;
        }
        actor->unk1CC = actor->y_position;
        actor->unk31C->unk54 = 8;
        temp_v0_3 = actor->unk76 + ((s32) (temp_v1_2 * D_800CC264) / 5);
        actor->unk78 = temp_v0_3;
        actor->unk7A = temp_v0_3;
        actor->unk76 = temp_v0_3;
        func_1505E650(actor, temp_t7, var_f12 * D_8009926C, 6.0f, 0.0f, 0.0f, 0);
    }
    /* The contact scan stores index + 1 in bits 0..6 and a separate flag
     * in bit 7. Zero clears the contact. Reload after movement callbacks. */
    temp_v0 = actor->unk31C->unk95;
#ifndef __sgi
    /* A flag without a one-based contact ID would index record -1. */
    if (temp_v0 == 0x80) temp_v0 = 0;
#endif
    if ((temp_v0 != 0) && (actor->stunned == 0)) {
        temp_v0_14 = actor->camera;
        if ((temp_v0_14 != NULL) && (temp_v0_14->unk2C != 0x100)) {
            contactRecord = &D_800D3098[(temp_v0 & 0x7F) - 1];
            var_f0 = (f32) currentInput->stickY;
            if ((actor->in_water != 0) && (actor->y_position < actor->unk118)) {
                actor->unk31C->pad96 = 8;
            }
            temp_v0 = actor->unk31C->pad96;
            if (temp_v0 != 0) {
                actor->unk31C->pad96 = temp_v0 - 1;
                var_f0 = 60.0f;
            }
            *(f32 *)&actor->unk31C->unk28 = (f32) contactRecord->x;
            *(f32 *)&actor->unk31C->unk2C = (f32) contactRecord->z;
            actor->unk31C->unk30 = 0xA;
            actor->unk31C->unk31 = 0;
            actor->xz_velocity = 0.0f;
            actor->pad54 = 0.0f;
            actor->disable_run = 0xFF;
            actor->gravity = 0.0f;
            actor->unk81 = 1;
            actor->unk80 = 1;
            actor->unk76 = (s32) (contactRecord->parameter10 * D_80099270) - 0x4000;
            actor->y_velocity = var_f0 * D_80099274;
            if (actor->unk31C->unk97 != 0) {
                actor->y_velocity = 0.0f;
            }
            actor->unk1CC = actor->y_position;
            actor->unk31C->unk54 = 8;
        }
    }
    if (actor->unk31C->unk6B == 0) {
        func_15059C84(actor);
        temp_t0 = actor->unk31C;
        temp_v1_2 = (s8) temp_t0->unk30;
        if (temp_v1_2 > 0) {
            temp_t0->unk30 = temp_v1_2 - D_800BE9A0;
            temp_t0 = actor->unk31C;
            var_f0 = actor->x_position;
            var_f12 = actor->z_position;
            actor->x_position = var_f0 + ((*(f32 *)&temp_t0->unk28 - var_f0) * D_80099278);
            actor->z_position = var_f12 + ((*(f32 *)&temp_t0->unk2C - var_f12) * D_8009927C);
        }
        func_1502178C(actor, 0, -1);
        func_1505A770(actor);
        func_1505D6F0(actor, (s32) D_800C3E78);
        if ((D_800CC26C != 0) && ((s16) actor->unk31C->unk8 <= 0) && (actor->unk13C == 0)) {
            temp_v0_21 = &D_800CC2D0[D_800CC26C];
            temp_v0_3 = func_1505A630(temp_v0_21->x_position - actor->x_position, actor->z_position - temp_v0_21->z_position, 0);
            if ((actor->unk28 == 0.0f) && (inputMagnitude > 15.0f) && (((D_800CC27E - temp_v0_3) - 0x4000) & 0x8000)) {
                spCC = D_80099280;
                temp_v0 = 1;
                temp_v0_21 = &D_800CC2D0[D_800CC26C];
                if (temp_v0_21->id == 0x61) {
                    if (actor->unk84.uh == 0x7A) {
                        temp_v0_3 = temp_v0_21->unk7A;
                        temp_t7 = ((actor->unk76 - temp_v0_3) + 0x2000) & 0xC000;
                        temp_t5 = temp_v0_3 + temp_t7;
                        if (temp_t7 & 0x4000) {
                            temp_v0_21->unk218 = NULL;
                            temp_v0_21->unk232 = 2;
                            temp_v0_21->unk76 = temp_t5;
                            actor->unk76 = temp_t5;
                            actor->unk31C->pad3C[0] = 1;
                            actor->pad54 *= D_80099284;
                        }
                    }
                } else {
                    var_f12 = D_80099288;
                    spC0 = 0.5f;
                    temp_f0_2 = fabsf(actor->y_position - temp_v0_21->y_position);
                    spD8 = temp_f0_2;
                    if (temp_f0_2 > 30.0f) {
                        spD8 = 30.0f;
                    }
                    spD8 = (2.0f * (f32) temp_v0_21->unkE4) - spD8;
                    actor->pad54 *= D_8009928C;
                    actor->xz_velocity = D_800CC2D0[D_800CC26C].unk44;
                    temp_v0_21 = &D_800CC2D0[D_800CC26C];
                    temp_f0_2 = temp_v0_21->unk44;
                    var_f0_4 = temp_v0_21->xz_velocity;
                    if (temp_f0_2 < var_f0_4) {
                        spD4 = var_f0_4;
                    } else {
                        spD4 = temp_f0_2;
                    }
                    actor->unk31C->pad3C[0] = (u8) (u32) ((32.0f - spD4) * 0.125f);
                    temp_v0_21 = &D_800CC2D0[D_800CC26C];
                    requestedClip = 0x18;
                    if (temp_v0_21->id == 0x34) {
                        if (temp_v0_21->unk251 != 1) {
                            temp_v0 = 0;
                        }
                        requestedClip = 0x23;
                        actor->unk31C->pad3C[0] = 2;
                        spCC = D_80099290;
                        if (actor->xz_velocity > 5.0f) {
                            spCC = D_80099294;
                        }
                        temp_v0_21 = (struct127 *)((u8 *)D_800CC2D0 + D_800CC26C * (s32)sizeof(struct127));
                    }
                    if ((requestedClip != actor->unk84.uh) && (D_800CC2D0[D_800CC26C].id != 0x17)) {
                        D_800D1580 = -0xF7FED5;
                        spC4 = var_f12;
                        func_1506E8D8();
                        temp_v0_21 = (struct127 *)((u8 *)D_800CC2D0 + D_800CC26C * (s32)sizeof(struct127));
                        spC0 = 0.5f;
                    }
                    var_v0_2 = (s16) temp_v0_21->unk224;
                    if (var_v0_2 != 0) {
                        var_f12 = (f32) var_v0_2 * D_80099298;
                    }
                    if (temp_v0 != 0) {
                        spC4 = var_f12;
                        func_1505A184(actor->unk76, spD8, 0.0f, &spD8, &spD4, &spD0);
                        var_f0 = actor->x_position;
                        var_f12 = spC4;
                        temp_f0_2 = actor->z_position;
                        temp_v0_33 = (struct127 *)((u8 *)D_800CC2D0 + D_800CC26C * (s32)sizeof(struct127));
                        actor->x_position = var_f0 + ((((temp_v0_33->x_position - spD8) + temp_v0_33->swimPitchDelta) - var_f0) * spCC);
                        temp_v0_33 = &D_800CC2D0[D_800CC26C];
                        actor->z_position = temp_f0_2 + ((((temp_v0_33->z_position - spD4) + temp_v0_33->unk148) - temp_f0_2) * spCC);
                        temp_v0_21 = &D_800CC2D0[D_800CC26C];
                        temp_v0_21->unk76 = actor->unk76;
                    }
                    temp_v0_21->unk87 = 1;
                    temp_v0 = temp_v0_21->id;
                    spD8 = actor->unk44 * var_f12;
                    if (temp_v0 == 0x25) {
                        spC0 = 1.0f;
                        spD8 = actor->unk44 * D_8009929C;
                        temp_t0 = actor->unk31C;
                        actor->xz_velocity += 2.0f;
                        temp_t0->pad3C[0] += 3;
                        temp_v0_21 = (struct127 *)((u8 *)D_800CC2D0 + D_800CC26C * (s32)sizeof(struct127));
                        temp_v0 = temp_v0_21->id;
                    }
                    if (temp_v0 == 0x34) {
                        actor->xz_velocity = temp_v0_21->xz_velocity;
                    } else {
                        var_f0 = temp_v0_21->xz_velocity;
                        var_f14 = spC0 * D_800BE9A4;
                        if (var_f0 < spD8) {
                            temp_v0_21->xz_velocity = var_f0 + var_f14;
                        }
                    }
                }
            }
        }
    }
    if ((D_800BE616 != 0) && (D_800CC268 != 0) && ((*(u8 *)((u8 *)actor->unk31C + 0x1AC)) != 0)) {
        func_15063168(actor);
    }
    actor->unk40 = (f32) (actor->unk7A + 0x4000) * 0.005493164f;
    func_1502178C(actor, 0, -1);
    /* The surface and fall checks use the position before movement. */
    startX = actor->x_position;
    startZ = actor->z_position;
    if (!(actor->unkF8 & 0x8000)) {
        func_15055E50(actor, (s32) actor->unk1E4);
        if (actor->unkF4 & 0x100000) {
            sp178 = D_800992A0;
        } else {
            sp178 = actor->old_y_position;
        }
        if ((D_800992A4 != actor->unk118) || (temp_a3 = &actor->unk18C, ((actor->unkF8 & 2) == 0)) || (sp60 = temp_a3, (func_150A3FC4(actor->x_position, actor->z_position, (void *) actor->pad188, (s16 *) temp_a3, &surfaceHeight) == 0))) {
            temp_a3 = &actor->unk18C;
            sp60 = temp_a3;
            func_1510E8BC((s32) &actor->pad188, (s32) temp_a3, (s32) &surfaceHeight, (s32) &actor->unk118, (s32) &actor->unk184, (s32) ((u8 *)actor + 0x1A2), actor->x_position, actor->y_position, actor->z_position, sp178, 0U, (s32) actor, D_800992A8, actor->y_position, actor->unkF8 & 0x04000000);
            var_f0 = (f32) (*(s16 *)((u8 *)actor + 0x120));
            if (actor->unk118 < var_f0) {
                actor->unk118 = var_f0;
            }
        }
        var_f0 = actor->y_position;
        if (var_f0 < surfaceHeight) {
            surfaceMargin = 30.0f;
        } else {
            surfaceMargin = 15.0f;
        }
        temp_t7 = actor->unkF8;
        if ((temp_t7 & 4) && (temp_t0 = actor->unk31C, (temp_t0->unk54 <= 0)) && (temp_t0->unk6B == 0) && (actor->unk137 == 0) && (actor->unk65 == 0) && ((temp_t0->unk84 == 0) || (actor->old_x_position != actor->x_position) || (actor->old_y_position != var_f0) || (actor->old_z_position != actor->z_position))) {
            if (temp_t7 & 0x08000000) {
                D_800CBDD3 = 1;
            }
            if (temp_t0->unk4E == 2) {
                D_800CBDD4 = 1;
            }
            func_15044380(actor->old_x_position, actor->old_y_position, actor->old_z_position, actor, 1, 1);
            D_800CBDD4 = 0;
            D_800CBDD3 = 0;
        } else {
            D_800CBDF4 = D_800CBDF8 = -32768.0f;
        }
        if ((startX != actor->x_position) || (startZ != actor->z_position)) {
            /* A successful surface query skips the fallback but still
             * updates the heading from the horizontal displacement. */
            var_f0 = D_800992AC;
            actor->unkF4 |= 0x10000;
            if ((var_f0 == actor->unk118) && (surfaceHeight == var_f0) && (actor->unkF8 & 2)) {
                if (func_150A3FC4(actor->x_position, actor->z_position, (void *) actor->pad188, (s16 *) sp60, &surfaceHeight) != 0) {
                    goto heading_update;
                }
                var_f0 = D_800992B0;
            }
            var_f12 = actor->y_position;
            func_1510E8BC((s32) &actor->pad188, (s32) sp60, (s32) &surfaceHeight, (s32) &actor->unk118, (s32) &actor->unk184, (s32) ((u8 *)actor + 0x1A2), actor->x_position, var_f12, actor->z_position, sp178, 0U, (s32) actor, var_f0, var_f12, actor->unkF8 & 0x04000000);
            var_f0 = (f32) (*(s16 *)((u8 *)actor + 0x120));
            if (actor->unk118 < var_f0) {
                actor->unk118 = var_f0;
            }
heading_update:
            /* Wrap the turn before checking the impact angle. Damage callbacks
             * can change health, so read it again before the decrement. */
            temp_v0_3 = func_1505A630(actor->x_position - startX, startZ - actor->z_position, 0);
            temp_t0 = actor->unk31C;
            temp_v0 = actor->unk31C->unk4E;
            temp_t7 = actor->unk76 - temp_v0_3;
            var_a1 = temp_t7 & 0xFFFF;
            temp_t5 = temp_v0_3;
            if (temp_v0 == 2) {
                if ((var_a1 >= 0x1E01) && (var_a1 < 0xE200)) {
                    var_a2_2 = (temp_t7 - 0x8000) & 0xFFFF;
                    if ((s16)var_a2_2 < 0) {
                        temp_t7 = ((var_a2_2 >> 2) + 0x9800) & 0xFFFF;
                    } else {
                        temp_t7 = ((var_a2_2 >> 2) + 0x2800) & 0xFFFF;
                    }
                    actor->unk76 = temp_t5 - temp_t7;
                    if ((actor->unk31C)->unk44 <= 0) {
                        u32 hitHealth = actor->health;
                        if ((hitHealth == 1) || ((var_a1 >= 0x5E01) && (var_a1 < 0xA200))) {
                            actor->health = 0;
                            func_150D5A6C(actor, 0xFFU, 1);
                            func_1507CD64(actor, 8);
                        } else if (hitHealth != 0) {
                            if (D_800BE616 == 0) {
                                D_800D1580 = -0xFDFE2A;
                                func_1506E9D8();
                                hitHealth = actor->health;
                            }
                            actor->health = hitHealth - 1;
                        }
                        actor->unk31C->unk44 = 0x14;
                    }
                }
                var_f0 = actor->xz_velocity;
                if (var_f0 > 30.0f) {
                    actor->disable_run = 0xC;
                    actor->xz_velocity = var_f0 * D_800992B4;
                }
                if ((actor->health != 0) && (func_100107F8(actor) == 0)) {
                    D_800D1580 = -0xF7FCF6;
                    func_1506E5FC();
                }
            } else {
                temp_v0_5 = actor->in_water;
                if (temp_v0_5 == 0) {
                    if (actor->unk28 > 60.0f) {
                        if ((var_a1 >= 0x5E01) && (var_a1 < 0xA200) && (temp_v0_5 != 0x64) && (actor->xz_velocity > 14.0f)) {
                            actor->xz_velocity = 14.0f;
                        }
                    } else if ((temp_t0->pad17[0] == 0) && ((*(u8 *)((u8 *)temp_t0 + 0x1B3)) == 0) && (actor->unk13C == 0) && (var_a1 >= 0x5E01) && (var_a1 < 0xA200) && ((var_f0 = actor->xz_velocity, (var_f0 > 10.0f)) || (((*(s32 *)((u8 *)temp_t0 + 0x4)) == 0) && (var_f0 > 2.0f)))) {
                        temp_t0_34 = temp_t0;
                        if (var_f0 > 14.0f) {
                            actor->xz_velocity = 14.0f;
                            temp_t0_34 = actor->unk31C;
                            temp_v0 = temp_t0_34->unk4E;
                        }
                        if ((temp_v0 == 0) && (temp_t0_34->unk11A == 0)) {
                            requestedClip = 0x7A;
                            if ((actor->unk81 == 0) && (actor->unk83 == 0)) {
                                actor->unk40 = (f32) (temp_t5 - 0x4000) * 0.005493164f;
                            }
                        }
                    }
                }
            }
        }
        temp_v0 = ((u32) actor->unk184 >> 0x1C) & 7;
        D_800CC27C = temp_v0;
        if ((temp_v0 & 0xFF) >= 7) {
            D_800CC27C = 0;
        }
        actor->unk180 = surfaceHeight;
        actor->unk31C->pad4F[0] = 0;
        temp_v0 = actor->unk31C->unk4E;
        if ((temp_v0 & 0xF) == 1) {
            if (actor->gravity < 1.0f) {
                actor->gravity = 5.0f;
            }
            if ((surfaceHeight + 45.0f) < actor->unk118) {
                actor->unk31C->pad4F[0] = 1;
                surfaceMargin = 0.0f;
            }
        } else if (temp_v0 == 2) {
            if (surfaceHeight == D_800992B8) {
                actor->health = 0;
                func_150D5A6C(actor, 0xFFU, 1);
                func_1507CD64(actor, 8);
            }
            if ((s8) actor->unk31C->pad4F[1] <= 0) {
                func_1504CA60(actor);
            }
            actor->unkCC = 0x1E;
            actor->unkCE = actor->unkCC;
            temp_v0_3 = (*(u16 *)((u8 *)actor->unk31C + 0x12C));
            if ((D_800BE9E4 < (s32) temp_v0_3) && (actor->health != 0)) {
                (*(u16 *)((u8 *)actor->unk31C + 0x12C)) = (u16) (temp_v0_3 - D_800BE9E4);
                actor->xz_velocity = 254.0f;
            } else {
                (*(u16 *)((u8 *)actor->unk31C + 0x12C)) = 0U;
            }
            temp_t0 = actor->unk31C;
            if ((temp_t0->unk8C & 0x2000) && (actor->health != 0)) {
                func_150D7790(actor, temp_t0->unk75 & 0x7F);
            }
        }
        if ((actor->y_position < (surfaceHeight + surfaceMargin)) && (actor->y_velocity < 0.0f) && ((surfaceMargin > 20.0f) || (actor->unk28 == 0.0f))) {
            actor->y_position = surfaceHeight - 1.0f;
        }
        temp_t0 = actor->unk31C;
        if ((temp_t0->unk4E == 2) || (temp_t0->matrix_physics != 0)) {
            func_1505B5F8(actor, actor->unk180);
        } else {
            func_1505A9AC(actor, actor->unk180);
        }
#ifdef __sgi
        if ((u8) actor->unk31C->unk95 != 0) {
#else
        if ((actor->unk31C->unk95 & 0x7F) != 0) {
#endif
            actor->unkB8 = 0.0f;
            if (actor->stunned == 0) {
                temp_v0_14 = actor->camera;
                if ((temp_v0_14 != NULL) && (temp_v0_14->unk2C != 0x100)) {
                    temp_t0 = actor->unk31C;
                    contactRecord = &D_800D3098[((u8)temp_t0->unk95 & 0x7F) - 1];
                    var_f0 = (f32) currentInput->stickY;
                    if (temp_t0->pad96 != 0) {
                        var_f0 = 60.0f;
                    }
                    temp_f0_17 = actor->y_position;
                    temp_f12_4 = var_f0 * D_800992BC;
                    actor->unk1CC = temp_f0_17;
                    var_f16_3 = temp_f12_4;
                    temp_f14 = (f32) (contactRecord->y + contactRecord->heightOffset);
                    if (temp_t0->unk97 != 0) {
                        var_f16_3 = 1.0f;
                        actor->unk83 = 0xFF;
                        actor->disable_run = 0xC;
                        actor->unk100 |= 0x20;
                        var_v0_8 = 0x31A;
                    } else {
                        if ((temp_f14 <= temp_f0_17) && (var_f0 >= 0.0f)) {
                            var_f16_3 = 1.0f;
                            var_v0_8 = 0x206;
                        } else {
                            var_v0_8 = 0x297;
                            if (var_f0 >= 0.0f) {
                                var_v0_8 = 0x193;
                            } else {
                                var_f16_3 = -temp_f12_4;
                            }
                        }
                        temp_t6_2 = actor->unk184 & ~0x1F;
                        actor->unk184 = temp_t6_2;
                        if (D_800BE9F0 == 0x23) {
                            actor->unk184 = temp_t6_2 | 9;
                        } else {
                            actor->unk184 |= 3;
                        }
                        temp_f0_18 = actor->y_position;
                        if ((temp_f14 - 80.0f) <= temp_f0_18) {
                            temp_t0_34 = actor->unk31C;
                            if (!((u8) temp_t0_34->unk95 & 0x80)) {
                                actor->unk137 = 2;
                                var_f16_3 = 3.0f;
                                var_v0_8 = 0x262;
                                temp_t0_34->unk95 = 0;
                            } else if (temp_f14 <= temp_f0_18) {
                                var_f16_3 = 1.0f;
                                var_v0_8 = 0x206;
                                actor->y_velocity = 0.0f;
                                actor->y_position = temp_f14;
                            }
                        } else if (temp_f0_18 < (f32) contactRecord->y) {
                            actor->disable_run = 0;
                            actor->unk31C->unk95 = 0;
                            actor->gravity = 4.0f;
                        }
                        if (((u8) actor->unk31C->unk95 == 0) && (actor->in_water != 0)) {
                            actor->gravity = 0.0f;
                        }
                    }
                    if (var_v0_8 != -1) {
                        func_1505E650(actor, var_v0_8, var_f16_3, 6.0f, 0.0f, 0.0f, 0);
                    }
                }
            }
            if (actor->unk28 == 0.0f) {
                temp_t0_35 = actor->unk31C;
                if (temp_t0_35->unk97 == 0) {
                    temp_t0_35->unk95 = 0;
                    actor->disable_run = 6;
                    actor->gravity = 4.0f;
                }
            }
        }
    }
    if ((actor->unk28 == 0.0f) && (actor->unk31C->unk4E != 2) && (actor->health != 0) && ((actor->unk184 & 0x1F) == 0xE)) {
        func_1505D024(actor, 1, actor->unk7A, -1);
        actor->unk10B |= 0x80;
    }
    if ((actor->unk180 < D_800992C0) && (actor->y_velocity < -120.0f)) {
        actor->unk31C->unk36 += D_800BE9A0;
        if ((s32) actor->unk31C->unk36 >= 0x24) {
            func_1506D538();
        }
    } else {
        actor->unk31C->unk36 = 0;
    }
    func_15051558(actor, startX, startZ, inputHeading);
    temp_t0_36 = actor->unk31C;
    temp_a2_4 = temp_t0_36->unk4E;
    if (temp_a2_4 == 0) {
        if ((actor->unk28 > 5.0f) && (actor->unk137 == 0) && (actor->disable_run == 0) && (temp_t0_36->unk78 == 0) && (temp_t0_36->pad17[0] == 0) && (actor->stunned == 0) && ((*(s16 *)((u8 *)temp_t0_36 + 0x46)) == 0) && (actor->in_water == 0) && (actor->unk13C == 0) && (D_800992C4 != actor->unk180) && (actor->health != 0) && ((s16) temp_t0_36->unk8 == 0) && (temp_a2_4 == 0) && (actor->unk110 == 0) && ((actor->unk1CC - actor->y_position) < 450.0f)) {
            var_v0_9 = 0;
            if (D_800CBDF4 != -32768.0f) {
                sp88 = D_800CBDF4;
                var_v0_9 = 1;
                sp92 = (s16) (s32) (((actor->unk40 + D_800CBD94) - 90.0f) / 1.40625f);
            } else if ((D_800CBDF8 != -32768.0f) && (actor->xz_velocity < 10.0f)) {
                sp88 = D_800CBDF8;
                var_v0_9 = 2;
                sp92 = (s16) (s32) ((actor->unk40 + D_800CBD98 + 90.0f) / 1.40625f);
            }
            if (var_v0_9 != 0) {
                actor->unk76 = sp92 * 256;
                actor->unk7A = actor->unk76;
                actor->y_position = sp88 - 25.0f;
                actor->x_position = D_800CBDFC;
                actor->z_position = D_800CBD90;
                temp_t0_36->pad53 = 1;
                actor->unk31C->unk55 = 0;
                actor->disable_run = 0xFF;
                actor->unk137 = 1;
                actor->unk81 = 1;
                actor->xz_velocity = 0.0f;
                actor->y_velocity = 0.0f;
                actor->gravity = 0.0f;
                actor->unk1CC = actor->y_position;
                func_1505E650(actor, 0x42U, 1.0f, 1.0f, 0.0f, 0.0f, 0);
                actor->unk31C->unk44 = 0xC;
            }
        }
        if (actor->y_velocity < 5.0f) {
            temp_f2_8 = actor->unk118;
            if ((D_800992C8 != temp_f2_8) && (actor->y_position < (temp_f2_8 - 60.0f)) && (actor->in_water != 1)) {
                var_f0_8 = 4.0f;
                actor->unk31C->unk55 = 0;
                actor->unk31C->unk31 = 0;
                actor->in_water = 1;
                actor->unk164 = 0.0f;
                actor->unk168 = 0.0f;
                ((u8 *)actor)[0x162] = 0;
                actor->unk1CC = actor->y_position;
                actor->xz_velocity *= 0.5f;
                actor->unk76 = actor->unk7A;
                temp_t0_36 = actor->unk31C;
                temp_t0_36->pad20[2] = 0;
                if (D_800BE9B4 == 0) {
                    temp_t0_36->pad20[1] = 1;
                    actor->unkB2 = 0;
                }
                if ((actor->unk31C->pad20[0] & 1) && (D_800BE616 == 0)) {
                    func_15083568(actor, 0x38, 0.0f, 0);
                    var_f0_8 = 4.0f;
                }
                if (actor->unk110 == 2) {
                    temp_t3 = actor->unk76 ^ 0x8000;
                    actor->unk76 = temp_t3;
                    actor->unk7A = temp_t3;
                    actor->xz_velocity = 20.0f;
                    actor->unkB8 = -30.0f;
                }
                temp_v0_40 = actor->unk84.uh;
                actor->unk110 = 0;
                if ((temp_v0_40 == 0x3C) || (temp_v0_40 == 0x3B)) {
                    var_f0_8 = 0.0f;
                    actor->y_velocity *= 0.5f;
                    actor->gravity = D_800992CC;
                    actor->unkB8 = 89.0f;
                } else {
                    actor->gravity = -3.0f;
                    actor->y_velocity *= D_800992D0;
                }
                actor->stunned = 0;
                actor->target_speed = 0.0f;
                actor->unk81 = 0;
                actor->unkA9 = 0;
                if (((u8) actor->unk31C->unk95 == 0) && (actor->health != 0)) {
                    func_1506B100(0xD1, 2.0f, var_f0_8);
                    actor->disable_run = 0;
                }
                if (actor->health == 0) {
                    actor->disable_run = 0xFF;
                    func_1507CD64(actor, 4);
                    actor->stunned = 0xFF;
                }
            }
        }
    }
    func_1505250C(actor, 1);
    if (actor->unkCC < -0x5D) {
        actor->health = 0;
        func_1507CD64(actor, 3);
    }
    if (actor->unkD0 != 0) {
        func_1505C7D8(actor, (s32) D_800C3E78);
    }
    if ((s32) actor->unk7F >= 9) {
        actor->unk80 = 1;
    }
    temp_v1_9 = actor->unk83;
    if (temp_v1_9 != 0) {
        if (temp_v1_9 != 0xFF) {
            if ((s32) D_800BE9A0 >= (s32) temp_v1_9) {
                actor->unk83 = 0;
            } else {
                actor->unk83 = temp_v1_9 - D_800BE9A0;
            }
        }
        temp_v0_41 = actor->unk84.uh;
        if ((temp_v0_41 == 0x36) || (temp_v0_41 == 0x19D)) {
            if ((actor->xz_velocity > 8.0f) && (actor->disable_run == 0)) {
                actor->unk83 = 0;
                inputMagnitude = actor->xz_velocity;
            }
        }
    } else {
        actor->unkAA = 0;
    }
    temp_v0_42 = actor->unkA8;
    if (temp_v0_42 != 0) {
        actor->unkA8 = temp_v0_42 - 1;
    }
    temp_v0_43 = actor->unk102;
    temp_t3_2 = temp_v0_43 - 1;
    if (temp_v0_43 != 0) {
        actor->unk102 = temp_t3_2;
        actor->gravity = 5.0f;
        if (!(temp_t3_2 & 0xFF)) {
            func_1506AF74();
        }
    }
    temp_v1_10 = actor->unk100;
    if (temp_v1_10 & 1) {
        temp_t0_37 = actor->unk31C;
        if (temp_t0_37->unk78 == 0) {
            temp_v0_44 = temp_t0_37->unk11A;
            if ((temp_v0_44 != 1) && (temp_v0_44 != 3) && (actor->in_water == 0) && (actor->stunned == 0) && (D_800CC2B1 == 0) && ((actor->disable_run == 0) || (actor->unk84.uh == 0x279)) && ((s16) temp_t0_37->unk8 <= 0) && (actor->unk28 == 0.0f) && (currentInput->buttons & 0x2000)) {
                actor->unk81 = 0;
                actor->unk83 = 0;
                actor->unk100 = temp_v1_10 & 0xFE;
                actor->unk76 = actor->unk7A;
            }
        }
    }
    temp_t0_38 = actor->unk31C;
    if (((actor->unk1CC - actor->y_position) > 600.0f) && (temp_t0_38->unk120 == 0)) {
        temp_v0_45 = temp_t0_38->unk11A;
        if ((temp_v0_45 != 1) && (temp_v0_45 != 3) && (D_800992D4 == actor->unk118)) {
            temp_v0_46 = actor->unk84.uh;
            if ((temp_v0_46 != 0x101) && (actor->in_water == 0)) {
                if (temp_v0_46 != 0xCF) {
                    actionCommand = 0x2007E5;
                    if (func_1506E46C((s32) actor, (s32) &actionCommand, 1) != 0) {
                        func_15060A30(actionCommand, actor);
                    }
                }
                actor->unk31C->unk31 = 0;
                func_1505E650(actor, 0xCFU, 1.0f, 2.0f, 0.0f, 0.0f, 0);
                actor->unk83 = 0xC8;
            }
        }
    }
    (*(s32 *)((u8 *)actor->unk31C + 0x4)) = 0;
    func_1504C0E8(actor, requestedClip, inputMagnitude);
    temp_f2_9 = actor->x_position - actor->old_x_position;
    temp_f12_5 = actor->z_position - actor->old_z_position;
    temp_t0 = actor->unk31C;
    *(f32 *)temp_t0 = (f32) (2.0f * sqrtf((temp_f2_9 * temp_f2_9) + (temp_f12_5 * temp_f12_5)));
    (*(u16 *)((u8 *)actor->unk31C + 0x32)) = 0U;
    /* Recorded and overridden inputs last for this actor update only. */
    if ((actor->unk31C->unk84 != 0) || (restoreInput != 0)) {
        *currentInput = savedInput;
    }
    actor->unk31C->unk88 = (s16) savedButtons;
}

#undef currentInput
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
                clamped = 1;
                directionZ = directionZ < 0 ? -1.0f : 1.0f;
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
                if ((actor->unk110 == 3) != 0) {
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

extern f32 D_8009933C, D_80099340;

/* Follow the handle until release, then stop vertical motion on water entry. */
void func_15052260(struct127 *actor) {
    struct126 *state = actor->unk31C;
    f32 blend;

    if (state->unk6B == 1 || state->unk6B == 3) {
        blend = D_8009933C;
    } else {
        blend = 1.0f;
    }
    actor->unk1CC = actor->y_position;
    if (state->unk6B < 4) {
        actor->x_position += (state->handleX - actor->x_position) * blend;
        actor->y_position += (state->handleY - 80 - actor->y_position) * blend;
        actor->z_position += (state->handleZ - actor->z_position) * blend;
        func_1505E650(actor, 0x14, 1.0f, 6.0f, 0.0f, 0.0f, 0);
        actor->y_velocity = -10.0f;
    } else {
        if ((s32)actor->unk28 == 0) {
            state->unk6B = 0;
        } else {
            func_1505E650(actor, 0x38, 1.0f, 6.0f, 0.0f, 0.0f, 0);
        }
        func_1505A770(actor);
    }
    actor->gravity = D_80099340;
    if (actor->y_position < actor->unk118) {
        actor->gravity = 0.0f;
        actor->y_velocity = 0.0f;
        actor->unk31C->unk6B = 0;
        actor->unk83 = 0;
        actor->in_water = 1;
    }
}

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
        func_15056B08(actor);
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

extern f32 D_80099348, D_8009934C;

/* Smooth the change in heading, suppressing reversals in the fast response mode. */
void func_15052760(struct127 *actor, s16 heading) {
    s32 turn;
    s32 divisor;
    f32 blend;
    s8 sample;

    /* Wrap the heading difference to a signed halfword before scaling. */
    heading = (u16)heading - actor->unk76;
    turn = (heading * 100) / D_800CC264;
    /* Retail tests 0x29 explicitly before excluding ID 8. */
    if (actor->id == 0x29 || actor->id != 8) {
        if (!(actor->unk22C & 8)) {
            blend = D_80099348;
            divisor = 7;
            if (actor->id == 10) divisor = 40;
            if (actor->unk226 == 0xFF) {
                sample = turn >> 8;
                if ((actor->unk87 ^ sample) & 0x80) turn = 0;
                blend = D_8009934C;
                divisor = 4;
                actor->unk87 = sample;
            }
            if (actor->unk1E5 != 0) {
                actor->unkC4 += (turn / (actor->unk1E5 * divisor) - actor->unkC4) * blend;
            }
        }
    }
}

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
    else func_15056B08(actor);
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

/* Launch the attached actor from the source position or a specific joint. */
void func_1505327C(struct127 *source, f32 velocity, f32 gravity, s32 delay, s32 joint) {
    struct113 *matrix;
    f32 rate = 1.3f;
    vertex position;
    struct127 *actor;
    struct126 *state;

    actor = &D_800CC2D0[source->unk124];
    if (actor->disable_run || actor->stunned) return;
    state = actor->unk31C;
    if (state != NULL && state->unk6B != 0) return;

    actor->immune = 0xFF;
    actor->y_velocity = velocity;
    actor->gravity = gravity;
    actor->unk83 = 0xFF;
    actor->disable_run = 0xFF;
    actor->unk76 = source->unk7A;
    source->unk232 = delay;
    source->unk218 = NULL;
    func_1505E650(actor, 50, rate, 4.0f, 0.0f, 0.0f, 0);

    /* Retail reselects the actor after animation and expects a live state.
     * These two state words hold floating-point coordinates during launch. */
    D_800CC2D0[source->unk124].unk31C->unk30 = 70;
    *(f32 *)&D_800CC2D0[source->unk124].unk31C->unk28 = source->x_position;
    *(f32 *)&D_800CC2D0[source->unk124].unk31C->unk2C = source->z_position;
    if (source->unk1D4 != NULL && joint != -1) {
        matrix = &((struct113 *)source->unk1D4)[joint];
        func_15043FF0(&position, matrix);
        *(f32 *)&D_800CC2D0[source->unk124].unk31C->unk28 = position.x;
        *(f32 *)&D_800CC2D0[source->unk124].unk31C->unk2C = position.z;
    }
    D_800CC2D0[source->unk124].unk31C->unk27 = 1;
}

s32 func_15053430(struct127 *arg0);
/* Original assembly: asm/nonmatchings/game_77AD0/func_15053430.s. */
/* Choose the actor death transition from the captured actor-definition flags. */
s32 func_15053430(struct127 *actor) {
    u8 flags;
    s32 response;

    if (actor->id == 0xFF) {
        func_15060F28(actor, 1);
        return 1;
    } else {
        flags = D_800D1C90[actor->id]->data.i.unk0;
        if ((actor->unk10E != 0) && (actor->unk10E < 0xF0)) {
            func_1505D2B8(actor, 9);
            goto deferTransition;
        }

        response = 0;
        if ((actor->unk10E < 0xF0) && (flags & 0x20)) {
            func_151669A0((s32)actor->x_position,
                         (s32)(actor->y_position + 50.0f),
                         (s32)actor->z_position, 0.5f, 255, 0);
        }
        if (flags & 4) {
            response = func_1507D754(actor);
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
        if (response == 1) {
            func_150536D0(actor);
            return 1;
        }
        if (response == 0) {
            func_15060F28(actor, 1);
        }
        return 1;
    }
deferTransition:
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
    if (((arg0->unk9C & 0x1000) == 0) && func_1506E46C((s32)arg0, (s32)&sp2C, 1)) {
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
