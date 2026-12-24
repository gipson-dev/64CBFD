#include <ultra64.h>

#include "functions.h"
/* This file uses the frame scale as a scalar, as in generated_11FF10.c. */
#define D_800D1550 D_800D1550_legacy_array
#include "variables.h"
#undef D_800D1550
extern f32 D_800D1550;

extern u8 D_800C3E90;

void func_15194FF4(struct127 *, struct127 *, u8);
void func_1503B840(struct127 *);


/* Original base for the one-based actor-slot ID lookup. */
extern u8 D_800CBFA8[];
s32 func_15080738(s32 command);
s32 func_15065A5C(struct127 *, u32, u32, f32, s32, s32, s32, s32, s32);
void func_150642AC(struct127 *, u32, f32, s32, s32);

typedef struct {
    u8 reserved[8];
    u16 firstSpan;
    u16 secondSpan;
} TextureSection15062E24;
extern TextureSection15062E24 *D_800C5338[];
void func_15094AB8(Vtx *, s16 *, s32, f32, s32, s32);

/* Generated placeholder declarations. */
s32 func_150562FC();
void func_15056A00(void *, u8, u8);
void func_15056B08(struct127 *actor);
void func_150597FC(struct127 *);
void func_15059C84(struct127 *);
void func_1505A770(struct127 *);
void func_1505A9AC(struct127 *, f32);
void func_15055C88(struct127 *);
void func_1507CD64(struct127 *, s32);
void func_1513783C(u8 *, u8, s32);
void func_15060A9C(s32, struct127 *);
extern f32 D_800994E8, D_800994EC, D_800994F0, D_800994F4, D_800994F8;
extern f32 D_800994FC, D_80099500, D_80099504, D_80099508;
s32 func_1505C7D8(struct127 *, s32);
extern f32 D_80099524, D_80099528, D_8009952C;
extern u8 D_800CC26C, D_800CC26D;
void func_1505D6F0(struct127 *, s32);
s8 func_1505DDA8(struct127 *, u8, u16, f32);
f32 func_1505DF10(struct127 *, u8, u16 *, f32 *, f32 *, s32);
u8 *func_1505ED34(void);
struct127 *func_1505EEF4(s32);
struct127 *func_1505EFD0(s32);
void func_1505F188(struct127 *object);
void func_1505F298(struct127 *, OSContPad *);
void func_1506045C(struct127 *, u32, u32, f32, s32);
void func_15060BE0(struct127 *);
void func_15060D54(struct127 *);
void func_150611E8(struct127 *, s32);
void func_150617BC(struct127 *);
void func_150619A8(void);
void func_15061B4C(void);
s32 func_150623F4(struct127 *);
void func_150626EC(struct127 *, s32);
void func_15062D10(s32, s32, s32, s32, s32, s32);
void func_15062E24(s32, s32, s32, s32, s32, s32, s32);
void func_15062FC0(struct127 *, s32, s32, s32, s32, s32, u32, u32);
void func_15063254(struct127 *, u32, u32, f32);
/* End generated placeholder declarations. */

void func_15058F24(struct127 *arg0, f32, f32);
u8   func_150599C8(struct127 *arg0, u8 arg1, u16 arg2);
void func_1505A250(f32 arg0, f32 arg1, f32 arg2, f32 *arg3, f32 *arg4);
void func_1505A3A8(f32 arg0, void *arg1, f32 arg2, f32 arg3, u8 arg4);

extern f32 D_800994C0, D_800994C4, D_800994C8, D_800994CC, D_800994D0;
extern u16 D_800C4ED0[];

typedef struct {
    s16 x, z, bottom, height;
    u16 radiusFlags;
} ActorBoundary;

typedef struct {
    ActorBoundary *entries;
    u16 count, id;
} ActorBoundaryGroup;

extern ActorBoundaryGroup *D_800D18B0;
extern f32 D_80099438;
f32 sqrtf(f32);

/* Keep the actor inside at least one allowed cylinder. Exclusions always apply. */
void func_15055E50(struct127 *actor, s32 groupId) {
    s32 i;
    s32 count;
    ActorBoundary *entries;
    s32 outside = 1;
    s32 hasBoundary = 0;
    f32 bestX, bestZ;
    f32 closest;

    if (actor->id == 58) {
        if (actor->x_position > 1200.0f) actor->x_position = 1200.0f;
        if (actor->x_position < -1200.0f) actor->x_position = -1200.0f;
        if (actor->z_position > 1200.0f) actor->z_position = 1200.0f;
        if (actor->z_position < -1200.0f) actor->z_position = -1200.0f;
    }
    if (!groupId || !D_800D18B0 || actor->unk13D >= 100) return;
    /* Retail assumes a finite candidate nearer than the sentinel. */
#if !defined(__sgi) || defined(__GNUC__)
    bestX = actor->x_position;
    bestZ = actor->z_position;
#endif
    closest = D_80099438;
    for (i = 0; D_800D18B0[i].id != groupId; i++) {
        if (!D_800D18B0[i].entries) return;
    }
    entries = D_800D18B0[i].entries;
    count = D_800D18B0[i].count;
    for (i = 0; i < count; i++) {
        if ((outside || (entries[i].radiusFlags & 0x8000)) &&
            entries[i].bottom <= actor->y_position && actor->y_position <= entries[i].bottom + entries[i].height) {
            f32 radius = entries[i].radiusFlags & 0x7FFF;
            f32 x = entries[i].x;
            f32 dx = actor->x_position - x;
            f32 z = entries[i].z;
            f32 dz = actor->z_position - z;
            f32 squared, distance, inverse;

            if (entries[i].radiusFlags & 0x8000) {
                squared = dx * dx + dz * dz + 0.1f;
                if (squared < radius * radius) {
                    inverse = 1.0f / sqrtf(squared);
                    actor->x_position = entries[i].x + dx * inverse * radius;
                    actor->z_position = entries[i].z + dz * inverse * radius;
                    actor->unkF4 |= 0x2000;
                }
            } else {
                hasBoundary = 1;
                squared = dx * dx + dz * dz + 0.1f;
                if (squared < radius * radius) {
                    outside = 0;
                } else {
                    distance = sqrtf(squared);
                    if (distance - radius < closest) {
                        inverse = 1.0f / distance;
                        bestX = entries[i].x + dx * inverse * radius;
                        bestZ = entries[i].z + dz * inverse * radius;
                        closest = distance - radius;
                    }
                }
            }
        }
    }
    if (outside && hasBoundary) {
        actor->x_position = bestX;
        actor->z_position = bestZ;
        actor->unkF4 |= 0x2000;
    }
}

void func_15056150(struct127 *arg0) {
    f32 temp_f0;
    f32 temp_f12;
    f32 temp_f14;
    f32 temp_f16;
    f32 temp_f18;
    f32 temp_f20;
    f32 temp_f22;
    f32 temp_f2;
    s16 *temp_v1;

    if (arg0->unk2E8 != 0) {
        temp_v1 = D_800D2104[arg0->unk13F];
        temp_f2 = temp_v1[4];
        temp_f12 = temp_v1[6];
        temp_f14 = temp_v1[5];
        temp_f16 = arg0->unk2E8;
        temp_f16 = temp_f16 * 8.0f;
        temp_f18 = arg0->x_position - temp_f2;
        temp_f20 = arg0->z_position - temp_f12;
        temp_f22 = arg0->y_position - temp_f14;
        temp_f0 = sqrtf((temp_f18 * temp_f18) + (temp_f20 * temp_f20) + (temp_f22 * temp_f22) + D_80099440);
        temp_f18 *= 1.0f / temp_f0;
        temp_f20 *= 1.0f / temp_f0;
        temp_f22 *= 1.0f / temp_f0;
        if (temp_f16 < temp_f0) {
            arg0->x_position = temp_f18 * temp_f16 + temp_f2;
            arg0->z_position = temp_f20 * temp_f16 + temp_f12;
            arg0->y_position = temp_f22 * temp_f16 + temp_f14;
        }
    }
}

void func_15056258(struct127 *arg0) {
    f32 temp_f2;
    f32 temp_f4;
    f32 phi_f12;

    temp_f4 = arg0->unk11C;
    temp_f2 = arg0->unk118 - arg0->unk11C;
    arg0->unk11C = arg0->unk118;
    phi_f12 = 2.0f * (arg0->y_position - ((arg0->unk118 - 60.0f) - 170.0f));
    if (!(phi_f12 < 0.0f)) {
        if (!(fabsf(temp_f2) > 30.0f)) {
            if (phi_f12 > 300.0f) {
                phi_f12 = 300.0f;
            }
            arg0->y_position += (phi_f12 * temp_f2 * D_80099444);
        }
    }
}
/* Non-matching C placeholders for asm/nonmatchings/game_83300/func_150562FC.s. */
#pragma GLOBAL_ASM("asm/nonmatchings/game_83300/func_150562FC.s")
// NON-MATCHING: 10% of the way there...
// void func_150562FC(struct127 *arg0) {
//     f32 sp70;
//     f32 sp6C;
//     f32 sp68;
//     u8 sp63;
//     s32 sp54;
//     f32 sp4C;
//     f32 temp_f0;
//     f32 temp_f12;
//     f32 temp_f14;
//
//     s32 *temp_a3;
//     // s32 temp_t1;
//     s32 temp_t1_2;
//     s32 temp_t2;
//     s32 temp_t9;
//     s32 temp_v0_6;
//     struct255 *temp_v1_2;
//     u16 temp_v0_2;
//     u16 temp_v0_3;
//     u16 temp_v0_4;
//     u16 temp_v0_5;
//     u16 temp_v0_7;
//     u16 temp_v0_8;
//     u16 temp_v1;
//     u8 temp_v0;
//     struct127 *temp_t0;
//     struct127 *temp_t0_2;
//     u8 *temp_v0_11;
//     s32 phi_a2;
//     s32 phi_t1;
//     s32 phi_t1_2;
//     s32 phi_t1_3;
//     s32 phi_a2_2;
//     f32 phi_f18;
//     s32 phi_t1_4;
//     f32 phi_f0;
//     s32 phi_t1_5;
//     s32 phi_t2;
//
//     sp63 = arg0->unk13D - 0x64;
//     sp54 = 0;
//     sp4C = 5.0f;
//     arg0->immune = (u8)0x1E;
//     temp_t0 = &D_800CC2D0[sp63];
//     arg0->unk180 = (f32) temp_t0->unk180;
//     arg0->unk1CC = (f32) arg0->y_position;
//     arg0->gravity = 4.5f;
//     arg0->y_velocity = 0.0f;
//     if ((s32) arg0->unk21C < 0x1E) {
//         arg0->unk21C += D_800BE9A0;
//     }
//     temp_v0 = arg0->id;
//     if (temp_v0 == 0x57) {
//         arg0->unk5C = 9;
//         if ((s32) arg0->unk21C >= 0xA) {
//             temp_v0_2 = temp_t0->unk84.uh;
//             sp54 = 1;
//             phi_a2 = 0xD;
//             if (temp_v0_2 == 0x114) {
//                 phi_a2 = 0x24;
//             }
//             phi_t1 = 0;
//             if (temp_v0_2 == 0x116) {
//                 phi_t1 = 1;
//             }
//             if (temp_v0_2 == 0x117) {
//                 phi_t1 = 2;
//             }
//             func_150649A0(sp63, D_800C3E78, phi_a2);
//             phi_t1_3 = phi_t1;
//             phi_a2_2 = phi_a2;
//         } else if (temp_v0 == 0x8C) {
//             arg0->unk5C = 4;
//             if ((s32) arg0->unk21C >= 0xA) {
//                 temp_v0_2 = temp_t0->unk84.uh;
//                 sp54 = 1;
//                 phi_t1_2 = 0;
//                 if (temp_v0_2 == 0x1A6) {
//                     phi_t1_2 = 1;
//                 }
//                 if (temp_v0_2 == 0x1A7) {
//                     phi_t1_2 = 2;
//                 }
//                 func_150649A0(sp63, D_800C3E78, 0xD);
//                 phi_t1_3 = phi_t1_2;
//                 phi_a2_2 = 0xD;
//             }
//         } else {
//             if ((temp_v0 == 0xA8) || (temp_v0 == 0xA9)) {
//                 arg0->unk5C = 9;
//                 temp_v0_2 = temp_t0->unk84.uh;
//                 sp54 = 1;
//                 phi_t1_3 = 0;
//                 if (temp_v0_2 == 0x1B0) {
//                     phi_t1_3 = 1;
//                 }
//                 phi_a2_2 = 0xD;
//                 if (temp_v0_2 == 0x1B1) {
//                     phi_t1_3 = 2;
//                     phi_a2_2 = 0xD;
//                 }
//             } else {
//                 phi_t1_3 = 0;
//                 phi_a2_2 = 0xD;
//                 if (temp_v0 == 0x5E) {
//                     arg0->unk5C = 9;
//                     temp_v0_2 = temp_t0->unk84.uh;
//                     sp54 = 1;
//                     sp4C = 16.0f;
//                     phi_t1_3 = 0;
//                     if (temp_v0_2 == 0x286) {
//                         phi_t1_3 = 2;
//                     }
//                     phi_a2_2 = 0xD;
//                     if (temp_v0_2 == 0x27E) {
//                         phi_t1_3 = 1;
//                         phi_a2_2 = 0xD;
//                     }
//                 }
//             }
//         }
//         temp_v0_6 = func_1505E7CC(phi_a2_2, arg0); //, phi_a2_2);
//         temp_t0_2 = &D_800CC2D0[sp63];
//         phi_t1_4 = phi_t1_3;
//         temp_t2 = temp_v0_6;
//         temp_a3 = D_800D1588[arg0->id] - 8;
//         if (temp_t0_2->interaction_state == 1) {
//             if (temp_t0_2->in_water != 0) {
//                 temp_t9 = temp_v0_6 * 3;
//                 arg0->unk5C = 4;
//                 sp54 = 1;
//                 if (((temp_a3 + (temp_t9 * 8)) + 14) != 0) { // unkE
//                     phi_t1_4 = 1;
//                 }
//             }
//         }
//         if ((s32) arg0->unk21C < 0x14) {
//             phi_f18 = (f32) (u32) arg0->unk21C / 50.0f;
//             if (D_800BE9B4 != 0) {
//                 phi_f18 = 1.0f;
//             }
//         } else {
//             phi_f18 = D_80099448;
//         }
//
//         sp70 = (f32) arg0->unk10F;
//
//         func_150599C8(arg0, 0x10, (temp_t0_2->unk7A + (arg0->unk13E << 8)) & 0xFFFF); //, temp_a3);
//         temp_t1_2 = phi_t1_4;
//         temp_v1_2 = temp_t0_2->unk1D4;
//         if (temp_v1_2 != 0) {
//             temp_f0 = (f32) ((s32) arg0->unk10C / 0x64);
//             if (temp_t0_2->interaction_state != 0x15) {
//                 temp_v0_8 = arg0->unk21C;
//                 if ((s32) temp_v0_8 >= 7) {
//                     arg0->y_position = (f32) temp_v1_2->unk240->unk1A;
//                     if ((s32) temp_v0_8 < 0xE) {
//                         // temp_f6 = (f32) temp_v0_8;
//                         temp_f0 = (temp_v0_8 / 14.0f) * temp_f0;
//                     }
//                     arg0->y_position = (f32) (arg0->y_position + temp_f0);
//                 }
//                 if (arg0->id == 0xE) {
//                     arg0->unkC4 = 0.0f;
//                 } else if (arg0->id == 0x13) {
//                     sp70 = 204.0f;
//                     arg0->unkC4 = 0.0f;
//                 }
//             }
//         }
//         phi_t1_5 = phi_t1_4;
//         phi_t2 = temp_t2;
//         if (temp_t0_2->interaction_state == 0x15) {
//             phi_t2 = func_1505E7CC(0x39, arg0);
//             arg0->unk7A = (u16) temp_t0_2->unk7A;
//             arg0->y_position = (f32) (temp_t0_2->y_position - 10.0f);
//             if ((arg0->unk28 > 100.0f) && ((s32) arg0->unk21C >= 0x15)) {
//                 phi_t1_5 = 1;
//             } else {
//                 sp4C = 0.0f;
//                 phi_t1_5 = phi_t1_4;
//             }
//             sp70 = 0.0f;
//             temp_f0 = arg0->unkC4;
//             arg0->xz_velocity = 0.0f;
//             arg0->unkC4 = (f32) (temp_f0 + ((temp_t0_2->unkC4 - temp_f0) * D_8009944C));
//         }
//         func_1505A184(D_800CC2D0[sp63].unk7A,  sp70, 0, &sp70, &sp6C, &sp68);
//         temp_t0_2 = &D_800CC2D0[sp63];
//         temp_f12 = temp_t0_2->x_position + sp70;
//
//         temp_f14 = temp_t0_2->z_position + sp6C;
//         arg0->x_position = (f32) (arg0->x_position + ((temp_f12 - arg0->x_position) * phi_f18));
//         arg0->z_position = (f32) (arg0->z_position + ((temp_f14 - arg0->z_position) * phi_f18));
//         temp_v0_11 = temp_a3 + (phi_t2 * 0x18) + (phi_t1_5 * 4);
//         func_1505E650(arg0, temp_v0_11[0xA],  temp_v0_11[0xC] / 100.0f, sp4C, 0.0f, 0.0f, 0);
//         if (sp54 != 0) {
//             arg0->unk65 = (s8) (sp63 + 1);
//             arg0->unk101 = (u8) (arg0->unk101 | 4);
//         } else {
//             arg0->unk65 = (u8)0;
//         }
//     }
// }

s32 func_1505693C(struct127 *arg0, s32 arg1) {
    f32 temp_f0;
    f32 temp_f12;
    f32 temp_f2;

    u16 *temp_v0 = (u16*)D_800D2104[(u16)arg0->unk13F];

    if (temp_v0[3] == 0) {
        return 1;
    }

    temp_f0 = temp_v0[3] * 8;
    temp_f0 = temp_f0 * temp_f0;
    temp_f2 = (s16)temp_v0[0] - D_800CC2D0[arg1].x_position;
    temp_f12 = (s16)temp_v0[2] - D_800CC2D0[arg1].z_position;

    if ((temp_f2 * temp_f2) + (temp_f12 * temp_f12) < temp_f0) {
        return 1;
    }
    return 0;
}
/* Select a turn animation from magnitude thresholds and wrapped heading sign. */
void func_15056A00(void *inputActor, u8 magnitude, u8 row) {
    struct127 *actor = inputActor;
    struct TurnAnimationRow15056A00 { u8 bytes[10]; } *rows = (void *)D_80099A3C;
    u8 *table = (u8 *)D_80099A3C;
    u8 index = 0;
    u16 heading;
    u8 *entry;

    if (rows[row].bytes[7] < magnitude) {
        index = 5;
    } else if (rows[row].bytes[2] < magnitude) {
        index = 2;
    }
    heading = actor->unk76;
    if ((actor->unk78 - heading) & 0x8000) {
        index += 3;
    } else {
        index += 4;
    }
    entry = table + row * 10 + index;
    if (*entry != 0xFF) {
        u8 animation;
        s32 flags = actor->unkF4;

        actor->unk218 = (struct216 *)((u32)actor->unk218 - 5u);
        actor->unk21C = 20000;
        actor->unk223 = 13;
        actor->unk44 = 0.0f;
        animation = *entry;
        /* Retain both observed flag stores before aligning the actor headings. */
        *(volatile s32 *)&actor->unkF4 = flags & ~0xE;
        *(volatile s32 *)&actor->unkF4 = (flags & ~0xE) | 4;
        actor->unk78 = heading;
        actor->unk7A = heading;
        actor->unk138 = 0;
        actor->unk244 = animation;
    }
}
extern f32 D_80099450, D_80099454, D_80099458, D_8009945C, D_80099460, D_80099464;
s32 func_1507BB28(s32, s32);
s32 func_150229E4(struct127 *);
void func_1507BC14(struct127 *);
void func_15047390(f32[4][4], f32, f32, f32, f32, f32, f32, f32, f32, f32);
void func_1504C9E4(struct127 *, s8, u8);
u8 func_15059B54(struct127 *, u16);
f32 sqrtf(f32);
typedef struct {
    s16 x, y, z;
    u16 radius;
} MotionPoint;
#define MOTION_PATH(i) ((MotionPoint *)D_800D2104[i])
extern f32 D_800CC2E4;
extern f32 D_800CC2EC;

/* Update scripted movement, select nearby targets and steer toward a
 * tracked actor or a waypoint. Path entry zero holds the bounds. */
void func_15056B08(struct127 *actor) {
    f32 goalX, goalZ, goalY;
    MotionPoint *point;
    f32 rangeSquared, distance;
    u8 targetIndex;
    f32 acceleration, deceleration;
    u8 turnAmount;
    f32 speed;
    u16 turnLimit;
    u8 headTurnRate;
    u8 mode;
    f32 travel;
    f32 horizontalSquared;
    f32 arrivalRadius;
    u8 checkPath;
    struct124 *settings;
    f32 deltaX[1], deltaZ, triggerRadius;
    f32 leadX, leadZ, leadY;
    s32 canTrigger;
    u16 bearing, cooldown;
    u16 flags;
    s32 useFallback;
    s32 i, nearestSlot;
    f32 bestDistance;
    struct127 *target;
    f32 playerDistanceSquared;
    f32 scanDistance;
    s32 scanWidth;
    struct127 *candidate;
    u8 playerSlot;
    f32 dx, dz;
    s32 heightUnits;
    f32 view[4][4];
    f32 eyeX, eyeZ, eyeY;
    s32 fieldWidth;
    f32 offsetX, offsetZ, offsetY;
    u16 oldHeading, lookHeading;
    u8 row, animation;
    u8 pathLength;
    f32 aimOffset;
    f32 velocityX, velocityZ, velocityY;
    f32 pitchLimit, rate, pitch, pitchStep;
    checkPath = 1;
    if (actor->unk23A) {
        actor->unk218 = (struct216 *)func_1507BB28(4, actor->unk23A);
        actor->unk21C = 0;
        actor->unk23A = 0;
    }
    if (D_800C3638 && func_150229E4(actor))
        return;
    if ((actor->unkF4 & 0x1000) && actor->unk28 < D_80099450)
        actor->unk21C = 0;
    func_1507BC14(actor);
    mode = actor->unk223;
    /* These script variants share steering with chase and patrol. */
    if (mode == 14 || mode == 15 || mode == 16)
        mode = 1;
    if (mode == 17)
        mode = 0;
    if (actor->stunned)
        return;
    turnLimit = (u16)((s32)(((actor->unk1E5 << 8) + actor->unk1E7) * D_800CC264) / 100);
    headTurnRate = actor->unk1E6;
    if (D_800D2108[actor->unk13F] == 0) {
        actor->xz_velocity = 0.0f;
        func_1505841C(actor, 0.0f);
        return;
    }

    settings = D_800D1C90[actor->id];
    if (actor->unk23D == 0xFF) {
        rangeSquared = D_80099454;
    } else {
        rangeSquared = (f32)(actor->unk23D * 8);
        rangeSquared = rangeSquared * rangeSquared;
    }
    point = MOTION_PATH(actor->unk13F);
    if (point->radius != 0) {
        goalX = (f32)point->x - actor->x_position;
        goalZ = (f32)point->z - actor->z_position;
    }
    if ((actor->unk25C & 4) && !(actor->unk25C & 1) && ((mode == 1) || (mode == 3))) {
        actor->unk21C = 0;
    }
    if ((actor->unk25C & 1) && ((mode == 0) || (mode == 5))) {
        if (func_1505693C(actor, (s32)actor->pad259[2]) != 0) {
            actor->unk218 = (struct216 *)func_1507BB28(1, (s32)actor->unk233);
            actor->unk21C = 0;
            actor->unkA8 = actor->pad259[2] | 0x80;
            actor->unk222 = actor->pad259[2];
        }
    }
    if (actor->pad259[1])
        actor->unk44 = (u32)actor->pad259[1];
    if ((mode == 1) || (mode == 0xC) || (mode == 2) || (mode == 3) || (mode == 9) || (mode == 0xA) ||
        ((mode == 6) && !(actor->unk22C & 1))) {
        targetIndex = actor->unk222;
        target = &D_800CC2D0[targetIndex];
        goalX = target->x_position;
        goalZ = target->z_position;
        goalY = target->y_position;
        /* Lead a moving target using its current heading. */
        if (actor->unk223 == 0x10) {
            leadZ = func_1505A72C(target, actor);
            leadX = target->xz_velocity * (leadZ / (f32)(u32)actor->unk231);
            func_1505A184(target->unk76, leadX, 0.0f, &leadX, &leadZ, &leadY);
            goalX += leadX;
            goalZ += leadZ;
        }
        deltaX[0] = goalX - actor->x_position;
        deltaZ = goalZ - actor->z_position;
        distance = sqrtf((deltaX[0] * deltaX[0]) + (deltaZ * deltaZ));
        if ((mode == 1) && (actor->unk44 > 1.0f) && (sqrtf(rangeSquared) < (distance * D_80099458))) {
            actor->unk21C = 0;
        }
        if (actor->id != 0x16) {
            if ((mode == 1) && (actor->unk234 != 0) && ((distance < 370.0f) || (actor->id == 0x21)) &&
                ((s32)targetIndex < 4) && ((actor->xz_velocity > 15.0f) || (actor->id == 0x53))) {
                if (target->unk31C != NULL) {
                    target->unk31C->chased = 0xA;
                }
            }
            if ((mode == 2) && (distance < 470.0f) && ((s32)targetIndex < 4) &&
                (((actor->unk76 - target->unk76) - 0x4000) & 0x8000)) {
                if (target->unk31C != NULL) {
                    target->unk31C->chasing = 6;
                }
            }
        }
        if (mode != 9) {
            flags = actor->unk22C;
            if (mode != 10 && mode != 12)
                checkPath = 0;
            if ((flags & 0x80) &&
                (fabsf((actor->y_position - actor->unk28) - (target->y_position - target->unk28)) > 30.0f)) {
                actor->unk21C = 0;
            }
            if (actor->unk223 != 0xF) {
                if (func_1505693C(actor, (s32)actor->unk222) == 0) {
                    actor->unk21C = 0;
                }
            }
            if ((u16)actor->unk22E != 0) {
                triggerRadius = 0.0f;
            } else {
                if (actor->unk236 == 0) {
                    triggerRadius = (f32)(actor->pad23C * 8);
                } else if (actor->unk236 == 0xFF) {
                    triggerRadius = D_8009945C;
                } else {
                    triggerRadius = (f32)(actor->unk236 * 8);
                }
            }
            if (((mode == 1) || (mode == 6) || (mode == 0xA)) && (actor->unk234 != 0) &&
                (distance < triggerRadius)) {
                canTrigger = 1;
                if ((actor->id == 8) && (triggerRadius < fabsf(actor->y_position - target->y_position))) {
                    canTrigger = 0;
                }
                if (actor->pad22A != 0) {
                    triggerRadius = ((f32)(u32)actor->pad22A * 8.0f);
                    if ((D_800C3E78 != 0) &&
                        (fabsf(actor->y_position - *D_800CC2E8) < triggerRadius)) {
                        canTrigger = 0;
                    }
                }
                if (canTrigger != 0) {
                    bearing = func_1505A630(deltaX[0], -deltaZ, 0);
                    if ((actor->unk237 != 0) &&
                        (((((s32)(actor->unk76 - bearing) >> 8) + ((s32)actor->unk237 / 2)) & 0xFF) <
                         (s32)actor->unk237)) {
                        actor->unk218 = (struct216 *)func_1507BB28(2, (s32)actor->unk234);
                        actor->unk21C = 0;
                    }
                }
            }
        }
    }
    if (checkPath != 0) {
        cooldown = (u16)actor->unk22E;
        if (actor->unk235 != 0) {
            useFallback = 0;
        } else {
            useFallback = 1;
        }
        if (cooldown != 0) {
            if ((s32)D_800BE9A0 >= (s32)cooldown) {
                actor->unk22E = 0;
            } else {
                actor->unk22E = cooldown - D_800BE9A0;
            }
        }
        if (actor->unk241 != 0) {
            /* Keep a one-based slot so zero can mean no candidate. */
            nearestSlot = 0;
            candidate = D_800CC2D0;
            i = 0;
            bestDistance = (f32)(actor->unk23F * 8);
            do {
                if ((candidate->interaction_state != 0) && (actor->unk240 == candidate->id) &&
                    (candidate->unk2FA != 0)) {
                    dx = candidate->x_position - actor->x_position;
                    dz = actor->z_position - candidate->z_position;
                    scanDistance = sqrtf((dx * dx) + (dz * dz));
                    if (scanDistance < bestDistance) {
                        scanWidth = (s32)(settings->unk17 * 3) / 2;
                        bearing = func_1505A630(dx, dz, 0) >> 8;
                        if ((((((s32)actor->unk7A >> 8) - bearing) +
                              (scanWidth / 2)) &
                             0xFF) < scanWidth) {
                            nearestSlot = i + 1;
                            bestDistance = scanDistance;
                        }
                    }
                }
                i += 1;
                candidate++;
            } while (i != 0x19);
            if (nearestSlot != 0) {
                actor->unk218 = (struct216 *)func_1507BB28(0, (s32)actor->unk241);
                actor->unk21C = 0;
                actor->unk222 = nearestSlot - 1;
                actor->unkA8 = nearestSlot + 0x7F;
                actor->unk22E = 5;
                if (actor->unk242 != 0) {
                    target = &D_800CC2D0[nearestSlot];
                    /* nearestSlot is one-based. Resolve the paired script with the
                     * selected actor as the current resource owner. */
                    D_800D154C = target - 1;
                    target[-1].unk218 = (struct216 *)func_1507BB28(0, (s32)actor->unk242);
                    target[-1].unk21C = 0;
                    target[-1].unk222 = (u8)D_800C3E78;
                    D_800D154C = actor;
                }
            }
        }
        if (((u16)actor->unk22E == 0) && (mode != 4) && (mode != 7) &&
            (((useFallback == 0) && (actor->unk235 != 0)) ||
             ((useFallback == 1) && (actor->unk233 != 0) && !(actor->unk25C & 4)))) {
            if ((f32)(u32)((u8 *)settings)[0x18] <= actor->xz_velocity) {
                if (func_1505693C(actor, 0) != 0) {
                    playerSlot = 0;
                    dx = D_800CC2E4 - (f32)(s16)actor->pad1A4;
                    dz = (f32) * (s16 *)&actor->pad1A8 - D_800CC2EC;
                    if ((actor->id == 0x9E) && (actor->unk2E4 == 0)) {
                        rangeSquared = D_80099460;
                    }
                    playerDistanceSquared = (dx * dx) + (dz * dz);
                    if ((playerDistanceSquared < rangeSquared) && (playerDistanceSquared < D_80099464)) {
                        if (func_1505693C(actor, 0) != 0) {
                            heightUnits = actor->unk229;
                            if (heightUnits == 0xFF) {
                                scanDistance = sqrtf(rangeSquared);
                            } else {
                                scanDistance = (f32)(u32)heightUnits * 8.0f;
                            }
                            if ((D_800C3E78 != 0) &&
                                ((heightUnits == 0) ||
                                 (fabsf(actor->y_position - *D_800CC2E8) < scanDistance))) {
                                /* This actor uses a projected view instead of a heading test. */
                                if (actor->id == 0x9E) {
                                    func_1505A184(actor->unk7A, 9000.0f, actor->unkB8, &eyeX, &eyeZ, &eyeY);
                                    aimOffset = eyeX + actor->x_position;
                                    eyeX = aimOffset;
                                    distance = eyeZ + actor->z_position;
                                    eyeZ = distance;
                                    deltaZ = eyeY + actor->y_position;
                                    eyeY = deltaZ;
                                    func_15047390(view, actor->x_position, actor->y_position,
                                                  actor->z_position, aimOffset, deltaZ, distance, 0.0f, 1.0f,
                                                  0.0f);
                                    if (func_15049440(view, D_800CC2E4, *D_800CC2E8, D_800CC2EC, 80.0f, 80.0f,
                                                      0.0f, 4000.0f, 320.0f, 320.0f) != 0) {
                                        playerSlot = 1;
                                    }
                                } else {
                                    fieldWidth = settings->unk17;
                                    if (useFallback == 0) {
                                        /* The widened cone can exceed one byte. */
                                        fieldWidth *= 3;
                                    }
                                    bearing = func_1505A630(dx, dz, 0) >> 8;
                                    if (((((((s32)actor->unk7A >> 8) + actor->unk2CA) -
                                           bearing) +
                                          ((s32)fieldWidth / 2)) &
                                         0xFF) < (s32)fieldWidth) {
                                        playerSlot = 1;
                                    }
                                }
                            }
                        }
                    }
                    /* Read the stack byte again after selecting the script. */
                    if (*(u8 *)&playerSlot != 0) {
                        if (useFallback == 0) {
                            actor->unk218 = (struct216 *)func_1507BB28(3, (s32)actor->unk235);
                        } else {
                            actor->unk218 = (struct216 *)func_1507BB28(1, (s32)actor->unk233);
                        }

                        actor->unk21C = 0;
                        i = playerSlot;
                        actor->unk222 = i - 1;
                        actor->unkA8 = i + 0x7F;
                    }
                }
            }
        }
        if (mode != 9) {
            if ((mode == 6) || (mode == 0xC)) {
                target = &D_800CC2D0[actor->unk222];
                goalX = target->x_position;
                goalZ = target->z_position;
                goalY = target->y_position;
            } else {
                point = MOTION_PATH(actor->unk13F) + actor->unk21E;
                goalX = (f32)point[1].x;
                goalZ = (f32)point[1].z;
                goalY = (f32)point[1].y;
            }
            if ((mode == 5) || (mode == 6)) {
                if ((mode == 6) && (actor->unk22C & 1)) {
                    actor->unk86 = (u8)((s32)D_800CC2D0[actor->unk222].unk7A >> 8);
                }
                actor->unk86 += actor->unk257;
                offsetX = (f32)(u32)actor->unk258 * 16.0f;
                func_1505A184((actor->unk86 << 8) & 0xFFFF, offsetX, 0.0f, &offsetX, &offsetZ, &offsetY);
                goalX += offsetX;
                goalZ += offsetZ;
            }
        }
    }
    speed = actor->unk44;
    if ((mode != 7) && (mode != 8)) {
        goalX = goalX - actor->x_position;
        goalZ = actor->z_position - goalZ;
        goalY = actor->y_position - goalY;
        if ((mode == 6) && (actor->unk22C & 1) && ((fabsf(goalZ) + fabsf(goalX)) < 100.0f)) {
            speed = 0.0f;
            target = &D_800CC2D0[actor->unk222];
            goalX = target->x_position - actor->x_position;
            goalZ = actor->z_position - target->z_position;
            actor->unk78 = func_1505A630(goalX, goalZ, 0);
        } else if (speed >= 0.5f && !(actor->unkF4 & 0x40)) {
            actor->unk78 = func_1505A630(goalX, goalZ, 0);
        }
    }
    acceleration = (f32)(u32)actor->unk247 / 10.0f;
    horizontalSquared = (goalX * goalX) + (goalZ * goalZ);
    travel = horizontalSquared;
    if (actor->unk22C & 8) {
        travel = horizontalSquared + (goalY * goalY);
    }
    /* Convert the squared separation to distance for the arrival tests. */
    travel = sqrtf(travel);
    if ((mode != 4) && (mode != 7) && (mode != 8)) {
        oldHeading = actor->unk76;
        if (mode == 2) {
            actor->unk78 = actor->unk78 ^ 0x8000;
            if (!(actor->unkF4 & 0x4000)) {
                actor->unk78 = actor->unk78 + ((u32)((((s32)actor->unk21C / 100) & 0x20) - 0x10) << 8);
            }
        }
        if (actor->unk223 == 0x11) {
            actor->unk78 += (u32)((((s32)actor->unk21C / 100) & 0x10) - 8) << 9;
        }
        if ((actor->unkF4 & 0x200) && (*(f32 *)&actor->unk1F4 < 3.0f)) {
            turnLimit = 0;
            headTurnRate = 0;
        }
        arrivalRadius = (f32)(actor->unk23E * 8);
        turnAmount = func_15059B54(actor, turnLimit);
        if (mode != 0xD) {
            animation = (u8)actor->unk24F;
            if ((animation != 0) && ((mode != 0) || (arrivalRadius < travel))) {
                row = animation - 1;
                if ((s32)((u8 *)D_80099A3C)[row * 10] < (turnAmount & 0xFF)) {
                    actor->unk76 = oldHeading;
                    func_15056A00(actor, turnAmount, row);
                }
            }
        }
        if (mode == 0xD) {
            turnLimit = 0;
            headTurnRate = 0;
        }
        if (((s32)((u8 *)settings)[0x19] < (s32)turnAmount) && (mode != 2)) {
            speed = 0.0f;
            if ((actor->unk24A != 0) && (actor->xz_velocity > 15.0f)) {
                actor->unk218 = (struct216 *)func_1507BB28(6, actor->unk24A & 0xFF);
                actor->unk21C = 0;
                actor->unk222 = 0;
            }
        }
        if (((mode == 0) || (mode == 0xA)) && (travel < arrivalRadius)) {
            pathLength = D_800D2108[actor->unk13F] - 1;
            if (actor->unk21F != 0) {
                pathLength = actor->unk21F;
            }
            if (actor->unk22C & 4) {
                i = actor->unk21E & 0xFF;
                actor->x_position = (f32)MOTION_PATH(actor->unk13F)[i + 1].x;
                actor->unk1FC |= 8;
                actor->z_position = (f32)MOTION_PATH(actor->unk13F)[i + 1].z;
                if (actor->unk22C & 8) {
                    actor->y_position = (f32)MOTION_PATH(actor->unk13F)[i + 1].y;
                }
            }
            if (!(actor->unkF4 & 0x10)) {
                actor->unk21C = 0;
            }
            /* The cursor wraps as a byte before the path-length remainder. */
            actor->unk21E += actor->unk221;
            actor->unk21E += pathLength;
            actor->unk21E %= pathLength;
            if (actor->unk21E < actor->unk220)
                actor->unk21E = actor->unk220;
        }
        lookHeading = actor->unk78;
        if (actor->unkF4 & 0x20000) {
            target = &D_800CC2D0[actor->unk222];
            lookHeading = func_1505A630(target->x_position - actor->x_position,
                                        actor->z_position - target->z_position, 0);
        }
        turnAmount = func_150599C8(actor, headTurnRate, lookHeading);
        deceleration = (f32)(u32)actor->unk248 / 10.0f;
        if ((actor->unk3A != 0) && (actor->unk28 == 0.0f) && !(actor->unk3A & 3 & D_800D1548)) {
            actor->unk84.uh = 0xFF;
            actor->y_velocity = (f32)actor->unk3A;
        }
        if (actor->unkF4 & 1) {
            speed = 0.0f;
        }
        if ((actor->unk22C & 0x10) && (actor->unk28 == 0.0f)) {
            speed = 0.0f;
            acceleration = 1.0f;
        }
        if (actor->interaction_state == 1) {
            actor->unk44 = speed;
            return;
        }
        if (actor->unkF4 & 0x80000) {
            aimOffset = goalY + 70.0f;
            if (D_800BE9F0 == 0x26) {
                aimOffset = aimOffset - (45.0f * actor->y_scale);
            }
            func_1504C9E4(actor, (s8)((s16)func_1505A630(sqrtf(horizontalSquared), aimOffset, 0) / 200), 0U);
        } else if (actor->unk1D1 != 0) {
            func_1504C9E4(actor, 0, 0U);
        }
        if (actor->unkF8 & 0x40000) {
            speed = actor->unk44;
            func_1505A184(actor->unk78, speed, 0.0f, &velocityX, &velocityZ, &velocityY);
            if (speed < 1.0f || (((oldHeading - actor->unk78) + 0x4000) & 0x8000))
                rate = deceleration;
            else
                rate = acceleration;
            func_1505A250(velocityX, velocityZ, rate, (f32 *)&actor->pad174, (f32 *)&actor->pad178);
            actor->unk76 = func_1505A630(*(f32 *)&actor->pad174, -*(f32 *)&actor->pad178, 0);
            dx = *(f32 *)&actor->pad174;
            dz = *(f32 *)&actor->pad178;
            actor->xz_velocity = 2.0f * sqrtf((dx * dx) + (dz * dz));
        } else {
            func_1505A3A8(speed, actor, acceleration, deceleration, (u8)(s32)turnAmount);
        }

    } else {
        func_150599C8(actor, actor->unk1E6, actor->unk78);
        actor->unk76 = actor->unk78;
        actor->xz_velocity = speed;
    }
    func_1505841C(actor, acceleration);
    if ((actor->unk22C & 8) && !(actor->unk1FC & 8)) {
        pitch = (f32)(u32)func_1505A630(sqrtf(horizontalSquared), goalY, 0) * 0.0054931640625f;
        if (pitch > 180.0f) {
            pitch = pitch - 360.0f;
        }
        pitchStep = (pitch - actor->unkB8) * 0.25f;
        pitchLimit = (f32)(u32)turnLimit * 0.0054931640625f;

        if (pitchLimit < pitchStep) {
            pitchStep = pitchLimit;
        }
        if (pitchStep < -pitchLimit) {
            pitchStep = -pitchLimit;
        }
        actor->unkB8 = actor->unkB8 + pitchStep;
    }
}
#undef MOTION_PATH

// Matched with guarded floating-point and global-load register normalization.
void func_1505841C(struct127 *arg0, f32 arg1) {
    struct197 *temp_v0_2;
    f32 temp_f0;
    f32 temp_f1;
    s32 idx;

    temp_f0 = (((arg0->unk246 & 0x1F) << 8) + arg0->unk249) * D_80099468;
    if ((arg0->unk246 & 0x80) == 0) {
        if ((arg0->xz_velocity <= 1.0f) || (((arg0->unk22C & 0x10) != 0) && (arg0->unk28 == 0.0f))) {
            temp_f0 = arg1;
        } else {
            temp_f1 = (arg0->xz_velocity * (0.5f / arg0->xz_scale));
            temp_f0 = temp_f1 / (temp_f0 * 10.0f);
            temp_f0 += D_8009946C;

            if ((arg0->unk246 & 0x20) == 0) {
                temp_f0 += D_80099470;
            }
        }
    }
    if (arg0->unk223 == 0xD) {
        temp_f0 = (arg0->unk250 & 0x7F) * D_80099474;
    }
    if (arg0->unk246 == 0xFF) {
        temp_f0 = 0.0f;
    }
    func_1505E650(arg0, arg0->unk244, temp_f0, arg0->unk1D0, 0.0f, 0.0f, 0);

    if (arg0->unk246 == 0xFF) {
        idx = D_800419A0 << 4;
        temp_f0 = D_800418B0[idx];
        if (temp_f0 >= 0.0f) {
            temp_v0_2 = arg0->unk2D0;
            temp_v0_2->unk8 = (f32) ((temp_v0_2->unk18 * (32768.0f - temp_f0)) / 32768.0f);
        }
    }
}

/* Advance actor water physics and stun recovery using the retail motion-call ABI. */
void func_150585F0(struct127 *arg0, f32 unused_argument) {
    u16 recovery_heading;
    f32 motion_scale;

    (void)unused_argument;
    motion_scale = (f32)(u32)arg0->unk109 * D_80099478;
    func_1505A3A8(0.0f, arg0, 1.0f, motion_scale, 0);
    if (arg0->unk1CC < D_8009947C) {
        arg0->unk1CC = arg0->y_position;
    }
    if ((arg0->in_water != 0) && ((s32) arg0->in_water < 0xA)) {
        arg0->gravity = 0.0f;
        if (arg0->y_velocity < 60.0f) {
            arg0->y_velocity *= D_80099480;
        }
        if (((arg0->unk118 - 60.0f) + 40.0f) < arg0->y_position) {
            arg0->unk81 = (u8)0;
            arg0->unk83 = (u8)0;
            arg0->in_water = (u8)0U;
            arg0->unkB8 = 0.0f;
            arg0->gravity = 4.0f;
        }
    }
    if ((D_800BE616 == 0) || (arg0->interaction_state != 1)) {
        arg0->unk21C = (u16)0;
    }
    if (arg0->stunned != 0xFF) {
        if (arg0->stunned != 0xFE) {
            if ((arg0->health != 0) || (1 != arg0->interaction_state)) {
                arg0->stunned -= 1;
            }
        }
        arg0->unk10C -= D_800CC264;
        if ((arg0->unk28 < D_80099484) && ((arg0->unkF4 & 0x100) != 0)) {
            arg0->unk10C = (u16)0;
        }
        if ((s32) arg0->unk10C <= 0) {
            if (arg0->unk31C != 0) {
                arg0->unk31C->matrix_physics = (u8)0;
            }
            arg0->unk10C = (u16)0;
            func_1505E874(D_800C3E78, arg0);
        }
        if (arg0->stunned == 0) {
            arg0->xz_velocity = 0.0f;
            arg0->unk81 = (u8)0;
            arg0->unk76 = arg0->unk78 = arg0->unk7A;
            if (arg0->in_water != 0) {
                arg0->y_velocity = 0.0f;
                if (arg0->interaction_state == 1) {
                    func_1506B078();
                }
            } else if (arg0->interaction_state == 1) {
                arg0->unkF8 &= 0xFFFF7FFF;
                arg0->gravity = 4.0f;
            }
            if (arg0->unk238 != 0) {
                arg0->unk23A = arg0->unk238;
            }
        } else {
            if ((arg0->unk10B & 2) == 0) {
                recovery_heading = arg0->unk76;
                if ((arg0->unk10B & 4) != 0) {
                    recovery_heading ^= 0x8000;
                }
                arg0->unk80 = (u8)0xA;
                func_150599C8(arg0, 12, recovery_heading);
            }
        }
    }
}

extern f32 D_80099488, D_8009948C, D_80099490, D_80099494;
extern f32 D_80099498, D_8009949C, D_800994A0;
extern u8 D_800CBDD3;
typedef struct {
    s32 flags;
    u8 remainder[0x328];
} ActorFlags15058898;
/* These symbols address the flags field at the actor stride, with
 * D_800B8698 biased by 100 slots for the encoded owner number. */
extern ActorFlags15058898 D_800CC3C8[], D_800B8698[];

void func_1502178C(void *, s32, s32);
s32 func_150A3FC4(f32, f32, void *, s16 *, f32 *);
void func_1510E8BC(s32, s32, s32, s32, s32, s32, f32, f32, f32, f32, u16, s32, f32, f32, s32);
f32 func_1510F648(f32, f32, f32);
s32 func_15044380(f32, f32, f32, void *, s32, s32);
void func_150B9ED0(u8 *, f32, f32, u8, s32);
s32 func_1505DADC(struct127 *, u16 *, s32, u8, u8);

/* Resolve the actor's floor, then recheck it if wall collision moved the actor. */
void func_15058898(struct127 *actor, f32 oldY) {
    f32 floor;
    s32 flags;
    s32 slotOrAngle;
    s32 wallFlags;
    f32 x, z;
    u16 heading;

    actor->unk118 = D_80099488;
    func_1502178C(actor, 0, -1);
    if (actor->unkF8 & 0x8000) {
        if (actor->unk5 == 7) {
            actor->unk28 = 0.0f;
        } else {
            actor->unk28 = 1.0f;
        }
        return;
    }
    if (actor->unkF8 & 0x200000) {
        actor->unk180 = (s16)actor->unk224;
        return;
    }
    /* Only owner 100 overrides the initial cached-triangle flag. */
    flags = actor->unkF8 & 2;
    if (actor->unk13C >= 100) {
        slotOrAngle = actor->unk13C - 100;
        if (slotOrAngle == 0) {
            flags = D_800CC3C8[slotOrAngle].flags & 2;
        }
    }
    if (!flags || !func_150A3FC4(actor->x_position, actor->z_position, (void *)actor->pad188, (s16 *)&actor->unk18C, &floor)) {
        func_1510E8BC((s32)&actor->pad188, (s32)&actor->unk18C, (s32)&floor,
                      (actor->unkF8 & 8) ? (s32)&actor->unk118 : 0,
                      (s32)&actor->unk184, (s32)actor + 0x1A2, actor->x_position, actor->y_position,
                      actor->z_position, oldY, 0, (s32)actor, D_8009948C, actor->y_position,
                      actor->unkF8 & 0x4000000);
    } else if (actor->unkF8 & 8) {
        actor->unk118 = func_1510F648(actor->x_position, actor->y_position, actor->z_position);
    }

    /* The wall check uses the owner's flags except for actor type 0x9A. */
    wallFlags = actor->unkF8;
    if (actor->unk13C && actor->id != 0x9A) {
        wallFlags = D_800B8698[actor->unk13C].flags;
    }
    if ((wallFlags & 4) && !actor->unk13D) {
        if (actor->unk127 == 255 && actor->x_position == actor->old_x_position &&
            floor == actor->old_y_position && actor->unk28 == 0.0f && actor->z_position == actor->old_z_position) {
            goto finish;
        }
        x = actor->x_position;
        z = actor->z_position;
        if (actor->id == 0x1B || actor->id == 0x7E) D_800CBDD3 = 1;
        func_15044380(actor->old_x_position, actor->old_y_position, actor->old_z_position, actor, 1, 0);
        if (actor->id == 0x1B || actor->id == 0x7E) D_800CBDD3 = 0;
        if (x != actor->x_position || z != actor->z_position) {
            actor->unkF4 |= 0x10000;
            if (actor->unk24E) {
                if (actor->id == 12) {
                    func_150B9ED0((u8 *)actor, x, z, 255, 0);
                }
                actor->unk232 = actor->unk24E;
                actor->unk24E = 0;
                actor->unk218 = NULL;
                actor->unk7A = actor->unk76;
                actor->unk78 = actor->unk76;
            }
            flags = actor->unkF8;
            /* Reflect the heading before applying state-specific damping. */
            if (flags & 0x1000) {
                slotOrAngle = func_1505A630(actor->x_position - x, z - actor->z_position, 0);
                actor->unk76 = slotOrAngle - actor->unk76 + slotOrAngle + 0x8000;
                if (actor->interaction_state == 33) {
                    actor->xz_velocity *= D_80099490;
                } else if (actor->interaction_state == 38) {
                    actor->xz_velocity *= D_80099494;
                } else if (actor->interaction_state != 4 || !actor->unk103) {
                    actor->xz_velocity *= D_80099498;
                } else {
                    actor->xz_velocity *= D_8009949C;
                    actor->unk7A = actor->unk76;
                    if (func_1505DADC(actor, &heading, 0, actor->unk124 - 1, 20) != 255) {
                        actor->unk76 = heading;
                    }
                }
                if (actor->unk2CC && actor->xz_velocity > 5.0f) {
                    D_800D1580 = actor->unk2CC;
                    func_1506E5FC();
                }
                if (actor->interaction_state == 4) {
                    actor->unk102 = 0;
                    actor->gravity = 3.0f;
                }
                flags = actor->unkF8;
            }
            if (!(flags & 2) ||
                !func_150A3FC4(actor->x_position, actor->z_position, (void *)actor->pad188, (s16 *)&actor->unk18C, &floor)) {
                func_1510E8BC((s32)&actor->pad188, (s32)&actor->unk18C, (s32)&floor, (s32)&actor->unk118,
                              (s32)&actor->unk184, (s32)actor + 0x1A2, actor->x_position, actor->y_position,
                              actor->z_position, oldY, 0, (s32)actor, D_800994A0, actor->y_position,
                              actor->unkF8 & 0x4000000);
            }
        }
    }

finish:
    if (actor->unk255 && !actor->stunned && floor < actor->unk180 - (actor->unk256 << 3)) {
        actor->xz_velocity = actor->gravity = actor->y_velocity = 0.0f;
        actor->unk218 = (struct216 *)func_1507BB28(0, actor->unk255);
        actor->unk21C = 0;
        actor->unk255 = 0;
    } else {
        actor->unk180 = floor;
    }
}

void func_15058EA4(struct127 *arg0, f32 arg1, f32 arg2, f32 arg3, f32 arg4, f32 arg5, f32 arg6) {
    if (arg1 < arg0->y_position) {
        arg0->gravity = arg2;
    } else if (arg0->y_position < arg3) {
        arg0->gravity = arg4;
    }
    if (arg5 < arg0->y_velocity) {
        arg0->y_velocity = arg5;
    } else if (arg0->y_velocity < arg6) {
        arg0->y_velocity = arg6;
    }
}

void func_15058F24(struct127 *arg0, f32 arg1, f32 arg2) {
    f32 temp_f12;
    f32 temp_f14;
    f32 tmp;
    f32 temp_f16;

    temp_f12 = arg1;
    temp_f16 = 0.5f - arg1;
    if (arg1 >= 0.5f) {
        arg1 -= 0.5f;
    }
    temp_f14 = arg0->unk118 + 9.0f;
    if ((arg0->y_position < temp_f14) || ((arg0->in_water < 0x64) == 0)) {

        if (0) {};

        if (arg0->in_water == 0) {
            arg0->y_position = temp_f14;
            arg0->in_water = (u8)0x64U;
            arg0->gravity = temp_f16 * -6.0f;
            arg0->y_velocity *= temp_f12;
        } else {
            if ((temp_f14 + 100.0f) < arg0->y_position) {
                arg0->in_water = (u8)0U;
            }
            if (temp_f16 < 0.0f) {
                arg0->gravity = temp_f16 * -6.0f;
            } else {
                temp_f12 = arg0->y_position - ((temp_f14 + 10.0f) - (120.0f * arg1));
                if ((fabsf(temp_f12) < 2.0f) && (fabsf(arg0->y_velocity) < 2.0f)) {
                    tmp = temp_f12 * D_800994A4;
                    arg0->gravity = 1.0f;
                    arg0->y_velocity = 0.0f;
                    arg0->y_position -= tmp;
                } else {
                    if (temp_f12 > 0.0f) {
                        if (arg0->y_velocity > 0.0f) {
                            arg0->gravity = temp_f16 * 6.0f;
                            arg0->y_velocity *= 0.5f;
                        }
                    } else {
                        temp_f12 = temp_f16 * 80.0f;
                        if (arg0->y_velocity > temp_f12) {
                            arg0->y_velocity = temp_f12;
                        }
                        arg0->gravity = temp_f16 * -6.0f;
                    }
                }
            }
        }
        temp_f12 = -100.0f * arg1;
        if (arg0->y_velocity < temp_f12) {
            arg0->y_velocity = temp_f12;
        }
    }
}

void func_15059140(struct127 *arg0) {
    f32 sp2C;

    sp2C = 0.5f;
    D_800CC268 = 0;
    if ((arg0->unk13D == 0) || ((s32) arg0->unk21C < 0x10)) {
        if (arg0->unk223 != 8) {
            func_15059C84(arg0);
            func_1505A770(arg0);
        }
    }
    func_1505D6F0(arg0, D_800C3E78);
    func_15055E50(arg0, arg0->unk1E4);
    if (arg0->id == 8) {
        func_15056150(arg0);
    }
    if (arg0->unk13D < 0x64) {
        func_15058898(arg0, arg0->old_y_position);
    }
    if (arg0->unkF4 & 0x40000) {
        if (((arg0->unkF4 & 0x12000) != 0) || (D_800CC268 != 0)) {
            arg0->unk21C = 0U;
        }
    }
    if (arg0->unkB0 != 0) {
        func_15058F24(arg0, arg0->unkB0 * D_800994A8, 1.0f);
    }
    if (arg0->unkF8 & 0x20000) {
        func_15056258(arg0);
    }
    if (arg0->in_water != 0) {
        func_15059444(arg0);
    }
    if (arg0->id == 0xA) {
        arg0->unk180 = D_800994AC;
    }
    if ((arg0->unkF8 & 0x180000) != 0) {
        func_150511E8(arg0);
    }
    func_1505B5F8(arg0, arg0->unk180);
    if (((arg0->unkF4 & 0x1000) != 0) && (arg0->unk28 < D_800994B0)) {
        func_15056B08(arg0);
    }
    if (arg0->unkF8 & 0x80000) {
        sp2C = D_800994B4;
    }
    func_1505A250(0, 0, sp2C, &arg0->unk164, &arg0->unk168);
    if (arg0->unkD0 != 0) {
        func_1505C7D8(arg0, D_800C3E78);
    }
    if (arg0->unk13D == 0) {
        if (D_800BE9A0 >= arg0->unk10F) {
            arg0->unk10F = 0U;
        } else {
            arg0->unk10F -= D_800BE9A0;
        }
    }
    if (arg0->unk107 != 0) {
        arg0->unk107 -= 1;
    }
    if (arg0->immune != 0xFF) {
        if (D_800BE9A0 >= arg0->immune) {
            arg0->immune = 0U;
        } else {
            arg0->immune -= D_800BE9A0;
        }
    }
}

void func_150593C4(struct127 *arg0, u16 arg1, f32 arg2, f32 arg3) {
    f32 sp2C;
    f32 sp28;
    f32 sp24;

    func_1505A184(arg1, arg2, 0, &sp2C, &sp28, &sp24);
    arg0->unk16C += (sp2C - arg0->unk16C) * arg3;
    arg0->unk170 += (sp28 - arg0->unk170) * arg3;
}

void func_15059444(struct127 *arg0) {
    s32 sp1C;
    s32 phi_v0;
    s32 tmp;

    sp1C = -1;

    switch (D_800BE9F0) {
        case 4:
            func_150593C4(arg0, 0x4000, 50.0f, 0.05999999865889549f);
            break;
        case 6:
            sp1C = func_15083E0C(28);
            break;
        case 41:
            if (func_150A29C8(D_800C3E78, 0x4028) == 0) {
                phi_v0 = 12;
            } else if (func_150A29C8(D_800C3E78, 0x400E) == 0) {
                phi_v0 = 10;
            } else if (func_150A29C8(D_800C3E78, 0x400D) == 0) {
                phi_v0 = 9;
            } else {
                phi_v0 = 6;
            }
            sp1C = func_15083E0C(phi_v0);
            // FIXME: fakematch to force regalloc
            dummy_label_858530:;
            break;
        case 43:
            sp1C = func_15083E0C(18);
            break;
        case 65:
            if (func_150A29C8(D_800C3E78, 0x401F) == 0) {
                phi_v0 = 27;
            } else {
                phi_v0 = 26;
            }
            sp1C = func_15083E0C(phi_v0);
            break;
    }

    if (sp1C != -1) {
        func_150611E8(arg0, sp1C);
    }
}

void func_1505959C(struct127 *arg0, s32 arg1) {
    struct252 *temp_v0;
    s32 *temp_v1;
    s32 phi_v1;

    arg0->unkF8 &= 0xFF7FFFFF;
    arg0->unk13D = arg1 + 100;
    arg0->unk21C = 0;
    arg0->gravity = 4.0f;
    arg0->unk25C &= ~8;

    D_800CC2D0[arg1].unk83 = 0xFF;
    D_800CC2D0[arg1].disable_run = 0xFF;
    phi_v1 = 0;
    if (arg0->id == 0x57) {
        phi_v1 = 1;
    }
    if (D_800CC2D0[arg1].id == 0x9B) {
        phi_v1 = 2;
    }
    if (arg0->id == 0x5E) {
        phi_v1 = 3;
    }
    if (arg0->id == 0x3C) {
        phi_v1 = 4;
        D_800CC2D0[arg1].unk13C = (u8)0;
        D_800CC2D0[arg1].unk76 = func_1505A630(arg0->x_position - D_800CC2D0[arg1].x_position, D_800CC2D0[arg1].z_position - arg0->z_position, 0);
    }
    if (arg0->id == 0x89) {
        phi_v1 = 5;
    }
    func_1505E650(&D_800CC2D0[arg1], D_800860C0[phi_v1], D_800860CC[phi_v1], 0.0f, 0.0f, 0.0f, 0);
    arg0->stunned = 0xFE;
    arg0->unk105 = 0;
    arg0->unk106 = func_1505E7CC(D_800860E4[phi_v1], arg0);
    arg0->unk84.uh = 0xFFFF;
    func_1505E874(D_800C3E78, arg0);
    temp_v1 = (s32*)D_800D1588[arg0->id];
    if (temp_v1 != 0) {
        temp_v0 = (struct252 *)*(temp_v1 - 2);
        if ((temp_v0 != 0) && ((temp_v0[arg0->unk106].unk15 & 2) != 0)) {
            arg0->unk7A = D_800CC2D0[arg1].unk7A;
        }
        if ((temp_v0 == 0) || ((temp_v0[arg0->unk106].unk15 & 1) == 0)) {
            arg0->unk13E = (arg0->unk7A - D_800CC2D0[arg1].unk7A) >> 8;
        } else {
            arg0->unk13E = 0;
        }
    } else {
        arg0->unk13E = (arg0->unk7A - D_800CC2D0[arg1].unk7A) >> 8;
    }
}
/* Select an eligible player before requesting the actor interaction. */
void func_150597FC(struct127 *actor) {
    s32 count;
    u32 mask;
    s32 index;
    struct127 *player;
    struct126 *attachment;

    count = D_8008FD8C;
    mask = (u32)D_800CC268;
    for (index = 0; index < count; index++) {
        player = &D_800CC2D0[index];
        /* The declared object table bounds every defined shift below 32. */
        if ((mask & (1u << index)) != 0 && player->unk13C == 0 &&
            player->disable_run == 0 && player->interaction_state == 1 &&
            player->stunned == 0 && player->unk127 != 0xFF) {
            break;
        }
    }
    if (index == count) return;
    player = &D_800CC2D0[index];
    if (player->unk13C != 0) return;
    attachment = player->unk31C;
    if (attachment->unk27 == 0 && player->health != 0 && actor->unk13D == 0 &&
        (actor->stunned != 0 || (actor->unk25C & 0x1000) != 0 || actor->id == 0x57) &&
        actor->unk28 == 0.0f && player->unk28 == 0.0f &&
        (actor->unk25C & 8) != 0 && attachment->unk19B == 0) {
    /* Retail reads one byte here, although the shared view retains a word. */
    if (actor->id == 0xA9 && ((u8 *)player)[0x128] != 0) return;
    if (actor->id == 0xA8 && ((u8 *)player)[0x128] == 0) return;
    player->xz_velocity = 0.0f;
    player->unk13C = D_800C3E78 + 100;
    attachment->unk18 = 0;
    func_1505959C(actor, index);
    }
}
/* Return the acceleration-limited error before applying the facing rate.
 * The body turn owns the previous step at unk1EC. */
u8 func_150599C8(struct127 *actor, u8 rate, u16 target) {
    s32 limit = ((rate << 8) + actor->unk1E8) * D_800CC264 / 100;
    s16 delta = target - actor->unk7A;
    s16 direction;

    if (actor->unk1EA) {
        s32 change = actor->unk1EA * D_800CC264 / 100;
        s16 upper = actor->unk1EC + change;
        s16 lower = actor->unk1EC - change;

        if (upper < delta) delta = upper;
        if (delta < lower) delta = lower;
    }
    direction = delta;
    if (delta < 0) delta ^= 0xFFFF;
    if (delta < limit) limit = delta;
    if (!(actor->unkF4 & 1) && actor->unk80) {
        if (direction < 0) {
            actor->unk7A -= limit;
        } else {
            actor->unk7A += limit;
        }
    }
    return delta >> 8;
}

/* Report the original heading error even when the turn is limited or locked.
 * Retail uses the one's complement for negative deltas, so -1 gives zero. */
u8 func_15059B54(struct127 *actor, u16 limit) {
    s16 delta = actor->unk78 - actor->unk76;
    s16 error = delta;
    s16 direction;

    if (delta < 0) error = delta ^ 0xFFFF;
    if (actor->unk1EA) {
        s32 change = actor->unk1EA * D_800CC264 / 100;
        s16 upper = actor->unk1EC + change;
        s16 lower = actor->unk1EC - change;

        if (upper < delta) delta = upper;
        if (delta < lower) delta = lower;
    }
    direction = delta;
    if (delta < 0) delta ^= 0xFFFF;
    if (delta < limit) limit = delta;
    if (!(actor->unkF4 & 1)) {
        if (direction < 0) {
            actor->unk76 -= limit;
            actor->unk1EC = -limit;
        } else {
            actor->unk76 += limit;
            actor->unk1EC = limit;
        }
    }
    return error >> 8;
}

typedef struct { f32 a[3], b[3], c[3]; } PlanePoints;
void func_15049350(PlanePoints points);

/* Integrate velocity and external offsets, preserving travel
 * distance when projecting movement onto the contact plane. */
void func_15059C84(struct127 *actor) {
    f32 dx, dz, dy;
    f32 speed;
    u16 yaw;
    union { PlanePoints plane; f32 v[3][3]; } tri;
    s32 i;
    f32 slope, horizontal, length;

    speed = actor->xz_velocity;
    yaw = actor->unk76;
    if (D_800D1548 == 1) return;
    if (actor->unk1FC & 8) {
        actor->unk1FC &= ~8;
        return;
    }
    if (actor->unk127 != 255 && *(s16 *)((u8 *)actor->unk31C + 0x46) > 0) {
        yaw += *(u16 *)((u8 *)actor->unk31C + 0x10);
        actor->unk7A = yaw;
    }
    if (actor->xz_velocity < 1.0f && actor->xz_velocity >= 0.0f && !(actor->unk1FC & 1)) {
        if (actor->unk7E < 250) actor->unk7E++;
        if (actor->unk164 == 0.0f && actor->unk168 == 0.0f && actor->unk16C == 0.0f && actor->unk170 == 0.0f) {
            *(f32 *)&actor->unk1F4 = 0.0f;
            return;
        }
    } else {
        actor->unk7E = 0;
    }

    /* The pitch argument shares storage with the X output. */
    if ((actor->in_water && (!actor->unk31C || !((u8 *)actor->unk31C)[0x21])) || (actor->unk22C & 8)) {
        dx = actor->unkB8;
        if (dx > 90.0f) dx = 90.0f;
        else if (dx < -90.0f) dx = -90.0f;
    } else {
        dx = 0.0f;
    }

    /* This actor variant stores the previous speed as a float at 0x1F4. */
    if (actor->unk1FC & 1) {
        actor->unk1FC &= ~1;
        if (D_800D1550) {
            speed = 2.0f * ((*(f32 *)&actor->unk1F4 * actor->xz_scale) / D_800D1550);
        }
        *(f32 *)&actor->unk1F4 = actor->xz_velocity;
        yaw = actor->unk7A;
    }
    *(f32 *)&actor->unk1F4 = speed;
    func_1505A184(yaw, speed, dx, &dx, &dz, &dy);
    dx += actor->unk164 + actor->unk16C;
    dz += actor->unk168 + actor->unk170;
    if (actor->in_water == 10) dy = 0.0f;
    if ((actor->interaction_state != 1 || !((u8 *)actor->unk31C)[0x4F]) &&
        actor->unk28 <= 0.0f && !actor->in_water && !(actor->unk22C & 8)) {
        /* Three packed signed XYZ triples start at offset 0x18C. */
        for (i = 0; i < 3; i++) {
            tri.v[i][0] = ((s16 *)((u8 *)actor + 0x18C))[i * 3];
            tri.v[i][1] = ((s16 *)((u8 *)actor + 0x18C))[i * 3 + 1];
            tri.v[i][2] = ((s16 *)((u8 *)actor + 0x18C))[i * 3 + 2];
        }
        func_15049350(tri.plane);
        if (D_800CC214 != 0.0f) {
            slope = (-D_800CC210 * dx - D_800CC218 * dz) / D_800CC214;
            if (slope > 4.0f || actor->interaction_state != 1 || ((u8 *)actor->unk31C)[0x4E] != 2) {
                length = sqrtf(dx * dx + dz * dz + slope * slope);
                if (length != 0.0f) {
                    horizontal = sqrtf(dx * dx + dz * dz);
                    dx = dx * horizontal / length;
                    dy = slope * horizontal / length;
                    dz = dz * horizontal / length;
                }
            }
        }
    }
    dx *= D_800D1550;
    dz *= D_800D1550;
    dy *= D_800D1550;
    actor->x_position += dx;
    actor->z_position += dz;
    actor->y_position += dy;
}
/* Form X/Z/Y offsets with captured pitch and yaw trig results. */
void func_1505A184(u16 yaw, f32 distance, f32 pitch, f32 *x, f32 *z, f32 *y) {
    f32 cosine;
    f32 sine;
    f32 yawAngle;

    distance *= 0.5f;
    pitch *= D_800994B8;
    *y = func_150AD78C(pitch) * -distance;
    distance = func_150AD780(pitch) * distance;
    yawAngle = (f32)(u32)yaw * D_800994BC;
    cosine = func_150AD780(yawAngle);
    sine = func_150AD78C(yawAngle);
    *x = cosine * distance;
    *z = -sine * distance;
}
/* Approach a float pair along its normalized delta, with per-axis clamps. */
void func_1505A250(f32 target_x, f32 target_z, f32 rate, f32 *x, f32 *z) {
    f32 delta_x;
    f32 delta_z;
    f32 distance;
    f32 step_x;
    f32 step_z;

    delta_x = target_x - *x;
    delta_z = target_z - *z;
    if ((delta_x == 0.0f) && (delta_z == 0.0f)) {
        return;
    }
    distance = sqrtf(delta_x * delta_x + delta_z * delta_z);
    rate *= D_800D1550;
    step_x = fabsf(delta_x / distance * rate);
    step_z = fabsf(delta_z / distance * rate);
    if (delta_x >= 0.0f) {
        *x = *x + step_x;
        if (*x > target_x) {
            *x = target_x;
        }
    } else {
        *x = *x - step_x;
        if (*x < target_x) {
            *x = target_x;
        }
    }
    if (delta_z >= 0.0f) {
        *z = *z + step_z;
        if (*z > target_z) {
            *z = target_z;
        }
    } else {
        *z = *z - step_z;
        if (*z < target_z) {
            *z = target_z;
        }
    }
}

/* Approach the actor target speed using state-dependent acceleration and braking. */
void func_1505A3A8(f32 target_speed, void *actor_pointer, f32 acceleration, f32 deceleration, u8 magnitude) {
    struct127 *actor = actor_pointer;

    deceleration *= D_800D1550;
    acceleration *= D_800D1550;
    if (D_800CC27C != 0 && actor->unk28 < 5.0f && actor->interaction_state != 30) {
        acceleration = 0.0f;
    }
    if (actor->interaction_state == 1) {
        if (actor->in_water != 0) {
            deceleration *= D_800994C0;
            acceleration = 2.0f;
        }
        if (actor->unkA8 != 0) {
            deceleration *= 0.25f;
        }
        if (actor->unk81 != 0) {
            if (actor->unk81 & 0x40) {
                if (actor->unk81 & 0x20) {
                    deceleration = 0.0f;
                } else {
                    deceleration = D_800994C4;
                }
            } else {
                deceleration *= D_800994C8;
                if (magnitude >= 46) {
                    acceleration *= 0.5f;
                }
                if (magnitude >= 91) {
                    target_speed *= 0.5f;
                }
            }
        }
        if (actor->unkAE != 0) {
            deceleration *= D_800994CC;
        }
    }
    if (target_speed < 0.0f) {
        if (actor->xz_velocity > 0.0f) {
            deceleration += acceleration;
        } else {
            deceleration = acceleration;
        }
    } else if (actor->xz_velocity < 0.0f) {
        acceleration += deceleration;
    }
    if (target_speed < actor->xz_velocity) {
        actor->xz_velocity = actor->xz_velocity - deceleration;
        if (actor->xz_velocity < target_speed) {
            actor->xz_velocity = target_speed;
        }
    } else {
        if (actor->xz_velocity > target_speed - 1.0f) {
            acceleration *= D_800994D0;
        }
        actor->xz_velocity = actor->xz_velocity + acceleration;
        if (target_speed < actor->xz_velocity) {
            actor->xz_velocity = target_speed;
        }
    }
}
f32 func_1505A5CC(struct49 *arg0) {
    f32 x, y;
    f32 ret;

    // regalloc nonsense
    ret = arg0->unk2;
    x = ret;
    y = arg0->unk3;

    x = sqrtf(x*x + y*y) * D_800994D4;
    ret = x;

    if (ret > 35.0f) {
        ret = 35.0f;
    }

    return ret;
}

u16 func_1505A630(f32 arg0, f32 arg1, s32 arg2) {
    return ((u16) (u32) (func_150484A0(-arg0, arg1) * D_800994D8)) + 16384;
}

f32 func_1505A6F8(struct127 *arg0, struct127 *arg1) {
    f32 x, z;

    x = arg0->x_position - arg1->x_position;
    x *= x;
    z = arg0->z_position - arg1->z_position;
    z *= z;
    return sqrtf(x + z);
}

// distance between two objects?
f32 func_1505A72C(struct127 *arg0, struct127 *arg1) {
    f32 x, y, z;

    x = arg0->x_position - arg1->x_position;
    x *= x;
    z = arg0->z_position - arg1->z_position;
    z *= z;
    y = arg0->y_position - arg1->y_position;
    y *= y;
    return sqrtf(x + z + y);
}
extern f32 D_800994DC;

/* Advance height and vertical velocity before clamping falling speed. */
void func_1505A770(struct127 *actor) {
    s32 steps;
    s32 index;
    f32 decrement;

    if (actor->unk28 != 0.0f || actor->y_velocity > 0.0f) {
        decrement = actor->gravity * D_800994DC;
        steps = (s32)(D_800D1550 / D_800994DC);
        for (index = 0; index < steps; index++) {
            actor->y_velocity -= decrement;
            actor->y_position += actor->y_velocity * 0.05f;
        }
        if (actor->y_velocity < -500.0f) {
            actor->y_velocity = -500.0f;
        }
    } else {
        actor->y_velocity -= actor->gravity * D_800D1550;
        actor->y_position += actor->y_velocity * D_800D1550 * 0.5f;
        if (actor->y_velocity < -500.0f) {
            actor->y_velocity = -500.0f;
        }
    }
}

/* Resolve floor contact, fall damage and vertical rebound.
 * func_1504CB98 passes the floor height from actor offset 0x180. */
void func_1505A9AC(struct127 *actor, f32 floorY) {
    f32 clearance;
    f32 fallLimit;
    u8 bounceFlags;
    u8 normalLanding;
    s32 headingDelta;
    f32 surfaceDistance;
    u8 runDelay;
    s32 fatalEffect;
    s32 fallAnimation;
    s32 specialFlags;
    f32 animationRate;
    s32 tookDamage;
    u8 linkedResponse;
    struct127 *linked;
    f32 fatalDrop;

    bounceFlags = 0;
    normalLanding = 1;
    clearance = actor->y_position - floorY;
    if (actor->unk31C->pad4F[0] != 0) {
        if (clearance < 0.0f) {
            actor->unk1CC = floorY;
            clearance = 0.0f;
        }
        actor->unk28 = clearance;
        surfaceDistance = (actor->y_position - (actor->unk118 - 34.0f));
        if (surfaceDistance < 70.0f) {
            if (actor->y_velocity < 18.0f) {
                if (actor->y_velocity > -25.0f) {
                    actor->unk31C->pad4F[0] = 2;
                }
                if (surfaceDistance < 0.0f) {
                    if (actor->y_velocity < -12.0f) {
                        actor->unk81 = 0;
                        if (actor->y_velocity < -25.0f) {
                            actor->xz_velocity *= D_800994E8;
                            actor->y_velocity = -30.0f;
                        }
                        actor->y_velocity *= D_800994EC;
                    }
                    actor->gravity = D_800994F0;
                    return;
                }
                if ((actor->y_velocity > 10.0f) && (actor->y_velocity < 25.0f)) {
                    actor->y_velocity = 10.0f;
                }
                actor->gravity = D_800994F4;
            }
        }
    } else {
        if (actor->unk65 != 0) {
            if (clearance < 0.0f) {
                actor->unk1CC = floorY;
                clearance = 0.0f;
                actor->y_position = floorY;
            }
            actor->unk28 = clearance;
            return;
        }
        if (clearance < 0.0f) {
            runDelay = 0;
            if (actor->in_water == 0) {
                actor->unk137 = 0;
                actor->gravity = 5.0f;
            }
            if (actor->in_water == 0) {
                actor->unk31C->unk55 = 4;
            }
            if (actor->unk28 > 0.0f) {
                actor->unk31C->pad4F[2] = 1;
                actor->unk31C->unk31 = 0;
            }
            actor->unk100 &= 0xFD;
            if ((((u32) actor->unk184 >> 0xC) & 0xF) == 1) {
                if (D_800BE9F0 == 0x14) {
                    func_1513783C((u8 *) actor, 0xFFU, 1);
                    func_1507CD64(actor, 8);
                    return;
                }
                func_15055C88(actor);
                return;
            }
            /* Large drops use a separate landing animation and damage path. */
            fallLimit = 600.0f;
            if (D_800BE9F0 == 0x43) {
                fatalDrop = 1000.0f;
            } else {
                fatalDrop = fallLimit * 3.0f;
            }
            if ((actor->unk1CC - actor->y_position) > fallLimit) {
                if ((actor->unk31C->unk120 == 0) && (actor->unk31C->unk78 != 1)) {
                    animationRate = D_800994F8;
                    actor->unk31C->unk95 = 0;
                    fatalEffect = 0;
                    actor->unk31C->pad4F[2] = 2;
                    specialFlags = 0;
                    tookDamage = 0;
                    fallAnimation = 0x30;
                    if (D_800BE9F0 != 0x29) {
                        /* Retail masks the equality result, so upper surface bits matter. */
                        if (((((u32) actor->unk184 >> 0xC) & 0xF) == 2) || ((actor->unk184 == 0x13) & 0x1F)) {
                            fallAnimation = 0xC8;
                            func_15060B70(0x1B8, actor);
                            animationRate = 1.0f;

                        } else {
                            if (actor->health != 0) {
                                if (actor->unk31C->unk78 == 0x21) {
                                    specialFlags = 1;
                                }
                                if (actor->id == 0x75) {
                                    specialFlags |= 2;
                                }
                            }
                            if ((actor->unk1CC < D_800994FC) && (fatalDrop < (actor->unk1CC - actor->y_position))) {
                                if (!(specialFlags & 2)) {
                                    actor->health = 0;
                                    if ((actor->unk184 & 0x1F) != 0xE) {
                                        func_1513783C((u8 *) actor, 0xFFU, 1);
                                        fatalEffect = 1;
                                    }
                                } else {
                                    tookDamage = 1;
                                    if (actor->health != 0) {
                                        actor->health = actor->health - 1;
                                    }
                                }
                            }
                            if (specialFlags == 0) {
                                actor->stunned = 8;
                                if (actor->health != 0) {
                                    actor->health = actor->health - 1;
                                }
                            }
                            if (specialFlags & 1) {
                                animationRate = 1.0f;
                                fallAnimation = 0x19D;
                            } else if (specialFlags & 2) {
                                if (tookDamage != 0) {
                                    fallAnimation = 0x27;
                                } else {
                                    fallAnimation = 9;
                                }
                            } else if (actor->health != 0) {
                                fallAnimation = 0x27;
                            }
                            if ((fallAnimation == 0x27) && (actor->unk31C->unk78 == 0x25)) {
                                fallAnimation = 0x1AA;
                            }
                        }
                    }
                    if (fatalEffect == 0) {
                        func_1505E650(actor, fallAnimation, animationRate, 2.0f, 6.0f, 0.0f, 0);
                    }
                    actor->stunned = 0;
                    actor->unk83 = 0xFF;
                    actor->disable_run = 0xFE;
                    if (specialFlags != 0) {
                        actor->unk228 = 0xA;
                    } else {
                        actor->unk228 = 0x1E;
                    }
                    actor->unk28 = 0.0f;
                    actor->unk76 = actor->unk7A;
                    actor->unk100 &= 0x8B;
                    actor->y_position = floorY;
                    actor->unkA9 = 0;
                    actor->y_velocity = -4.0f;
                    actor->unk1CC = floorY;
                    if (fatalEffect == 0) {
                        func_15174690((s32) D_800C3E78, 0, 0x1F, 0, 0x199, 4, 0xAA, 0xFF, 0);
                        return;
                    }
                    func_1507CD64(actor, 8);
                    return;
                }
            }
            actor->unk1CC = floorY;
            if (actor->in_water != 0) {
                actor->y_position = floorY;
                actor->unk28 = 0.0f;
                return;
            }
            if (actor->stunned == 0) {
                if ((actor->unk7F == 0) && (actor->xz_velocity < 9.0f)) {
                    actor->unk76 = actor->unk7A;
                }
                headingDelta = ((s32)(actor->unk76 - actor->unk7A) >> 8) & 0xFF;
                if (headingDelta >= 0x81) {
                    headingDelta = -headingDelta & 0xFF;
                }
                if ((actor->unk7F == 0) && (headingDelta < 0x50)) {
                    actor->unk7F = 0xA;
                }
                if (actor->unkA9 == 2) {
                    linkedResponse = 0;
                    if (actor->unk274 != 0) {
                        /* Linked actors use a one-based slot number. */
                        linked = &D_800CC2D0[actor->unk274 - 1];
                        if (linked->unk24C != 0) {
                            linkedResponse = 1;
                            linked->unk218 = 0;
                            linked->unk232 = linked->unk24C;
                        }
                    }
                    actor->xz_velocity = 0.0f;
                    actor->unk83 = 0xFF;
                    runDelay = 0xFF;
                    func_1505E650(actor, 0x4BU, 1.0f, 2.0f, 0.0f, 0.0f, 0);
                    if ((s32) D_800C3E78 < 4) {
                        actor->unk31C->unk57 = 1;
                    }
                    if (linkedResponse == 0) {
                        func_15060A9C(0x19, actor);
                    }
                } else {
                    s32 landingAnimation;
                    landingAnimation = 0;
                    if ((s32) actor->unk28 > 0) {
                        if ((actor->unk31C->unk11A != 1) && (actor->unk31C->unk11A != 3) &&
                            (actor->unk31C->unk4E == 0) &&
                            ((actor->unk100 & 0x10) || (!(actor->unk100 & 8) &&
                             (((actor->unk44 == 0.0f) && (actor->unkA8 == 0)) || (actor->unk100 & 4))))) {
                            if ((actor->unk100 & 0x10) != 0) {
                                actor->unk83 = 8;
                                if (!(actor->unk100 & 0x40)) {
                                    actor->xz_velocity = 0.0f;
                                    actor->unk83 = 0xD;
                                    runDelay = 5;
                                }
                            } else if (actor->unk100 & 4) {
                                actor->xz_velocity *= D_80099500;
                                actor->unk83 = 0x14;
                            } else {
                                actor->xz_velocity = 0.0f;
                                actor->unk83 = 0x10;
                            }
                            if ((actor->unk31C->unk78) == 0x21) {
                                landingAnimation = 0x19D;
                            } else if ((actor->unk31C->unk78) == 0x25) {
                                landingAnimation = 0xD8;
                            } else {
                                landingAnimation = 0x36;
                            }
                        }
                    }
                    if (((actor->unk84.uh) == 0x3B) || ((actor->unk84.uh) == 0x3C)) {
                        u32 surface = actor->unk184 & 0x1F;
                        runDelay = 0xFE;
                        normalLanding = 0;
                        actor->unk83 = 0xFF;
                        if ((surface == 0xA) || (surface == 0xB) || (surface == 0xC) || (surface == 0xF) || (surface == 0x13)) {
                            landingAnimation = 0xC8;
                            func_15060B70(0x1B8, actor);
                        } else if ((surface == 1) || (surface == 2) || (surface == 7) || (surface == 0x11)) {
                            landingAnimation = 0xC8;
                            func_15060B70(0xA7, actor);
                        } else {
                            landingAnimation = 0x27;
                            func_15060B70(0xA7, actor);
                        }
                    }
                    if ((landingAnimation != 0) && !(actor->unk100 & 0x20)) {
                        func_1505E650(actor, landingAnimation, 1.0f, 2.0f, 0.0f, 0.0f, 0);
                    }
                    if (!(actor->unk100 & 0x80)) {
                        actor->unk100 = 1;
                    }
                    if (normalLanding == 0) {
                        actor->unk100 = 0x90;
                    }
                }
                if ((actor->unk28 > 0.0f) && !(actor->unk100 & 8)) {
                    if (D_800CC27C != 0) {
                        if (actor->xz_velocity > 20.0f) {
                            actor->xz_velocity = 20.0f;
                        }
                    } else if (actor->unk110 == 0) {
                        actor->unk164 = 0.0f;
                        actor->unk168 = 0.0f;
                    }
                    actor->disable_run = runDelay;
                    if ((actor->unk31C->unk4E == 1) && (actor->y_velocity < -10.0f)) {
                        bounceFlags = 2;
                    }
                }
                actor->unkA9 = 0;
            }
            if (!(actor->unk100 & 8)) {
                clearance = 0.0f;
            } else {
                clearance = D_80099504;
            }
            actor->y_position = floorY;
            if ((actor->stunned == 0) && !(bounceFlags & 2)) {
                actor->y_velocity = -4.0f;
            } else {
                if (actor->unkF4 & 0x80) {
                    actor->y_velocity = -20.0f;
                } else {
                    if (actor->y_velocity > -10.0f) {
                        actor->y_velocity = 0.0f;
                    } else {
                        actor->y_velocity = (actor->y_velocity) * -0.5f;
                        if (actor->y_velocity > 28.0f) {
                            actor->y_velocity = 28.0f;
                        }
                    }
                }
                if (actor->unk109 != 0) {
                    actor->xz_velocity *= D_80099508;
                }
            }
            actor->unk81 = 0;
            if ((s32) actor->unk7F < 0xFA) {
                actor->unk7F = actor->unk7F + 1;
            }
            actor->unk100 &= 0x9F;
        } else {
            if ((clearance < 1.0f) && (actor->unk28 > 0.0f)) {
                clearance = 1.0f;
            }
        }
        if (clearance > 20.0f) {
            actor->unk7F = 0;
        }
        if (actor->in_water != 0) {
            actor->unk1CC = actor->y_position;
        }
        actor->unk28 = clearance;
    }
}


extern f32 D_8009950C, D_80099510, D_80099514;

/* Keep the previous floor separation for the landing effect and bounce tests. */
void func_1505B5F8(struct127 *actor, f32 floorY) {
    f32 previous = actor->unk28;
    f32 restitution;

    if (actor->unkF8 & 0x8000) return;
    if (actor->unk252 && actor->unk253 * 8 < actor->unk1CC - actor->y_position &&
        !actor->stunned) {
        actor->stunned = 0xFE;
        actor->unk105 = 0;
        actor->unk106 = func_1505E7CC(actor->unk252, actor);
        actor->unk84.uh = 0xFF;
        func_1505E874(D_800C3E78, actor);
        actor->y_position = actor->old_y_position;
    }
    actor->unk28 = actor->y_position - floorY;
    if (actor->y_position <= floorY) {
        actor->unkF4 |= 0x8000;
        if (D_800B0DF0->unk13 && previous != 0.0f) {
            func_15174690(D_800C3E78, 0, 4096 / D_800B0DF0->unk13, 0, 0x199, 4, 0xAA, 0xFF, 0);
        }
        actor->y_position = floorY;
        actor->unk28 = 0.0f;
        if (!actor->stunned && (actor->unkF8 & 0x10000)) return;
        if (actor->interaction_state == 1) {
            if (actor->y_velocity < -6.0f) actor->y_velocity = -6.0f;
            return;
        }
        if (actor->unk1CC - actor->y_position > 450.0f && actor->health > 0 &&
            actor->unk144 && !(actor->unk144->unkE & 0x80)) {
            actor->health--;
        }
        actor->unk1CC = floorY;
        if (!actor->stunned && actor->gravity > 0.5f) {
            if ((actor->unkF8 & 0x800) && previous != 0.0f &&
                actor->y_velocity < -4.0f * actor->gravity * D_800D1550) {
                restitution = actor->unk2CB * D_8009950C;
                actor->y_velocity = (0.0f - actor->y_velocity) * restitution;
                if (actor->unk2CC && actor->y_velocity > 5.0f) {
                    D_800D1580 = actor->unk2CC;
                    func_1506E5FC();
                }
            } else if (actor->interaction_state != 7) {
                actor->y_velocity = -4.0f * D_800D1550;
            }
        } else {
            if (actor->unkF4 & 0x80) {
                actor->y_velocity = -4.0f;
            } else if (previous == 0.0f ||
                       actor->y_velocity > -1.5f * actor->gravity * D_800D1550) {
                actor->y_velocity = 0.0f;
            } else {
                restitution = actor->unk2CB * D_80099510;
                actor->y_velocity = (0.0f - actor->y_velocity) * restitution;
            }
            actor->xz_velocity *= D_80099514;
        }
    }
}
typedef struct {
    u8 key, pad1[3];
    s32 sound;
    u8 callback, pad9[6], damage, heading, pad11[3];
    f32 speed, lift, gravity;
    u8 reaction, pad21, immunity, pad23;
    u16 flags;
    u8 pad26[2];
} HitResponse;

typedef struct {
    struct127 *actor;
    u8 uniqueId;
} HitParticipant;

extern void (*D_80086694[])(struct127 *, struct127 *, u8 *);
extern f32 D_80099518, D_800CC270, D_800CC274, D_800CC278;
f32 func_1506AD30(struct127 *, f32, u8);
void func_151AE264(struct127 *);
void func_151E5FF4(struct127 *, struct127 *, s32);
s32 func_1506E46C(s32, s32, s32);

/* Apply the selected hit, then start the target's reaction sequence. */
void func_1505B9C4(struct127 *source, struct127 *target, HitResponse *base, HitResponse *overrides,
                   u8 index, s32 targetSlot, u8 damageMask) {
    u8 key;
    u8 linkedSlot;
    u8 callback;
    s32 damageOrAction;
    struct127 *other;
    s32 savedSlot;
    HitParticipant participant;
    s32 address;
    HitResponse *hit;
    HitResponse *rule;

    hit = (HitResponse *)((u8 *)overrides + index * (s32)sizeof(HitResponse));
    rule = (HitResponse *)((u8 *)base + index * (s32)sizeof(HitResponse));
    if (hit->key & 0x80) key = hit->key & 0x7F;
    else key = rule->key & 0x7F;
    target->unk10B = 0;
    if ((rule->flags & 1) && target->stunned) damageMask = 0;
    if (!(hit->damage & 0x40)) {
        target->unk76 = (hit->heading << 8) + source->unk76;
        if (rule->flags & 0x10)
            target->unk76 = func_1505A630(target->x_position - source->x_position,
                                         source->z_position - target->z_position, 0);
        if (source->id == 0x44) target->unk76 = 0;
    }
    if ((hit->damage | rule->damage) & 0x20) target->unk10B |= 2;
    target->unk3A = 0;
    target->unk109 = hit->reaction;
    target->y_velocity = hit->lift;
    target->xz_velocity = hit->speed;
    target->gravity = hit->gravity;
    target->unk100 &= 0xD6;
    damageOrAction = hit->damage & damageMask;
    if (damageOrAction < target->health) target->health -= damageOrAction;
    else target->health = 0;

    /* Temporarily select the struck player while resetting motion. */
    if (target->interaction_state == 1) {
        struct126 *state;
        other = D_800D154C;
        savedSlot = D_800C3E78;
        D_800D154C = target;
        D_800C3E78 = target - D_800CC2D0;
        state = D_800CC2D0[D_800C3E78].unk31C;
        if (state->unk4E != 2) state->unk4E = 0;
        func_1506AD30(target, 800.0f, 1);
        D_800D154C = other;
        D_800C3E78 = savedSlot;
        target->unkF8 &= 0xFEFF7FFF;
        target->unk31C->unk95 = 0;
        target->unk31C->unk6B = 0;
        if (target->unk31C->pad98[0]) func_151AE264(target);
        target->unk31C->unk54 = 0;
        target->unk137 = 0;
        if (target->unk65) {
            linkedSlot = target->unk65 - 1;
            other = &D_800CC2D0[linkedSlot];
            if ((other->id != 0x8A && other->id != 0x23) || !target->health ||
                (D_800BE616 && target->y_velocity > 30.0f)) {
                damageOrAction = 0;
                if (other->id == 0x8A) damageOrAction = 1;
                if (other->id == 0x23) damageOrAction = 10;
                if (other->id == 0xC) damageOrAction = 15;
                if (damageOrAction) {
                    other->unk232 = damageOrAction;
                    other->unk218 = 0;
                }
                other->pad2FC[0] = 0;
                other->unk13C = 0;
                target->unk239 = 0;
                target->unk65 = 0;
            }
        }
    }
    /* The callback can replace the key before multiplayer and reaction dispatch. */
    callback = hit->callback;
    if (!callback) callback = rule->callback;
    if (key != 0x27) D_80086694[callback](source, target, &key);
    if (D_800BE616)
        func_151E5FF4(source->unk124 ? &D_800CC2D0[source->unk124 - 1] : source, target, key);
    /* Send the same participant payload first for the source, then the target. */
    address = (s32)&participant;
    participant.actor = source;
    participant.uniqueId = source->unique_id;
    func_15169070(0, 0x68, address, 2);
    participant.actor = target;
    participant.uniqueId = target->unique_id;
    func_15169070(0, 0x68, address, 2);
    address = (s32)&D_800D1580;
    if (rule->sound) {
        *(s32 *)address = rule->sound;
        if (func_1506E46C((s32)target, address, 0))
            func_10010630(D_800D1582, target, 28000, 300, 1800);
    } else if (hit->sound) {
        *(s32 *)address = hit->sound;
        if (func_1506E46C((s32)target, address, 0))
            func_10010630(D_800D1582, target, 28000, 300, 1800);
    }
    source->unk107 = 60;
    if (!D_800BE616 || target->interaction_state != 1) {
        target->unk21C = 0;
        if (rule->flags & 0x100) target->unk218 = 0;
    }
    targetSlot--;
    target->unkD0 = 0;
    if (source->unk124) target->pad10A = source->unk124 + 0x7F;
    else target->pad10A = D_800C3E78 | 0x80;
    source->pad108 = targetSlot | 0x80;
    if (key != 0x27) {
        if ((rule->flags & 0x40) && target->interaction_state == 1) {
            *(u16 *)&D_800CC2D0[targetSlot].unk31C->pad45[1] = 8000;
        } else {
            if (target->unk23B) key = target->unk23B;
            target->stunned = 0xFE;
            target->unk105 = 0;
            target->unk106 = func_1505E7CC(key, target);
            target->unk84.uh = 0xFFFF;
            func_1505E874(targetSlot, target);
            if (rule->flags & 0x200) target->unk10B |= 0x20;
            if (target->y_velocity > 0.0f) target->unk28 += D_80099518;
            if (rule->flags & 8) {
                target->unk10B |= 0x40;
                D_800CC270 = source->x_position;
                D_800CC274 = source->z_position;
                D_800CC278 = source->y_position;
            }
        }
        if (rule->flags & 2) target->unk10B |= 0x80;
    }
    if ((rule->flags & 0x400) || (hit->flags & 0x400)) target->unk10B |= 4;
    if (rule->immunity & 0x80) target->immune = rule->immunity & 0x3F;
}
s16 func_1505C140(struct127 *arg0, struct127 *arg1) {
    s16 ret = func_1505A630(arg0->x_position - arg1->x_position, arg1->z_position - arg0->z_position, 0);
    ret -= arg1->unk7A;

    if (ret < 0) {
        ret = -ret;
    }
    return ret;
}

struct252 *func_1505C1A4(struct127 *arg0) {
    s32 *temp_v1;
    struct252 *ret;

    if ((arg0->id != 0xFF) && (D_800D1588[arg0->id] != 0)) {
        temp_v1 = (s32*)D_800D1588[arg0->id] - 3;
        ret = *temp_v1;
    } else {
        ret = &D_8009A9F8;
    }
    return ret;
}
typedef struct {
    u8 condition;
    u8 key;
    u8 action;
    u8 parameter;
} HitRule;

extern u8 D_8009A6A0[];
extern HitRule *D_80086AA0[];
void func_15060B04(s32, struct127 *, s32);

/* Resolve the target's hit rules before applying the selected response. */
s32 func_1505C1E4(struct127 *source, struct127 *target, HitResponse *responses, s32 index,
                  s32 slot, s32 mask, s32 damageMask) {
    s32 i;
    u8 handled = 0;
    u8 key;
    u8 callback;
    u8 count;
    HitResponse *overrides;
    HitRule *table;
    u16 side;
    u8 action;
    u8 callbackKey; /* Retail passes scratch storage and ignores the returned key. */
    s32 sound;
    HitResponse *hit;
    s32 op; /* Reused for the command address and the final slot bit. */

    /* The high bit of an action reverses the rule's key comparison. */
    hit = (HitResponse *)((u8 *)responses + index * (s32)sizeof(HitResponse));
    key = hit->key & 0x7F;
    overrides = responses;
    if (*(u8 *)&target->unk239 & 0x7F) {
        count = D_8009A6A0[*(u8 *)&target->unk239 & 0x7F];
        table = D_80086AA0[*(u8 *)&target->unk239 & 0x7F];
        for (i = 0; i < count; i++) {
            if ((!(table[i].action & 0x80) && key == table[i].key) ||
                ((table[i].action & 0x80) && key != table[i].key)) {
                action = table[i].action & 0x7F;
                if (table[i].condition == 1 && func_1505C140(source, target) > 0x4000) action = 0xFF;
                if (table[i].condition == 2 && func_1505C140(source, target) < 0x4000) action = 0xFF;
                if (table[i].condition == 3 && !target->stunned) action = 0xFF;
                if (table[i].condition == 4 && target->stunned) action = 0xFF;
                op = action;
                if (op < 2) {
                    side = (func_1505A630(source->x_position - target->x_position,
                                         target->z_position - source->z_position, 0) -
                            target->unk7A + 0x4000) >> 15;
                    if (op == (u16)side) index = table[i].parameter;
                    break;
                }
                if (op == 2) {
                    index = table[i].parameter;
                    break;
                }
                if (op == 3) {
                    handled = 1;
                    break;
                }
                if (op == 4) {
                    if (table[i].parameter != 0xFF) index = table[i].parameter;
                    damageMask = 0;
                    break;
                }
                /* The receiver indexes both tables with the original index.
                 * Bias the override address so it selects the requested global record. */
                if (op == 5) {
                    u8 param = table[i].parameter;
                    overrides = (HitResponse *)((u32)D_8009A6D8 + -(index * (s32)sizeof(HitResponse)) +
                                                (s32)sizeof(HitResponse) * param);
                    break;
                }
                if (op == 6) {
                    u8 param = table[i].parameter;
                    damageMask = 0;
                    overrides = (HitResponse *)((u32)D_8009A6D8 + -(index * (s32)sizeof(HitResponse)) +
                                                (s32)sizeof(HitResponse) * param);
                    break;
                }
                if (op == 7) {
                    if ((hit->damage & damageMask) >= target->health) {
                        u8 param = table[i].parameter;
                        overrides = (HitResponse *)((u32)D_8009A6D8 + -(index * (s32)sizeof(HitResponse)) +
                                                    (s32)sizeof(HitResponse) * param);
                        target->health = 0;
                        break;
                    }
                    continue;
                }
                if (op == 8) {
                    handled = 1;
                    target->unkF4 &= 0xFFFBFFBF;
                    mask |= 1U << (slot - 1);
                    source->pad108 = slot + 0x7F;
                    source->unk107 = 60;
                    target->pad1C4 = 0;
                    target->unk232 = table[i].parameter;
                    target->unk218 = 0;
                    target->disable_run = 1;
                    target->unkD0 = 0;
                    op = (s32)&D_800D1580;
                    *(s32 *)op = hit->sound;
                    if (*(s32 *)op) func_1506E5FC();
                    if (target->interaction_state == 1 && target->unk31C->unk4E == 2 &&
                        !target->unk31C->unk84) {
                        target->unk31C->pad4F[1] = 30;
                        target->unk81 = 0;
                        target->y_velocity = 50.0f;
                        target->gravity = 2.0f;
                    }
                    break;
                }
                if (op == 9) break;
                if (op == 10) {
                    if (target->unk84.uh == 0x283) {
                        target->unk76 = source->unk7A;
                        target->xz_velocity = 25.0f;
                        op = (s32)&D_800D1580;
                        *(s32 *)op = 0xFF0102E2;
                        func_1506E5FC();
                        source->unkD0 = 0;
                        source->unk232 = 13;
                        source->unk218 = 0;
                        handled = 1;
                    }
                    break;
                }
                if (op == 11) {
                    if (target->unk28 > 8.0f) handled = 1;
                    break;
                }
                if (op == 12) {
                    if (target->unk28 == 0.0f) {
                        source->unk2EC = 100;
                        source->unkD0 = 0;
                    }
                    handled = 1;
                    break;
                }
                if (op == 13) {
                    callback = hit->callback;
                    op = (s32)&D_800D1580;
                    *(s32 *)op = hit->sound;
                    if (*(s32 *)op) func_1506E5FC();
                    D_80086694[callback](source, target, &callbackKey);
                    if (target->unkFC) {
                        sound = target->unkFC;
                        if (func_1506E46C((s32)source, (s32)&sound, 1))
                            func_15060B04(sound, target, 24000);
                    }
                    mask |= 1U << (slot - 1);
                    handled = 1;
                    break;
                }
            }
        }
    }
    if (handled) return mask;
    /* Actor slots are one-based. */
    op = 1U << (slot - 1);
    func_1505B9C4(source, target, responses, overrides, index, slot, damageMask);
    return mask | op;
}
/* Box hits can reuse X and Z left on the stack by a previous scan. See Note 3906. */
#pragma GLOBAL_ASM("asm/nonmatchings/game_83300/func_1505C7D8.s")
// Matched with guarded call-argument register normalization.
s32 func_1505D024(struct127 *arg0, s32 arg1, u16 arg2, s32 arg3) {
    s32 pad;
    s32 ret;
    s32 temp_lo;
    struct252 *sp30;

    sp30 = &D_8009A9F8;
    if (D_800C35EA == 1) {
        return 0;
    }
    if ((arg1 & 0x20000) && (arg0->immune != 0)) {
        return 0;
    }
    if ((arg1 & 0x40000) && (arg0->stunned != 0)) {
        return 0;
    }
    if (((arg1 << 0xB) >= 0) && (arg0->health == 0)) {
        return 0;
    }
    if (arg3 == -1) {
        D_800D1340 = (u8)0;
    } else {
        D_800D1340 = arg3 + 1;
    }
    D_800D1292 = arg2;
    D_800D1296 = arg2;
    if (arg1 & 0x10000) {
        sp30 = func_1505C1A4(D_800D154C);
    }

    temp_lo = ((s32)arg0 - (s32)D_800CC2D0) / (s32)sizeof(struct127);
    ret = 1 << temp_lo;
    if (arg1 & 0x80000) {
        ret = func_1505C1E4((struct127 *)&D_800D121C, arg0, (HitResponse *)sp30, arg1 & 0xFF, temp_lo + 1, 0, 7);
    } else {
        func_1505B9C4((struct127 *)&D_800D121C, arg0, (HitResponse *)sp30, (HitResponse *)sp30, arg1 & 0xFF, temp_lo + 1, 7);
    }
    return ret;
}

/* Initialize object slot 25 and restore the previous current-object index. */
s32 func_1505D1C4(f32 arg0, f32 arg1, f32 arg2, s32 arg3, s32 arg4, u16 arg5, s32 arg6, s32 arg7) {
    s32 pad;
    s32 tmp;
    s32 result;

    tmp = D_800C3E78;
    func_1505F188((struct127 *)&D_800D121C);
    D_800D1230 = arg0;
    D_800D1234 = arg1;
    D_800D1238 = arg2;
    D_800D1340 = arg4 + 1;
    D_800D1359 = arg6;
    D_800D1292 = arg5;
    D_800C3E78 = 25;
    D_800D1510 = arg7;
    D_800D1330 = 100.0f;
    D_800D12EC = (arg3 & 0xFFFF) + 1;
    D_800D1368 = 0.5f;
    D_800D136C = 0.5f;
    /* Return the hit mask from the temporary actor's scan. */
    result = func_1505C7D8((struct127 *)&D_800D121C, 25);
    D_800C3E78 = tmp;
    return result;
}

void func_1505D2B8(struct127 *arg0, u8 arg1) {
    struct253 *temp_v0;

    temp_v0 = &D_8009A6D8[arg1];
    arg0->y_velocity = temp_v0->unk18;
    arg0->xz_velocity = temp_v0->unk14;
    arg0->gravity = temp_v0->unk1C;
    arg0->stunned = 0xFE;
    arg0->unk105 = 0;
    arg0->unk106 = func_1505E7CC(arg0->unk10E & 0x7F, arg0);
    arg0->unk10E = 0xFF;
    func_1505E874(D_800C3E78, arg0);
}

f32 func_1505D34C(f32 arg0, f32 arg1, f32 arg2, f32 arg3, f32 *arg4) {
    f32 sp24;
    s32 pad;
    f32 temp_f0;
    f32 temp_f12;

    if (arg3 != 1.0f) {
        arg1 = arg1 * arg3;
        arg2 = arg2 * arg3;
    }
    temp_f12 = (arg0 - 90.0f) * D_80099520; // 0.01745329238474369f;
    sp24 = func_150AD780(temp_f12);
    temp_f0 = func_150AD78C(temp_f12);
    *arg4 = (-arg1 * temp_f0) + (arg2 * sp24);
    return (arg1 * sp24) + arg2 * temp_f0;
}
/* Record contact even when priority prevents moving the source actor. */
void func_1505D408(struct127 *source, struct127 *actor, f32 dx, f32 dy, f32 dz,
                   f32 distanceSquared, f32 radius, s32 slot) {
    f32 response = D_80099524;
    u8 sourcePriority = 0;
    u8 actorPriority = 0;
    f32 distance;
    f32 inverse;

    if (distanceSquared < 1.0f) {
        distanceSquared = D_80099528;
    }
    if (dx == 0.0f && dz == 0.0f) {
        dx = 1.0f;
    }
    D_800CC268 |= 1U << slot;
    if (actor->unkF8 & 0x10) {
        D_800CC26C = slot;
        response = D_8009952C;
        if (actor->id == 0x61 && source->interaction_state == 1) {
            return;
        }
    }
    if (source->unkF8 & 1) {
        sourcePriority = 1;
    }
    if (source->unkF8 & 0x200) {
        sourcePriority |= 2;
    }
    if (actor->unkF8 & 1) {
        actorPriority = 1;
    }
    if (actor->unkF8 & 0x200) {
        actorPriority |= 2;
    }
    if (sourcePriority > actorPriority) {
        return;
    }
    if ((actor->unkF8 & 0x400) && actor->unk28 == 0.0f) {
        D_800CC26D = slot + 100;
    }
    distance = sqrtf(distanceSquared);
    inverse = 1.0f / distance;
    dx *= inverse;
    dy *= inverse;
    dz *= inverse;
    radius -= distance;
    radius *= response;
    source->x_position += radius * dx;
    source->z_position += radius * dz;
    source->y_position += radius * dy;
}
/* Rotate the part offset into world space and resolve strict overlaps only. */
void func_1505D5D0(struct127 *source, struct127 *actor, f32 x, f32 y, f32 z,
                   f32 ratio, f32 radius, s32 context, f32 partRadius, f32 partHeight,
                   f32 offsetY, f32 offsetX, f32 offsetZ) {
    f32 dx, dy, dz;
    f32 combinedRadius;
    f32 rotatedX;
    f32 distanceSquared;

    rotatedX = func_1505D34C(actor->unk40, offsetX, offsetZ, actor->xz_scale, &offsetZ);
    partRadius *= actor->xz_scale;
    partHeight *= actor->y_scale;
    dx = x - (actor->x_position + rotatedX);
    dz = z - (actor->z_position + offsetZ);
    dy = y - (actor->y_position + offsetY * actor->y_scale);
    dy *= (ratio + partRadius / partHeight) * 0.5f;
    combinedRadius = radius + partRadius;
    distanceSquared = dx * dx + dy * dy + dz * dz;
    if (distanceSquared < combinedRadius * combinedRadius) {
        func_1505D408(source, actor, dx, dy, dz, distanceSquared, combinedRadius, context);
    }
}
extern f32 D_80099530;

/* Reset contact results and scan eligible actors against the source's scaled radius. */
void func_1505D6F0(struct127 *source, s32 slot) {
    s32 i;
    s32 count = 25;
    struct127 *actor;
    f32 x, y, z;
    f32 radius, ratio;
    f32 dx, dy, dz;
    f32 distanceSquared, combinedRadius, otherRadius;

    D_800CC268 = 0;
    D_800CC26C = 0;
    D_800CC26D = 0;
    if (source->interaction_state == 1 &&
        (D_800CC2D0[slot].unk31C->unk4E || D_800CC2D0[slot].unk31C->unk27)) return;
    if (source->unk13D >= 100 || !source->unkE4 || source->unk65 ||
        (source->unkF8 & 0x1000000) || (source->unkF8 & 0x4000)) return;

    radius = source->unkE4;
    ratio = source->unkEC;
    x = source->x_position;
    y = source->y_position + (s16)source->unkE8;
    z = source->z_position;
    /* The restricted scan tests slot zero only. */
    if (source->unkF8 & 0x2000000) count = 1;
    for (i = 0; i < count; i++) {
        actor = &D_800CC2D0[i];
        if (!actor->interaction_state || actor->unkE4 < 2 ||
            ((actor->unkF8 & 0x2000000) && source->unk127 == 0xFF) ||
            (actor->unkF8 & 0x1000000) || i == slot || actor->unk65 == slot + 1 ||
            actor->unk13D >= 100 || !actor->unk2FA) continue;

        otherRadius = actor->unkE4;
        dx = x - actor->x_position;
        dz = z - actor->z_position;
        dy = y - (actor->y_position + (s16)actor->unkE8);
        dy *= (ratio + actor->unkEC) * 0.5f;
        if (D_800BE616 && dx * dx + dy * dy + dz * dz < D_80099530 &&
            source->interaction_state == 1 && actor->interaction_state == 1 &&
            *(u8 *)&actor->pad128 != *(u8 *)&source->pad128 &&
            !source->unk31C->unk78 && actor->unk31C->unk78) {
            source->unk31C->chased = 20;
        }
        distanceSquared = dx * dx + dy * dy + dz * dz;
        combinedRadius = radius + otherRadius;
        if (distanceSquared < combinedRadius * combinedRadius) {
            func_1505D408(source, actor, dx, dy, dz, distanceSquared, combinedRadius, i);
        }
        /* Actor 0x34 also has a separate, state-dependent collision volume. */
        if (actor->id == 0x34) {
            if (actor->unk251 == 2) {
                func_1505D5D0(source, actor, x, y, z, ratio, radius, i,
                              120.0f, 250.0f, 120.0f, -130.0f, 0.0f);
            } else {
                func_1505D5D0(source, actor, x, y, z, ratio, radius, i,
                              130.0f, 140.0f, 250.0f, -50.0f, 0.0f);
            }
        }
    }
}

extern f32 D_80099534, D_80099538;
s32 func_150AC9C0(f32, f32, f32, f32, f32, f32, u8 **, void *,
                  f32 *, f32 *, f32 *, f32 *, s32 *, s32, f32);

/* Select a visible target within the horizontal and vertical aim windows. */
s32 func_1505DADC(struct127 *actor, u16 *outHeading, s32 pitch, u8 excluded, u8 range) {
    u8 i;
    u8 stunned = 0;
    u16 heading;
    struct127 *target;
    f32 closest = D_80099534;
    f32 distance;
    f32 horizontalSquared, height;
    u8 best = 0xFF;
    u8 *surface;
    u32 plane[5];
    f32 x, y, z, hitDistance;

    if (excluded == 0xFE) closest = D_80099538;
    for (i = 0; i < 25; i++) {
        target = &D_800CC2D0[i];
        if (!target->interaction_state || !target->health ||
            i == (u8)(actor - D_800CC2D0) || !(target->unkF8 & 0x40) ||
            i == excluded || !target->unk2FA) continue;

        distance = func_1505DF10(actor, i, &heading, &horizontalSquared, &height, 0);
        /* An unstunned actor can replace a closer stunned target. */
        if (distance < closest || (!target->stunned && stunned)) {
            if ((u8)(((heading - actor->unk7A) >> 8) + range) < range * 2) {
                if ((u8)((u8)(func_1505A630(sqrtf(horizontalSquared), -height, 0) >> 8) -
                         (u8)pitch + 16) >= 32) continue;
                if (func_150AC9C0(actor->x_position, actor->y_position + 80.0f, actor->z_position,
                                  target->x_position - actor->x_position,
                                  target->y_position - actor->y_position,
                                  target->z_position - actor->z_position,
                                  &surface, plane, &x, &y, &z, &hitDistance, NULL, 0, 0.0f)) {
                    hitDistance *= hitDistance;
                    if (hitDistance < distance) continue;
                }
                stunned = target->stunned;
                best = i;
                closest = distance;
                *outHeading = heading;
            }
        }
    }
    return best;
}

/* Find the first active actor slot inside the scaled radius and heading sector. */
s8 func_1505DDA8(struct127 *actor, u8 unused, u16 angle_range, f32 scale) {
    u8 slot;
    u16 heading;
    f32 horizontal_squared;
    f32 height;
    f32 radius;

    for (slot = 0; slot <= D_80082FA0; slot++) {
        if (D_800CC2D0[slot].interaction_state == 0) {
            continue;
        }
        radius = actor->xz_velocity * scale * 0.5f;
        if (func_1505DF10(actor, slot, &heading, &horizontal_squared, &height, 0) < radius * radius) {
            if ((u16)(actor->unk76 - heading + angle_range / 2) < angle_range) {
                return (s8)slot;
            }
        }
    }
    return -1;
}
/* Return squared distance and report the heading, horizontal range and height. */
f32 func_1505DF10(struct127 *actor, u8 slot, u16 *heading, f32 *horizontalSquared,
                  f32 *height, s32 unused) {
    struct127 *target = &D_800CC2D0[slot];
    f32 dx = target->x_position - actor->x_position;
    f32 dy = actor->y_position - target->y_position;
    f32 dz = actor->z_position - target->z_position;

    *height = dy;
    *heading = func_1505A630(dx, dz, 0);
    dx *= dx;
    dy *= dy;
    dz *= dz;
    *horizontalSquared = dx + dz;
    return dx + dy + dz;
}
void func_1505DFDC(u8 *arg0) {
    s32 idx;
    u8 *data = *(u8 **)(arg0 + 0x2D0);

    *(u16 *)(arg0 + 0x84) = 0xFFFF;
    if (data != NULL) {
        idx = arg0[4];
        *(s32 *)(data + 0x28) = 0;
        bzero(data + 0x40, 0x3A0);
        data[0x41] = D_800C4ED0[idx] + 1;
        data[0x211] = D_800C4ED0[idx] + 1;
        *(s32 *)(data + 0x30) = 0;
        *(s32 *)(data + 0x34) = 0;
    }
}
void func_1505E060(u8 *arg0) {
    *(u16 *)(arg0 + 6) = *(u16 *)(arg0 + 4);
    *(f32 *)(arg0 + 0xC) = *(f32 *)(arg0 + 8);
    *(f32 *)(arg0 + 0x14) = *(f32 *)(arg0 + 0x10);
    *(f32 *)(arg0 + 0x24) = *(f32 *)(arg0 + 0x20);
    *(f32 *)(arg0 + 0x1C) = *(f32 *)(arg0 + 0x18);
    arg0[0x39] = ((s8 *)arg0)[0x38];
    *(s32 *)(arg0 + 0x2C) = *(s32 *)(arg0 + 0x28);
    bcopy(arg0 + 0x40, arg0 + 0x210, 0x1D0);
}

/* The actor path supplies a table entry. Standalone animation nodes pass
 * neither an actor nor an entry and use the model and animation IDs. */
typedef struct AnimEntry {
    u16 component;
    u16 table;
    u32 flags;
} AnimEntry;
extern u32 D_8008630C[];
extern u16 D_800993F8[];
extern f32 D_8009953C;
u32 *func_1502AF04(u32, void *, u32, u32);
u32 *func_1502B110(u32, u32, void *, u32, ...);

#define ANIM_FIELD(type, off) (*(type *)(state + (off)))
void func_1505E0C4(struct127 *actor, AnimEntry *entry, u8 *state, s32 unused,
                   s32 force, s32 id, s32 model, f32 rate, f32 blend,
                   f32 frame, f32 limit, s32 flag) {
    s32 slot;
    s32 reload;
    s32 component;
    s32 group;
    s32 size;
    u32 address;
    u32 *range;
    u32 buffer[13];
    s32 aligned;
    s32 mask;
    s16 previous;

    reload = 0;
    if (force) {
        reload = 1;
        blend = 0.0f;
    } else if (id != (ANIM_FIELD(u16, 4) & ~0x8000)) {
        reload = 1;
    } else if (actor && (id != actor->unk84.uh ||
                         actor->unk84.uh == 0xFFFF || actor->unk103)) {
        reload = 1;
    }
    if (reload) {
        if (actor) {
            slot = actor - D_800CC2D0;
            group = 2;
            model = actor->unk6;
        } else {
            group = 10;
        }
        if (entry) component = entry->component;
        else component = id * 2;
        if (actor) {
            actor->unk84.uh = id;
            actor->animation_speed = rate;
            actor->pad1C4 = entry->flags;
            actor->unk138 = 0;
            actor->unk103 = 0;
            actor->animationFrame = 0.0f;
            if (slot < D_8008FD8C) {
                ((u8 *)D_800CC2D0[slot].unk31C)[0x58] = 0;
                *(u16 *)((u8 *)D_800CC2D0[slot].unk31C + 0x5A) = 0;
                ((u8 *)D_800CC2D0[slot].unk31C)[0x59] = 0;
            }
        }

        /* Preserve the old clip for blending, reversing an active blend
         * when switching back to the previously selected clip. */
        if (ANIM_FIELD(u32, 0x28)) {
            previous = ANIM_FIELD(s16, 0x3C);
            if (blend >= 1.0f) {
                ANIM_FIELD(s16, 0x3A) = 500 / (s16)blend;
                if (ANIM_FIELD(s16, 0x3C) > 0 && id == (ANIM_FIELD(u16, 6) & ~0x8000)) {
                    ANIM_FIELD(s16, 0x3C) = 1023 - ANIM_FIELD(s16, 0x3C);
                    previous = 0;
                } else if (previous < 600) {
                    ANIM_FIELD(s16, 0x3C) = 1023;
                }
            } else {
                ANIM_FIELD(s16, 0x3C) = 0;
            }
            if (previous < 600) {
                ANIM_FIELD(u16, 6) = ANIM_FIELD(u16, 4);
                ANIM_FIELD(f32, 12) = ANIM_FIELD(f32, 8);
                ANIM_FIELD(f32, 20) = ANIM_FIELD(f32, 16);
                ANIM_FIELD(f32, 36) = ANIM_FIELD(f32, 32);
                ANIM_FIELD(f32, 28) = ANIM_FIELD(f32, 24);
                ANIM_FIELD(s8, 0x39) = ANIM_FIELD(s8, 0x38);
                ANIM_FIELD(u32, 44) = ANIM_FIELD(u32, 40);
                bcopy(state + 0x40, state + 0x210, 0x1D0);
            }
        }
        ANIM_FIELD(u16, 4) = id;
        if (flag) ANIM_FIELD(u16, 4) |= 0x8000;
        ANIM_FIELD(f32, 8) = frame;
        ANIM_FIELD(f32, 16) = rate;
        ANIM_FIELD(f32, 32) = limit;
        if (entry) ANIM_FIELD(u32, 0) = D_8008630C[entry->table];
        else ANIM_FIELD(u32, 0) = 0;

        /* Retail expects a valid component path. A zero-length descriptor
         * triggers cleanup. A missing descriptor leaves size and address
         * undefined in the original code. */
        if (actor && actor->pad58) {
            range = func_1502AF04(actor->pad58, buffer, component, 2);
        } else {
            range = func_1502B110(0, 2, buffer, 3, group, model, component);
        }
        if (range) {
            size = range[1];
            address = range[0];
            ANIM_FIELD(u32, 40) = range[2];
        }
        if (size == 0) {
            func_1505DFDC((u8 *)actor);
            return;
        }
        /* The transfer size is rounded up before choosing the loader. */
        aligned = (size + 15) & ~15;
        if (aligned < 200) func_1000480C(address, state + 64, aligned);
        else func_10004514(address, state + 64, aligned, 1);
        ANIM_FIELD(f32, 24) = state[0x43];
        if (state[0x43] == 255 && actor) {
            switch (actor->id) {
                case 0x92:
                    ANIM_FIELD(f32, 24) = D_800993F8[actor->unk84.uh];
                    break;
                case 0xB7: case 0xB8: case 0xB9:
                    ANIM_FIELD(f32, 24) = D_8009953C;
                    break;
            }
        }

        mask = 0x303;
        if (actor) {
            actor->unk24E = 0;
            actor->unk1FC |= 2;
            actor->unk1FC &= ~1;
            if (!actor->stunned) mask = 0x30B;
            actor->unkF4 &= ~mask;
            if (actor->unkF4 & 0x20) {
                actor->unkF4 |= 2;
                actor->unkF4 &= ~0x20;
            }
            if (state[0x47] & 0x20) actor->unk1FD = state[0x4B];
            else actor->unk1FD = 0;
        }
        if (!state[0x45]) ANIM_FIELD(u32, 40) = 1;
    } else {
        if (actor) actor->animation_speed = rate;
        ANIM_FIELD(f32, 16) = rate;
        if (flag) ANIM_FIELD(u16, 4) |= 0x8000;
        else ANIM_FIELD(u16, 4) &= ~0x8000;
        if (D_800C35EA == 1 && (ANIM_FIELD(u16, 4) & 0x8000)) ANIM_FIELD(f32, 8) = frame;
    }
    if (actor && reload) func_150627D4(actor);
}
#undef ANIM_FIELD

/* Select an actor animation. Missing tables and invalid components reset the pose. */
void func_1505E650(struct127 *actor, u16 animation, f32 rate, f32 blend,
                   f32 frame, f32 limit, s32 flag) {
    s32 count;
    s32 id;
    s32 index;
    u8 *state;
    AnimEntry *entries;
    AnimEntry *entry;

    /* Retail keeps the original table ID across the filter, but validates
     * the actor's current ID and count again before accessing its state. */
    id = actor->id;
    if (D_800C3638 && (!*(u8 *)&D_800C3654 || func_150229E4(actor))) return;
    if (actor->id == 0xFF || !(u16)D_800C5A90[actor->id]) return;
    state = (u8 *)actor->unk2D0;
    if (!state || !(u16)D_800C5A90[actor->id] ||
        animation >= (u16)D_800C5A90[actor->id]) return;
    index = animation;
    entries = (AnimEntry *)D_800D1588[id];
    if (!entries) {
        func_1505DFDC((u8 *)actor);
        return;
    }
    count = (u16)D_800C5A90[id];
    if (index >= count || entries->component == 999) return;
    entry = entries + animation;
    if (entry->component == 999) return;
    if (entry->component >= 30000) {
        func_1505DFDC((u8 *)actor);
        return;
    }
    if (!actor->unk2FF) blend = 0.0f;
    func_1505E0C4(actor, entry, state, 0, 0, index, 0, rate, blend, frame, limit, flag);
}

/* Find the first matching record in the actor's 0x18-byte table. */
u32 func_1505E7CC(s32 key, struct127 *actor) {
    u8 *header;
    u8 *entries;
    u8 *cursor;
    u32 count;
    u32 index;
    u8 id = actor->id;

    if (id == 0xFF) {
        return 0;
    }
    header = (u8 *)D_800D1588[id];
    if (header == NULL) {
        return 0;
    }
    count = *(u32 *)(header - 4);
    if (count == 0) {
        return 0;
    }
    count /= 0x18;
    entries = *(u8 **)(header - 8);
    if (entries == NULL) {
        return 0;
    }

    index = 0;
    if (count != 0) {
        cursor = entries;
        do {
            if (key == cursor[0]) {
                return index;
            }
            index++;
            cursor += 0x18;
        } while (index < count);
    }
    return 0;
}
typedef struct {
    u16 animation;
    u8 rate, flags;
} ReactionStep;

typedef struct {
    u8 key;
    u8 pad[3];
    s32 sound;
    u8 status, pad9;
    ReactionStep steps[3];
    u16 end; /* Zero animation sentinel following the three steps. */
} ActorReaction;

void func_15060A30(s32, struct127 *);
void func_1517F488(s32, s32, s32, s32, s32, s32);

/* Advance the actor's reaction sequence or select a terminal death response. */
void func_1505E874(s32 slot, struct127 *actor) {
    u8 *header;
    ActorReaction *records;
    f32 rate;
    f32 blend = 6.0f;
    u16 next;
    u16 animation;
    s32 sound;
    u8 duration;
    s32 last;
    s32 reason;
    u8 key;

    if (actor->id == 0xFF) return;
    animation = actor->unk106;
    header = (u8 *)D_800D1588[actor->id];
    records = *(ActorReaction **)(header - 8);
    if (!records) return;
    if (actor->unk105 == 0) {
        actor->unk10F = records[animation].status;
        actor->disable_jump = 0;
        if (actor->unk31C) actor->unk31C->unk26 = 0;
        if (actor->id == 0x5E && actor->unk13D) blend = 0.0f;
        if (records[animation].sound) {
            sound = records[animation].sound;
            if (func_1506E46C((s32)actor, (s32)&sound, 1)) {
                if (sound != 0x33) func_15060A30(sound, actor);
                else func_15060B04(sound, actor, 24000);
            }
        }
    }
    actor->unkF4 &= 0xFFF3FEB1;
    if (actor->unk105 < 3) {
        ActorReaction *record;
        record = records + animation;
        /* Bit zero is a playback flag. The even portion encodes duration. */
        duration = record->steps[actor->unk105].flags & 0xFE;
        actor->unk10B &= ~1;
        actor->unk10B |= record->steps[actor->unk105].flags & 1;
        if (actor->unk127 != 0xFF && !actor->unk105 && actor->unk31C && actor->camera &&
            ((u8 *)actor->unk31C)[0x197]) {
            func_1517F488(255, 0, 0, 180, 20, actor->camera->unk23D);
        }
        if (actor->unk127 != 0xFF && !actor->health) {
            u8 *scan = (u8 *)record + (actor->unk105 << 2);
            last = actor->unk105;
            /* The final halfword is a sentinel, outside the steps array. */
            while (*(u16 *)(scan + 10)) {
                last++;
                scan += sizeof(ReactionStep);
            }
            if (last < 2) last = 2;
            if (last == actor->unk105 + 1) {
                key = *((u8 *)records + animation * (s32)sizeof(ActorReaction));
                if (actor->id == 0x9A) reason = 14;
                else if (actor->id == 0x53) reason = 10;
                else if (actor->in_water) reason = 4;
                else if (((actor->unk184 & 31) == 14 || (actor->unk184 & 31) == 19) &&
                         D_800BE9F0 != 0x34) reason = 13;
                else {
                    switch (key) {
                    case 32: case 33: case 37: case 38: case 51: case 52: case 72:
                        reason = 0;
                        break;
                    case 45: case 46: case 47:
                        reason = 7;
                        break;
                    case 44: reason = 8; break;
                    case 66: reason = 12; break;
                    case 67: reason = 11; break;
                    case 14: case 15: reason = 16; break;
                    case 16:
                        reason = 0;
                        ((u8 *)actor->unk31C)[0x1AC] = 1;
                        D_800D1580 = 0xFF010434;
                        func_1506E5FC();
                        D_800D1580 = 0xFF070169;
                        func_1506E8D8();
                        break;
                    default: reason = 1; break;
                    }
                }
                func_1507CD64(actor, reason);
                actor->unk105 = 3;
                return;
            }
        }
        if (duration == 200) {
            actor->unkF4 |= 8;
            actor->unk10B |= 1;
        }
        actor->unk10C = duration * 100;
        rate = (u32)(records + animation)->steps[actor->unk105].rate;
        rate /= 100.0f;
        next = animation = (records + animation)->steps[actor->unk105].animation;
        if (animation) actor->unk105++;
        if (rate == 0.0f) rate = 1.0f;
    } else {
        actor->unk10C = 20000;
        rate = 1.0f;
        next = animation = 0;
    }
    if (!next) {
        actor->unkF4 &= ~8;
        actor->stunned = 0;
        actor->unk10B = 0;
        actor->unk10F = 0;
        if (actor->interaction_state == 1) {
            actor->unk31C->unk58 = 0;
            actor->unkF8 &= 0xFEFFFDFF;
        }
    } else {
        func_1505E650(actor, animation, rate, blend, 0.0f, 0.0f, 0);
    }
}
/* Allocate an actor, recycling eligible entries before using reserved slot 25. */
u8 *func_1505ED34(void) {
    s32 index;
    struct127 *actor;

    for (index = 0, actor = D_800CC2D0; index < 25 && actor->interaction_state != 0; index++, actor++) {
    }
    if (index == 25) {
        for (actor = D_800CC2D0, index = 0; index < 25 && (actor->interaction_state != 0x27 || actor->unk1D4 != NULL); index++, actor++) {
        }
        if (index != 25 && actor->interaction_state != 0) {
            func_15060F28(actor, 0);
        }
    }
    if (index == 25) {
        for (actor = D_800CC2D0, index = 0; index < 25 && actor->interaction_state != 0x27; index++, actor++) {
        }
        if (index != 25 && actor->interaction_state != 0) {
            func_15060F28(actor, 0);
        }
    }
    if (index == 25 && actor->interaction_state != 0) {
        func_15060F28(actor, 0);
    }
    func_1505F188(actor);
    return (u8 *)actor;
}
/* Return the first matching actor, or the reserved slot at index 25. */
struct127 *func_1505EEB0(s32 state, s32 *index) {
    struct127 *actor = D_800CC2D0;
    s32 i = 0;

    while (i < 25 && state != actor->interaction_state) {
        i++;
        actor++;
    }
    *index = i;
    return actor;
}
/* Return the first active actor whose key matches, excluding reserved slot 25. */
struct127 *func_1505EEF4(s32 key) {
    struct127 *actor;
    s32 index;

    actor = D_800CC2D0;
    for (index = 0; index < 25; actor++, index++) {
        if (actor->interaction_state != 0 && actor->unk13F == key) {
            return actor;
        }
    }
    return NULL;
}
/* Return the first active actor whose alternate key matches, excluding reserved slot 25. */
struct127 *func_1505EFD0(s32 key) {
    struct127 *actor;
    s32 index;

    actor = D_800CC2D0;
    for (index = 0; index < 25; actor++, index++) {
        if (actor->interaction_state != 0 && actor->unk127 == key) {
            return actor;
        }
    }
    return NULL;
}
/* Return the first active actor with this ID, excluding reserved slot 25. */
struct127 *func_1505F0AC(s32 id) {
    struct127 *actor;
    s32 index;

    actor = D_800CC2D0;
    for (index = 0; index < 25; actor++, index++) {
        if (actor->interaction_state != 0 && actor->id == id) {
            return actor;
        }
    }
    return NULL;
}
extern f32 D_8009962C, D_80099630;
/* Clear the object and initialize defaults around the original helpers. */
void func_1505F188(struct127 *object) {
    u32 *cursor = (u32 *)object;
    u32 *end = (u32 *)((u8 *)object + 0x32C);
    f32 unit;
    f32 base;
    f32 gravity;
    while ((u32)cursor < (u32)end) {
        *cursor++ = 0;
    }
    unit = 1.0f;
    base = D_8009962C;
    ((u8 *)object)[0x2FD] = 2;
    *(s16 *)((u8 *)object + 0x38) = -10000;
    object->xz_scale = unit;
    object->y_scale = unit;
    object->unk118 = base;
    object->unk180 = base;
    gravity = D_80099630;
    ((u8 *)object)[0x1DC] = 255;
    object->unk127 = 255;
    object->unk84.uh = 65535;
    object->unk13F = 255;
    *(u8 **)((u8 *)object + 0x2C4) = (u8 *)object + 4;
    ((u8 *)object)[0x2C8] = 1;
    object->unk2C9 = 1;
    object->id = 255;
    object->unk2CB = 50;
    object->unk48 = unit;
    object->gravity = gravity;
    object->unk6E = (u32)func_150ADA20() % 50U + 50;
    func_150615DC(object);
    ((u8 *)object)[0x1DD] = 255;
    ((u8 *)object)[0x1DE] = 255;
    ((u8 *)object)[0x1DF] = 255;
    *(s16 *)((u8 *)object + 0x18C) = 0;
    *(s16 *)((u8 *)object + 0x18E) = 0;
    *(s16 *)((u8 *)object + 0x190) = 0;
    *(s16 *)((u8 *)object + 0x192) = 0;
    *(s16 *)((u8 *)object + 0x194) = 0;
    *(s16 *)((u8 *)object + 0x196) = 10;
    *(s16 *)((u8 *)object + 0x198) = 10;
    *(s16 *)((u8 *)object + 0x19A) = 0;
    *(s16 *)((u8 *)object + 0x19C) = 0;
}
void func_151C6EA0(void *, u8, s32);
s32 func_1000EFB4(struct57 *, s32, s32 *, struct11 *, s32, s32 *, u16 *);
extern u8 D_80099428[];
extern f32 D_80099634, D_80099638, D_8009963C, D_80099640, D_80099644, D_80099648;
extern f32 D_8009964C, D_80099650, D_80099654, D_80099658, D_8009965C, D_80099660;
extern f32 D_80099664, D_80099668, D_8009966C, D_80099670, D_80099674, D_80099678;
extern f32 D_8009967C, D_80099680, D_80099684, D_80099688;
#define MOTION_BYTE(offset) (((u8 *)actor->unk31C)[offset])
#define MOTION_SIGNED(offset) (((s8 *)actor->unk31C)[offset])

/* Resolve swim, ledge, jump and airborne spin input for the current player. */
void func_1505F298(struct127 *actor, OSContPad *pad) {
    /* Retail reuses sp+0x8C when water mode is neither 0 nor 1.
     * Only the matching IDO build retains that stack dependency. */
#if defined(__sgi) && !defined(__GNUC__)
    s32 animation;
#else
    s32 animation = 0;
#endif
    s32 sound;
    f32 rate;
    f32 offset;
    f32 blend;
    f32 speed;
    u8 wasAirborne = ((volatile struct127 *)actor)->unk31C->unk31;
    f32 height;
    struct126 *state;
    s32 buttons;
    volatile s32 reserved64; /* Preserve the linked-actor spill slots. */
    s32 linked;
    s32 detach;
    u8 jump;

    blend = 0.0f;
    sound = 0;
    rate = 1.0f;
    if (actor->stunned || !actor->health) {
        actor->target_speed = 0.0f;
        return;
    }
    if (*(s16 *)((u8 *)actor->unk31C + 0x46) > 0 || actor->unk31C->unk36 >= 100 || actor->unk31C->unk6B)
        return;
    height = actor->unk28;
    if (actor->unk31C->unk4E == 2) height = actor->unk28 - 150.0f;
    else if (MOTION_BYTE(0x4F) == 2) height = 0.0f;
    else if (actor->y_velocity > 0.0f) height += 50.0f;
    if (actor->unk110) buttons = pad->button & ~0x2000;
    else buttons = pad->button;

    if (actor->in_water && !MOTION_BYTE(0x95) && actor->unk84.uh != 0x262) {
        if (actor->in_water == 1) {
            animation = 0;
            blend = 2.0f;
            if ((D_800CC288 & 0x8000) && (D_800BE9F0 != 0x29 || (s16)actor->unk31C->unk8 <= 0) &&
                actor->unk118 - 60.0f - 30.0f < actor->y_position) {
                func_15052408(actor);
                actor->unk31C->unk31 = 0;
                animation = 0x32;
                blend = 0.0f;
                if (MOTION_BYTE(0x7B) != 7 && MOTION_BYTE(0x7B) != 8) actor->unk31C->unk31 = 1;
                actor->unk76 = actor->unk7A = actor->unk78 = actor->unk31C->unk4C;
                if (actor->unk31C->unk68 && ((actor->unk76 - actor->unk31C->unk68 + 0x4000) & 0x8000)) {
                    actor->xz_velocity = 0.0f;
                    actor->disable_run = 255;
                }
                actor->unkAE = 12;
                actor->y_velocity = 46.0f;
                actor->gravity = D_80099634;
                actor->unk81 = 2;
                actor->unk83 = 0;
            }
            actor->target_speed = 0.0f;
            if ((D_800CC288 & 0x4000) && !(pad->button & 0x10) && MOTION_SIGNED(0x22) < 105)
                MOTION_SIGNED(0x22) = 15;
            if (((actor->xz_velocity > 2.0f && MOTION_BYTE(0x21)) ||
                 (!MOTION_BYTE(0x21) && (MOTION_SIGNED(0x22) > 0 || (!(pad->button & 0x10) && (pad->button & 0x4000))))) &&
                animation != 0x32) {
                blend = 9.0f;
                actor->unk83 = 0;
                if (actor->unk118 - 60.0f < actor->y_position) {
                    rate = D_80099638;
                    animation = 0x22;
                    actor->target_speed = 15.0f;
                } else {
                    rate = D_8009963C;
                    animation = 0xCE;
                    actor->target_speed = 23.0f;
                }
            }
        }
        if (!animation) {
            blend = 10.0f;
            rate = D_80099640;
            animation = 0xD1;
            if (actor->unk118 - actor->y_position < 70.0f) {
                animation = 0xCC;
                rate = D_80099644;
            }
            actor->target_speed -= D_80099648;
            if (actor->target_speed < 0.0f) actor->target_speed = 0.0f;
        }
        if (actor->in_water && actor->unk13C) {
            blend = 7.0f;
            animation = 0xCB;
        }
        if (actor->unk31C->unk11A || (actor->unk31C->unk78 && actor->unk31C->unk78 != 0x27))
            func_1506045C(actor, 0, 0, height, 1);
        if (animation) func_1505E650(actor, animation, rate, blend, 0.0f, 0.0f, 0);
        return;
    }
    /* A ledge transition can consume input before the ground jump. */
    if (actor->unk137 == 1) {
        animation = 0;
        if (!MOTION_BYTE(0x53)) {
            if (pad->stick_y > 50) {
                rate = D_8009964C;
                actor->unk31C->unk54 = 12;
                animation = 0xEA;
                actor->unk137 = 0;
                actor->disable_run = 16;
                actor->unk81 = 1;
                actor->gravity = 5.0f;
                actor->y_velocity = 48.0f;
            } else if (pad->stick_y < -50) {
                animation = 0x38;
                actor->unk137 = 0;
                actor->gravity = 3.5f;
            }
        }
        if ((D_800CC288 & 0x8000) || actor->unk31C->unk84) {
            actor->unk137 = 2;
            animation = 0x40;
            rate = 3.0f;
        }
        if (animation) {
            func_1505E650(actor, animation, rate, 4.0f, 0.0f, 0.0f, 0);
            return;
        }
    }

    linked = 0;
    detach = 0;
    animation = 0;
    /* The actor slot is one-based. Detach only for the supported IDs. */
    if (actor->unk65) {
        s32 id = D_800CBFA8[actor->unk65 * 0x32C];
        if ((id == 0x28 && D_800BE9F0 != 0x23) || id == 0x8A || id == 0x23) {
            linked = id + 1;
            detach = 1;
        }
    }
    if (linked || height <= 0.0f || actor->unk31C->unk55) {
        actor->unk137 = 0;
        jump = 0;
        offset = 0.0f;
        if ((D_800CC288 & 0x8000) && actor->unk31C->unk11A != 1 && actor->unk31C->unk11A != 3 &&
            (linked || (actor->unk13C < 100 && !actor->disable_jump && actor->disable_run != 255))) {
            offset = 15.0f;
            jump = 1;
            actor->unk100 &= 0xFE;
            if (detach) func_1506160C(actor, 1, 255, 0, 0);
            if (MOTION_BYTE(0x17)) {
                offset = 0.0f;
                animation = 0x279;
                rate = 1.25f;
                actor->unk84.uh = 0;
                actor->disable_jump = 10;
                actor->disable_run = 255;
                actor->unk83 = 255;
            } else if ((s16)actor->unk31C->unk8) {
                actor->unk83 = 255;
                actor->disable_run = 255;
                jump = 0;
                func_1505E650(actor, 0x43, 1.3f, 2.0f, 0.0f, 0.0f, 0);
            } else if (MOTION_BYTE(0x1A)) {
                animation = 0x32;
                offset = 0.0f;
                actor->disable_run = 255;
                actor->unk81 = 1;
                actor->y_velocity = 47.0f;
                actor->gravity = 6.0f;
            } else if (!(buttons & 0x2000) || MOTION_BYTE(0x7B) == 7 || MOTION_BYTE(0x7B) == 8) {
                if (actor->disable_run) {
                    actor->disable_run = 0;
                    actor->unk7A = actor->unk76 = actor->unk31C->unk4C;
                }
                animation = 0x32;
                if (actor->xz_velocity < 9.0f) {
                    offset = 0.0f;
                    actor->unk31C->unk31 = 1;
                } else {
                    rate = D_80099650;
                    actor->unk31C->unk31 = 2;
                    animation = 0x37;
                    if (actor->unk31C->unk78 == 0x21) {
                        animation = 0x19E;
                        rate = D_80099654;
                    }
                }
                if (MOTION_BYTE(0x7B) == 7 || MOTION_BYTE(0x7B) == 8) actor->unk31C->unk31 = 0;
                if (actor->unk31C->unk4E == 1) actor->y_velocity = 40.0f;
                else actor->y_velocity = 59.0f;
                if (actor->unk31C->unk4E == 2) {
                    actor->y_velocity = 80.0f;
                    sound = 0x7E2;
                }
                actor->gravity = 4.0f;
                if ((actor->unk184 & 31) == 12) actor->y_velocity *= D_80099658;
                if ((actor->unk184 & 31) == 19) {
                    animation = 0x32;
                    actor->y_velocity *= D_8009965C;
                }
                if (D_800CC27C) actor->unk81 = 0x82;
                else actor->unk81 = 2;
            } else {
                speed = actor->xz_velocity;
                if (!D_800CC27C) actor->unk81 = 1;
                else actor->unk81 = 0x81;
                offset = 0.0f;
                rate = D_80099660;
                actor->disable_run = 23;
                actor->unk83 = 100;
                animation = 0xEB;
                if (D_800CC27C) {
                    actor->xz_velocity = speed;
                    actor->y_velocity *= D_80099664;
                    actor->gravity = D_80099668;
                }
            }
        }
        if (jump) {
            if (sound && func_1506E46C((s32)actor, (s32)&sound, 1)) func_15060A30(sound, actor);
            wasAirborne = 0;
            if (linked) {
                actor->xz_velocity = 20.0f;
                if (linked == 0x29) func_15052F58(actor->unk65 - 1, 14);
                else if (linked == 0x8B) {
                    func_15052F58(actor->unk65 - 1, 5);
                    actor->xz_velocity = 30.0f;
                    if (D_800BE616) {
                        actor->unk7A = 0x3000;
                        if (actor->z_position > 0.0f) actor->unk7A = 0xB000;
                    }
                } else if (linked == 0x24) {
                    func_15052F58(actor->unk65 - 1, 14);
                    actor->xz_velocity = 27.0f;
                }
                actor->unk31C->unk30 = 0;
                actor->immune = 20;
                actor->unk76 = actor->unk7A + 0x1200;
                actor->unk65 = 0;
                actor->disable_run = 255;
                actor->y_velocity = 30.0f;
                actor->unk31C->unk31 = 0;
            }
            sound = 0;
            actor->unk31C->unk55 = 0;
            if (actor->unk31C->unk4E) actor->unkA9 = 5;
            if (animation != 0xEB && animation != 0x279) {
                actor->unk83 = 0;
                actor->unk28 = 80.0f;
            }
            if (actor->unk31C->unk4E != 2)
                func_1505E650(actor, animation, rate, 2.0f, offset, 0.0f, 0);
            height = 25.0f;
            actor->unkB8 = 0.0f;
            actor->unk110 = 0;
            actor->unk100 &= 0x53;
        }
        animation = 0;
    }
    func_1506045C(actor, buttons, D_800CC288, height, 0);
    blend = 2.0f;
    /* Dispatch can replace the motion state. Read the current pointer. */
    state = actor->unk31C;
    if ((MOTION_BYTE(0x98) || (u8)state->unk95) && !actor->disable_jump && (D_800CC288 & 0x8000)) {
        actor->unk76 = actor->unk7A = actor->unk31C->unk4C;
        actor->unk31C->unk31 = 1;
        actor->unk80 = 10;
        actor->unk83 = 0;
        actor->unk100 |= 8;
        actor->disable_run = 0;
        actor->unk100 &= 0xDE;
        animation = 0x37;
        rate = D_8009966C;
        if (!actor->in_water) {
            actor->y_velocity = 40.0f;
            actor->gravity = D_80099670;
        }
        actor->xz_velocity = actor->unk44 * D_80099674 + 15.0f;
        if (actor->unk44 < 4.0f) actor->unk76 = actor->unk7A = actor->unk76 + 0x8000;
        actor->unk31C->unk95 = 0;
        actor->unk31C->unk97 = 0;
        if (MOTION_BYTE(0x98)) func_151AE264(actor);
        actor->unk31C->unk54 = 0;
    } else if ((D_800CC288 & 0x8000) && !actor->unk31C->unk4E &&
               actor->unk84.uh != 0x3B && actor->unk84.uh != 0x3C &&
               !actor->unk137 && !actor->unk13C && !MOTION_BYTE(0x95) && !actor->unk31C->unk31 &&
               height > 55.0f && actor->unk118 != D_80099678 && actor->unk118 - actor->unk180 > 100.0f) {
        actor->unk81 = 1;
        actor->disable_run = 120;
        actor->unk137 = 0;
        animation = 0x3B;
        actor->gravity = 6.0f;
        actor->unk1CC = actor->y_position;
    }
    /* Start or sustain the tail spin, then cap the falling speed. */
    if (!D_800BE616 && wasAirborne && !actor->in_water && actor->unk13C < 101 &&
        actor->id != 150 && actor->unk31C->unk31 && !actor->unk31C->unk4E) {
        if (actor->unk31C->unk31 < 3) {
            if ((D_800CC288 & 0x8000) && actor->unk28 > 1.0f) {
                actor->xz_velocity *= D_8009967C;
                blend = 6.0f;
                animation = 0xE9;
                actor->unk31C->unk31 = 3;
                actor->y_velocity = 0.0f;
                actor->unk81 = 1;
                actor->gravity = 1.0f;
                actor->unk1CC = actor->y_position;
                if (actor->unk84.uh != 0xE9) {
                    func_100109D0(actor);
                    func_1000FA64(0x61E, actor->x_position, actor->y_position, actor->z_position, 0x7FFF,
                                  500, 200, (s32)func_1000EFB4, actor, (s32)D_80099428, 0, 0);
                    func_151C6EA0(actor, 255, 1);
                }
            }
        } else {
            actor->unk31C->unk31 += D_800BE9A0;
            if (actor->unk31C->unk31 < 13) actor->y_velocity = 8.0f;
            if (actor->unk31C->unk31 < 17) actor->animation_speed += 0.25f;
            else actor->animation_speed += (D_80099680 - actor->animation_speed) * D_80099684;
            rate = actor->animation_speed;
            animation = 0xE9;
            MOTION_BYTE(0x3C) = 6;
            if ((!(pad->button & 0x8000) && actor->unk31C->unk31 >= 19) || actor->unk31C->unk31 >= 62) {
                actor->disable_run = 255;
                actor->unk100 = 0x55;
                actor->unk31C->unk31 = 0;
                actor->gravity = 4.5f;
                func_1506AF74();
                animation = 0;
            } else {
                actor->unk80 = 1;
                actor->unkAA = 75;
                actor->unk83 = 1;
                if (actor->y_velocity < -8.0f) actor->y_velocity = -8.0f;
            }
        }
    }
    if (animation) func_1505E650(actor, animation, rate, blend, 0.0f, 0.0f, 0);
    if (sound) func_15060A30(sound, actor);
    if ((actor->unk81 & 7) == 2 && !(pad->button & 0x8000)) {
        actor->unk81--;
        actor->gravity = D_80099688;
    }
}
#undef MOTION_BYTE
#undef MOTION_SIGNED


/* Dispatch the actor's selected state, preserving the recursive overlay. */
void func_1506045C(struct127 *actor, u32 buttons, u32 flags, f32 height, s32 secondary) {
    s32 stunned;
    s32 command;
    s32 expired;
    s32 force;
    s32 result = 0;
    s32 saved;
    u8 *state;

    if (D_800C35EA == 1) {
        return;
    }
    force = 0;
    state = (u8 *)actor->unk31C;
    stunned = 0;
    expired = 0;
    if ((*(u16 *)(state + 0x72) != 0) && (secondary == 0)) {
        if (D_800BE9E4 < *(u16 *)(state + 0x72)) {
            *(u16 *)(state + 0x72) -= (u32)D_800BE9E4;
        } else {
            expired = 1;
            *(u16 *)(state + 0x72) = 0;
        }
    }
    state = (u8 *)actor->unk31C;
    command = state[0x75] & ~0x80;
    if ((state[0x7C] != 0) && (command == 0)) {
        command = state[0x7C];
    }
    if ((D_800BE9F0 != 0x29) && (D_800BE9F0 != 0x2E) &&
        (state[0x78] == 0) && (*(u16 *)D_800CC284 & 0x20) &&
        func_15080738(command)) {
        command = 0x1A;
    }
    state = (u8 *)actor->unk31C;
    if (state[0x78] == 0x1A) {
        command = 0x1A;
    }
    if (state[0x78] == 0x2A) {
        command = 0x2A;
    }
    if ((actor->unk13C != 0) || (actor->unk137 != 0)) {
        if (secondary == 0) {
            command = 0;
        } else {
            force = 1;
        }
    }
    if ((actor->unk65 != 0) && (secondary == 0)) {
        switch (D_800CBFA8[actor->unk65 * sizeof(struct127)]) {
            case 0x23:
            case 0x8A: command = 0x1B; break;
            case 0xC: command = 8; break;
            case 0x28: command = 0; break;
            default: command = 0xE; break;
        }
    }
    if (state[0x17] != 0) {
        command = 0x3C;
    }
    if ((secondary == 0) && (state[0x78] != 0) && (command != (state[0x78] & ~0x80))) {
        saved = state[0x75];
        state[0x75] = state[0x78];
        func_1506045C(actor, buttons, flags, height, 1);
        ((u8 *)actor->unk31C)[0x75] = saved;
        ((u8 *)actor->unk31C)[0x78] = 0;
    }
    if (actor->stunned != 0) {
        stunned = 1;
        flags = 0;
        buttons = 0;
    }
    state = (u8 *)actor->unk31C;
    if ((command != 0) && (state[0x4E] == 0)) {
        result = func_15065A5C(actor, buttons, flags, height, secondary,
            command, stunned, expired, force);
    }
    state = (u8 *)actor->unk31C;
    if ((state[0x7B] != 0) || (flags & 0x4000)) {
        func_150642AC(actor, flags, height, force, result);
    }
}
/* Original actor sound adapter: cached handles, material effect and spatial updates. */
void func_15060778(s32 arg0, struct127 *arg1, u16 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6) {
    s32 handle = 0;
    u16 result;
    u16 *slot = NULL;
    s32 effect = (arg6 & 8) ? 0 : (((u32)arg1->unk184 >> 3) & 0x30);

    switch (arg6 & 3) {
        case 1:
            slot = &arg1->unk8C;
            handle = *slot;
            break;
        case 2:
        case 3:
            slot = &arg1->unk8E;
            handle = *slot;
            if ((arg6 & 3) == 2) {
                break;
            }
            if ((func_1001147C(handle) == arg0) & 0x7FFF) {
                if (arg6 & 4) {
                    func_1000F91C(handle, arg2 + effect * 50, arg3 + arg1->unk13F * 10,
                        effect, 0, (s32)arg1->x_position, (s32)arg1->y_position,
                        (s32)arg1->z_position, arg4, arg5);
                } else {
                    func_1000F85C(handle, 0x10, arg3);
                    /* Command 8 consumes the full sum, unlike the spatial helpers. */
                    func_1000F85C(handle, 8, arg2 + effect * 50);
                }
                return;
            }
            arg0 |= 0x8000;
            break;
    }
    if (arg6 & 4) {
        result = func_10010E78(handle, arg0, arg2 + effect * 50, arg3, effect, 0,
            (s32)arg1->x_position, (s32)arg1->y_position,
            (s32)arg1->z_position, arg4, arg5);
    } else {
        result = func_10010BE8(handle, arg0, arg2 + effect * 50, 0x40, arg3, effect, 1);
    }
    if (slot != NULL) {
        *slot = result;
    }
}
void func_15060A30(s32 arg0, struct127 *arg1) {
    if (arg1->camera == NULL) {
        func_10010344(arg0, arg1, 0x6D60, 500, 2500);
    } else {
        func_15060778(arg0, arg1, 0x5DC0, 0, 500, 2500, 1);
    }
}

void func_15060A9C(s32 arg0, struct127 *arg1) {
    if (arg1->camera == NULL) {
        func_10010630(arg0, arg1, 0x5DC0, 500, 2500);
    } else {
        func_15060778(arg0, arg1, 0x5DC0, 0, 500, 2500, 0);
    }
}

void func_15060B04(s32 arg0, struct127 *arg1, s32 arg2) {
    if (arg1->camera == NULL) {
        func_10010630(arg0, arg1, arg2, 500, 2500);
    } else {
        func_15060778(arg0, arg1, arg2, 0, 500, 2500, 0);
    }
}

void func_15060B70(s32 arg0, void *arg1) {
    func_10010154(arg0, arg1, 0x6D60, 0x1F4, 0x9C4);
}

s32 func_15060BA4(struct127 *arg0, s32 arg1) {
    if (arg0->health == 6) {
        return 0;
    }
    arg0->health += arg1;
    if (arg0->health >= 7) {
        arg0->health = 6;
    }
    return 1;
}
/* Update the actor anchor from its selected transform, or its own position. */
void func_15060BE0(struct127 *actor) {
    s32 updated = 0;
    struct124 *model;
    f32 *transform;
    f32 x;
    f32 z;
    f32 y;
    f32 length;
    f32 direction_x;
    f32 direction_y;
    f32 direction_z;

    if ((actor->id != 0xFF) && (actor->unk1D4 != NULL) && (D_800C3E90 == 0)) {
        model = D_800D1C90[actor->id];
        /* Metadata +0x27 selects a 0x40-byte matrix; +0x14 is signed distance. */
        transform = ((f32 (*)[16])actor->unk1D4)[((u8 *)model)[0x27]];
        /* The radial distance becomes the Y component after normalization. */
        y = *(s16 *)model->pad14 * actor->y_scale;
        if (y != 0.0f) {
            direction_x = transform[4];
            direction_y = transform[5];
            direction_z = transform[6];
            length = sqrtf(direction_x * direction_x + direction_y * direction_y + direction_z * direction_z);
            if (length != 0.0f) {
                length = y / length;
            }
            x = direction_x * length;
            y = direction_y * length;
            z = direction_z * length;
        } else {
            z = y = x = 0.0f;
        }
        /* Reserved actor bytes 0x1BC..0x1C1 contain three signed coordinates. */
        ((s16 *)&actor->pad1BC)[0] = (s16)(s32)(transform[12] + x);
        ((s16 *)&actor->pad1BC)[1] = (s16)(s32)(transform[13] + y);
        *(s16 *)&actor->pad1C0 = (s16)(s32)(transform[14] + z);
        updated = 1;
    }
    if (updated == 0) {
        ((s16 *)&actor->pad1BC)[0] = (s16)(s32)actor->x_position;
        ((s16 *)&actor->pad1BC)[1] = (s16)(s32)actor->y_position;
        *(s16 *)&actor->pad1C0 = (s16)(s32)actor->z_position;
    }
}

extern struct127 D_800CC5FC[24];
extern u8 D_800CC335;

/* Clear occupied actors' one-based links, using the retail wrapped address difference. */
void func_15060D54(struct127 *removed) {
    s32 index;

    if (D_800CC2D0[0].interaction_state != 0 &&
        ((s32)((u32)removed - (u32)D_800CC2D0) / 0x32C) + 1 == D_800CC335) {
        D_800CC335 = 0;
    }
    for (index = 0; index < 24; index++) {
        if (D_800CC5FC[index].interaction_state != 0 &&
            ((s32)((u32)removed - (u32)D_800CC2D0) / 0x32C) + 1 == D_800CC5FC[index].unk65) {
            D_800CC5FC[index].unk65 = 0;
        }
    }
}

extern u8 *D_800D210C;
s32 func_1514D310(u8 *);
void func_151695F0(void *, u8);
void func_15084558(struct127 *);
void func_1504AF10(struct127 *, s32, s32);
void func_1503E260(s32);
s32 func_150303E4(u8 *);
void func_15188AD0(s32);

/* Release an actor's slot and owned resources before returning it to the pool.
 * These untyped areas of struct127 hold 32-bit pointers in the guest layout. */
void func_15060F28(struct127 *actor, s32 reason) {
    struct129 *record;
    void *resource;
    struct126 *data;
    u8 i;

    func_1514D310((u8 *)actor);
    func_151695F0(actor, 0);
    if (actor->unk5 != 2 && actor->unk5 != 3) {
        func_15084558(actor);
        func_150626EC(actor, reason);
    }
    if (reason == 1) {
        func_1504AF10(actor, 1, 0);
        func_1503E260(actor - D_800CC2D0);
    }

    /* Some records preserve the high bit of the slot state. */
    if (actor->unk13F != 0xFF) {
        if (reason != 2) {
            if (actor->unk144 != 0) {
                record = actor->unk144;
                if (record->unk0 & 0x20) {
                    record->unk2 = 1;
                    D_800D210C[actor->unk13F] = 0;
                } else if (record->unk0 & 1) {
                    D_800D210C[actor->unk13F] = 0;
                } else {
                    record->unk2 = 1;
                    D_800D210C[actor->unk13F] &= 0x80;
                }
            } else {
                D_800D210C[actor->unk13F] &= 0x80;
            }
        } else {
            D_800D210C[actor->unk13F] = 0;
        }
    }

    if (*(void **)&actor->pad260[0] != 0) {
        func_10004074(*(void **)&actor->pad260[0]);
    }
    if (*(void **)&actor->pad260[4] != 0) {
        resource = *(void **)&actor->pad260[4];
        func_10004074(resource);
    }
    if (*(void **)&actor->pad260[8] != 0) {
        resource = *(void **)&actor->pad260[8];
        func_10004074(resource);
    }
    if (*(void **)&actor->pad260[12] != 0) {
        resource = *(void **)&actor->pad260[12];
        func_10004074(resource);
    }
    if (*(void **)&actor->pad1D8 != 0) {
        func_10004074(*(void **)&actor->pad1D8);
    }
    if (*(struct102 **)actor->pad2D4 != 0) {
        func_1516972C(*(struct102 **)actor->pad2D4);
    }

    /* The last per-player index is inclusive. */
    if (*(s32 **)&actor->unk301[3] != 0) {
        for (i = 0; i <= D_80082FA0; i++) {
            func_100043B4(((s32 **)&actor->unk301[3])[i], 4);
        }
    }
    if (*(s32 **)&actor->unk301[19] != 0) {
        resource = *(s32 **)&actor->unk301[19];
        func_100043B4(resource, 4);
    }
    if (actor->unk2D0 != 0) {
        func_10004074(actor->unk2D0);
    }
    if (actor->channel_descriptor != 0) {
        func_10004074(actor->channel_descriptor);
    }
    if (actor->unk31C != 0) {
        if (actor->unk31C->unk11C != 0) {
            func_10004074(actor->unk31C->unk11C);
        }
    }

    /* The callbacks may change the attachment. Read it again before freeing it. */
    func_10010AA8(actor);
    func_150303E4((u8 *)actor);
    func_15060D54(actor);
    func_15188AD0((s32)actor);
    if (actor->unk31C != 0) {
        data = actor->unk31C;
        func_10004074(data);
    }
    func_1505F188(actor);
}

extern f32 D_8009968C;
typedef struct {
    s16 x, y, z;
    u16 speed;
} PathPoint611E8;

/* Find the closest path point in the XZ plane. At a distant interior
 * point, use the closer neighbor to choose the segment to follow. */
void func_150611E8(struct127 *actor, s32 path) {
    s32 i;
    s32 nearest;
    s32 best;
    s16 x, z;
    s32 count;
    PathPoint611E8 *points;
    f32 speed;
    f32 factor;
    u16 angle;

    count = D_800D2108[path];
    if (count >= 3) {
        x = actor->x_position;
        z = actor->z_position;
        best = 0x7FFFFFFF;
        for (i = 0; i < count; i++) {
            s32 dx, dz;
            dx = x - ((PathPoint611E8 **)D_800D2104)[path][i].x;
            dz = z - ((PathPoint611E8 **)D_800D2104)[path][i].z;
            /* Strict comparison preserves the first point on ties. */
            if (dx * dx + dz * dz < best) {
                nearest = i;
                best = dx * dx + dz * dz;
            }
        }
        if (nearest != 0 && count != nearest + 1) {
            points = (PathPoint611E8 *)D_800D2104[path];
            if (best > 28000) {
                s32 dx, dz;
                dx = x - points[nearest + 1].x;
                dz = z - points[nearest + 1].z;
                best = dx * dx + dz * dz;
                dx = x - points[nearest - 1].x;
                dz = z - points[nearest - 1].z;
                /* Strict comparison preserves the first point on ties. */
            if (dx * dx + dz * dz < best) {
                    nearest--;
                }
            }
            speed = points[nearest + 1].speed == 0 ? 8.0f : (f32)points[nearest + 1].speed;
            factor = speed * D_8009968C;
            if (factor > 1.0f) {
                factor = 1.0f;
            }
            angle = func_1505A630(points[nearest + 1].x - points[nearest].x,
                                  points[nearest].z - points[nearest + 1].z, 0);
            if (actor->unk31C != NULL && speed > 20.0f) {
                *(s16 *)((u8 *)actor->unk31C + 0x68) = angle | 1;
            }
            func_150593C4(actor, angle, speed, factor);
        }
    }
}
// TODO: is this really struct127?
void func_150615DC(struct127 *arg0) {
    arg0->unk7 = 0xFF;
    arg0->unk8 = 0xFF;
    arg0->unk9 = 0;
    arg0->unkA = 0;
    arg0->unkE.ub[1] = 0;
    arg0->unkB = arg0->unkC = arg0->unkD = arg0->unkE.ub[0] = 0xFF;
}
/* Apply command priority and per-slot byte resets to the actor's command state. */
void func_1506160C(struct127 *actor, u8 command, u8 first, u8 second, u8 slot) {
    s32 value;
    u32 mask;

    value = command;
    if (value >= 8) {
        if (value != 10) {
            if (value == 8) {
                value = slot;
                mask = 1U << value;
                actor->unkE.ub[1] |= mask;
                first = 0;
            } else {
                value = slot;
                mask = 1U << value;
                actor->unkE.ub[1] &= ~mask;
                first = 255;
            }
            if (actor->unkE.ub[1] & (mask << 4)) {
                ((u8 *)actor)[0xB + value] = first;
            }
            actor->unkE.ub[1] &= ~(mask << 4);
        } else {
            value = slot;
            actor->unkE.ub[1] |= (1U << value) << 4;
            first = 0;
        }
        if (actor->pad2FC[1] || D_800DBFF4.bytes[value]) {
            ((u8 *)actor)[0xB + value] = first;
        }
    } else {
        if (value < actor->unkA) {
            return;
        }
        if (value == 4) {
            actor->unkA = command;
            actor->unk7 = 0;
            actor->unk8 = 255;
            actor->unk9 = 32;
        } else if (value == 5) {
            actor->unkA = command;
            actor->unk8 = 0;
            actor->unk9 = 32;
        } else if (value == 6) {
            actor->unkA = command;
            actor->unk8 = 0;
            actor->unk9 = 8;
        } else if (value == 2) {
            actor->unkA = command;
            actor->unk8 = first;
            actor->unk9 = second;
        } else if (value == 1) {
            actor->unkA = 0;
            actor->unk7 = first;
            actor->unk8 = first;
        }
        if (D_800DBFF4.word) {
            actor->unk7 = actor->unk8;
        }
    }
}
/* Update channel fades and complete the actor's transition state. */
void func_150617BC(struct127 *actor) {
    s32 slot;
    s32 level;
    s32 value;
    u32 mask;
    u8 *cursor;
    if (actor->interaction_state != 0) {
        mask = 1;
        for (slot = 0, cursor = (u8 *)actor; slot <= D_80082FA0; slot++, cursor++) {
            if (actor->unkE.ub[1] & mask) {
                level = cursor[0xB];
                if (level > 0) {
                    value = D_800DBFF4.bytes[slot] == 0 ? level - 50 : 0;
                    if (value < 0) value = 0;
                    cursor[0xB] = value;
                }
            } else {
                level = cursor[0xB];
                if (level < 255) {
                    value = D_800DBFF4.bytes[slot] == 0 ? level + 50 : 255;
                    if (value > 255) value = 255;
                    cursor[0xB] = value;
                }
            }
            mask <<= 1;
        }
        if (actor->unkA != 0) {
            if (actor->unk7 != actor->unk8) {
                if (actor->unk7 < actor->unk8) {
                    value = actor->unk7 + actor->unk9;
                    if (value > actor->unk8) value = actor->unk8;
                } else {
                    value = actor->unk7 - actor->unk9;
                    if (value < actor->unk8) value = actor->unk8;
                }
                actor->unk7 = value;
            }
            if (actor->unk7 == actor->unk8) {
                if (actor->unkA == 6) func_15060F28(actor, 1);
                else if (actor->unkA == 5) func_15060F28(actor, 2);
                else actor->unkA = 0;
            }
        }
    }
}
// ???
s32 func_1506196C(u8 *arg0, s32 arg1) {
    s32 result;

    result = arg0[7] * (arg0 + arg1)[0xB];
    if (result == 0xFE01) {
        result = 0xFF;
    } else {
        result = result >> 8;
    }
    return result;
}
/* Refresh active-actor flags, then make one ordered pass over queued links. */
void func_150619A8(void) {
    struct127 *actor;
    struct127 *linked;
    u8 pending[25];
    s32 count = 0;
    s32 i, j, index;

    for (i = 0; i < 25; i++) {
        actor = &D_800CC2D0[i];
        if (actor->interaction_state != 0) {
            if (((u8 *)actor)[0x2FD] != 0) {
                ((u8 *)actor)[0x2FD]--;
            }
            func_150617BC(actor);
            if (func_150623F4(actor) != 0) {
                actor->unk2FA |= 1;
            } else {
                actor->unk2FA &= ~1;
                if (((u8 *)actor)[0x20B] != 0 ||
                    ((u8 *)actor)[0x20C] != 0 ||
                    ((u8 *)actor)[0x20D] != 0 ||
                    ((u8 *)actor)[0x20E] != 0) {
                    pending[count++] = i;
                }
            }
        }
    }
    if (count != 0) {
        for (i = 0; i < count; i++) {
            index = pending[i];
            actor = &D_800CC2D0[index];
            for (j = 0; j < 4; j++) {
                if (((u8 *)actor)[0x20B + j] != 0) {
                    linked = func_15083E90(((u8 *)actor)[0x20B + j]);
                    if (linked != 0 && (linked->unk2FA & 1) != 0) {
                        actor->unk2FA |= 1;
                        break;
                    }
                }
            }
        }
    }
}
/* The shared 24-byte block also holds two signed rotation counters at 0x12. */
typedef struct {
    f32 fastAngle, slowAngle;
    s8 drift, offset, direction;
    u8 phase[4];
    u8 ticks, fade;
#ifdef __GNUC__
} __attribute__((__may_alias__)) ActorVisualState;
#else
} ActorVisualState;
#endif

typedef struct { u8 rate[4]; } PaletteRates;

extern PaletteRates D_800860F0;
extern s32 D_8009942C[];
extern f32 D_80099690;
extern u32 D_800C4020[];

f32 func_150489B0(u8);
void func_1501B660(struct127 *, f32 *, s32);
void func_150F1CB0(u8 *);

#define FX (*(ActorVisualState *)D_800CC298)
#define FRAME ((u8 *)actor + 0x68)

/* Scroll shared textures once per type, but animate individual visible actors. */
void func_15061B4C(void) {
    struct127 *actor;
    s32 id;
    s32 i;
    s32 offset;
    u8 updated[10];
    f32 weights[4];
    PaletteRates rates;

    bzero(updated, sizeof(updated));
    /* The linker symbol after the 25 regular slots is a separate object on hosts. */
    actor = D_800CC2D0;
    do {
        if (!actor->interaction_state || !actor->unk2FA) {
            continue;
        }
        id = actor->id;
        if (id == 0x13 && !updated[0]) {
            func_15062D10(id, 0x5E, 0, -1, 0, 0);
            func_15062D10(id, 0x60, 0, -1, 0, 0);
            func_15062D10(id, 0x62, 0, -1, 0, 0);
            func_15062D10(id, 0x64, 0, -1, 0, 0);
            updated[0] = 1;
        } else if (id == 0x23 && !updated[1]) {
            func_15062D10(id, 0x1E9, 0, -1, 0, 0);
            func_15062D10(id, 0x1EB, 0, -1, 0, 0);
            func_15062D10(id, 0x1ED, 0, -1, 0, 0);
            func_15062D10(id, 0x1EF, 0, -1, 0, 0);
            updated[1] = 1;
        } else if (id == 0x24 && !updated[2]) {
            if ((u32)func_150ADA20() % 1000U < 300U) {
                FX.drift = (u32)func_150ADA20() % 5U - 2;
            }
            func_15062D10(id, 4, -4, FX.drift, 0, 0);
            if (D_800C4020[id]) {
                func_15062E24(id, ((s32 *)D_800C4020[id])[0], 55, 0, FX.slowAngle, 2, 1);
                func_15062E24(id, ((s32 *)D_800C4020[id])[1], 39, 55, FX.fastAngle, 1, 0);
            }
            FX.fastAngle += -4.0f * D_800BE9E4;
            if (FX.fastAngle <= 0.0f) {
                FX.fastAngle += 360.0f;
            }
            FX.slowAngle += -0.5f * D_800BE9E4;
            if (FX.slowAngle <= 0.0f) {
                FX.slowAngle += 360.0f;
            }
            updated[2] = 1;
        } else if (id == 0x2C && !updated[3]) {
            offset = FX.offset;
            if (offset >= 41) {
                FX.direction = -1;
            } else if (offset <= 0) {
                FX.direction = 1;
            }
            FX.offset = offset + FX.direction;
            func_15062D10(id, 170, FX.offset, 0, 0, 1);
            updated[3] = 1;
        } else if (id == 0x3A && !updated[4]) {

            rates = D_800860F0;

            if (actor->unk1D4) {
                for (i = 0; i < 4; i++) {
                    weights[i] = (func_150489B0(FX.phase[i]) + 1.0f) * 0.5f;
                    FX.phase[i] += rates.rate[i];
                }
                func_1501B660(actor, weights, 1);
                updated[4] = 1;
            }
        } else if (id == 0x3F && !updated[5]) {
            func_15062D10(id, 4, 0, -4, 0, 0);
            updated[5] = 1;
        } else if (id == 0x4B) {
            if (!updated[6]) {
                updated[6] = 1;
                func_15062D10(id, 0x173, -4, 0, 0, 0);
                func_15062D10(id, 0x175, -2, 0, 0, 0);
                func_15062D10(id, 0x177, -1, 0, 0, 0);
            }
            /* This timer advances per actor even when texture scrolling was shared. */
            if (FX.ticks >= 4) {
                FX.ticks = 0;
                FRAME[1] = FRAME[1] == 5 ? 0 : FRAME[1] + 1;
                if (FRAME[1] >= 3) {
                    FRAME[0] = 5 - FRAME[1];
                } else {
                    FRAME[0] = FRAME[1];
                }
                FRAME[0] += 15;
            } else {
                FX.ticks += D_800BE9E4;
            }
        } else if (id == 0x45) {
            s32 frame = FRAME[5];

            if (frame >= 10) {
                frame -= 10;
            } else {
                frame = frame * 2 + 6;
            }
            FRAME[0] = frame;
        } else if (id == 0x5B) {
            for (i = 0; i < 2; i++) {
                s32 frame = FRAME[4 + i];

                if (frame >= 10) {
                    frame -= 10;
                } else {
                    frame = D_8009942C[frame];
                }
                FRAME[i] = frame;
            }
        } else if (id == 0x54) {
            f32 weight;

            if (actor->unk2EC) {
                FX.fade = FX.fade < 235 ? FX.fade + 20 : 255;
            } else {
                FX.fade = FX.fade > 20 ? FX.fade - 20 : 0;
            }
            weight = (u32)FX.fade * D_80099690;
            func_1501B660(actor, &weight, 0);
        } else if (id == 0x8A) {
            if (D_800BE9F0 != 0x30) {
                if (actor->unk84.uh == 1) {
                    func_15062D10(id, 0x253, 0, 16, 0, 0);
                    func_15062D10(id, 0x255, 0, 8, 0, 0);
                    func_15062D10(id, 0x257, 0, 4, 0, 0);
                }
            } else {
                func_15062FC0(actor, 0, 0, 4096, 4096, 12, 0, actor->unk84.uh == 1 ? -D_800BE9E4 * 40 : 0);
            }
        } else if (id == 0x42) {
            if (actor->unk84.uh == 2 || actor->unk84.uh == 1) {
                if (FRAME[0] == 13) {
                    FRAME[0] = 12;
                }
                if (((u32)func_150ADA20() & 3) == 0) {
                    FRAME[0] = FRAME[0] == 21 ? 12 : 21;
                }
            } else {
                FRAME[0] = 13;
            }
        } else if (id == 0x7B) {
            func_150F1CB0((u8 *)actor);
        } else if (id == 0x92 && !updated[9]) {
            func_15062D10(id, 4, 0, -2, 0, 0);
            func_15062D10(id, 0x13B, 0, -2, 0, 0);
            func_15062D10(id, 0x20D, 0, -2, 0, 0);
            updated[9] = 1;
        } else if (id == 0x43) {
            func_15062D10(id, 4, 20, 8, 0, 0);
        }
#if defined(__GNUC__)
    } while (++actor != D_800CC2D0 + 25);
#else
    } while (++actor != (struct127 *)&D_800D121C);
#endif
}

#undef FRAME
#undef FX

extern f32 D_800D9C10[][4][4];
s32 func_150229E4(struct127 *);
s32 func_150A6360(u8 *, f32 [4][4], f32, f32, f32, f32, f32, f32);

/* Keep actors with a nearby spawn point or a visible bounding volume active. */
s32 func_150623F4(struct127 *actor) {
    u8 id;
    s32 i;
    s32 hidden;
    s32 count;
    f32 radius, height;
    f32 dx, dz;

    radius = actor->unk144 ? *(u16 *)((u8 *)actor->unk144 + 0x2A) : 0U;
    if (radius == 0.0f) return 1;
    if (actor->unk127 != 255) return 1;
    if (D_800C3638 && func_150229E4(actor)) return 1;
    count = 0;
    if (D_80082FA0 >= 0) {
        u8 *p = (u8 *)actor;
        do {
            count += p[0xB];
        } while (++p <= D_80082FA0 + (u8 *)actor);
    }
    /* A nonzero sum also guarantees the view loop below runs. */
    if (!count) return 0;
    if ((actor->unk74 & 15) != 15) return 1;
    /* The spawn point stores signed coordinates and an unsigned radius.
     * The distance test compares against the signed low word of its square. */
#define SPAWN_FIELD(n) (((u16 *)D_800D2104[actor->unk13F])[n])
    if (D_800D2108[actor->unk13F]) {
        hidden = 1;
        for (i = 0; i < D_8008FD8C; i++) {
            dx = (s16)SPAWN_FIELD(0) - D_800CC2D0[i].x_position;
            dz = (s16)SPAWN_FIELD(2) - D_800CC2D0[i].z_position;
            if (dx * dx + dz * dz < (s32)((u32)SPAWN_FIELD(3) * SPAWN_FIELD(3))) {
                hidden = 0;
                break;
            }
        }
        if (!hidden) return 1;
    }
#undef SPAWN_FIELD

    id = actor->id;
    height = *(s16 *)((u8 *)D_800D1C90[id] + 0x10) * actor->y_scale;
    for (i = 0; i <= D_80082FA0; i++) {
        hidden = 1;
        if (func_150A6360(i * 0x180 + (u8 *)D_800BE628, D_800D9C10[i],
                          actor->x_position, actor->y_position + height, actor->z_position,
                          radius, radius, 20000.0f)) {
            hidden = 0;
            break;
        }
    }
    if (!hidden) return 1;
    return 0;
}

/* Submit the request to active actors attached to the selected owner slot. */
void func_150626EC(struct127 *owner, s32 request) {
    s32 index;
    struct127 *record;

    for (index = 0; index < 25; index++) {
        record = &D_800CC2D0[index];
        if (record->interaction_state != 0 &&
            record->unk65 == (s32)((u32)owner - (u32)D_800CC2D0) / (s32)sizeof(struct127) + 1 &&
            record->unk127 == 255) {
            func_15060F28(record, request);
        }
    }
}
void func_150627D4(struct127 *arg0) {
    arg0->unk2FB = 0;
    func_1503B840(arg0);
    func_15039CC8(arg0);
}
void func_15033EC4(s32, s32);

/* Exchange the actor records while keeping each slot's identity and 0x144 pointer. */
void func_15062800(struct127 *src, struct127 *dst) {
    u32 dstSlot;
    u32 srcSlot;
    struct127 saved;
    s32 i;
    struct129 *slotData;

    func_15146508(src, dst);
    bcopy(dst, &saved, sizeof(saved));
    bcopy(src, dst, sizeof(saved));
    bcopy(&saved, src, sizeof(saved));

    dstSlot = dst - D_800CC2D0;
    dst->unk127 = dstSlot;
    dst->unique_id = dstSlot + 1;
    dst->unk13F = dstSlot;
    dst->camera = &D_800DBFF0[dstSlot];
    srcSlot = src - D_800CC2D0;
    src->unk127 = srcSlot;
    src->unique_id = srcSlot + 1;
    src->unk13F = srcSlot;
    src->camera = NULL;

    slotData = src->unk144;
    src->unk144 = dst->unk144;
    dst->unk144 = slotData;
    D_800DBFF0[dstSlot].unk3D4 = (struct127 *)dst->unk31C;
    ((u8 *)dst->unk31C)[0x197] = 0;
    func_15033EC4(dst->unique_id, src->unique_id);
    if (*(struct102 **)dst->pad2D4) {
        func_1516972C(*(struct102 **)dst->pad2D4);
        *(struct102 **)dst->pad2D4 = NULL;
    }
    if (*(struct102 **)src->pad2D4) {
        func_1516972C(*(struct102 **)src->pad2D4);
        *(struct102 **)src->pad2D4 = NULL;
    }
    func_150615DC(dst);
    for (i = 0; i < 25; i++) {
        if ((u32)i != dstSlot && (u32)i != srcSlot && D_800CC2D0[i].interaction_state) {
            s32 target = D_800CC2D0[i].unk65;
            if (target) {
                target--;
                if ((u32)target == dstSlot) D_800CC2D0[i].unk65 = srcSlot + 1;
                else if ((u32)target == srcSlot) D_800CC2D0[i].unk65 = dstSlot + 1;
            }
        }
    }
    if (dst->unk13C >= 100) {
        u8 linked = dst->unk13C - 100;
        D_800CC2D0[linked].unk13D = dstSlot + 100;
    }
    func_150627D4(dst);
}

void func_15062AC4(struct127 *arg0) {
    if (arg0->unkE6 && arg0->unkE4) {
        f32 tmp = arg0->unkE4;
        arg0->unkEC = tmp / arg0->unkE6;
        arg0->unkF0 = arg0->unkE6 / tmp;
    } else {
        arg0->unkF0 = arg0->unkEC = 0.0f;
    }
}

void func_15062B1C(struct127 *arg0, f32 arg1) {
    arg0->unkE4 = arg0->xz_scale * arg1;
    func_15062AC4(arg0);
}

void func_15062B50(struct127 *arg0, f32 arg1) {
    arg0->unkE6 = arg0->y_scale * arg1;
    func_15062AC4(arg0);
}

void func_15062B84(struct127 *arg0) {
    if (arg0->unkD4 && arg0->unkD2) {
        f32 tmp = arg0->unkD2;
        arg0->unkDC = tmp / arg0->unkD4;
        arg0->unkE0 = arg0->unkD4 / tmp;
    } else {
        arg0->unkDC = 0.0f;
        arg0->unkE0 = 0.0f;
    }
}

void func_15062BDC(struct127 *arg0, f32 arg1, f32 arg2) {
    struct124 *temp_v0;

    arg0->xz_scale = arg1;
    arg0->y_scale = arg2;
    if (arg0->id != 255) {
        temp_v0 = D_800D1C90[arg0->id];
        arg0->unkD2 = (s32) (temp_v0->unk20 * arg0->xz_scale);
        arg0->unkD4 = (s32) (temp_v0->unk22 * arg0->y_scale);
        arg0->unkD6 = (s32) (temp_v0->unk24 * arg0->y_scale);
        arg0->unkE4 = (s32) (temp_v0->unk1A * arg0->xz_scale);
        arg0->unkE6 = (s32) (temp_v0->unk1C * arg0->y_scale);
        arg0->unkE8 = (s32) (temp_v0->unk1E * arg0->y_scale);
        func_15062AC4(arg0);
        func_15062B84(arg0);
    }
}
extern s32 **D_800C4488[];
/* Update packed coordinates with the original strict single-wrap tests. */
void func_15062D10(s32 slot, s32 entry, s32 dx, s32 dy, s32 bank, s32 absolute) {
    s32 *command;
    s32 first;
    s32 *entryHome = &entry;
    s32 width;
    s32 height;
    s32 x;
    s32 y;
    if ((&D_800D19A0)[slot] == 0) {
        return;
    }
    command = D_800C4488[slot][bank] + *entryHome * 2;
    width = ((command[1] >> 12) & 0xFFF) + 2;
    height = (command[1] & 0xFFF) + 2;
    first = command[0];
    if (absolute != 0) {
        x = dx & 0xFFF;
    } else {
        x = (s32)((u32)((first >> 12) & 0xFFF) + (u32)dx);
        if (width < x) {
            x -= width;
        } else if (x < 0) {
            x += width;
        }
    }
    if (absolute != 0) {
        y = dy & 0xFFF;
    } else {
        y = (s32)((u32)(first & 0xFFF) + (u32)dy);
        if (height < y) {
            y -= height;
        } else if (y < 0) {
            y += height;
        }
    }
    first = (first & 0xFF000000) | (y & 0xFFF);
    command[0] = first | ((x & 0xFFF) << 12);
}
/* Non-matching C placeholders for asm/nonmatchings/game_83300/func_15062E24.s. */
/* Rotate the selected texture-coordinate section of each matching actor.
 * Reload the coordinate slot for each dispatch, preserving helper mutations.
 */
void func_15062E24(s32 category, s32 vertexOffset, s32 vertexCount,
    s32 coordinateOffset, s32 angle, s32 sectionIndex, s32 doubleSpan) {
    struct127 *actor;
    s32 index;
    s32 firstSpan;
    s32 secondSpan;
    Vtx *vertices;
    s32 *coordinateSlot = &D_800C6360[category];

    index = 0;
    if (*coordinateSlot != 0) {
        actor = D_800CC2D0;
        for (; index < 25; index++, actor++) {
            if (actor->interaction_state != 0 && actor->id == category &&
                actor->unk2FA != 0) {
                firstSpan = ((TextureSection15062E24 *)((u8 *)D_800C5338[category] + (u32)sectionIndex * 12))->firstSpan;
                secondSpan = ((TextureSection15062E24 *)((u8 *)D_800C5338[category] + (u32)sectionIndex * 12))->secondSpan;
                if (doubleSpan != 0) {
                    firstSpan *= 2;
                    secondSpan *= 2;
                }
                vertices = *(Vtx **)((u8 *)&D_800CC2D0[index] +
                    (u32)D_800BE9C0 * 4 + 0x28C);
                if (vertices != NULL) {
                    vertices += vertexOffset;
                    func_15094AB8(vertices,
                        (s16 *)((u8 *)(u32)*coordinateSlot + (u32)coordinateOffset * 4),
                        vertexCount, (f32)angle, secondSpan, firstSpan);
                }
            }
        }
    }
}
extern u32 D_800C4020[];
/* Shift the selected vertex bank's texture coordinates from the other bank. */
void func_15062FC0(struct127 *owner, s32 part, s32 unusedWord,
    s32 sPeriod, s32 tPeriod, s32 count, u32 sOffset, u32 tOffset) {
    Vtx *current;
    Vtx *previous;
    u8 *bankBase;
    s32 bank;
    s32 partIndex;
    s32 index;
    u32 sSpan = sPeriod;
    bank = D_800BE9C0;
    bankBase = (u8 *)owner + owner->pad1C8 * 8;
    current = *(Vtx **)(bankBase + bank * 4 + 0x28C);
    previous = *(Vtx **)(bankBase + (bank == 0) * 4 + 0x28C);
    if (current != NULL) {
        if (part != -1) {
            partIndex = ((s32 *)D_800C4020[owner->id])[part];
            current += partIndex;
            previous += partIndex;
        }
        if (sOffset != 0) {
            if (current->v.tc[0] > (s32)sSpan) {
                sOffset = sOffset - sSpan;
            } else if (current->v.tc[0] < 0) {
                sOffset = sOffset + sSpan;
            }
        }
        if (tOffset != 0) {
            if (current->v.tc[1] > tPeriod) {
                tOffset = tOffset - tPeriod;
            } else if (current->v.tc[1] < 0) {
                tOffset = tOffset + tPeriod;
            }
        }
        for (index = 0; index < count; index++) {
            current[index].v.tc[0] = previous[index].v.tc[0] + sOffset;
            current[index].v.tc[1] = previous[index].v.tc[1] + tOffset;
        }
    }
}
/* Notify other live object slots whose attached reaction byte is still clear. */
void func_15063168(struct127 *object) {
    s32 index;
    s32 selfIndex;
    struct126 *attached;

    if (D_8008FD8C > 0) {
        selfIndex = ((char *)object - (char *)D_800CC2D0) / 0x32C;

        index = 0;
        do {
            if (index == selfIndex) {
                goto next;
            }
            if (!((1 << index) & D_800CC268)) {
                goto next;
            }
            attached = D_800CC2D0[index].unk31C;
            if (attached == 0) {
                goto next;
            }
            if (*(u8 *)((char *)attached + 0x1AC) != 0) {
                goto next;
            }
            func_15194FF4(object, &D_800CC2D0[index], 1);
        next:
            index++;
        } while (index < D_8008FD8C);
    }
}
s32 func_15082A44(u8 *, s32, s32, s32, s32);
/* Refresh the actor resource while preserving its placement and motion snapshots. */
void func_15063254(struct127 *actor, u32 field4, u32 field3, f32 value) {
    u32 identifier;
    struct129 *auxiliary;
    struct108 *camera;
    f32 x;
    f32 y;
    f32 z;
    f32 fieldB8;
    f32 field40;
    f32 fieldC4;
    u32 facing;

    identifier = actor->unk13F;
    auxiliary = actor->unk144;
    auxiliary->unk4 = field4;
    auxiliary->unk3 = field3;
    auxiliary->unk20 = value;
    auxiliary->unk24 = value;
    auxiliary->unk2 = 0;
    camera = actor->camera;
    x = actor->x_position;
    y = actor->y_position;
    z = actor->z_position;
    fieldB8 = actor->unkB8;
    field40 = actor->unk40;
    fieldC4 = actor->unkC4;
    facing = actor->unk76;
    func_15060F28(actor, 0);
    func_15082A44((u8 *)auxiliary, identifier, 0, 0,
                  (s32)((u32)actor - (u32)D_800CC2D0) / (s32)sizeof(struct127) + 1);
    actor->x_position = x;
    actor->y_position = y;
    actor->camera = camera;
    actor->z_position = z;
    actor->unkB8 = fieldB8;
    actor->unk40 = field40;
    actor->unk76 = facing;
    actor->unk7A = facing;
    actor->old_x_position = x;
    actor->old_y_position = y;
    actor->unk1CC = actor->y_position;
    actor->old_z_position = actor->z_position;
    actor->unkC4 = fieldC4;
    camera->unk3D4 = (struct127 *)actor->unk31C;
}
