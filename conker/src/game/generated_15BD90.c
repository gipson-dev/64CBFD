#include <ultra64.h>

#include <functions.h>

void func_1512FE00(struct108 *, s32);
s32 func_151239CC(struct108 *, s32);
s32 func_15123934(struct108 *, s32, s32, s32, s32);
void func_151254F4(struct108 *, s32);
void func_15125594(struct108 *);
void func_15128774(struct108 *, struct127 *);
void func_151287E0(struct108 *, f32 *, f32 *);
void func_1512E140(void *);
void func_15124C38(struct108 *, f32 *);
void func_1512DD50(struct108 *);
void func_150495B0(f32 *, f32, f32 *, f32, f32, f32);
struct127 *func_1505EEF4(s32);
s32 func_15085DF8(f32, f32, f32, s8, s8);

extern f32 D_800A3740;
extern f32 D_800A3744;
extern f32 D_800A3748;
extern f32 D_800A374C;
extern f32 D_800A3750;
extern f32 D_800A3754;
extern f32 D_800A3758;
extern f32 D_800A375C;
extern f32 D_800A3760;
extern f32 D_800A3764;
extern f32 D_800A3768;

typedef struct {
    s16 active, id, kind, pending, hold;
    u8 padA[6];
    f32 progress, amount, x, y, z, eyeX, eyeY, eyeZ;
} CameraTransition15BD90;

typedef struct {
    u32 kind;
    s16 id;
    u8 pad6[2];
    s32 mode;
    u8 padC[4];
    s16 x, y, z;
    u8 pad16[6];
    s32 arg1C, arg20;
    u8 pad24[16];
    s16 value34;
    u8 pad36[2];
} CameraCommand15BD90;
extern struct127 D_800CC2D0[26];

typedef struct {
    s16 x, y, z;
    u8 pad6[3];
    u8 links[5];
    u8 padE[2];
} CameraNode15BD90;
extern CameraNode15BD90 *D_800D2350;

typedef struct {
    s16 x, y, z;
    u8 pad[18];
} CameraWaypoint15BD90;
extern CameraWaypoint15BD90 *D_800DC020, *D_800DC024;

#define CAM_AT(t, offset) (*(t *)((u8 *)camera + (offset)))

/* Process the camera command at 0x6FC. While it is active, update the
 * focus and eye targets. On release, blend back to the camera position. */
void func_1512E8E0(struct108 *camera) {
    CameraCommand15BD90 *command;
    CameraTransition15BD90 *transition;
    u8 neighborId;
    s32 index;
    f32 focusMetric; /* Nearest squared distance or vertical offset, by command. */
    struct17 eyeDelta;
    struct17 direction;
    struct17 projected;
    struct17 origin;
    struct17 neighbor;
    struct17 point;
    struct17 candidate;
    f32 value;
    CameraNode15BD90 *node;
    f32 second;
    f32 limit;
    struct127 *actor;
    f32 distance;
    s32 options;
    f32 focusOffset;
    f32 third;
    f32 targetOffset;
    f32 commandValue; /* Waypoint Z or the command height, depending on mode. */
    CameraNode15BD90 *linkedNode;

    /* A new command resets the transition state and clears its camera events. */
    if (!(camera->unk2C & 0x100) && (camera->unk73C == 0)) {
        func_151239CC(camera, 0xD);
        transition = &CAM_AT(CameraTransition15BD90, 0x6CC);
        command = &CAM_AT(CameraCommand15BD90, 0x6FC);
        if (camera->unk2C & 0x40000) {
            return;
        }
        if (transition->id != command->id) {
            CAM_AT(u8, 0x92C) = 0;
            transition->id = command->id;
            transition->pending = 0;
            func_151239CC(camera, 0xC);
            func_151239CC(camera, 0xD);
            func_151239CC(camera, 2);
            func_151239CC(camera, 7);
        }
        if ((command->kind != 4) && (camera->unk3D4->unk120 != 0) && (CAM_AT(u8, 0x92C) == 0)) {
            transition->pending = 1;
        }
        if (transition->pending != 0) {
            func_151239CC(camera, 0xC);
        }
        if ((CAM_AT(CameraTransition15BD90, 0x6CC).active != 0) && (transition->pending == 0) && (transition->hold == 0)) {
            transition->kind = (s16) command->kind;
            if (command->kind != 0xA) {
                func_1512FE00(camera, command->mode);
            }
            if (command->kind == 4) {
                CAM_AT(s16, 0x272) = -1;
                camera->unk6C8 = 1;
                CAM_AT(u16, 0x1C4) = (u16) CAM_AT(s16, 0x1B4);
                CAM_AT(u16, 0x1F0) = (u16) CAM_AT(s16, 0x1E0);
                return;
            }
            if (command->kind == 7) {
                /* Find the nearest projection on a link from the current node. */
                index = func_15085DF8(camera->unk2F8, camera->unk2FC, camera->unk300, 7, 0);
                focusMetric = D_800A3740;
                node = &D_800D2350[index];

                if (!(camera->unk2C & 0x100)) {
#ifdef __GNUC__
                    /* Retail reads prior stack contents if no projection wins.
                     * Native fallback keeps the current focus in that case. */
                    point.unk0 = camera->unk2F8;
                    point.unk4 = camera->unk2FC;
                    point.unk8 = camera->unk300;
#endif

                    origin.unk0 = (f32) node->x;
                    origin.unk4 = (f32) node->y;
                    origin.unk8 = (f32) node->z;
                    func_15048F90(&origin, (struct17 *) &camera->unk2F8, &eyeDelta);
                    index = 0;
                    do {
                        neighborId = node->links[index];
                        if (neighborId != 0xFF) {
                            linkedNode = &D_800D2350[neighborId];
                            neighbor.unk0 = (f32) linkedNode->x;
                            neighbor.unk4 = (f32) linkedNode->y;
                            neighbor.unk8 = (f32) linkedNode->z;
                            func_150491EC(&origin, &neighbor, &direction);
                            func_15049148(&direction, func_150AD900(&direction.unk0, &eyeDelta.unk0), &projected);
                            func_15048F20(&origin, &projected, &candidate);
                            value = camera->unk2F8 - candidate.unk0;
                            second = camera->unk2FC - candidate.unk4;
                            third = camera->unk300 - candidate.unk8;
                            limit = (value * value) + (second * second) + (third * third);
                            if (limit < focusMetric) {
                                focusMetric = limit;
                                point = candidate;
                            }
                        }
#if defined(__sgi) && !defined(__GNUC__)
                        /* Schedule the increment before the loop bound. */
advanceNeighbor:
#endif
                        index++;
                    } while (index != 5);
                    if (func_15123934(camera, camera->unk2C, 0, camera->unk134, 0xC) != 0) {
                        camera->unk6C8 = 1;
                        camera->unk84 &= 0x7FFFFFF9;
                        CAM_AT(u16, 0x920) = (u16) command->mode;
                        CAM_AT(f32, 0x924) = (f32)(unsigned int)command->arg1C;
                        CAM_AT(f32, 0x928) = (f32)(unsigned int)command->arg20;
                        if (CAM_AT(u16, 0x920) & 1) {
                            camera->unk84 |= 4;
                        }
                        if (CAM_AT(u16, 0x920) & 2) {
                            camera->unk84 |= 2;
                        }
                        if (CAM_AT(u16, 0x920) & 7) {
                            camera->unk84 |= 0x20000;
                        }
                        CAM_AT(u8, 0x92C) = 1;
                    }
                    if (CAM_AT(u16, 0x920) & 0x20) {
                        camera->unk84 |= 8;
                    } else {
                        camera->unk84 &= ~8;
                    }
                    options = CAM_AT(u16, 0x920);
                    CAM_AT(f32, 0x910) = 1.5f;
                    CAM_AT(f32, 0x914) = 2.5f;
                    if ((options & 2) && (*camera->unk36C & 7)) {
                        camera->unk84 |= 8;
                        CAM_AT(f32, 0x910) *= 0.25f;
                        CAM_AT(f32, 0x914) *= 0.25f;
                    } else if (options & 0x40) {
                        if (camera->unk3D0->xz_velocity > 30.0f) {
                            CAM_AT(f32, 0x910) *= 7.0f;
                            CAM_AT(f32, 0x914) *= 7.0f;
                        } else {
                            CAM_AT(f32, 0x910) *= 4.0f;
                            CAM_AT(f32, 0x914) *= 4.0f;
                        }
                        camera->unk84 |= 0x20000;
                    }
                    if (camera->unk23C != 0) {
                        CAM_AT(f32, 0x918) = 0.0f;
                        CAM_AT(f32, 0x908) = CAM_AT(f32, 0x910);
                        CAM_AT(f32, 0x91C) = 0.0f;
                        CAM_AT(f32, 0x90C) = CAM_AT(f32, 0x914);
                    } else {
                        func_150495B0(&CAM_AT(f32, 0x908), CAM_AT(f32, 0x910), &CAM_AT(f32, 0x918), 1.5f, 2.0f, camera->unk7B4);
                        func_150495B0(&CAM_AT(f32, 0x90C), CAM_AT(f32, 0x914), &CAM_AT(f32, 0x91C), 1.5f, 2.0f, camera->unk7B4);
                    }
                    if (!(CAM_AT(u16, 0x920) & 0x10)) {
                        if (camera->unk23C != 0) {
                            CAM_AT(f32, 0x8F4) = 0.0f;
                            CAM_AT(f32, 0x904) = 0.0f;
                            camera->unk2F8 = point.unk0;
                            camera->unk300 = point.unk8;
                        } else {
                            func_150495B0(&camera->unk2F8, point.unk0, &CAM_AT(f32, 0x8F4), CAM_AT(f32, 0x908), CAM_AT(f32, 0x90C), camera->unk7B4);
                            func_150495B0(&camera->unk300, point.unk8, &CAM_AT(f32, 0x904), CAM_AT(f32, 0x908), CAM_AT(f32, 0x90C), camera->unk7B4);
                        }
                    }
                    if (!(CAM_AT(u16, 0x920) & 8)) {
                        if (camera->unk23C != 0) {
                            camera->unk2FC = point.unk4;
                            CAM_AT(f32, 0x8FC) = 0.0f;
                        } else {
                            func_150495B0(&camera->unk2FC, point.unk4, &CAM_AT(f32, 0x8FC), CAM_AT(f32, 0x908), CAM_AT(f32, 0x90C), camera->unk7B4);
                        }
                    }
                    func_15125594(camera);
                    CAM_AT(f32, 0x924) = (f32)(unsigned int)command->arg1C;
                    CAM_AT(f32, 0x928) = (f32)(unsigned int)command->arg20;
                    camera->unk374 = CAM_AT(f32, 0x924);
                    camera->unk348 = CAM_AT(f32, 0x928);
                    if (CAM_AT(u16, 0x920) & 4) {
                        CAM_AT(s32, 0x734) = command->id | 0x4000;
                        CAM_AT(s32, 0x738) = 1;
                    }
                }
            } else {
                /* A waypoint change can snap both eye positions to the same point. */
                if (command->kind == 5) {
#if defined(__sgi) && !defined(__GNUC__)
                    /* Load the event code in the dispatch delay slot. */
checkWaypointEvent:
#endif
                    if (func_15123934(camera, 0x40, 0, 0, 0xC) != 0) {
                        camera->unk84 &= ~0xE;
                        camera->unk84 |= 0x200;
                        CAM_AT(struct17, 0x27C) = CAM_AT(struct17, 0x2F8);
                    }
                    if ((command->mode == 5) || (command->mode == 0x11)) {
                        if (command->arg1C != CAM_AT(s16, 0x272)) {
                            CAM_AT(s16, 0x272) = (s16) command->arg1C;
                            D_800DC024 = D_800DC020;
                            D_800DC024 = &D_800DC024[CAM_AT(s16, 0x272)];
                            CAM_AT(f32, 0x278) = (f32)(unsigned int)command->arg20;
                            CAM_AT(f32, 0x288) = (f32) D_800DC024->x;
                            CAM_AT(f32, 0x28C) = (f32) D_800DC024->y;
                            CAM_AT(f32, 0x290) = (f32) D_800DC024->z;
                            camera->unk5F0 |= 4;
                            value = CAM_AT(f32, 0x288);
                            second = CAM_AT(f32, 0x28C);
                            commandValue = CAM_AT(f32, 0x290);
                            camera->unk2F8 = value;
                            CAM_AT(f32, 0x27C) = value;
                            camera->unk2FC = second;
                            CAM_AT(f32, 0x280) = second;
                            camera->unk300 = commandValue;
                            CAM_AT(f32, 0x284) = commandValue;
                            func_15128774(camera, camera->unk3D0);
                            camera->unk23C = 1;
                        }
                    } else {
                        CAM_AT(s16, 0x272) = (s16) command->arg1C;
                        D_800DC024 = D_800DC020;
                        D_800DC024 = &D_800DC024[CAM_AT(s16, 0x272)];
                        CAM_AT(f32, 0x288) = (f32) D_800DC024->x;
                        CAM_AT(f32, 0x28C) = (f32) D_800DC024->y;
                        CAM_AT(f32, 0x290) = (f32) D_800DC024->z;
                        CAM_AT(f32, 0x278) = (f32)(unsigned int)command->arg20;
                    }
                    CAM_AT(u16, 0x274) = (u16) command->mode;
                    camera->unk6C8 = 1;
                    return;
                }
                if (command->kind == 0xB) {
                    transition->eyeX = (f32)(unsigned int)command->arg1C;
                    transition->eyeY = (f32)(unsigned int)command->arg20;
                    transition->eyeZ = (f32)(unsigned int)command->mode;
                    return;
                }
                /* Follow the requested actor or the current player. */
                if ((command->kind == 0xA) || (command->kind == 0xE)) {
                    actor = func_1505EEF4(func_15083E0C((u8)command->arg1C));
                    if (actor != NULL) {
                        if (func_15123934(camera, 0x400, 0, camera->unk134, 2) != 0) {
                            if (command->kind == 0xE) {
                                func_151254F4(camera, (s32) (actor - D_800CC2D0));
                            }
                            camera->unk84 &= ~8;
                            CAM_AT(s32, 0x628) = 0;
                            CAM_AT(f32 *, 0x614) = &CAM_AT(f32, 0x618);
                            camera->unk6C8 = 1;
                            CAM_AT(f32, 0x62C) = 0.0f;
                            CAM_AT(f32, 0x5DC) = 0.0f;
                            second = camera->unk2F8 - actor->x_position;
                            value = camera->unk300 - actor->z_position;
                            distance = sqrtf((second * second) + (value * value));
                            CAM_AT(f32, 0x618) = -sinf(camera->unk37C * D_800A3744) * distance + CAM_AT(f32, 0x2A4);
                            CAM_AT(f32, 0x61C) = CAM_AT(f32, 0x2A8);

                            CAM_AT(f32, 0x620) = -cosf(camera->unk37C * D_800A3748) * distance + CAM_AT(f32, 0x2AC);
                            CAM_AT(f32, 0x384) = camera->unk37C;
                        }
                        if (command->kind == 0xE) {
                            CAM_AT(f32, 0x618) = D_800CC2D0[camera->unk23D].x_position;
                            CAM_AT(f32, 0x61C) = D_800CC2D0[camera->unk23D].y_position;
                            CAM_AT(f32, 0x620) = D_800CC2D0[camera->unk23D].z_position;
                        } else {
                            if (camera->unk23C != 0) {
                                CAM_AT(f32, 0x618) = actor->x_position;
                                CAM_AT(f32, 0x61C) = actor->y_position;
                                CAM_AT(f32, 0x620) = actor->z_position;
                            } else {
                                /* Use the same blend rate on all three axes. */
                                value = D_800A374C;
                                second = CAM_AT(f32, 0x618);
                                third = CAM_AT(f32, 0x61C);
                                limit = CAM_AT(f32, 0x620);
                                CAM_AT(f32, 0x618) += ((actor->x_position - second) * value);
                                CAM_AT(f32, 0x61C) += ((actor->y_position - third) * value);
                                CAM_AT(f32, 0x620) += ((actor->z_position - limit) * value);
                            }
                        }
                        if (command->mode != 0) {
                            camera->unk374 = (f32)(unsigned int)command->arg20;
                        }
                        if (command->mode != 0) {
                            focusMetric = CAM_AT(f32, 0x2A8) - CAM_AT(f32, 0x61C);
                            value = (f32)(unsigned int)command->mode - focusMetric;
                            CAM_AT(f32, 0x34C) = value;
                            command->value34 = (s16) command->mode;
                        }
                    }
                } else if (command->kind == 0xF) {
                    if (func_15123934(camera, 0x800000, 0, camera->unk134, 2) != 0) {
                        camera->unk134 = 0;
                        camera->unk84 |= 0x200;
                        camera->unk84 &= ~8;
                        func_1512DD50(camera);
                    }
                } else {
                    if (command->kind == 3) {
                        if (func_15123934(camera, 0x400, 0, camera->unk134, 2) != 0) {
                            CAM_AT(s32, 0x628) = 0;
                            camera->unk84 |= 8;
                            CAM_AT(f32 *, 0x614) = &CAM_AT(f32, 0x618);
                            CAM_AT(f32, 0x62C) = 0.0f;
                            CAM_AT(f32, 0x5DC) = 0.0f;
                            camera->unk374 = (f32)(unsigned int)command->arg1C;
                            CAM_AT(f32, 0x34C) = (f32)(unsigned int)command->arg20;
                            command->value34 = (s16) command->arg20;
                            camera->unk6C8 = 1;
                        }
                        CAM_AT(f32, 0x618) = (f32) command->x;
                        CAM_AT(f32, 0x61C) = (f32) command->y;
                        CAM_AT(f32, 0x620) = (f32) command->z;
                        camera->unk374 = (f32)(unsigned int)command->arg1C;
                        return;
                    }
                    /* Maintain the requested horizontal distance from the focus. */
                    if (command->kind == 2) {
                        if (func_15123934(camera, 0x2000, 0, camera->unk134, 2) != 0) {
                            camera->unk374 = (f32)(unsigned int)command->arg1C;
                            CAM_AT(f32, 0x34C) = (f32)(unsigned int)command->arg20;
                            command->value34 = (s16) command->arg20;
                        }
                        camera->unk6C8 = 1;
                        func_1512E140(camera);
                        second = camera->unk2F8 - CAM_AT(f32, 0x2A4);
                        value = camera->unk374;
                        third = camera->unk300 - CAM_AT(f32, 0x2AC);
                        limit = sqrtf((second * second) + (third * third));
                        CAM_AT(f32, 0x370) = limit;
                        if (limit < value) {
                            focusOffset = value - CAM_AT(f32, 0x370);
                            camera->unk2F8 += focusOffset * transition->amount * func_150AD78C(camera->unk39C);
                            value = func_150AD780(camera->unk39C);
                        third = D_800A3750;
                        camera->unk300 += focusOffset * transition->amount * value;
                        transition->amount += D_800A3754;
                            second = transition->amount;
                            if (third < second) {
                                transition->amount = third;
                            } else {
                                transition->amount = second;
                            }
                        }
                        func_151287E0(camera, NULL, NULL);
                        return;
                    }
                    if ((command->kind == 1) || (command->kind == 0)) {
                        second = camera->unk2F8 - (f32) command->x;
                        value = camera->unk300 - (f32) command->z;
                        third = sqrtf((second * second) + (value * value));
                        if ((camera->unk6C8 == 0) || (command->kind == 0)) {
                            if (func_15123934(camera, camera->unk2C, 0, camera->unk134, 2) != 0) {
                                camera->unk6C8 = 1;
                                camera->unk374 = (f32)(unsigned int)command->arg1C;
                                CAM_AT(f32, 0x34C) = (f32)(unsigned int)command->arg20;
                                command->value34 = (s16) command->arg20;
                                camera->unk84 &= ~4;
                                if (command->kind == 0) {
                                    CAM_AT(s32, 0x734) = command->id | 0x4000;
                                    CAM_AT(s32, 0x738) = 1;
                                }
                            }
                        }
                        camera->unk374 = (f32)(unsigned int)command->arg1C;
                        commandValue = (f32)(unsigned int)command->arg20;
                        camera->unk348 = commandValue;
                        CAM_AT(f32, 0x34C) = commandValue;
                        command->value34 = (s16) command->arg20;
                        value = camera->unk374;
                        if ((third < value) && (command->kind == 1)) {
                            targetOffset = value - third;
                            camera->unk2F8 += targetOffset * transition->amount * func_150AD78C(camera->unk39C);
                            value = func_150AD780(camera->unk39C);
                            third = D_800A3758;
                            camera->unk300 += targetOffset * transition->amount * value;
                            transition->amount += D_800A375C;
                            second = transition->amount;
                            if (third < second) {
                                transition->amount = third;
                            } else {
                                transition->amount = second;
                            }
                        }
                        third = D_800A3760;
                        if (command->kind == 1) {
                            value = transition->x;
                            second = transition->z;
                            transition->x += (((f32) command->x - value) * third);
                            transition->z += (((f32) command->z - second) * third);
                            value = CAM_AT(f32, 0x2A4);
                            second = CAM_AT(f32, 0x2AC);
                            CAM_AT(f32, 0x2A4) += ((transition->x - value) * 0.5f);
                            CAM_AT(f32, 0x2AC) += ((transition->z - second) * 0.5f);
                        }
                        if (command->kind != 0) {
                            func_1512E140(camera);
                            func_15124C38(camera, NULL);
                            transition->progress = 0.0f;
                        }
                    } else {
                        if (camera->unk6FC == 0xD) {
                            func_15123934(camera, camera->unk2C, 0, camera->unk134, 2);
                            return;
                        }
                        goto finishTransition;
                    }
                }
            }
        } else {
finishTransition:
            /* Blend the horizontal focus back and retire the active command. */
            transition->eyeX = 0.0f;
            transition->eyeY = 0.0f;
            transition->eyeZ = 0.0f;
            if (CAM_AT(CameraTransition15BD90, 0x6CC).active == 0) {
                transition->pending = 0;
            }
            if ((camera->unk6C8 == 1) && (transition->kind == 1)) {
                limit = CAM_AT(f32, 0x2A4);
                transition->x = limit + ((transition->x - limit) * 0.5f);
                value = CAM_AT(f32, 0x2AC);
                transition->amount = 0.0f;
                transition->z = value + ((transition->z - value) * 0.5f);
            }
            if (camera->unk2C == 0x40) {
                CAM_AT(s16, 0x272) = -1;
                func_151239CC(camera, 0xC);
            }
            if (camera->unk6C8 == 1) {
                if (transition->kind == 0) {
                    transition->x = CAM_AT(f32, 0x2A4);
                    transition->z = CAM_AT(f32, 0x2AC);
                }
                if (transition->kind == 0xE) {
                    CAM_AT(f32, 0x670) = D_800A3764;
                    func_151254F4(camera, (s32) camera->unk23D);
                }
            }
            if (camera->unk23C != 0) {
                transition->x = CAM_AT(f32, 0x2A4);
                transition->z = CAM_AT(f32, 0x2AC);
                transition->progress = 1.0f;
            } else {
                value = transition->x;
                limit = transition->progress;
                second = transition->z;
                transition->x += ((CAM_AT(f32, 0x2A4) - value) * limit);
                transition->z += ((CAM_AT(f32, 0x2AC) - second) * limit);
            }
            CAM_AT(f32, 0x2A4) = transition->x;
            CAM_AT(f32, 0x2AC) = transition->z;
            transition->progress += D_800A3768;
            transition->progress = transition->progress > 1.0f ? 1.0f : transition->progress;
            if ((transition->progress != 1.0f) && (transition->kind == 1)) {
                transition->hold = (s16) 1;
            } else {
                transition->hold = 0;
            }
            if (camera->unk6C8 == 1) {
                CAM_AT(s16, 0x272) = -1;
                CAM_AT(f32 *, 0x614) = NULL;
                camera->unk6C8 = 0;
                command->value34 = 0;
                command->kind = 0xD;
                CAM_AT(f32, 0x8F0) = 0.0f;
                CAM_AT(f32, 0x8F4) = 0.0f;
                CAM_AT(f32, 0x8F8) = 0.0f;
                CAM_AT(f32, 0x8FC) = 0.0f;
                CAM_AT(f32, 0x900) = 0.0f;
                CAM_AT(f32, 0x904) = 0.0f;
                CAM_AT(f32, 0x910) = 0.0f;
                CAM_AT(f32, 0x908) = 0.0f;
                CAM_AT(f32, 0x918) = 0.0f;
                CAM_AT(f32, 0x914) = 0.0f;
                CAM_AT(f32, 0x90C) = 0.0f;
                CAM_AT(f32, 0x91C) = 0.0f;
                CAM_AT(u16, 0x920) = 0;
                CAM_AT(u8, 0x92C) = 0;
                CAM_AT(u8, 0x948) = 0;
                CAM_AT(f32, 0x384) = camera->unk37C;
                CAM_AT(f32, 0x924) = 0;
                CAM_AT(f32, 0x928) = 0;
                func_151239CC(camera, 1);
                func_151239CC(camera, 0xC);
                func_151239CC(camera, 0xD);
                func_151239CC(camera, 2);
                func_151239CC(camera, 7);
            }
        }
    }
}

#undef CAM_AT

/* Apply the selected camera mode before changing its control flags.
 * Unassigned mode numbers leave the current settings intact. */
void func_1512FE00(struct108 *camera, s32 mode) {
    switch (mode) {
    case 1:
        func_15123934(camera, camera->unk2C, 0, 0, 7);
        break;
    case 2:
        func_15123934(camera, camera->unk2C, 0, camera->unk134, 7);
        camera->unk84 &= ~8;
        break;
    case 3:
        func_15123934(camera, camera->unk2C, 0, camera->unk134, 7);
        camera->unk84 |= 0x10000000;
        break;
    case 8:
        func_15123934(camera, camera->unk2C, 0, camera->unk134, 7);
        camera->unk84 |= 0x80;
        break;
    case 9:
        func_15123934(camera, camera->unk2C, 0, camera->unk134, 7);
        camera->unk84 &= ~8;
        camera->unk84 |= 0x80;
        break;
    case 11:
        func_15123934(camera, camera->unk2C, 0, camera->unk134, 7);
        camera->unk84 |= 0x4000;
        break;
    case 12:
        func_15123934(camera, camera->unk2C, 0, camera->unk134, 7);
        camera->unk84 |= 0x8000;
        break;
    case 13:
        func_15123934(camera, camera->unk2C, 0, camera->unk134, 7);
        camera->unk84 |= 0x20000;
        break;
    case 16:
        func_15123934(camera, 8, 0, camera->unk134, 7);
        break;
    case 14:
        func_15123934(camera, 2, 0, camera->unk134, 7);
        break;
    case 18:
        func_15123934(camera, camera->unk2C, 0, camera->unk134, 7);
        camera->unk84 |= 0x100000;
        break;
    case 19:
        func_15123934(camera, camera->unk2C, 0, camera->unk134, 7);
        camera->unk84 |= 0x400000;
        break;
    case 21:
        func_15123934(camera, camera->unk2C, 0, camera->unk134, 7);
        camera->unk190 = 0.0f;
        break;
    case 22:
        func_15123934(camera, camera->unk2C, 0, camera->unk134, 7);
        camera->unk84 |= 0x800;
        camera->unk190 = -30.0f;
        break;
    case 25:
        func_15123934(camera, camera->unk2C, 0, camera->unk134, 7);
        camera->unk84 |= 0x40;
        break;
    case 23:
        func_15123934(camera, camera->unk2C, 0, camera->unk134, 7);
        camera->unk84 |= 0x1000000;
        break;
    case 24:
        func_15123934(camera, camera->unk2C, 0, camera->unk134, 7);
        camera->unk84 |= 0x80000000;
        break;
    case 26:
        func_15123934(camera, camera->unk2C, 0, camera->unk134, 7);
        camera->unk84 |= 0x10;
        break;
    case 27:
        func_15123934(camera, camera->unk2C, 0, camera->unk134, 7);
        camera->unk84 |= 0x20;
        break;
    case 28:
        func_15123934(camera, camera->unk2C, 0, camera->unk134, 7);
        camera->unk84 |= 0x10;
        camera->unk84 &= ~8;
        break;
    case 29:
        func_15123934(camera, camera->unk2C, 0, camera->unk134, 7);
        camera->unk84 |= 0x1000010;
        camera->unk84 &= ~8;
        break;
    case 30:
        func_15128774(camera, camera->unk3D0);
        break;
    }
}
