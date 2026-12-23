#include <ultra64.h>
extern s32 D_800BE9E4;
extern u16 D_800D9910;

/* Actor callbacks from asm/1048D0.s. */

/* Apply selector-dependent flag and byte updates for command 0x36. */
void func_150D7420(u8 *actor, u8 *event, u8 command) {
    if (command == 0x36) {
        switch (event[0]) {
            case 1:
                *(u32 *)(actor + 0x58) |= 2;
                actor[0x28] = 0xFF;
                actor[0x29] = 0;
                actor[0x2A] = 0;
                break;
            case 2:
                *(u32 *)(actor + 0x58) |= 2;
                actor[0x28] = 0xFF;
                actor[0x29] = 0;
                actor[0x2A] = 0;
                break;
            case 3:
                *(u32 *)(actor + 0x58) |= 2;
                actor[0x28] = 0;
                actor[0x29] = 0xFF;
                actor[0x2A] = 0;
                break;
            case 0:
            default:
                *(u32 *)(actor + 0x58) &= ~2;
                break;
        }
    }
}

/* Apply selector-dependent flag and byte updates for command 0x36. */
void func_150D74DC(u8 *actor, u8 *event, u8 command) {
    if (command == 0x36) {
        switch (event[0]) {
            case 1:
                *(u32 *)(actor + 0x58) &= ~2;
                break;
            case 2:
                *(u32 *)(actor + 0x58) |= 2;
                actor[0x28] = 0xFF;
                actor[0x29] = 0;
                actor[0x2A] = 0;
                break;
            case 3:
                *(u32 *)(actor + 0x58) |= 2;
                actor[0x28] = 0;
                actor[0x29] = 0xFF;
                actor[0x2A] = 0;
                break;
            case 0:
            default:
                *(u32 *)(actor + 0x58) &= ~2;
                break;
        }
    }
}

/* Apply selector-dependent flag and byte updates for command 0x36. */
void func_150D758C(u8 *actor, u8 *event, u8 command) {
    if (command == 0x36) {
        switch (event[0]) {
            case 1:
                *(u32 *)(actor + 0x58) &= ~2;
                break;
            case 2:
                *(u32 *)(actor + 0x58) &= ~2;
                break;
            case 3:
                *(u32 *)(actor + 0x58) |= 2;
                actor[0x28] = 0;
                actor[0x29] = 0xFF;
                actor[0x2A] = 0;
                break;
            case 0:
            default:
                *(u32 *)(actor + 0x58) &= ~2;
                break;
        }
    }
}

void func_150D7630(s32 arg0) {
    if (arg0 == 0) {
        D_800D9910 = D_800D9910 + (D_800BE9E4 << 6);
    }
}

typedef struct {
    s32 *ids[2];
} SegmentFrames150D765C;

extern SegmentFrames150D765C D_80088900;
u32 func_1510D0EC(s32, s32 *, s32, s32);

/* Cycle segments 2 through 7 across two five-frame resource banks. */
Gfx *func_150D765C(Gfx *dl) {
    u8 reserved[8];
    s32 initial;
    s32 extent;
    s32 i;
    s32 frame;
    s32 bank;
    SegmentFrames150D765C frames = D_80088900;
    u32 address;

    bank = 0;
    initial = D_800D9910 >> 8;
    frame = initial;
    for (i = 0; i < 6; i++, frame += 13) {
        if (i >= 4) {
            bank = 1;
        }
        address = func_1510D0EC(frames.ids[bank][frame % 5], &extent, 3, 0);
        gSPSegment(dl++, i + 2, address);
    }
    return dl;
}

/* Local 0x32C player stride. The control block is separate from the actor. */
typedef struct {
    s32 state;
    u8 type, pad05[0xF];
    f32 x, y, z, vertical, gravity, height;
    u8 pad2C[0x10];
    f32 speed, angle, pitch;
    u8 pad48[0xC];
    f32 value54;
    u8 pad58[13], flag65, pad66[16];
    u16 direction, pad78, yaw;
    u8 pad7C[0xE], timer8A, pad8B[5];
    s16 saved90;
    u8 pad92[0x18], timerAA, padAB[2], flagAD, padAE[2], timerB0, padB1[11];
    f32 valueBC, spin, rotation, offset;
    s16 lift;
    u8 padCE[2], flagD0, padD1[0x13];
    s16 valueE4;
    u8 padE6[0x12];
    u32 flags;
    u8 padFC[6], airborne, pad103, timer104, pad105[0x1F];
    u8 player, timer125, pad126[0x16], attached, pad13D[0x13];
    f32 scale;
    u8 pad154[0x2C];
    f32 floorY;
    u32 surface, pad188;
    s16 samples[9];
    u8 pad19E[0x2C], sound, pad1CB[0x51];
    u16 heading;
    u8 pad21E[0x14], mode, pad233[0xE9];
    u8 *control;
    u8 pad320[12];
} RideActor;

extern RideActor D_800CC2D0[];
extern u8 D_800C3E78, D_800C35EA, D_800CC4B4;
extern u32 D_800CC268;
extern f32 D_800A0AF0, D_800A0AF4, D_800A0AF8, D_800A0AFC, D_800A0B00, D_800A0B04, D_800A0B08;
extern u8 *func_15033E84(RideActor *);
struct struct127;
extern s32 func_1505C7D8(struct struct127 *, s32);
extern void func_1505A3A8(f32, RideActor *, f32, f32, u8);
extern void func_15059140(RideActor *);
extern s32 func_15052F9C(RideActor *, f32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void func_1505327C(RideActor *, f32, f32, s32, s32);
extern void func_15058EA4(RideActor *, f32, f32, f32, f32, f32, f32);
extern void func_1506B100(s32, f32, f32);
extern void func_100109D0(RideActor *);
extern void func_10010FFC(s32, s32, s32, s32, s32, RideActor *);
extern s32 func_100107F8(RideActor *);
extern void func_10010154(s32, RideActor *, s32, s32, s32);
extern void func_1001091C(RideActor *, s32);
extern void func_15052490(RideActor *, u16, f32, f32);
extern void func_150535F4(RideActor *);
extern f32 fabsf(f32);
#pragma intrinsic (fabsf)

extern RideActor *func_1506C460(f32, f32, f32, f32, s32, s32, f32, f32, s32, s32, s32);
extern s32 func_1508855C(s32);
extern s32 func_1508868C(u8 *);
extern void func_150885EC(s32, s32);

/* Consume a charge for commands 0x30 through 0x33. Only 0x33 copies the actor record. */
void func_150D7790(RideActor *actor, s32 command) {
    s32 alternate = 0;
    s32 source;
    s32 duration;
    RideActor *spawned;

    if (actor->control != NULL && *(s8 *)(actor->control + 0x1AE) <= 0) {
        return;
    }
    switch (command) {
    case 0x30:
    case 0x31:
        if (actor->control != NULL) {
            *(s16 *)(actor->control + 0x12C) = 120;
            (*(s8 *)(actor->control + 0x1AE))--;
            func_10010154(0x628, actor, 0x7FFF, 500, 1000);
        }
        break;
    case 0x33:
        alternate = 1;
        /* fall through */
    case 0x32:
        duration = 30 + 30 * alternate;
        spawned = func_1506C460(actor->angle, 310.0f, 0.0f, 0.0f, duration, 13,
                                0.0f, 1.0f, 0, 1, !alternate);
        if (spawned != NULL) {
            spawned->player = D_800C3E78 + 1;
        }
        if (spawned != NULL && duration != 30) {
            *((s8 *)spawned + 0x221) = -1;
            source = func_1508855C((s32)actor);
            if (source != -1) {
                /* Reuse the command slot for the destination record index. */
                command = func_1508868C((u8 *)spawned);
                if (command != -1) {
                    func_150885EC(source, command);
                }
            }
        }
        if (actor->control != NULL) {
            (*(s8 *)(actor->control + 0x1AE))--;
        }
    }
}

/* Follow the attached player or scan for a new rider, then update motion and sound. */
void func_150D7928(RideActor *actor) {
    f32 tilt;
    u8 index = actor->player;
    f32 speed = actor->speed;
    u8 *link;
    s32 subtype = -1;
    u16 yaw;
    u16 previous;
    f32 minimum;
    s32 j;
    s16 *to, *from;
    s32 pad5C;
    f32 savedSpeed;
    s32 i;
    f32 radius;
    f32 top;
    s32 volume;
    s32 pad44;
    s32 type;
    RideActor *player;

    type = actor->type;
    if (actor->type == 0x48) {
        link = func_15033E84(actor);
        if (link != NULL) {
            subtype = link[6];
        }
    }
    actor->timerB0 = 25;
    if (actor->valueE4 != 0) {
        actor->saved90 = actor->valueE4;
    }
    if (actor->attached && D_800CC2D0[index].control[0x4E]) {
        player = &D_800CC2D0[index];
        yaw = player->yaw;
        actor->valueE4 = 0;
        actor->floorY = player->floorY;
        actor->surface = player->surface;
        to = actor->samples;
        from = player->samples;
        for (j = 0; j < 9; j++) {
            to[j] = from[j];
        }
        actor->gravity = 6.0f;
        tilt = player->value54 * D_800A0AF0;
        actor->pitch = player->rotation;
        if (type == 0x7F) {
            player->surface &= ~31;
            player->timer125 = 20;
            player->surface |= 4;
            actor->y = player->y;
            actor->x += (player->x - actor->x) * 0.5f;
            actor->z += (player->z - actor->z) * 0.5f;
            player->timer8A = 10;
            if (player->control[0x4F] == 2) {
                minimum = player->pitch * D_800A0AF4;
                if (speed < minimum) {
                    speed = minimum;
                }
                player->timerAA = 70;
            }
        } else {
            actor->vertical = 0.0f;
        }
        /* Turn by a third of the signed wrapped delta, exposing the old yaw this tick. */
        previous = actor->heading;
        actor->heading += (s16)(yaw - actor->heading) / 3;
        actor->direction = actor->yaw = previous;
        actor->speed = player->speed;
        if (actor->flagD0) {
            func_1505C7D8((struct struct127 *)actor, D_800C3E78);
        }
    } else {
        actor->heading = actor->yaw;
        if (actor->attached) {
            if (D_800CC2D0[index].timer104) {
                actor->spin = 15.0f;
                actor->vertical = 80.0f;
            }
            actor->attached = 0;
        }
        index = D_800C3E78;
        actor->valueE4 = actor->saved90;
        actor->flag65 = 0;
        func_1505A3A8(0.0f, actor, 0.0f, 0.5f, 1);
        savedSpeed = actor->speed;
        actor->timer104 = 30;
        func_15059140(actor);
        actor->speed = savedSpeed;
        tilt = (actor->rotation - actor->pitch) * D_800A0AF8;
        if (actor->mode == 4) {
            if (type == 0x48) {
                D_800CC4B4 = 1;
            }
            if (func_15052F9C(actor, 50.0f, 23, 4, 0, 5, 0, 0, 0, 0)) {
                return;
            }
        } else {
            /* Both slots can trigger callbacks on the same tick. */
            for (i = 0, player = D_800CC2D0; i < 2; i++, player++) {
                if (player->state == 1 && !player->control[0x78] && !player->control[0x11A] &&
                    ((1 << i) & D_800CC268) && player->vertical < 0.0f) {
                    actor->player = i;
                    radius = 39.0f;
                    if (type == 0x48) {
                        player->timer104 = 0;
                        radius = 0.0f;
                    }
                    func_1505327C(actor, radius, 3.0f, 4, -1);
                }
            }
        }
    }
    actor->timer125 = 255;
    actor->height = actor->y - actor->floorY;
    if (type == 0x48) {
        if (subtype == 0x7A) {
            top = actor->floorY + 180.0f;
            actor->flags |= 0x10000;
            func_15058EA4(actor, top + 10.0f, 1.2f, top, D_800A0AFC, 4.0f, -4.0f);
            if (actor->attached) {
                D_800CC2D0[actor->player].lift = 30;
            }
            actor->rotation = -actor->vertical;
            actor->angle = actor->yaw * (360.0f / 65536.0f);
        }
    } else {
        func_1506B100(0, 2.0f, 4.0f);
        if (actor->height > 75.0f) {
            if (actor->airborne < 30) {
                actor->airborne++;
            }
        } else if (actor->airborne < 10) {
            actor->airborne = 0;
        }
        if (actor->airborne > 10 && (D_800CC2D0[index].height == 0.0f || actor->flagAD ||
            (actor->player && D_800CC2D0[index].control[0x4F] == 2))) {
            if (actor->attached) {
                D_800CC2D0[actor->player].lift = 0;
                D_800CC2D0[actor->player].control[0x4E] = 0;
                D_800CC2D0[actor->player].flagAD = 0;
                D_800CC2D0[actor->player].gravity = 4.0f;
            }
            func_100109D0(actor);
            func_10010FFC(0, 0x51, 0x6D60, 0, 0, actor);
            actor->sound = 0;
        }
        if (actor->scale < 1.0f) {
            actor->scale += D_800A0B00;
        }
        if (actor->height == 0.0f) {
            actor->spin = 0.0f;
            actor->valueBC *= 0.5f;
        }
        if (actor->spin == 0.0f) {
            actor->rotation = actor->pitch + tilt;
        } else {
            actor->rotation += actor->spin;
            if (actor->rotation < 0.0f) {
                actor->rotation += 360.0f;
            } else if (actor->rotation > 360.0f) {
                actor->rotation -= 360.0f;
            }
        }
        if (actor->attached) {
            actor->offset = (s16)(fabsf(actor->rotation * D_800A0B04) + 44.0f);
            D_800CC2D0[actor->player].lift = (s16)(actor->offset + 44) * actor->scale;
        } else {
            actor->offset = 44.0f;
        }
        if (speed > D_800A0B08 && actor->height < 10.0f && actor->sound && D_800C35EA != 1) {
            volume = 1000.0f * speed;
            if (volume > 18000) {
                volume = 18000;
            }
            if (!func_100107F8(actor)) {
                func_10010154(0x678, actor, volume, 1000, 2000);
            } else {
                func_1001091C(actor, volume);
            }
        } else {
            func_100109D0(actor);
        }
        func_15052490(actor, actor->direction, speed, 0.55f);
    }
    func_150535F4(actor);
}
