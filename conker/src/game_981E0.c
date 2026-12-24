#include <ultra64.h>

#include "functions.h"
/* This owner consumes the complete three-float constant, while the shared
 * legacy declaration names only its first component. Keep the view local. */
#define D_800A5480 D_800A5480_legacyScalarDeclaration981E0
#include "variables.h"
#undef D_800A5480
extern f32 D_800A5480[3];

typedef union {
    struct17 point;
    f32 coordinates[3];
} ActorEffectPoint15070D24;
/* The RNG words are consumed by the first submission. Only then does the
 * integer-position member become live for the second submission. */
typedef union {
    u32 randoms[2];
    Header2 position;
} ActorEffectScratch15070D24;
extern struct17 D_80099B88, D_80099B94;
extern struct17 D_80099BA0, D_80099BAC;
void func_151D5334(struct17 *, f32, f32, f32, s32, s32, s32);
extern f32 D_80099F2C;
void *func_15102B38(struct127 *, u8, struct17 *, struct17 *, f32 *, s16, u8,
                   f32, struct17 *, u8, s32, s16, u8, s32);
struct225 *func_151602C0(Header *, Header2 *, s32, s32, s32, s32,
                       u8, u8, s32, u8, s32);


void func_150B3AB0(u8 *, u8);
void func_150AEEB0(u8 *actor, u8 flags);
void *func_151925C4(u8 *, s16, u8, s32);

s32 func_151EF610(void);

void func_1507CD64(struct127 *, s32);
void func_1517F488(s32,s32,s32,s32,s32,s32);


void func_15192800(void *, s32);
void func_151D0058(void *, u8, u8, s32);

void func_151B5BA0(struct127 *owner, struct127 *carried);

void func_150A7960(f32 *, f32, f32, f32, f32 *, f32 *, f32 *);
void func_151700D8(f32 *, f32, f32, s32, f32, s32, s32, s32, u8, s32);

/* Owner-local forward declarations. */
f32 func_1506AD30(struct127 *, f32, u8);
void func_1506B3B8(void);
void func_1506B634(u8 choiceCount);
void func_1506BCC8(void);
void func_1506BF5C(void);
void func_1506C32C(void);
void func_1506CE6C(void);
s32 func_1506D2E8();
void func_1506D958(void);
void func_1506DE84(void);
void func_1506E0EC(void);
void func_1506E2CC(void);
s32 func_1506E46C(s32 arg0, s32 arg1, s32 arg2);
void func_1506F1A8(s32);
void func_1506F54C(s32);
void func_1506FD30(s32 arg0);
void func_15070300(s32);
void func_15070898(s32);
void func_15070D24(s32);
void func_15070F60(volatile u8);
void func_15071B18(s32);
void func_15071FDC(void);
void func_15072420(void);
void func_1507266C(void);
void func_150727F0(void);
void func_15072B44(void);
s32 func_15072F10();
struct127 *func_15073118(struct127 *, s32, s32, f32, f32, f32, f32, f32, f32, f32, s32);
void func_1507342C(void);
void func_15073B38(void);
void func_15073FA0(void);
void func_150746F0(void);
struct127 *func_1507515C(struct127 *);
/* End owner-local forward declarations. */

extern f32 D_80099F48;
extern f32 D_8009A108;
extern f32 D_8009A10C;
extern f32 D_8009A110;
extern s32 D_80099BB8;
extern f32 D_80099BBC[3];

void func_150F2230(struct127 *, u8, s32);
void func_150F10D4(void *source);
void func_150BA4C0(void *source, u8 variant, s32 parameter);
void func_151AB930(u8 *actor);
void func_15131D4C(s32 *arg0, s32 arg1);
void func_15103E40(struct127 *arg0, struct127 *arg1, struct17 *arg2, u8 arg3, s32 arg4, s32 arg5, s32 arg6);
void func_15143134(f32 *point, f32 *output, u8 *matrix);
void func_151C329C(struct17 *arg0, s32 arg1, s32 arg2);
void func_151DC484(struct17 *point, void *context, u8 selector, u8 channel, s32 request);
/* Animation commands are twelve-byte records; the payload has raw word bits. */
typedef struct {
    f32 frame;
    u8 retained04[3];
    u8 command;
    union { u32 word; f32 floating; } payload;
} AnimationEvent1506AD30;

extern void (*D_800863FC[])(void);
extern u8 D_80099A30[];
extern u8 D_800C365E;

/* Execute due commands, restarting at a changed sequence's current frame. */
f32 func_1506AD30(struct127 *actor, f32 frame, u8 mode) {
    AnimationEvent1506AD30 *events;
    AnimationEvent1506AD30 *event;
    struct197 *state;

    u32 sequence;
    u8 command;
    u8 allowed;
    u8 *filter;


    if (actor->unk5 == 4) {
        return 0.0f;
    }
    D_800D1878 = 0.0f;
    if (frame < actor->animationFrame) {
        actor->unk138 = 0;
    }
    D_800D1880 = 1;
    while ((events = (AnimationEvent1506AD30 *)actor->pad1C4) != 0 && (event = &events[actor->unk138])->frame <= frame &&
           D_800D1880 != 0) {
        if (event->frame < 900.0f) {
            D_800D1580 = event->payload.word;
            D_800D1874 = event->payload.floating;
            state = actor->unk2D0;
            sequence = state->animation.sequence;
            if (D_800C35EA == 0 || D_800C365E != 0) {
                command = ((AnimationEvent1506AD30 *)actor->pad1C4)[actor->unk138].command;
                if (mode) {
                    for (filter = D_80099A30; mode; filter++) {
                        allowed = *filter;
                        if (allowed == 0) {
                            command = 0;
                        }
                        if (command == allowed) {
                            break;
                        }
                    }
                }
                if (command != 0) {
                    D_800863FC[command]();
                    state = actor->unk2D0;
                }
            }
            if (sequence != state->animation.sequence) {
                frame = state->unk8;
            } else {
                actor->unk138++;
            }
        }
    }
    return D_800D1878;
}
void func_1506AF74(void) {
    if ((D_800D154C->unk100 & 8) != 0) {
        D_800D154C->unk100 |= 4;
    }
    D_800D154C->unk100 &= 0xF7;
    func_1505E650(D_800D154C, 0x38, 1.0f, 5.0f, 0.0f, 0.0f, 0);
}

void func_1506AFE0(void) {
    func_1505E650(D_800D154C, 0x48, 1.0f, 5.0f, 0.0f, 0.0f, 0);
}

void func_1506B020(void) {
    D_800D154C->unk1CB = (u8)1;
    func_1505E650(D_800D154C, 0x39, 1.0f, 5.0f, 0.0f, 0.0f, 0);
}

void func_1506B070(void) {
}

void func_1506B078(void) {
    f32 tmp = (D_800D154C->y_position - (D_800D154C->unk118 - 150.0f)) * D_80099C34;

    if (tmp < 0.0f) {
        tmp = 1.0f;
    } else {
        tmp +=  1.0f;
    }
    func_1506B100(0xD1, tmp, 4.0f);
}

// triggered when entering water?
void func_1506B100(s32 arg0, f32 arg1, f32 arg2) {
    func_1505E650(D_800D154C, arg0, arg1, arg2, 0.0f, 0.0f, 0);
}

void func_1506B14C(void) {
    func_1505E650(D_800D154C, D_800D154C->unk84.uh + 1, D_800D154C->animation_speed, 3.0f, 0.0f, 0.0f, 0);
}

void func_1506B198(void) {
    func_1505E650(D_800D154C, D_800D154C->unk84.uh + 1, D_800D154C->animation_speed, 3.0f, 0.0f, 0.0f, 1);
}

void func_1506B1E8(void) {
    func_1505E650(D_800D154C, 0x3C, 1.0f, 3.0f, 0.0f, 0.0f, 0);
}

void func_1506B228(void) {
    func_1505E650(D_800D154C, 0x54, 1.0f, 3.0f, 0.0f, 0.0f, 0);
}

void func_1506B268(void) {
    D_800D154C->unk83 = 0;
    D_800D154C->disable_run = 0;
    func_1505E650(D_800D154C, 0xF, 1.0f, 6.0f, 0.0f, 0.0f, 0);
}

void func_1506B2BC(void) {
    struct127 *temp_v0 = func_150721E8(D_800D154C);
    if ((temp_v0 != 0) && (((((s32)temp_v0 - (s32)&D_800CC2D0) / 0x32C) + 1) == D_800CC2D0[0].unk274)) {
        D_800D154C->unk218 = 0;
        D_800D154C->unk232 = (u8)4;
    }
}

void func_1506B328(void) {
    func_1505E650(D_800D154C, 0x3E, 1.0f, 5.0f, 0.0f, 0.0f, 0);
}

void func_1506B368(void) {
}

void func_1506B370(void) {
    // return index of D_800D154C in structs array
    func_1507D4F8(((s32)D_800D154C - (s32)D_800CC2D0) / (s32)sizeof(struct127));
}

void func_1506B3B0(void) {
}
/* Select a relative-facing table entry, restart it, and set the actor timeout. */
void func_1506B3B8(void) {
    s16 difference;
    u8 magnitude;
    u16 angle;
    u8 choice = 0;
    s32 signedHigh;
    s32 highByte;
    struct127 *actor;

    angle = func_1505A630(D_800CC2D0[0].x_position - D_800D154C->x_position,
                         D_800D154C->z_position - D_800CC2D0[0].z_position, 0);
    actor = D_800D154C;
    difference = actor->unk7A + (actor->unk1FD << 8) - angle;
    signedHigh = difference >> 8;
    highByte = signedHigh & 0xFF;
    magnitude = signedHigh;
    if ((highByte & 0x80) != 0) {
        magnitude = (u8)-highByte;
    }
    if (magnitude < ((u8 *)D_80099A3C)[0]) {
        choice = 1;
    } else {
        if (D_80099A43 < magnitude) {
            choice = 5;
        } else if (((u8 *)&D_80099A3E)[0] < magnitude) {
            choice = 2;
        }
        if (difference < 0) {
            choice += 4;
        } else {
            choice += 3;
        }
    }
    actor->unk138 = 0;
    D_800D154C->unk244 = ((u8 *)D_80099A3C)[choice];
    D_800D154C->unk21C = 20000;
}

void func_1506B4EC(void) {
    func_1506B3B8();
}

void func_1506B50C(void) {
    D_800D154C->unk21C = 0;
}

void func_1506B520(void) {
    s32 tmp;

    if (D_800D154C->health != 0) {
        if ((D_800D154C->unk31C != 0) && (D_800D154C->unk31C->unk78 == 0x25)) {
            tmp = 427;
        } else {
            tmp = 240;
        }
        func_1505E650(D_800D154C, tmp, 1.5f, 3.0f, 0.0f, 0.0f, 0);
    } else {
        func_1507CD64(D_800D154C, 1);
    }
}

void func_1506B5A4(void) {
}

void func_1506B5AC(void) {
}

void func_1506B5B4(void) {
    D_800D154C->unk1CB = (u8)1;
}

void func_1506B5CC(void) {
    D_800D154C->unk1CB = (u8)1;
}

void func_1506B5E4(void) {
    func_1506160C(D_800D154C, 2, 7, 8, 0);
    D_800D154C->animation_speed = 0.0f;
    D_800D154C->unk2D0->unk10 = 0.0f;
}
/* Select a packed byte animation entry and apply its special follow-up. */
void func_1506B634(u8 choiceCount) {
    u32 remainder;
    u8 choice;
    struct126 *state;

    remainder = (u32)func_150ADA20() % choiceCount;
    choice = (u8)remainder;
    state = D_800D154C->unk31C;
    if (state->unk16 != 0) {
        if ((D_800BE9F0 == 0x29) && ((u8)remainder == 7)) {
            choice = 0;
        }
        /* Both choice tables contain bytes despite their legacy s16 declarations. */
        state->unkE = ((u8 *)D_80099ABC)[choice];
    } else {
        state->unkE = ((u8 *)D_80099AB4)[(u8)remainder];
    }
    if (D_800D154C->unk31C->unkE == 0xA7) {
        D_800D1580 = 0xFF020144;
        D_800D154C->unk31C->unkC = ((u32)func_150ADA20() % 3U) + 2;
        func_1506E8D8();
        D_800D154C->xz_velocity *= D_80099C38;
    }
}

void func_1506B740(void) {
    u8 res = func_150ADA20() & 0xFF;

    if ((D_80099C3C != D_800D154C->unk118) && (D_800D154C->y_position < D_800D154C->unk118)) {
        D_800D154C->unk31C->unkE = 0x2D0;
    } else {
        if (D_800D154C->unk84.uh == 0xA7) {
            if (D_800D154C->unk31C->unkC == 0) {
                res = 0;
            } else {
                D_800D154C->unk31C->unkC--;
                res = 0xFF;
            }
        }
        if (res < 0x80) {
            func_1506B634(8);
        }
    }
}

void func_1506B7F4(void) {
    D_800D154C->disable_run = 0;
    D_800D154C->unk83 = 0;
    func_1506B634(2);
}

void func_1506B82C(void) {
    D_800D154C->disable_run = 0;
    D_800D154C->unk83 = 0;
    func_1507F640();
}

void func_1506B860(void) {
    func_1506B100(181, 0.6299999952316284f, 5.0f);
}

void func_1506B88C(void) {
    func_1506B100(182, 1.0f, 4.0f);
}

void func_1506B8B4(void) {
    D_800D154C->unk31C->unk78 = (u8)0;
    D_800D154C->disable_run = (u8)0;
    D_800D154C->unk83 = (u8)0;
    func_1507F640();
}

void func_1506B8F4(void) {
    func_1506B100(222, 0.75f, 4.0f);
}

void func_1506B91C(void) {
    func_1506B100(191, 1.0f, 4.0f);
}

void func_1506B944(void) {
    D_800D154C->disable_run = (u8)0;
    D_800D154C->unk83 = (u8)0;
    func_1506B100(0xC5, 1.0f, 4.0f);
}

void func_1506B984(void) {
    func_1506B100(0xAF, 1.0f, 4.0f);
}

void func_1506B9AC(void) {
    D_800D154C->unk244 = (u16)0;
}

void func_1506B9C0(void) {
    struct126 *temp_a0;

    D_800BE720[D_800C3E78] |= 0x4000;
    temp_a0 = D_800D154C->unk31C;
    if (temp_a0 != 0) {
        temp_a0->unk78 = 0;
        D_800D2E60[D_800D1940 >> 3] |=  (1 << (D_800D1940 & 7));
    }
    func_1507F640(temp_a0);
}

void func_1506BA4C(s32 arg0, s32 arg1) {
    if (D_800D1580 == 0) {
        func_100109D0(D_800D154C);
    } else {
        if (D_800D154C->camera == 0) {
            func_10010154(D_800D1580, D_800D154C, 28000, arg0, arg1);
        } else {
            func_10010154(D_800D1580, D_800D154C, 24000, 500, 2500);
        }
    }
}

extern f32 D_80099D8C, D_80099D90, D_80099D94;
void func_151875E0(f32, f32, f32, s32, s32, s32, f32, f32);
void func_1516F1C0(s32, s32, s32, s32);
void func_1516F2F8(s32, s32, s32, s32, s32, s32);
void func_150AFE64(s32);
void func_150AFDB0(void);

/* Animation command 0x4E selects an effect from the event payload.
 * The random variant replaces the payload before invoking the next handler. */
void func_1506DE84(void) {
    switch (D_800D1580) {
    case 0:
        if (0.0f == D_800D154C->unk28) {
            f32 scale = D_80099D8C;
            func_151875E0(D_800D154C->x_position, D_800D154C->y_position,
                          D_800D154C->z_position, 30, 30, 7, scale, scale);
        }
        break;
    case 1:
        if ((func_150ADA20() & 0xFF) < 64U) {
            func_151875E0(D_800D154C->x_position, D_800D154C->y_position,
                          D_800D154C->z_position, 10, 20, 7, D_80099D90, D_80099D94);
            D_800D1580 = 0x106;
            func_1506BA4C(300, 1800);
        }
        break;
    case 2:
        func_1516F1C0(D_800C3E78, 16, 255, 0);
        break;
    case 3:
        func_1516F1C0(D_800C3E78, 40, 255, 0);
        break;
    case 4:
        func_1516F1C0(D_800C3E78, 40, 255, 0);
        break;
    case 5:
        func_1516F2F8(D_800C3E78, 30, 20, 2, 255, 0);
        break;
    case 6:
        func_1516F2F8(D_800C3E78, 18, 12, 2, 255, 0);
        break;
    case 7:
        func_1516F2F8(D_800C3E78, 60, 120, 2, 255, 0);
        break;
    case 8:
        func_1506E0EC();
        break;
    case 9:
        func_150AFE64(0);
        break;
    case 10:
        func_150AFE64(1);
        break;
    case 11:
        func_1506E2CC();
        break;
    case 12:
        func_1516F2F8(D_800C3E78, 18, 12, 0, 255, 0);
        break;
    case 13:
        func_150AFDB0();
        break;
    }
}

void func_1506BAD8(s32 arg0, s32 arg1) {
    if (D_800D1580 == 0) {
        func_10010A3C(D_800D154C);
    } else {
        if (D_800D154C->camera == 0) {
            func_10010344(D_800D1580, D_800D154C, 28000, arg0, arg1);
        } else {
            func_10010344(D_800D1580, D_800D154C, 24000, 500, 2500);
        }
    }
}

void func_1506BB64(s32 arg0, s32 arg1) {
    func_10012718(D_800D1582, D_800D154C, 28000, arg0, arg1);
}

void func_1506BBA8(s32 arg0, s32 arg1) {
    if (D_800D154C->camera == 0) {
        func_10010154(D_800D1582, D_800D154C, 14000, arg0, arg1);
    } else {
        func_10010154(D_800D1582, D_800D154C, 12000, 500, 2500);
    }
}

void func_1506BC24(s32 arg0, s32 arg1) {
    if (D_800D154C->camera == 0) {
        func_10010344(D_800D1582, D_800D154C, 0x36B0, arg0, arg1);
    } else {
        func_10010344(D_800D1582, D_800D154C, 0x2EE0, 0x1F4, 0x9C4);
    }
}

void func_1506BCA0(void) {
    D_800D154C->y_velocity = D_800D1580;
}

/* Apply vertical velocity at the reference height, with state-22 random scaling. */
void func_1506BCC8(void) {
    f32 heightDifference;

    if (D_800D154C->interaction_state == 0x16) {
        if (D_800D154C->y_position == D_800D154C->unk180) {
            /* Add with retail 32-bit wrapping before the signed float conversion. */
            D_800D154C->y_velocity = (f32)(s32)((u32)(func_151EF610() % 8) + (u32)D_800D1580);
            if (D_800D154C->xz_velocity != 0.0f) {
                D_800D154C->y_velocity *= D_800D154C->xz_velocity / 40.0f;
            } else {
                D_800D154C->y_velocity = 0.0f;
            }
        }
    } else {
        heightDifference = D_800D154C->y_position - D_800D154C->unk180;
        if ((-5.0f < heightDifference) && (heightDifference < 5.0f)) {
            D_800D154C->y_velocity = (f32)D_800D1580;
        }
    }
}
void func_1506BDE8(void) {
    if (D_800D154C->y_position < D_80099C40) {
        D_800D154C->y_velocity = (f32) D_800D1580;
    }
}

void func_1506BE2C(void) {
    D_800D154C->gravity = D_800D1580;
}

void func_1506BE54(void) {
    D_800D154C->gravity = D_800D1580 * D_80099C44;
}

void func_1506BE84(void) {
    D_800D154C->disable_run = 0;
}

void func_1506BE98(void) {
    D_800D154C->target_speed = D_800D1580;
}

void func_1506BEC0(void) {
    D_800D154C->disable_run = D_800D1580;
}

void func_1506BEDC(void) {
    D_800D154C->unkD0 = D_800D1580;
    D_800D154C->unk114 = (f32) ((s32) D_800D1580 >> 8);
}

void func_1506BF1C(void) {
    if (D_800D154C->unk118 <= D_800D154C->y_position) {
        func_1506BF5C();
    }
}
extern u8 *D_80086CAC[];
extern f32 D_80099C48;
extern u32 D_800D187C;
s32 func_1000F568(s32, u32);
u32 func_1510F8CC(u32);

/* Use the unsigned view so advancing a deferred command wraps at 32 bits. */
#define SOUND_COMMAND (*(u32 *)&D_800D1580)

/* Dispatch the packed animation sound command for the current actor. */
void func_1506BF5C(void) {
    u32 sound = SOUND_COMMAND & 0x7FF;
    s32 actorId;
    u16 volume;
    struct124 *resource = D_800D1C90[D_800D154C->id];
    u32 filter = SOUND_COMMAND >> 24;
    f32 speed;
    s32 surface;
    f32 limit;

    /* Indirect actor resources carry their ID in the referenced data. */
    if (resource->unk4) {
        actorId = *D_80086CAC[(u8)resource->unk5];
    } else {
        actorId = D_800D154C->id;
    }
    D_800D187C = 0;
    switch (SOUND_COMMAND & 0xC000) {
    case 0x4000:
        if (actorId != filter) return;
        break;
    case 0x8000:
        if (actorId == filter) return;
        break;
    }
    if (SOUND_COMMAND & 0x10000) {
        D_800D187C = SOUND_COMMAND + 1;
        return;
    }

    volume = 32000;
    switch (SOUND_COMMAND & 0x3800) {
    case 0x2000:
        if (D_80082FA0 >= 2) return;
        surface = func_1510F8CC(D_800D154C->unk184);
        if (surface == 12 && D_800D154C->unkCC > -17.0f) {
            sound = func_1000F568(156, 2);
        } else if (D_800D154C->unk118 != D_80099C48 && D_800D154C->y_position <= D_800D154C->unk118) {
            sound = func_10011EB8(8, NULL, sound);
            surface = 8;
        } else {
            sound = func_10011EB8(surface, (s16 *)&volume, sound);
        }
        if (!sound) break;
        /* Map the clamped speed to half through full volume. */
        speed = D_800D154C->unk31C ? *(f32 *)D_800D154C->unk31C : D_800D154C->y_velocity;
        limit = surface == 12 ? 10.0f : 30.0f;
        if (speed > limit) speed = limit;
        if (speed < 0.0f) speed = 0.0f;
        speed *= 0.5f / limit;
        speed += .5f;
        volume *= speed;
        if (surface == 8) {
            func_10010630(sound, D_800D154C, volume, 500, 2500);
            return;
        }
        /* fall through */
    case 0:
        func_10010154(sound, D_800D154C, volume, 500, 2500);
        break;
    case 0x1000:
        func_10010344(sound, D_800D154C, volume, 500, 2500);
        break;
    case 0x3800:
        if (func_1001147C(D_800D154C->unk8E) != sound) {
            func_10010154(sound, D_800D154C, volume, 500, 2500);
        }
        break;
    case 0x3000:
        func_10010630(sound, D_800D154C, volume, 500, 2500);
        break;
    }
}
#undef SOUND_COMMAND
/* ROM animation command 0x0A: choose an authored alternative for the
 * pending sound, preserving the original packed flag and index semantics. */
extern u32 D_800D187C;
extern s32 func_1000F568(s32 arg0, u32 arg1);
void func_1506C32C(void) {
    u32 packed;
    u32 choices[4];
    s32 selected;

    if (D_800D187C == 0) {
        return;
    }
    D_800D187C--;
    packed = D_800D1580;
    choices[0] = D_800D187C & 0x7FF;
    choices[1] = packed & 0x7FF;
    choices[2] = ((s32)packed >> 11) & 0x7FF;
    choices[3] = ((s32)packed >> 22) & 0x7FF;
    if (choices[3] != 0) {
        selected = 4;
    } else if (choices[2] != 0) {
        selected = 3;
    } else if (choices[1] != 0) {
        selected = 2;
    } else {
        selected = 0;
    }
    if (selected != 0) {
        selected = func_1000F568(choices[0], selected) - choices[0];
    }
    if (choices[selected] != 0) {
        D_800D187C &= 0xFFFEF800;
        D_800D1580 = choices[selected] | D_800D187C;
        func_1506BF5C();
    }
}
void func_1506C418(void) {
    func_10010A3C(D_800D154C);
}

void func_1506C43C(void) {
    func_100109D0(D_800D154C);
}

typedef struct {
    s16 x, y, z, joint;
} LaunchAttachment;

extern LaunchAttachment D_80099AD8[];
extern u8 D_80099AC4[], D_800C3E90;
extern f32 D_80099C90, D_80099C94;
u8 *func_1505ED34(void);
struct127 *func_1505EEB0(s32, s32 *);
s32 func_1505DADC(struct127 *, u16 *, s32, u8, u8);
u8 *func_1515D480(s32);
u8 *func_1515D440(void);
void *func_15158BD0(u8 *, u8, s32);
s32 func_1514EC1C(s32, s32, s16);
void func_1506AC8C(struct127 *, s32, void *);
void *allocate_memory(s32, s32, s32, s32);

struct127 *func_1506C460(f32 yaw, f32 horizontal, f32 vertical, f32 offset,
                          s32 duration, s32 command, f32 height, f32 scale,
                          const struct17 *origin, s32 variant, s32 flags) {
    struct127 *actor;
    u16 aim;
    s16 heading;
    s32 index;
    struct127 *scan;
    s32 count;
    s32 i;
    f32 *matrix;
    f32 x, y, z;
    f32 converted[4][4];
    s32 model;
    s32 selected;
    struct127 *target;
    f32 targetY;
    f32 leadX, leadZ, leadY;
    f32 dx, dy, dz;
    f32 vx, vz, vy;
    f32 pitch;
    f32 unused;
    LaunchAttachment *attachment;
    s16 pitchAngle;
    s32 pad[2]; /* Keep the retail 0x100-byte frame. */

    /* Slot 25 is the fallback and does not count against the five-projectile limit. */
    count = 0;
    for (scan = D_800CC2D0; scan < &D_800CC2D0[25]; scan++) {
        if (scan->interaction_state == 4) {
            count++;
        }
    }
    if (count >= 5) {
        actor = func_1505EEB0(4, &index);
        func_15060F28(actor, 0);
    } else {
        actor = (struct127 *)func_1505ED34();
        if ((u32)(actor - D_800CC2D0) >= 25U && count > 0) {
            actor = func_1505EEB0(4, &index);
            func_15060F28(actor, 0);
        }
    }

    actor->pad134[2] = 11;
    actor->interaction_state = 4;
    actor->health = 1;
    actor->unk7A = D_800D154C->unk7A;
    if (origin) {
        actor->x_position = origin->unk0;
        actor->y_position = origin->unk4;
        actor->z_position = origin->unk8;
    } else if (!D_800D154C->unk1D4) {
        actor->x_position = D_800D154C->x_position;
        actor->y_position = D_800D154C->y_position + 50.0f;
        actor->z_position = D_800D154C->z_position;
    } else {
        matrix = (f32 *)D_800D154C->unk1D4;
        attachment = &D_80099AD8[command];
        if (D_800C3E90) {
            guMtxL2F(converted, (Mtx *)matrix + attachment->joint);
            matrix = &converted[0][0];
        } else {
            matrix += attachment->joint * 16;
        }
        func_150A7960(matrix, attachment->x, attachment->y, attachment->z, &x, &y, &z);
        actor->x_position = x;
        actor->y_position = y;
        actor->z_position = z;
    }
    if (height != 0.0f && actor->y_position < D_800D154C->y_position + height) {
        actor->y_position = D_800D154C->y_position + height;
    }
    *(s16 *)actor->pad160 = 110;
    actor->unique_id = 255U - (actor - D_800CC2D0);
    if (command == 0 || command == 1) {
        actor->unk5 = 2;
        actor->unk103 = 1;
    } else {
        actor->unk5 = 5;
        for (i = 0; i <= D_80082FA0; i++) {
            *(u8 **)((u8 *)actor + 0x304 + i * 4) = func_1515D480(1);
        }
        if (*(u8 **)((u8 *)actor + 0x300 + i * 4)) {
            actor->unk301[0] = 1;
        }
        *(u8 **)((u8 *)actor + 0x314) = func_1515D440();
        switch (command) {
        case 2:
            actor->unk103 = 1;
            actor->unkB8 = 260.0f;
            model = 42;
            break;
        case 18:
            actor->unk103 = 1;
            actor->unkB8 = 260.0f;
            model = 34;
            break;
        case 11: model = 109; break;
        case 12: model = 107; break;
        case 3: model = 57; break;
        case 6: model = 81; break;
        case 15: model = 147; break;
        case 17: model = 57; break;
        default: model = 80; break;
        }
        func_15083568(actor, model, 1.0f, 0);
    }

    heading = (s32)(yaw * D_80099C90) - 0x4000;
    if (D_800BE616 && !(variant & 1) && command != 5 && command != 9 &&
        command != 10 && command != 4) {
        aim = func_1505A630(horizontal, vertical, 0);
        selected = func_1505DADC(actor, &aim, (aim >> 8) & 0xFF, 255, 20);
        if (selected != 255) {
            target = &D_800CC2D0[(u8)selected];
            targetY = target->y_position;
            pitch = func_1505A6F8(D_800D154C, target);
            heading = aim;
            if (command == 2 || command == 18) {
                targetY -= 30.0f;
            }
            vertical = (targetY - D_800D154C->y_position) / (pitch / horizontal);
            offset = 0.0f;
        }
    }
    /* Apply overrides in order. Predictive aim replaces the earlier trajectory. */
    if (variant & 2) {
        heading = func_1505A630(D_800CC2D0[0].x_position - actor->x_position,
                                actor->z_position - D_800CC2D0[0].z_position, 0);
    }
    if (variant & 4) {
        pitch = func_1505A6F8(actor, D_800CC2D0);
        vertical = (D_800CC2D0[0].y_position + 60.0f - actor->y_position) / (pitch / horizontal);
    }
    if (variant & 8) {
        heading += (u32)func_150ADA20() % 0x1200 - 0x900;
    }
    if (variant & 0x10) {
        /* Aim four frames ahead of the source actor's target. */
        target = &D_800CC2D0[D_800D154C->unk222];
        func_1505A184(target->unk76, target->xz_velocity * 4.0f, 0, &vx, &vz, &vy);
        leadX = target->x_position + vx;
        leadZ = target->z_position + vz;
        leadY = target->y_position + 30.0f + target->y_velocity * 4.0f;
        dx = leadX - actor->x_position;
        dz = leadZ - actor->z_position;
        dy = leadY - actor->y_position;
        pitch = func_150484A0(dy, sqrtf(dx * dx + dz * dz)) * D_80099C94;
        heading = func_1505A630(dx, -dz, 0);
        pitchAngle = (s32)pitch;
        func_1505A184(pitchAngle, horizontal, 0, &horizontal, &vertical, &unused);
        vertical = -vertical;
    }

    actor->unk7A = heading;
    actor->unk76 = heading;
    actor->unk40 = (s16)(heading + 0x4000) * (360.0f / 65536.0f);
    actor->gravity = offset;
    actor->y_velocity = vertical;
    actor->xz_velocity = horizontal;
    actor->unk81 = 0;
    actor->unk7F = 0;
    actor->unk80 = 255;
    actor->unk83 = duration;
    actor->unk82 = 38;
    if (variant & 0x20) {
        actor->pad126 = actor->unk80 = D_800D154C->unk222;
    }
    if (!flags) {
        actor->unkD0 = D_80099AC4[command] + 1;
    }
    actor->unk28 = 100.0f;
    actor->unk114 = 255.0f;
    actor->unkE4 = 5;
    actor->unkE6 = 5;
    actor->unkE0 = actor->unkDC = actor->unkF0 = actor->unkEC = 1.0f;
    actor->unk124 = D_800C3E78 + 1;
    actor->unk122 = 17;
    actor->unk232 = 0;
    actor->immune = 255;
    actor->unkF8 = 0x100E;
    if (flags) {
        actor->unkF8 |= 0x8000;
        actor->unk31C = allocate_memory(0x1C0, 1, 0, 0);
        bzero(actor->unk31C, 0x1C0);
        actor->unk103 = 1;
    }
    actor->y_scale = actor->xz_scale = scale;
    actor->pad66 = D_800D154C->pad66 & 0xC;
    actor->unk284 = flags;
    actor->unk278 = command;
    if (command == 2 || command == 18) {
        actor->unk282 = 60;
    }
    switch (command) {
    case 1:
        func_1506AC8C(actor, 1, NULL);
        func_1514EC1C((s32)func_15158BD0((u8 *)actor, 1, 0), (s32)actor, 19);
        break;
    case 15:
        func_1506AC8C(actor, 13, NULL);
        break;
    case 13:
        func_10010154(0x237, actor, 30000, 500, 2000);
        /* fall through */
    case 5:
    case 9:
    case 10:
        func_1506AC8C(actor, 12, NULL);
        break;
    case 0:
        func_1506AC8C(actor, 8, NULL);
        func_1514EC1C((s32)func_15158BD0((u8 *)actor, 1, 0), (s32)actor, 19);
        break;
    }
    return actor;
}

extern f32 D_80099CD8, D_80099CDC, D_80099CE0, D_80099CE4;
extern f32 D_80099D30, D_80099D34, D_80099D38, D_80099D3C, D_80099D40;
extern struct126 *D_800CC5EC;
void func_15145974(struct17 *, f32 *, f32 *);

/* Animation event 11 and command 61 share this launch calculation. */
void func_1506CE6C(void) {
    s32 angle;
    s32 command;
    f32 pitch = 45.0f;
    f32 yaw;
    f32 speed = D_80099CD8;
    f32 offset = 0.0f;
    f32 horizontal;
    f32 vertical;
    f32 scale = 0.5f;
    f32 unused;
    s32 joint;
    f32 x;
    f32 y;
    f32 z;
    f32 heading;
    f32 elevation;
    s32 flag;
    s32 variant = 0;
    struct17 *origin;
    struct17 position;
    f32 *matrix;

    yaw = (D_800D154C->unk7A + 0x4000) * (360.0f / 65536.0f);
    command = D_800D1580;
    joint = -1;
    flag = 0;
    origin = NULL;
    if (command == 5 || command == 9 || command == 10) {
        joint = 3;
    }
    if (joint != -1) {
        if (D_800D154C->unk1D4) {
            matrix = (f32 *)D_800D154C->unk1D4 + joint * 16;
            func_150A7960(matrix, 0.0f, 0.0f, 1.0f, &x, &y, &z);
            x -= matrix[12];
            y -= matrix[13];
            z -= matrix[14];
            heading = func_150484A0(x, z);
            elevation = func_150484A0(y, sqrtf(x * x + z * z));
            elevation *= D_80099CDC;
            heading *= D_80099CDC;
            if (heading > 180.0f) {
                heading -= 360.0f;
            }
            if (elevation > 180.0f) {
                elevation -= 360.0f;
            }
            yaw = heading;
            pitch = elevation;
        }
    } else if (D_800D154C->camera && D_800D154C->camera->unk2C == 0x100) {
        pitch = D_800D154C->camera->unk780;
        elevation = pitch;
        if (pitch < 0.0f) {
            elevation = pitch * -0.5f + pitch * D_80099CE0 + 7.0f;
        } else {
            elevation = elevation * -0.5f + (60.0f - elevation) * D_80099CE4;
        }
        pitch = elevation * 1.40625f;
    } else {
        pitch = -D_800D154C->unk1D1;
    }

    /* Keep the incoming pitch separate from the address passed by command 3. */
    elevation = pitch;
    switch (command) {
    case 2:
    case 11:
    case 12:
    case 18:
        pitch = elevation;
        flag = 1;
        break;
    case 15:
        pitch = elevation * D_80099D30 + 7.0f;
        offset = D_80099D34;
        break;
    case 1:
        pitch = elevation;
        offset = D_80099D38;
        break;
    case 3:
        speed = 500.0f;
        /* The direction at 0xE8 follows the launch origin at 0xDC. */
        func_15145974((struct17 *)&D_800CC5EC->pad98[0x50], &yaw, &pitch);
        position.unk0 = *(f32 *)&D_800CC5EC->pad98[0x44];
        position.unk4 = *(f32 *)&D_800CC5EC->pad98[0x48];
        position.unk8 = *(f32 *)&D_800CC5EC->pad98[0x4C];
        origin = &position;
        pitch = -pitch;
        flag = 1;
        break;
    case 6:
        speed = 500.0f;
        pitch = 0.0f;
        flag = 1;
        break;
    case 17:
        speed = 150.0f;
        pitch = 0.0f;
        variant = 48;
        break;
    case 4:
        pitch = elevation;
        speed = 250.0f;
        break;
    case 5:
    case 9:
    case 10:
        pitch = elevation;
        offset = 5.0f;
        speed = D_80099D3C;
        scale = 1.5f;
        flag = 1;
        break;
    }
    angle = pitch * D_80099D40;
    func_1505A184(angle, speed, 0.0f, &horizontal, &vertical, &unused);
    vertical = -vertical;
    func_1506C460(yaw, horizontal, vertical, offset, 100, command, 0.0f, scale,
                  origin, variant, flag);
}

/* Non-matching C placeholders for asm/nonmatchings/game_981E0/func_1506D2E8.s. */
/* Includes the original separate no-op entry at 1506D4EC, used by the
 * animation-event table. Retain the complete original containing span. */
#pragma GLOBAL_ASM("asm/nonmatchings/game_981E0/func_1506D2E8.s")
// NON-MATCHING: plenty to figure out here
// void func_1506D2E8(void) {
//     f32 sp40;
//     f32 sp3C;
//     f32 sp38;
//     f32 sp2C;
//     u16 temp_v0_2;
//     struct127 *temp_s0;
//     f32 phi_f0;
//
//     temp_s0 = func_1505EEF4(func_15083E0C(D_800D1580 & 0xFF));
//     if (temp_s0 != NULL) {
//         sp2C = 0.0f;
//         func_151A3390(temp_s0, 0xFF);
//         phi_f0 = 0.0f;
//         if ((D_800D1580 & 0xFF00) != 0) {
//             phi_f0 = D_800D154C->camera->unk780 - 15.0f;
//         }
//         temp_v0_2 = D_800D154C->unk7A;
//         temp_s0->unk78 = temp_v0_2;
//         temp_s0->unk7A = temp_v0_2;
//         temp_s0->unk76 = temp_v0_2;
//         func_1505A184(temp_v0_2, 5000.0f, phi_f0, &sp40, &sp3C, &sp38);
//         D_800D2104[temp_s0->unk13F]->unk8 = (s16) (s32) (D_800D154C->x_position + sp40);
//         D_800D2104[temp_s0->unk13F]->unkC = (s16) (s32) (D_800D154C->z_position + sp3C);
//         D_800D2104[temp_s0->unk13F]->unkA = (s16) (s32) (D_800D154C->y_position + sp38);
//         temp_s0->unk65 = (u8)0;
//         temp_s0->unk218 = 0;
//         if ((D_800D1580 & 0xFF00) != 0) {
//             temp_s0->unk232 = (u8)4;
//             temp_s0->unk14C = 0.25f;
//             temp_s0->unk150 = 0.25f;
//             temp_s0->y_position = (f32) (D_800D154C->y_position + 70.0f);
//         } else {
//             temp_s0->unk232 = (u8)2;
//             temp_s0->xz_velocity = -15.0f;
//             temp_s0->y_velocity = 34.0f;
//             temp_s0->unk14C = 0.5f;
//             temp_s0->unk150 = 0.5f;
//             temp_s0->gravity = (f32) D_80099D44;
//         }
//     }
// }

void func_1506D4F4(void) {
    func_1505E650(D_800D154C, D_800D154C->unk84.uh, 0.009999999776482582f, 0.0f, 0.0f, 0.0f, 0);
}

void func_1506D538(void) {
    if (D_800C35EA != 1) {
        func_1507D4F8(D_800C3E78);
    }
}

void func_1506D570(void) {
    D_800D154C->unk6E = 0;
}
extern f32 D_80099D48;
void func_1507E7E4(u8 *, u8, u8, u16, s32);

/* Animation command 12. Scale finite durations by the current animation rate. */
void func_1506D584(void) {
    u8 channel;
    u8 priority;
    u16 duration;
    f32 rate;

    if (((u8 *)D_800D154C)[0x70] == 0x2A) {
        return;
    }
    channel = D_800D1580 >> 24;
    priority = (D_800D1580 >> 16) & 0xFF;
    duration = D_800D1580 & 0xFFFF;
    rate = D_800D154C->unk2D0->unk10;
    if (rate == 0.0f) {
        rate = D_80099D48;
    }
    if (duration != 0xFFFF) {
        duration = (u32)((u32)duration / rate);
    }
    func_1507E7E4((u8 *)D_800D154C, channel, priority, duration, 0);
}
// ???
void func_1506D6B4(void) {
    struct127 *player = D_800D154C;
    f32 floor = player->unk118;
    s32 value;

    if (floor == D_80099D4C) {
        return;
    }
    if (floor < (f32)player->unk1A6) {
        return;
    }
    value = player->health >= 2 ? 0x2C : 0x29;
    D_800D1580 = (value << 24) | (D_800D1580 & 0xFFFF);
    func_1506D584();
}
/* Raise and reposition the current actor, then initialize its movement state. */
void func_1506D74C(void) {
    f32 dx;
    f32 dz;
    f32 dy;

    if (D_800D154C->in_water == 0) {
        D_800D154C->gravity = 5.0f;
        D_800D154C->y_velocity = 0.0f;
    }
    D_800D154C->y_position += 70.0f;
    (*(s8 *)((char *)(D_800D154C) + 0x137)) = 0;
    D_800D154C->disable_run = 0;
    func_1505A184((s32) D_800D154C->unk76, (f32) D_800D1580, 0.0f, &dx, &dz, &dy);
    func_1505E650(D_800D154C, 0xFU, 1.0f, 0.0f, 0.0f, 0.0f, 0);
    D_800D154C->x_position += dx;
    D_800D154C->z_position += dz;
    D_800D154C->unk100 |= 2;
    D_800D154C->unk28 = 0.0f;
    D_800D154C->unk83 = 0x14;
    D_800D154C->unk31C->unk44 = 0xC;
    D_800D154C->unk31C->unk54 = 0xA;
}
void func_1506D898(void) {
    D_800D154C->y_position -= 80.0f;
    func_1505E650(D_800D154C, 663, 1.0f, 0.0f, 0.0f, 0.0f, 0);
    D_800D154C->unk100 &= 0xFFDF;
    D_800D154C->unk83 = 0;
    D_800D154C->disable_run = 0;
    D_800D154C->unk31C->unk97 = 0;
    D_800D154C->unk31C->unk44 = 12;
}

void func_1506D934(void) {
    D_800D154C->unk103 = D_800D1580;
}

void func_1506D950(void) {
}
/* Clear bit zero, then apply the packed high byte to the first matching owner/tag record. */
void func_1506D958(void) {
    s32 flagBits;
    s32 matchByte;
    s32 slot;

    matchByte = D_800D1580 & 0xFF;
    flagBits = (D_800D1580 >> 8) & 0xFF;
    for (slot = 0; slot < 25; slot++) {
        if ((D_800CC2D0[slot].interaction_state != 0) &&
            (D_800CC2D0[slot].unkAB == matchByte) &&
            (D_800CC2D0[slot].unk65 == D_800C3E78 + 1)) {
            D_800CC2D0[slot].unk101 &= ~1;
            D_800CC2D0[slot].unk101 |= flagBits;
            return;
        }
    }
}
void func_1506DA78(void) {
    D_800D154C->immune = D_800D1580;
}

void func_1506DA94(void) {
    if (D_800D1580 != 0) {
        if ((D_800D154C->unk44 > 20.0f) && (D_800D154C->xz_velocity > 20.0f)) {
            D_800D154C->unk83 = (u8)0;
        }
    }
    func_15174690(D_800C3E78, 0, 24, 0, 409, 4, 170, 0xFF, 0);
}

void func_1506DB30(void) {
    D_800D1890 = (s8) D_800D1580;
    func_15076760();
}

void func_1506DB5C(void) {
    D_800D154C->xz_velocity = (f32) D_800D1580;
}

void func_1506DB84(void) {
    D_800D154C->unk239 = (s8) D_800D1580;
}

void func_1506DBA0(void) {
    D_800D154C->unk1E5 = D_800D1580 & 0xff;
    D_800D154C->unk1E6 = (D_800D1580 >> 8) & 0xff;
}

void func_1506DBD4(void) {
    struct127 *temp_v0 = func_15072208(D_800D154C, 0);
    if (temp_v0 != NULL) {
        func_15054A5C(temp_v0, D_800D154C);
    }
}

void func_1506DC10(void) {
    s32 value;
    s32 random;
    f32 floor = D_800D154C->unk118;

    if (((floor - 60.0f) < D_800D154C->y_position) || (D_80099D50 == floor)) {
        random = func_150ADA20() & 3;
        if (random >= 2) {
            value = random + 0x612;
        } else {
            value = random + 0x8F;
        }
    } else {
        value = 9;
    }
    func_15060A9C(value, D_800D154C);
}

void func_1506DCA4(void) {
    D_800D154C->unk2E8 = D_800D1580;
}

void func_1506DCC0(void) {
    D_800D154C->unk2EC = (s32) D_800D1580;
}

void func_1506DCDC(void) {
    D_800D154C->health = (s8) D_800D1580;
}

void func_1506DCF8(void) {
}

void func_1506DD00(void) {
    struct127 *temp_v1;

    if (D_800D1580 == 0) {
        temp_v1 = D_800D154C;
        temp_v1->unkF8 = (s32) temp_v1->unk144->unk18;
    } else {
        temp_v1 = D_800D154C;
        temp_v1->unkF8 |= D_800D1580;
    }
}

void func_1506DD44(void) {
    D_800D154C->unkF8 &= ~D_800D1580;
}

void func_1506DD6C(void) {
    if (D_800D154C->unk31C != 0) {
        D_800D154C->unk31C->matrix_physics = D_800D1580 & 0x7F;
    }
    if (D_800D1580 == 0) {
        D_800D154C->unk76 = D_800D154C->unk7A;
    }
}

void func_1506DDB8(void) {
}

void func_1506DDC0(void) {
    if (func_15178E50(D_800BE9F0) != 0) {
        func_1516EED4(D_800C3E78, D_800D1580, 0xFF, 0);
    }
}

void func_1506DE04(void) {
    s32 i;
    for(i = 0; i < 2; i++) {
        func_15174690(D_800C3E78, 10, 18, 12, 0x199, 4, 0xAA, 0xFF, 0);
    }
}

extern f32 D_80099D98, D_80099D9C;

/* Emit four corner effects and a quad at the captured actor height.
 * Reload actor and matrix pointers around the callbacks.
 */
void func_1506E0EC(void) {
    f32 x;
    f32 y;
    f32 z;
    /* Captured effect values and final origins have disjoint lifetimes. */
    union {
        struct { f32 extent; f32 effectSecond; f32 effectFirst; f32 height; } transform;
        struct { f32 originX; f32 originZ; } perimeter;
    } values;
    f32 quad[12];
    f32 *point = quad;
    f32 *second;
    f32 *third;
    f32 *end;

    values.transform.extent = 270.0f;
    if (D_800D154C->unk1D4 != NULL) {
        values.transform.effectFirst = D_80099D98;
        values.transform.effectSecond = D_80099D9C;
        values.transform.height = D_800D154C->unk180;
        second = &quad[3];
        third = &quad[6];
        end = &quad[12];
        x = values.transform.extent;
        z = values.transform.extent;
        for (; point != end; point += 3) {
            y = 0.0f;
            func_150A7960((f32 *)D_800D154C->unk1D4, x, 0.0f, z, &x, &y, &z);
            point[0] = x;
            point[1] = values.transform.height;
            point[2] = z;
            func_151875E0(x, y, z, 30, 20, 7, values.transform.effectSecond, values.transform.effectFirst);
            if (point == quad) {
                x = -values.transform.extent;
                z = values.transform.extent;
            } else if (point == second) {
                x = -values.transform.extent;
                z = -values.transform.extent;
            } else if (point == third) {
                x = values.transform.extent;
                z = -values.transform.extent;
            }
        }
        values.perimeter.originX = D_800D154C->x_position;
        values.perimeter.originZ = D_800D154C->z_position;
        func_151700D8(quad, values.perimeter.originX, values.perimeter.originZ,
            4, D_800D154C->xz_scale, 0, 4, 4, 0xFF, 0);
    }
}
/* Retail source map: asm/nonmatchings/game_981E0/func_1506E2CC.s. */
/* Transform four perimeter corners, preserving height across matrix calls.
 * Actor and matrix pointers are read again after each callback.
 */
void func_1506E2CC(void) {
    f32 x;
    f32 y;
    f32 z;
    /* The transform scalars and final origin scalars have disjoint lifetimes. */
    union {
        struct { f32 extentX; f32 extentZ; f32 zero; f32 height; } transform;
        struct { f32 originX; f32 originZ; } perimeter;
    } values;
    f32 quad[12];
    f32 *point = quad;
    f32 *second;
    f32 *third;
    f32 *end;

    values.transform.extentX = 100.0f;
    values.transform.extentZ = 100.0f;
    values.transform.zero = 0.0f;
    if (D_800D154C->unk1D4 != NULL) {
        second = &quad[3];
        third = &quad[6];
        end = &quad[12];
        values.transform.height = D_800D154C->unk180;
        x = values.transform.extentX;
        z = values.transform.extentZ;
        for (; point != end; point += 3) {
            y = values.transform.zero;
            func_150A7960((f32 *)D_800D154C->unk1D4, x, values.transform.zero, z, &x, &y, &z);
            point[0] = x;
            point[1] = values.transform.height;
            point[2] = z;
            if (point == quad) {
                x = -values.transform.extentX;
                z = values.transform.extentZ;
            } else if (point == second) {
                x = -values.transform.extentX;
                z = -values.transform.extentZ;
            } else if (point == third) {
                x = values.transform.extentX;
                z = -values.transform.extentZ;
            }
        }
        values.perimeter.originX = D_800D154C->x_position;
        values.perimeter.originZ = D_800D154C->z_position;
        func_151700D8(quad, values.perimeter.originX, values.perimeter.originZ,
            5, D_800D154C->xz_scale * 0.5f, 0, 4, 4, 0xFF, 0);
    }
}
extern u32 *D_800BE5A8[];
s32 func_151F2CDC(void);

/* Resolve the actor command, storing it only after all gates succeed. */
s32 func_1506E46C(s32 actorWord, s32 commandWord, s32 mode) {
    u32 command;
    u32 index;
    u32 replacement;
    u32 flags;
    u32 options;

    command = *(u32 *)(u32)commandWord;
    index = *(u32 *)(u32)commandWord & 0x7FFF;
    if (command & 0x200000) {
        switch (mode) {
        case 0:
            if (func_100107F8((struct127 *)(u32)actorWord)) return 0;
            break;
        case 1:
            if (func_10010894((struct127 *)(u32)actorWord)) return 0;
            break;
        case 2:
            if (func_151F2CDC() == 1) return 0;
            break;
        }
    }
    if (index >= 2000) {
        replacement = D_800BE5A8[((u8 *)(u32)actorWord)[0x288]][index - 2000];
        if (replacement == 0) return 0;
        flags = command & 0xFF200000;
        if (flags != 0) command = flags | (replacement & 0xFFFFFF);
        else command = flags | replacement;
    }
    options = command >> 16;
    if (options != 0) {
        if ((command >> 24) >= ((u32)func_150ADA20() & 0xFF)) {
            command &= 0x7FFF;
            if (options & 0x1F) command = func_1000F568(command, options & 0x1F);
        } else {
            return 0;
        }
    }
    *(u32 *)(u32)commandWord = command;
    return 1;
}

void func_1506E5FC(void) {
    if (func_1506E46C(D_800D154C, &D_800D1580, 0) != 0) {
        func_1506BA4C(300, 1800);
    }
}

void func_1506E63C(void) {
    if (func_1506E46C(D_800D154C, &D_800D1580, 0) != 0) {
        func_1506BA4C(100, 800);
    }
}

void func_1506E67C(void) {
    if (func_1506E46C(D_800D154C, &D_800D1580, 0) != 0) {
        func_1506BA4C(190, 1300);
    }
}

void func_1506E6BC(void) {
    if (func_1506E46C(D_800D154C, &D_800D1580, 0) != 0) {
        func_1506BA4C(300, 3000);
    }
}

void func_1506E6FC(void) {
    if (func_1506E46C(D_800D154C, &D_800D1580, 0) != 0) {
        func_1506BA4C(700, 4000);
    }
}

void func_1506E73C(void) {
    if (func_1506E46C(D_800D154C, &D_800D1580, 0) != 0) {
        func_1506BA4C(3000, 8000);
    }
}

void func_1506E77C(void) {
    if (func_1506E46C(D_800D154C, &D_800D1580, 0) != 0) {
        func_1506BBA8(300, 1800);
    }
}

void func_1506E7BC(void) {
    if (func_1506E46C(D_800D154C, &D_800D1580, 0) != 0) {
        func_1506BBA8(300, 3000);
    }
}

void func_1506E7FC(void) {
    if (D_800D154C->unk28 == 0.0f) {
        if (D_800D154C->unk107 == 0) {
            func_1506E5FC();
        }
    }
}

void func_1506E848(void) {
    if ((func_1506E46C(D_800D154C, &D_800D1580, 0) != 0) && (func_1000F4D8((u16)D_800D1582) == 0)) {
        func_1506BA4C(0x50, 800);
    }
}

void func_1506E898(void) {
    if (func_1506E46C(D_800D154C, &D_800D1580, 2) != 0) {
        func_1506BB64(300, 1800);
    }
}

void func_1506E8D8(void) {
    if (func_1506E46C(D_800D154C, &D_800D1580, 1) != 0) {
        func_1506BAD8(300, 1800);
    }
}

void func_1506E918(void) {
    if (func_1506E46C(D_800D154C, &D_800D1580, 1) != 0) {
        func_1506BAD8(100, 800);
    }
}

void func_1506E958(void) {
    if (func_1506E46C(D_800D154C, &D_800D1580, 1) != 0) {
        func_1506BAD8(190, 1300);
    }
}

void func_1506E998(void) {
    if (func_1506E46C(D_800D154C, &D_800D1580, 1) != 0) {
        func_1506BAD8(300, 3000);
    }
}

void func_1506E9D8(void) {
    if (func_1506E46C(D_800D154C, &D_800D1580, 1) != 0) {
        func_1506BAD8(700, 4000);
    }
}

void func_1506EA18(void) {
    if (func_1506E46C(D_800D154C, &D_800D1580, 1) != 0) {
        func_1506BAD8(3000, 8000);
    }
}

void func_1506EA58(void) {
    if (func_1506E46C(D_800D154C, &D_800D1580, 1) != 0) {
        func_1506BC24(300, 3000);
    }
}

void func_1506EA98(void) {
    u8 temp_t6;
    struct127 *temp_a1;

    temp_t6 = (D_800D154C->unk13C - 100);
    if (D_800D154C->unk13C != 0) {
        temp_a1 = &D_800CC2D0[temp_t6];
        if (D_800CC2D0[temp_t6].unk13D >= 100) {
            D_800CC2D0[temp_t6].unk13D = (u8)0U;
            D_800CC2D0[temp_t6].xz_velocity = 18.0f;
            D_800CC2D0[temp_t6].y_velocity = 40.0f;
            D_800CC2D0[temp_t6].gravity = 6.0f;
            D_800CC2D0[temp_t6].unk76 = (u16) D_800D154C->unk7A;
            D_800CC2D0[temp_t6].unk65 = (u8)0;
            if (D_800CC2D0[temp_t6].id  == 0x20) {
                D_800CC2D0[temp_t6].unkF8 |= 0x200;
                D_800CC2D0[temp_t6].y_velocity = 0.0f;
                D_800CC2D0[temp_t6].gravity = 0.0f;
                D_800CC2D0[temp_t6].xz_velocity = 0.0f;
            }
            D_800CC2D0[temp_t6].stunned = (u8)0xFE;
            D_800CC2D0[temp_t6].unk105 = (u8)0;
            D_800CC2D0[temp_t6].unk106 = func_1505E7CC(0xC, temp_a1); //, temp_t6);
            D_800CC2D0[temp_t6].unk84.uh = (u16)0xFFFF;
            D_800CC2D0[temp_t6].unk1CC = (f32) D_80099DA0;
            func_1505E874(temp_t6, temp_a1);
            D_800CC2D0[temp_t6].unk25C |= 0x40;
        }
        D_800D154C->unk13C = (u8)0;
    }
}

void func_1506EBC0(void) {
    u8 temp_v0 = (u8)(D_800D154C->unk13C - 100);

    if (D_800D154C->unk13C) {
        if ((s32) D_800CC2D0[temp_v0].unk13D >= 0x64) {
            D_800CC2D0[temp_v0].unk65 = 0;
            D_800CC2D0[temp_v0].unk13D = (u8)0U;
            D_800CC2D0[temp_v0].xz_velocity = 0.0f;
            D_800CC2D0[temp_v0].y_velocity = 0.0f;
            D_800CC2D0[temp_v0].gravity = 6.0f;
            D_800CC2D0[temp_v0].unk1CC = D_80099DA4; // 1000000.0
        }
        D_800D154C->unk13C = 0U;
    }
}

void func_1506EC50(void) {
    if (D_80099DA8 < D_800D154C->unk28) {
        if (((D_800D1580 & 0x8000) == 0) || (D_800CC2E8[0] < D_800D154C->y_position)) {
            D_800D1878 = D_800D1580 & 0xFF;
            D_800D1880 = 0;
            D_800D154C->unk138 -= 1;
        }
    }
}

void func_1506ECD0(void) {
    D_800D154C->unk2D0->unk4 |= 0x8000;
}

void func_1506ECF0(void) {
    D_800D154C->unk3A = (s8) D_800D1580;
}

void func_1506ED0C(void) {
    D_800D154C->unk83 = (s8) D_800D1580;
    D_800D154C->unk100 |= 0x10;
    D_800D154C->unk31C->unk31 = (u8)1;
}

void func_1506ED4C(void) {
    D_800D154C->unk100 = (s8) D_800D1580;
}

void func_1506ED68(void) {
    D_800D154C->unkA9 = (u8)5;
    D_800D154C->unk31C->unk31 = (u8)0;
}

void func_1506ED90(void) {
    D_800D154C->unk21C = (s16) D_800D1580;
}

void func_1506EDAC(void) {
    D_800D154C->unkF4 = (s32) D_800D1580;
}

void func_1506EDC8(void) {
    D_800D154C->unkF4 &= ~D_800D1580;
}

void func_1506EDF0(void) {
    D_800D154C->unkF4 |= D_800D1580;
}

void func_1506EE14(void) {
    D_800D154C->unk25C |= D_800D1580;
}

void func_1506EE38(void) {
    D_800D154C->unk25C &= ~D_800D1580;
}

void func_15188810(u8 *owner, s32 timer, s32 mode);
void func_15188A9C(s32 ownerKey);

/* A zero command clears all matching timers. Otherwise the high half
 * selects the signed mode and the low half supplies the timer. */
void func_1506EE60(void) {
    s32 packed = D_800D1580;
    s32 timer = packed & 0xFFFF;

    if (packed != 0) {
        func_15188810((u8 *)D_800D154C, timer, packed >> 16);
    } else {
        func_15188A9C((s32)D_800D154C);
    }
}

void func_1506EEAC(void) {
    func_151898C0(D_800D154C, D_800D1580);
}

void func_1506EED8(void) {
    D_800D154C->unk24E = (s8) D_800D1580;
}

void func_1506EEF4(void) {
    D_800D154C->unk276 = (D_800D1580 >> 16) & 0xFFFF;
    D_800D154C->unk278 = (D_800D1580 >> 24) & 0xFF;
    D_800D154C->unk282 = D_800D1580 & 0xFFFF;
    D_800D154C->unk284 = 0;
    D_800D154C->unk285 = 0;
    D_800D154C->unk286 = 0;
    D_800D154C->unk287 = 0;
}

void func_1506EF5C(void) {
    s32 temp = D_800D1580;
    s32 offset = ((temp >> 16) & 0xFF) * 2;

    D_800D154C->unk282 = 0xFFFF;
    D_800D154C->unk276 = 5;
    ((u8 *)D_800D154C)[offset + 0x284] = temp >> 8;
    ((u8 *)D_800D154C)[offset + 0x285] = temp;
}

void func_1506EFB4(void) {
    D_800D154C->unk282 = (u16)0;
}

void func_1506EFC8(s32 arg0) {
    if (D_800D154C->id != 0x8C) {
        func_150BB760(D_800D154C);
    }
}

void func_1506F004(s32 arg0) {
    func_150BCBBC(D_800D154C);
}

void func_1506F02C(s32 arg0) {
    func_150BA4C0(D_800D154C, 0xFF, 0);
}

void func_1506F05C(s32 arg0) {
    func_151925C4((u8 *)D_800D154C, 0x32, 0xFF, 1);
}

void func_1506F090(s32 arg0) {
    func_151925C4((u8 *)D_800D154C, -1, 0xFF, 1);
}

void func_1506F0C4(s32 arg0) {
    func_150C1260(D_800D154C, 0);
}

void func_1506F0F0(s32 arg0) {
    func_150C1260(D_800D154C, 1);
}

void func_1506F11C(s32 arg0) {
    func_150BABE0(D_800D154C, 0, 0xFF);
}

void func_1506F14C(s32 arg0) {
    func_150BABE0(D_800D154C, 1, 0xFF);
}

void func_1506F17C(s32 arg0) {
    func_150AEEB0((u8 *)D_800D154C, 0xFF);
}
/* The script presets use the 0x11C-byte input layout consumed by func_151994B8.
 * Keep the two local points and the three parameter blocks in descriptor order. */
typedef struct {
    s32 count;
    struct127 *owner;
    u8 ownerId, matrixIndex, pad0A[2];
    f32 localPoint[3], localEnd[3];
    f32 field24[5];
    s8 setupIndex, field39, field3A, soundIndex, field3C, field3D;
    u8 initialValue, pad3F;
    f32 field40[3];
    s8 field4C;
    u8 pad4D[3], childA, childB, childC, childD, flags, pad55[3];
    struct {
        f32 field58[2];
        s16 field60[2];
        f32 field64[10];
        s16 field8C[2];
        f32 field90;
        u8 field94[2], pad96[2];
        f32 field98;
    } first;
    struct {
        f32 field9C[5];
        s32 fieldB0[2];
        s16 fieldB8[2];
        f32 fieldBC[7];
        s16 fieldD8[4];
    } second;
    struct {
        f32 fieldE0[5];
        s16 fieldF4[4];
        f32 fieldFC[7];
        s16 field118[2];
    } third;
} ScriptEffectPreset;

u8 *func_151994B8(s32, void *, u8, s32);
extern f32 D_80099DAC, D_80099DB0, D_80099DB4, D_80099DB8, D_80099DBC;
extern f32 D_80099DC0, D_80099DC4, D_80099DC8, D_80099DCC, D_80099DD0;
extern f32 D_80099DD4, D_80099DD8, D_80099DDC, D_80099DE0, D_80099DE4;
extern f32 D_80099DE8, D_80099DEC, D_80099DF0, D_80099DF4, D_80099DF8;
extern f32 D_80099DFC, D_80099E00, D_80099E04, D_80099E08, D_80099E0C;
extern f32 D_80099E10, D_80099E14, D_80099E18, D_80099E1C, D_80099E20;

/* Script command 9 attaches the paired effect to matrix 12. */
void func_1506F1A8(s32 unusedOpcode) {
    ScriptEffectPreset preset;

    preset.owner = D_800D154C;
    preset.ownerId = D_800D154C->unique_id;
    preset.matrixIndex = 12;
    preset.localPoint[0] = 0.0f;
    preset.localPoint[1] = 0.0f;
    preset.localPoint[2] = 80.0f;
    preset.localEnd[0] = 0.0f;
    preset.localEnd[1] = 0.0f;
    preset.localEnd[2] = 102.0f;
    preset.field24[0] = D_80099DAC;
    preset.field24[1] = D_80099DB0;
    preset.field24[2] = 1200.0f;
    preset.field40[0] = D_80099DB4;
    preset.field24[3] = 26.0f;
    preset.field24[4] = D_80099DB8;
    preset.initialValue = 200;
    preset.field40[1] = -187.0f;
    preset.field40[2] = D_80099DBC;
    preset.setupIndex = -1;
    preset.field39 = 2;
    preset.field3A = -1;
    preset.soundIndex = 0;
    preset.field3C = 0;
    preset.field3D = 0;
    preset.field4C = -1;
    preset.count = 15;
    preset.flags = 1;
    preset.childA = 60;
    preset.childB = 255;
    preset.childC = 235;
    preset.childD = 82;
    preset.first.field58[0] = D_80099DC0;
    preset.first.field58[1] = D_80099DC4;
    preset.first.field60[0] = 30;
    preset.first.field60[1] = 15;
    preset.first.field64[0] = D_80099DC8;
    preset.first.field64[2] = D_80099DCC;
    preset.first.field64[1] = D_80099DD0;
    preset.first.field64[3] = D_80099DD4;
    preset.first.field64[4] = D_80099DD8;
    preset.first.field64[5] = D_80099DDC;
    preset.first.field64[6] = D_80099DE0;
    preset.first.field64[7] = D_80099DE4;
    preset.first.field64[8] = D_80099DE8;
    preset.first.field64[9] = D_80099DEC;
    preset.first.field8C[0] = 12;
    preset.first.field8C[1] = 21;
    preset.first.field90 = D_80099DF0;
    preset.first.field94[0] = 80;
    preset.first.field94[1] = 120;
    preset.first.field98 = D_80099DF4;
    preset.second.field9C[0] = 0.0f;
    preset.second.field9C[1] = 5.0f;
    preset.second.field9C[2] = 100.0f;
    preset.second.field9C[3] = D_80099DF8;
    preset.second.field9C[4] = D_80099DFC;
    preset.second.fieldB0[0] = 4;
    preset.second.fieldB0[1] = 2;
    preset.second.fieldB8[0] = 30;
    preset.second.fieldB8[1] = 17;
    preset.second.fieldBC[0] = 14.0f;
    preset.second.fieldBC[1] = 9.0f;
    preset.second.fieldBC[2] = 0.5f;
    preset.second.fieldBC[3] = 0.5f;
    preset.second.fieldBC[4] = 25.0f;
    preset.second.fieldBC[5] = D_80099E00;
    preset.second.fieldBC[6] = D_80099E04;
    preset.second.fieldD8[0] = 80;
    preset.second.fieldD8[1] = 120;
    preset.second.fieldD8[2] = 16;
    preset.second.fieldD8[3] = 15;
    preset.third.fieldE0[0] = 0.0f;
    preset.third.fieldE0[1] = 5.0f;
    preset.third.fieldE0[2] = 100.0f;
    preset.third.fieldE0[3] = D_80099E08;
    preset.third.fieldE0[4] = D_80099E0C;
    preset.third.fieldF4[0] = 40;
    preset.third.fieldF4[1] = 15;
    preset.third.fieldF4[2] = 80;
    preset.third.fieldF4[3] = 80;
    preset.third.fieldFC[0] = 402.0f;
    preset.third.fieldFC[1] = D_80099E10;
    preset.third.fieldFC[2] = D_80099E14;
    preset.third.fieldFC[3] = D_80099E18;
    preset.third.fieldFC[4] = 45.0f;
    preset.third.fieldFC[5] = D_80099E1C;
    preset.third.fieldFC[6] = D_80099E20;
    preset.third.field118[0] = 20;
    preset.third.field118[1] = 12;
    func_151994B8(0, &preset, 255, 0);
}
void func_1506F524(s32 arg0) {
    func_15197A7C(D_800D154C);
}
extern f32 D_80099E2C, D_80099E30, D_80099E34;
extern f32 D_80099E38, D_80099E3C, D_80099E40, D_80099E44, D_80099E48;
extern f32 D_80099E4C, D_80099E50, D_80099E54, D_80099E58, D_80099E5C;
extern f32 D_80099E60, D_80099E64, D_80099E68, D_80099E6C, D_80099E70;
extern f32 D_80099E74, D_80099E78, D_80099E7C, D_80099E80, D_80099E84;
extern f32 D_80099E88, D_80099E8C, D_80099E90, D_80099E94;

/* Script command 12 attaches the paired effect to matrix 13. */
void func_1506F54C(s32 unusedOpcode) {
    ScriptEffectPreset preset;

    preset.owner = D_800D154C;
    preset.ownerId = D_800D154C->unique_id;
    preset.matrixIndex = 13;
    preset.localPoint[0] = 22.0f;
    preset.localPoint[1] = 22.0f;
    preset.localPoint[2] = 165.0f;
    preset.localEnd[0] = 22.0f;
    preset.localEnd[1] = 22.0f;
    preset.localEnd[2] = 193.0f;
    preset.field24[0] = D_80099E2C;
    preset.field24[1] = D_80099E30;
    preset.field24[2] = 370.0f;
    preset.field40[0] = D_80099E34;
    preset.field24[3] = D_80099E38;
    preset.field24[4] = D_80099E3C;
    preset.initialValue = 159;
    preset.field40[1] = -191.0f;
    preset.field40[2] = D_80099E40;
    preset.setupIndex = 0;
    preset.field39 = -1;
    preset.field3A = 0;
    preset.soundIndex = 0;
    preset.field3C = 0;
    preset.field3D = 0;
    preset.field4C = -1;
    preset.count = 15;
    preset.flags = 1;
    preset.childA = 60;
    preset.childB = 255;
    preset.childC = 235;
    preset.childD = 82;
    preset.first.field58[0] = D_80099E44;
    preset.first.field58[1] = D_80099E48;
    preset.first.field60[0] = 35;
    preset.first.field60[1] = 10;
    preset.first.field64[0] = D_80099E4C;
    preset.first.field64[2] = D_80099E50;
    preset.first.field64[1] = D_80099E54;
    preset.first.field64[3] = D_80099E58;
    preset.first.field64[4] = D_80099E5C;
    preset.first.field64[5] = D_80099E60;
    preset.first.field64[6] = 0.0f;
    preset.first.field64[7] = D_80099E64;
    preset.first.field64[8] = D_80099E68;
    preset.first.field64[9] = D_80099E6C;
    preset.first.field8C[0] = 15;
    preset.first.field8C[1] = 17;
    preset.first.field90 = D_80099E70;
    preset.first.field94[0] = 80;
    preset.first.field94[1] = 80;
    preset.first.field98 = D_80099E74;
    preset.second.field9C[0] = 22.0f;
    preset.second.field9C[1] = 58.0f;
    preset.second.field9C[2] = 212.0f;
    preset.second.field9C[3] = 0.2f;
    preset.second.field9C[4] = D_80099E78;
    preset.second.fieldB0[0] = 3;
    preset.second.fieldB0[1] = 2;
    preset.second.fieldB8[0] = 25;
    preset.second.fieldB8[1] = 10;
    preset.second.fieldBC[0] = 6.0f;
    preset.second.fieldBC[1] = 10.0f;
    preset.second.fieldBC[2] = D_80099E7C;
    preset.second.fieldBC[3] = 0.2f;
    preset.second.fieldBC[4] = 37.0f;
    preset.second.fieldBC[5] = D_80099E80;
    preset.second.fieldBC[6] = D_80099E84;
    preset.second.fieldD8[0] = 80;
    preset.second.fieldD8[1] = 80;
    preset.second.fieldD8[2] = 15;
    preset.second.fieldD8[3] = 17;
    preset.third.fieldE0[0] = 22.0f;
    preset.third.fieldE0[1] = 130.0f;
    preset.third.fieldE0[2] = 306.0f;
    preset.third.fieldE0[3] = D_80099E88;
    preset.third.fieldE0[4] = D_80099E8C;
    preset.third.fieldF4[0] = 35;
    preset.third.fieldF4[1] = 15;
    preset.third.fieldF4[2] = 80;
    preset.third.fieldF4[3] = 100;
    preset.third.fieldFC[0] = 198.0f;
    preset.third.fieldFC[1] = 102.0f;
    preset.third.fieldFC[2] = 0.040000003f;
    preset.third.fieldFC[3] = 0.040000003f;
    preset.third.fieldFC[4] = 89.0f;
    preset.third.fieldFC[5] = D_80099E90;
    preset.third.fieldFC[6] = D_80099E94;
    preset.third.field118[0] = 15;
    preset.third.field118[1] = 17;
    func_151994B8(0, &preset, 255, 0);
}
void func_1506F8C0(s32 arg0) {
    func_1519EF70(D_800D154C, 0, 0);
}

void func_1506F8F0(s32 arg0) {
    struct127* a0;
    func_150E2EA4(a0 = D_800D154C, a0->unique_id, 0x14, -1, 482.0f, -127.0f, -45.0f, D_80099E98, -211.0f, -114.0f, 3, 3, 5, 20.0f, (func_150ADA68() * 10.0f) + 40.0f, 0, 0.0f);
}

void func_1506F9C0(s32 arg0) {
    struct127* a0;
    func_150E2EA4(a0 = D_800D154C, a0->unique_id, 0x14, -1, 241.0f, -127.0f, -45.0f, 418.0f, -211.0f, -114.0f, 3, 3, 5, 20.0f, (func_150ADA68() * 10.0f) + 40.0f, 0, 0.0f);
}

void func_1506FA90(s32 arg0) {
    struct127* a0;
    func_150E2EA4(a0 = D_800D154C, a0->unique_id, 0x1A, -1, -181.0f, -218.0f, -1.0f, D_80099E9C, -584.0f, -2.0f, 3, 3, 5, 20.0f, (func_150ADA68() * 10.0f) + 40.0f, 0, 0.0f);
}

/* Retail passes promoted argument words. The callee reads the low bytes. */
#if defined(__sgi) && !defined(__GNUC__)
void *func_151C62D0(u8 *, s32, s32, u8 *, s16, s32, s32);
#else
void *func_151C62D0(u8 *, u8, u8, u8 *, s16, u8, s32);
#endif

void func_1506FB60(s32 arg0) {
    if (func_151044F4() != 0) {
        func_151C6A28(D_800D154C, (arg0 - 0x13) & 0xFF, 0xFF, 0);
    } else {
        func_151C62D0((u8 *)D_800D154C, (arg0 - 0x13) & 0xFF, 0, 0, -1, 0xFF, 0);
    }
}

void func_1506FBE8(s32 arg0) {
    func_151A0A10(D_800D154C, 0x46, 0xFF, 0);
}

void func_1506FC1C(s32 arg0) {
    func_151A0A10(D_800D154C, 0x28, 0xFF, 0);
}

void func_1506FC50(s32 arg0) {
    func_1519E688();
}

void func_1506FC74(s32 arg0) {
    func_1519E6BC(D_800D154C);
}

void func_1506FC9C(s32 arg0) {
    func_150B3AB0((u8 *)D_800D154C, 0xFF);
}

void func_1506FCC8(s32 arg0) {
    func_15196438(D_800D154C, 6, 0xFF, 0);
}

void func_1506FCFC(s32 arg0) {
    func_15196438(D_800D154C, 5, 0xFF, 0);
}
extern f32 D_80099EA0;
/* Submit the current actor effect with its randomized scalar. */
void func_1506FD30(s32 arg0) {
    f32 random = func_150ADA68();
    f32 zero = 0.0;

    func_150E2EA4(D_800D154C, D_800D154C->unique_id, 1, -1,
        0.0f, zero, D_80099EA0, 0.0f, zero, 414.0f,
        3, 3, 5, 20.0f, random * 10.0f + 40.0f, 1, 50.0f);
}
void func_1506FDF0(s32 arg0) {
    func_151AABC4(D_800D154C, 0);
}

void func_1506FE1C(s32 arg0) {
    func_151AABC4(D_800D154C, 1);
}

void func_1506FE48(s32 arg0) {
    func_151AABC4(D_800D154C, 0);
}

void func_1506FE74(s32 arg0) {
    func_151AABC4(D_800D154C, 1);
}

void func_1506FEA0(s32 arg0) {
    func_151AABC4(D_800D154C, 2);
}

void func_1506FECC(s32 arg0) {
    func_151AABC4(D_800D154C, 3);
}

void func_1506FEF8(s32 arg0) {
    func_151AB920(D_800D154C, 0);
}

void func_1506FF24(s32 arg0) {
    func_151AB920(D_800D154C, 1);
}

void func_1506FF50(s32 arg0) {
    func_151AB930((u8 *)D_800D154C);
}

void func_150CBF80(u8 *actor, u8 index, s32 group, u8 alpha);

void func_1506FF78(s32 arg0) {
    func_150CBF80((u8 *)D_800D154C, 0, 1, 0xFF);
}

void func_1506FFAC(s32 arg0) {
    func_150CBF80((u8 *)D_800D154C, 1, 1, 0xFF);
}

void func_1506FFE0(s32 arg0) {
    func_150CBF80((u8 *)D_800D154C, 2, 1, 0xFF);
}

void func_150CA150(struct127 *actor);

void func_15070014(s32 arg0) {
    func_150CA150(D_800D154C);
}

void func_1507003C(s32 arg0) {
    func_151B01B8(D_800D154C, 0);
    func_151B09BC(D_800D154C, 0, 0x3E8, 0xFF, 0);
}

void func_151AECA0(struct127 *actor, u8 slot, s32 context);

void func_15070084(s32 arg0) {
    func_151AECA0(D_800D154C, 0xFF, 1);
}

void func_151B03B8(struct127 *actor, u8 slot, s32 context);

void func_150700B4(s32 arg0) {
    func_151B03B8(D_800D154C, 0xFF, 1);
}

void func_150700E4(s32 arg0) {
    func_15193660(D_800D154C, 0xFF, 1);
}

void func_15070114(s32 arg0) {
    func_151937F4(D_800D154C, 0xFF, 1);
}

void func_151C0698(struct127 *, struct127 *, ProjectileExclusions *, s32, u8, s32);

void func_15070144(s32 arg0) {
    ProjectileExclusions tmp;
    s32 tmp0;

    tmp.count = 1;
    tmp.actors[1] = NULL;
    tmp.actors[2] = NULL;
    tmp.actors[0] = D_800D154C;

    if (D_800BE9F0 == 0x2B) {
        tmp0 = 3;
    } else {
        tmp0 = 0;
    }
    func_151C0698(D_800D154C, 0, &tmp, tmp0 & 0xFF, 0xFF, 1);
    func_151C1FB8(D_800D154C);
}

void func_150701C4(s32 arg0) {
    func_151C5280(D_800D154C, 0xFF, 1);
}

void func_150701F4(s32 arg0) {
    func_151C9740(D_800D154C, 0xFF, 1);
}

void func_15070224(s32 arg0) {
    Header header;
    Header2 position;

    header.unk0 = 3;
    header.unk1 = -1;
    header.unk2 = (s16)((u32)func_150ADA20() % 5U + 4U);
    header.unk4 = 0;
    position.unk0 = (s32)D_800D154C->x_position;
    position.unk4 = (s32)D_800D154C->y_position;
    position.unk8 = (s32)D_800D154C->z_position;
    func_151602C0(&header, &position, (u32)func_150ADA20() % 3U + 4U,
                 255, 255, 255, 255, 0, 0, 255, 1);
}
extern s8 D_800E0BCE[];
extern struct17 D_80099B70, D_80099B7C;
extern f32 D_80099EA4, D_80099EA8;
void func_15145EA4(struct17 **, struct17 **, u8 *, s32);
void func_151C1860(struct17 *, u8, s32);

/* Command 61 uses the linked actor for type 0x28. That path requires a live link. */
void func_15070300(s32 unused) {
    u8 active;
    struct127 *actor;
    u8 mode;
    struct127 *partner = NULL;
    u8 slot;
    ProjectileExclusions request;
    struct17 first;
    struct17 second;
    f32 parameters[2];
    struct17 position;
    struct17 *src;
    struct17 *dst;
    s32 pad; /* Preserve the stack offsets of the two RNG draws. */
    u32 randoms[2];
    f32 sample;

    if (D_800D154C->id == 0x77) {
        actor = D_800D154C;
        mode = 1;
        slot = D_800D154C - D_800CC2D0;
        if (slot < 2 && D_800E0BCE[slot]) {
            partner = &D_800CC2D0[D_800E0BCE[slot]];
            active = 1;
        } else {
            active = actor->unk31C->pad196[1] ? 1 : 0;
        }
    } else if (D_800D154C->id == 0x28) {
        actor = func_1507515C(D_800D154C);
        mode = 0;
        active = actor->unk31C->pad196[1] ? 1 : 0;
    } else {
        return;
    }
    func_151C1FB8(actor);
    if (partner) {
        func_151C1FB8(partner);
    }
    if (D_800BE616) {
        if (D_800D154C->unk31C->unk128 & 0x10) {
            D_800D1580 = 10;
            mode = 2;
            /* The state counter at 0x12C precedes the action dispatch. */
            (*(u16 *)&D_800D154C->unk31C->pad129[3])--;
        } else {
            D_800D1580 = 9;
        }
    } else {
        D_800D1580 = 5;
    }
    if (active) {
        request.count = 3;
        request.actors[0] = actor;
        request.actors[1] = partner;
        request.actors[2] = D_800D154C;
        func_151C0698(actor, partner, &request, mode, 0xFF, 1);
    } else {
        func_1506CE6C();
    }
    if (D_800D154C->unk1D4 && (D_800D154C->unk74 & 0xF) != 0xF) {
        first = D_80099B70;
        second = D_80099B7C;
        parameters[0] = func_150ADA68() * 30.0f + 40.0f;
        parameters[1] = func_150ADA68() * D_80099EA4 + D_80099EA8;
        src = &first;
        dst = &position;
        func_15145EA4(&src, &dst, (u8 *)D_800D154C->unk1D4 + 0x100, 1);
        randoms[0] = (u32)func_150ADA20();
        randoms[1] = (u32)func_150ADA20();
        sample = func_150ADA68();
        func_15102B38(D_800D154C, 4, &first, &second, parameters,
                      randoms[0] % 5U + 5U, randoms[1] % 56U + 200U,
                      sample * 510.0f + 1296.0f, &position, 255, 0, -1, 255, 1);
        func_151C1860(&position, 255, 1);
    }
}
void func_15070690(s32 arg0) {
    func_150EEE00(D_800D154C, (arg0 - 0x3E) & 0xFF, arg0);
}

void func_150706C4(s32 arg0) {
    func_150EEF40(D_800D154C, (arg0 - 0x3E) & 0xFF, arg0);
}

void func_150706F8(s32 arg0) {
    if ((D_800D154C->unk94 & 0x10) == 0) {
        func_150F03F8(D_800D154C, 0, 0xFF, 1);
    }
    if ((D_800D154C->unk94 & 8) == 0) {
        func_150F03F8(D_800D154C, 1, 0xFF, 1);
    }
}

void func_15070760(s32 arg0) {
    func_150EBEC0(D_800D154C, 0, 0xFF, 1);
}

void func_15070794(s32 arg0) {
    func_150EBEC0(D_800D154C, 1, 0xFF, 1);
}

void func_150707C8(s32 arg0) {
    func_150FDDA0(D_800D154C, 0xFF, 1);
}

void func_150707F8(s32 arg0) {
    func_150FDF38(D_800D154C, 0xFF, 1, 0, 0);
}

void func_15070830(s32 arg0) {
    func_150FE320(D_800D154C, 0xFF, 1);
}

void func_15070860(s32 arg0) {
    func_150FE49C(D_800D154C, 0xFF, 1, 0, 0);
}
extern f32 D_80099EBC;
extern f32 D_80099EC0, D_80099EC4, D_80099EC8, D_80099ECC, D_80099ED0;
extern f32 D_80099ED4, D_80099ED8, D_80099EDC, D_80099EE0, D_80099EE4;
extern f32 D_80099EE8, D_80099EEC, D_80099EF0, D_80099EF4, D_80099EF8;
extern f32 D_80099EFC, D_80099F00, D_80099F04, D_80099F08, D_80099F0C;
extern f32 D_80099F10, D_80099F14, D_80099F18, D_80099F1C, D_80099F20;
extern f32 D_80099F24, D_80099F28;

/* Script command 73 attaches the paired effect to matrix 9. */
void func_15070898(s32 unusedOpcode) {
    ScriptEffectPreset preset;

    preset.owner = D_800D154C;
    preset.ownerId = D_800D154C->unique_id;
    preset.matrixIndex = 9;
    preset.localPoint[0] = D_80099EBC;
    preset.localPoint[1] = D_80099EC0;
    preset.localPoint[2] = 33.4733963f;
    preset.localEnd[0] = -8.83799744f;
    preset.localEnd[1] = -159.75f;
    preset.localEnd[2] = 33.4733963f;
    preset.field24[0] = D_80099EC4;
    preset.field24[1] = D_80099EC8;
    preset.field24[2] = 312.0f;
    preset.field40[0] = D_80099ECC;
    preset.field24[3] = D_80099ED0;
    preset.field24[4] = 5.0f;
    preset.initialValue = 180;
    preset.field40[1] = -232.0f;
    preset.field40[2] = D_80099ED4;
    preset.setupIndex = -1;
    preset.field39 = 1;
    preset.field3A = -1;
    preset.soundIndex = -1;
    preset.field3C = -1;
    preset.field3D = -1;
    preset.field4C = -1;
    preset.count = 15;
    preset.flags = 17;
    preset.childA = 60;
    preset.childB = 255;
    preset.childC = 235;
    preset.childD = 82;
    preset.first.field58[0] = D_80099ED8;
    preset.first.field58[1] = D_80099EDC;
    preset.first.field60[0] = 25;
    preset.first.field60[1] = 10;
    preset.first.field64[0] = D_80099EE0;
    preset.first.field64[2] = D_80099EE4;
    preset.first.field64[1] = D_80099EE8;
    preset.first.field64[3] = D_80099EEC;
    preset.first.field64[4] = D_80099EF0;
    preset.first.field64[5] = D_80099EF4;
    preset.first.field64[6] = 0.125f;
    preset.first.field64[7] = D_80099EF8;
    preset.first.field64[8] = D_80099EFC;
    preset.first.field64[9] = D_80099F00;
    preset.first.field8C[0] = 12;
    preset.first.field8C[1] = 21;
    preset.first.field90 = D_80099F04;
    preset.first.field94[0] = 80;
    preset.first.field94[1] = 80;
    preset.first.field98 = D_80099F08;
    preset.second.field9C[0] = -8.83799744f;
    preset.second.field9C[1] = -159.75f;
    preset.second.field9C[2] = 33.4733963f;
    preset.second.field9C[3] = 0.3f;
    preset.second.field9C[4] = D_80099F0C;
    preset.second.fieldB0[0] = 4;
    preset.second.fieldB0[1] = 2;
    preset.second.fieldB8[0] = 26;
    preset.second.fieldB8[1] = 16;
    preset.second.fieldBC[0] = 6.0f;
    /* Keep this 5.0 separate from the header constant in IDO. */
    preset.second.fieldBC[1] = 5.0;
    preset.second.fieldBC[2] = 0.3f;
    preset.second.fieldBC[3] = 0.3f;
    preset.second.fieldBC[4] = 50.0f;
    preset.second.fieldBC[5] = 0.0f;
    preset.second.fieldBC[6] = D_80099F10;
    preset.second.fieldD8[0] = 80;
    preset.second.fieldD8[1] = 120;
    preset.second.fieldD8[2] = 15;
    preset.second.fieldD8[3] = 17;
    preset.third.fieldE0[0] = -8.83799744f;
    preset.third.fieldE0[1] = -159.75f;
    preset.third.fieldE0[2] = 33.4733963f;
    preset.third.fieldE0[3] = D_80099F14;
    preset.third.fieldE0[4] = D_80099F18;
    preset.third.fieldF4[0] = 30;
    preset.third.fieldF4[1] = 15;
    preset.third.fieldF4[2] = 80;
    preset.third.fieldF4[3] = 80;
    preset.third.fieldFC[0] = 140.0f;
    preset.third.fieldFC[1] = 182.0f;
    preset.third.fieldFC[2] = D_80099F1C;
    preset.third.fieldFC[3] = D_80099F20;
    preset.third.fieldFC[4] = 42.0f;
    preset.third.fieldFC[5] = D_80099F24;
    preset.third.fieldFC[6] = D_80099F28;
    preset.third.field118[0] = 10;
    preset.third.field118[1] = 25;
    func_151994B8(0, &preset, 255, 0);
}
void func_15070C18(s32 arg0) {
    func_15199834(D_800D154C);
}

/* Dispatch the captured position using the current or selected actor. */
void func_15070C40(u8 mode) {
    struct17 position;
    struct127 *actor = D_800D154C;

    position.unk0 = actor->x_position;
    position.unk4 = actor->y_position;
    position.unk8 = actor->z_position;
    func_15103E40(actor->unk124 != 0 ? &D_800CC2D0[actor->unk124 - 1] : actor,
                 actor, &position, mode, 0, 0xFF, 0);
}

void func_15070CDC(s32 arg0) {
    func_15070C40(1);
}

void func_15070D00(s32 arg0) {
    func_15070C40(0);
}
/* Copy both local effect vectors before checking the current actor's gates.
 * The callback argument is retained by the ABI but unused by this command.
 * Keep both integer RNG draws before the following float RNG draw. */
void func_15070D24(s32 unused) {
    ActorEffectPoint15070D24 first;
    struct17 second;
    f32 parameters[2];
    ActorEffectPoint15070D24 position;
    Header header;
    ActorEffectScratch15070D24 scratch;
    f32 sample;

    first.point = D_80099B88;
    second = D_80099B94;
    if (D_800D154C->unk1D4 != NULL && (D_800D154C->unk74 & 0xF) != 0xF) {
        parameters[0] = func_150ADA68() * 101.0f + 151.0f;
        parameters[1] = func_150ADA68() * 4.0f + 4.0f;
        func_15143134(first.coordinates, position.coordinates,
                     (u8 *)D_800D154C->unk1D4 + 0x40);
        scratch.randoms[0] = (u32)func_150ADA20();
        scratch.randoms[1] = (u32)func_150ADA20();
        sample = func_150ADA68();
        func_15102B38(D_800D154C, 1, &first.point, &second, parameters,
                     (s16)(scratch.randoms[0] % 6U + 5U), (u8)(scratch.randoms[1] % 156U + 100U),
                     sample * 2496.0f + D_80099F2C, &position.point, 255, 0, -1, 255, 0);
        header.unk0 = 3;
        header.unk1 = -1;
        header.unk2 = (s16)((u32)func_150ADA20() % 6U + 10U);
        header.unk4 = 0;
        scratch.position.unk0 = (s32)position.point.unk0;
        scratch.position.unk4 = (s32)position.point.unk4;
        scratch.position.unk8 = (s32)position.point.unk8;
        func_151602C0(&header, &scratch.position, (u32)func_150ADA20() % 201U + 55U,
                     255, 255, 255, 255, 0, 0, 255, 0);
    }
}
/* Select both effect modes from the low argument byte, and sequence the
 * integer draws before the float draw. Retain the live point through all
 * four submissions, with integer coordinates captured before the last draw. */
void func_15070F60(volatile u8 choice) {
    ActorEffectPoint15070D24 first;
    struct17 second;
    f32 parameters[2];
    ActorEffectPoint15070D24 position;
    Header header;
    Header2 integerPosition;
    u32 secondRandom;
    f32 sample;
    u32 firstRandom;
    s32 mode;

    first.point = D_80099BA0;
    second = D_80099BAC;
    if (D_800D154C->unk1D4 != NULL && (D_800D154C->unk74 & 0xF) != 0xF) {
        parameters[0] = func_150ADA68() * 180.0f + 150.0f;
        parameters[1] = func_150ADA68() * 2.0f + 2.5f;
        func_15143134(first.coordinates, position.coordinates,
                     (u8 *)D_800D154C->unk1D4 + ((choice != 0 ? 1 : 2) << 6));
        mode = choice != 0 ? 1 : 2;
        firstRandom = (u32)func_150ADA20();
        secondRandom = (u32)func_150ADA20();
        sample = func_150ADA68();
        func_15102B38(D_800D154C, mode, &first.point, &second, parameters,
                     (s16)(firstRandom % 5U + 5U), (u8)(secondRandom % 156U + 100U),
                     sample * 4000.0f + 4000.0f, &position.point, 255, 0, -1, 255, 0);
        header.unk0 = 3;
        header.unk1 = -1;
        header.unk2 = (s16)((u32)func_150ADA20() % 5U + 3U);
        header.unk4 = 0;
        integerPosition.unk0 = (s32)position.point.unk0;
        integerPosition.unk4 = (s32)position.point.unk4;
        integerPosition.unk8 = (s32)position.point.unk8;
        func_151602C0(&header, &integerPosition, (u32)func_150ADA20() % 201U + 55U,
                     255, 255, 255, 255, 0, 0, 255, 0);
        func_151D5404(&position.point, 506.0f, 1013.0f, 0.000987166888f, 15, 20, 255, 0);
        func_151D5334(&position.point, 506.0f, 1013.0f, 0.000987166888f, 5, 255, 0);
    }
}
void func_15071230(s32 arg0) {
    func_15070F60(0);
}

void func_15071254(s32 arg0) {
    func_15070F60(1);
}

void func_15071278(s32 arg0) {
    func_150FC438(D_800D154C, 0, 1, D_800D154C->unk84.ub[1]);
}

void func_150712AC(s32 arg0) {
    s8 sp18[7];

    func_150FE860(D_800D154C, 0xFF, 1);
    if (D_800D154C->camera != NULL) {
        sp18[0] = 1;
        *(s16 *)&sp18[2] = (func_150ADA20() % 7U) + 10;
        sp18[5] = 1 << D_800D154C->camera->unk23D;
        sp18[4] = (func_150ADA20() % 7U) + 2;
        sp18[6] = -1;
        func_151D8868(sp18, 0, 0xFF, 1);
    }
}

void func_15071360(s32 arg0) {
    s8 sp18[7];

    if (func_151044F4() != 0) {
        func_150FF084(D_800D154C, 0xFF, 1);
    } else {
        func_150FED30(D_800D154C, 0xFF, 1);
    }

    if (D_800D154C->camera != NULL) {
        sp18[0] = 1;
        *(s16 *)&sp18[2] = (func_150ADA20() % 5U) + 15;
        sp18[5] = 1 << D_800D154C->camera->unk23D;
        sp18[4] = (func_150ADA20() & 3) + 3;
        sp18[6] = -1;
        func_151D8868(sp18, 0, 0xFF, 1);
    }
}

void func_15071434(s32 arg0) {
    func_150FF840(D_800D154C, 1, 0, 0xFF, 1);
}

void func_15071470(s32 arg0) {
    func_150FF840(D_800D154C, 0, 0, 0xFF, 1);
}

void func_150714AC(s32 arg0) {
    func_150FF840(D_800D154C, 0, 1, 0xFF, 1);
}

void func_150714E8(s32 arg0) {
    func_151D5714(D_800D154C, &D_800A2148, &D_800A2154, D_80088BB0, 1.0f, 0xFF, 1);
}

void func_15071544(s32 arg0) {
    func_151D4668(D_800D154C);
    func_151D469C(D_800D154C, 4, 0x78, 0xFF, 1);
}

void func_1507158C(s32 arg0) {
    func_151D4668(D_800D154C);
    func_151D469C(D_800D154C, 2, 0x78, 0xFF, 1);
}

void func_150715D4(s32 arg0) {
    func_151D4668(D_800D154C);
    func_151D469C(D_800D154C, 3, 0x78, 0xFF, 1);
}

void func_1507161C(s32 arg0) {

}

void func_15071628(s32 arg0) {
    func_151D0058(D_800D154C, (u8)(arg0 - 0x55), 0xFF, 1);
}

void func_15071668(s32 arg0) {
    func_151D0024(D_800D154C);
}

typedef struct {
    f32 x, y, z;
} CompositeEffectPosition;
/* Array helpers and the aggregate descriptor share the same three floats. */
typedef union {
    CompositeEffectPosition vector;
    f32 array[3];
} CompositePositionStorage150B5A3C;
void func_150B60E0(u8 *,f32 *);
void func_150B5C38(CompositePositionStorage150B5A3C *,u8,s32);
/* The transform and preset consume a complete three-float position. */
void func_15071690(s32 arg0) {
    CompositePositionStorage150B5A3C position;
    struct127 *temp_a0;

    temp_a0 = D_800D154C;
    if ((temp_a0->unk1D4 != 0) && ((temp_a0->unk74 & 0xF) != 0xF)) {
        func_150B60E0((u8 *)temp_a0, position.array);
        func_150B5C38(&position, 0xFF, 1);
    }
}

void func_150716EC(s32 arg0) {
    struct17 tmp;
    struct127 *temp_v0;

    temp_v0 = D_800D154C;
    tmp.unk0 = temp_v0->x_position;
    tmp.unk4 = temp_v0->y_position;
    tmp.unk8 = temp_v0->z_position;
    func_151D5404(&tmp, 1502.0f, 3000.0f, 0.00033333332976326346f, 0xC, 0xF, 0xFF, 0);
}

void func_150F0BEC(struct127 *);

void func_15071764(s32 arg0) {
    struct127 *sp34 = func_15083E90(18);
    if (sp34 != NULL) {
        func_150F0BEC(sp34);
        func_150F10D4(sp34);
        func_15161E24(sp34, 1, 2, 300, 70, 255, 130, 0, 255, 1);
    }
}

void func_150717E0(s32 arg0) {
    s32 sp20[2];
    struct127 *temp_v0;

    temp_v0 = func_15083E90(0x12);
    if (temp_v0 != NULL) {
        sp20[0] = (s32)temp_v0;
        ((u8 *)sp20)[4] = temp_v0->unique_id;
        func_15131D4C(sp20, 0x43);
        func_151494E0((s32)sp20, 0x43);
    }
}

void func_15071830(s32 arg0) {
    func_150F9BB0(D_800D154C, 0xFF, 1);
}

void func_15071860(s32 arg0) {
    func_1519072C(D_800D154C);
}

void func_15071888(s32 arg0) {
    func_151D5714(D_800D154C, &D_800A1FB0, &D_800A1FBC, D_80088B90, D_80099F30, 0xFF, 1);
}

void func_150718E4(s32 arg0) {
    ActorEffectPoint15070D24 sp24;
    s32 sp20 = D_80099BB8;
    u8 temp_t1;

    if ((D_800D154C->unk1D4 != NULL) || ((D_800D154C->unk74 & 0xF) == 0xF)) {
        temp_t1 = ((u8 *)&sp20)[func_150ADA20() & 3];
        func_15143134(D_800A5480, sp24.coordinates, (u8 *)D_800D154C->unk1D4 + (temp_t1 << 6));
        sp24.point.unk4 = D_800D154C->unk180 + 20.0f;
        func_151C329C(&sp24.point, 0xFF, 1);
    }
}

void func_15071998(s32 arg0) {
    func_150FA520(D_800D154C, 0, 0xFF, 1);
}

void func_150719CC(s32 arg0) {
    func_150FA520(D_800D154C, 1, 0xFF, 1);
}

void func_15071A00(s32 arg0) {
    func_150FA520(D_800D154C, 2, 0xFF, 1);
}

void func_15071A34(s32 arg0) {
    func_151D09A8(D_800D154C, 0xFF, 1);
}

void func_15071A64(s32 arg0) {
    ActorEffectPoint15070D24 sp4C;
    u32 sp28[9];

    if ((func_150ADA20() & 1) == 0) {
        if ((D_800D154C->unk1D4 != NULL) && ((D_800D154C->unk74 & 0xF) != 0xF) &&
            (D_800CC2D0[0].stunned != 0) && (D_800CC2D0[0].health > 0)) {
            func_1504715C(&sp28, D_800D154C);
            func_15143134(D_80099BBC, sp4C.coordinates, (u8 *)D_800D154C->unk1D4 + 0x3C0);
            func_151DC484(&sp4C.point, &sp28, 0, 0xFF, 1);
        }
    }
}

typedef struct {
    s32 count, countRange;
    struct17 position;
    s16 angle, angleRange, pitch, pitchRange;
    f32 speed, speedRange, vertical, verticalRange;
    s16 lifetime, lifetimeRange;
    f32 scale, scaleRange, spread;
} BurstConfiguration15071B18;

extern f32 D_80099BC8[][3];
extern s32 D_80099BEC[];
extern f32 D_80099C04[];
extern f32 D_80099F34, D_80099F38, D_80099F3C, D_80099F40, D_80099F44;
void func_151DC260(struct17 *, void *, u8, u8, s32);
void func_15152190(BurstConfiguration15071B18 *, s32 *, f32 *, s32, f32, u8, u8, s32);

/* Choose a point on the actor, then roll independently for trails and a model burst. */
void func_15071B18(s32 arg0) {
    ActorEffectPoint15070D24 point;
    u32 context[9];
    BurstConfiguration15071B18 burst;

    if (D_800D154C->unk1D4 != NULL && (D_800D154C->unk74 & 0xF) != 0xF) {
        func_15143134(D_80099BC8[(u32)func_150ADA20() % 3], point.coordinates,
                      (u8 *)D_800D154C->unk1D4 + 0x1C0);
        func_1504715C(&context, D_800D154C);
        if (func_150ADA20() & 1) {
            if (func_150ADA20() & 1) {
                func_151DC260(&point.point, &context, 0, 0xFF, 1);
            } else {
                func_151DC484(&point.point, &context, 0, 0xFF, 1);
            }
        }
        if (func_150ADA20() & 1) {
            f32 speed = 10.0f;

            burst.count = 8;
            burst.countRange = 5;
            burst.position = point.point;
            burst.angle = 0;
            burst.angleRange = 255;
            burst.pitch = -64;
            burst.pitchRange = 60;
            burst.speed = speed;
            burst.speedRange = speed;
            burst.vertical = D_80099F34;
            burst.verticalRange = D_80099F38;
            burst.lifetime = 25;
            burst.lifetimeRange = 20;
            burst.scale = D_80099F3C;
            burst.scaleRange = D_80099F40;
            burst.spread = D_80099F44;
            func_15152190(&burst, D_80099BEC, D_80099C04, 6, 25.0f, 0, 0xFF, 1);
        }
    }
}

void func_15071D08(s32 arg0) {
    func_150F2230(D_800D154C, 0xFF, 1);
}

void func_15071D38(void) {
    void (*func)(s32);

    func = D_80086150[D_800D1580];
    if (func != 0) {
        func(D_800D1580);
    }
}

void func_15071D78(void) {
    struct127 *tmp;
    struct127 *orig;

    tmp = func_150721E8(D_800D154C);
    if (tmp != NULL) {
        orig = D_800D154C;
        D_800D154C = tmp;
        func_15071D38();
        D_800D154C = orig;
    }
}

void func_15071DC8(void) {
    func_15141A7C(D_800D154C, D_800D1580);
}

void func_15071DF4(void) {
    func_15192800(D_800D154C, D_800D1580);
}

void func_15071E20(void) {
    D_800D154C->unk247 = (s8) D_800D1580;
}

void func_15071E3C(void) {
    D_800D154C->unk248 = (s8) D_800D1580;
}

void func_15071E58(void) {
    D_800D1878 = D_800D1580 & 0xFF;
    D_800D154C->unk244 = (D_800D1580 >> 8) & 0xFF;
    func_1505E650(D_800D154C, D_800D154C->unk244, 1.2000000476837158f, 3.0f, D_800D1878, 0.0f, 0);
}

void func_15071ED4(void) {
    func_1505E650(D_800D154C, 0x59, 1.0f, 3.0f, 0.0f, 0.0f, 0);
}

void func_15071F14(void) {
    func_1505E650(D_800D154C, 0x24, 1.0f, 3.0f, 0.0f, 0.0f, 0);
}

void func_15071F54(void) {
    func_1507C8E0(D_800D154C, D_800D1580);
}

void func_15071F80(void) {
    if (D_800C35EA == 1) {
        D_800D154C->unk138++;
    }
}

void func_15071FB0(void) {
    if (D_800D154C->unk28 == 0.0f) {
        D_800D154C->unk10C = (u16)0;
    }
}
/* Retail symbols alias fields of the first actor-table record. */
extern f32 D_800CC2F0;
extern f32 D_800CC2F4;
extern u16 D_800CC346;
extern u8 D_800CC351;
extern f32 D_800CC49C;
extern u8 D_800CC544;
extern struct108 *D_800CC5E8;

/* Copy the selected actor parameters before issuing the record request. */
void func_15071FDC(void) {
    s32 index;
    s32 selected_index;
    struct127 *record;
    struct127 *volatile *actor_slot;
    s32 request_flag = 1;
    u32 request_id = 0x194;

    actor_slot = &D_800D154C;

    if (D_800D1580 == 0) {
        s32 player_id = D_800C3E78 + 1;
        selected_index = -1;
        for (index = 0, record = D_800CC2D0; index < 25; index++, record++) {
            if (record->unk65 == player_id) {
                selected_index = index;
                break;
            }
        }
        if (selected_index + 1 != D_800CC544) return;
        D_800CC346 = (*actor_slot)->unk76 + 0x8000;
        D_800CC49C = D_80099F48;
        goto copy_parameters;
    }
    {
        s32 actor_counter = 0x32;
        struct127 *actor = *actor_slot;
        if (actor->unk2E8 >= 0x71) {
            actor->unk2E0 = 0.0f;
            request_id = 0x2E5;
            actor = *actor_slot;
        } else {
            D_800CC346 = actor->unk76;
            actor = *actor_slot;
            request_id = 0x32;
            request_flag = 0;
            if (actor->unk251 != 0) {
                D_800CC49C = D_800CC2E8[0] + 800.0f;
                actor = *actor_slot;
            }
        }
        actor->unk2E4 = actor_counter;
    }
copy_parameters:
    D_800CC2F0 = (*actor_slot)->unk2D8;
    D_800CC2F4 = (*actor_slot)->unk2DC;
    D_800CC30C[0] = (*actor_slot)->unk2E0;
    D_800CC351 = 1;
    func_1505E650(&D_800CC2D0[0], (u16)request_id, 1.0f, 2.0f, 6.0f, 0.0f, 0);
    D_800CC5EC->unk31 = request_flag;
    if (D_800CC5E8 != 0) {
        D_800CC5E8->unk5F0 |= 0x400;
    }
}
// IDO stages the packed-byte arguments through two redundant register
// moves. Guarded word normalization removes those moves and preserves retail's
// equivalent direct masks and call schedule.
void func_150721A4(void) {
    func_1506160C(D_800D154C, (D_800D1580 >> 0x10) & 0xFF, D_800D1580 & 0xFF, (D_800D1580 >> 8) & 0xFF, 0);
}

struct127 *func_150721E8(struct127 *arg0) {
    return func_15072208(arg0, 0);
}
/* Return the zero-based ordinal match for the owner's one-based actor link.
 * Slot 25 is the pool sentinel; only slots 0 through 24 are searched. */
struct127 *func_15072208(struct127 *owner, s32 ordinal) {
    s32 ownerIndex;
    s32 matchIndex;
    s32 slot;

    ownerIndex = owner - D_800CC2D0 + 1;
    matchIndex = 0;
    for (slot = 0; slot < 25; slot++) {
        if (D_800CC2D0[slot].unk65 == ownerIndex) {
            if (matchIndex == ordinal) {
                return &D_800CC2D0[slot];
            }
            matchIndex++;
        }
    }
    return NULL;
}
void func_150722F0(void) {
    struct127 *temp_v0 = func_150721E8(D_800D154C);
    if (temp_v0 != 0) {
        s32 tmp0 = D_800D1580 >> 8;
        u16 tmp1 = D_800D1580;
        func_1506160C(temp_v0, 2, tmp0, tmp1, 0);
    }
}

void func_1507233C(void) {
    D_800D154C->unk94 = (s32) ~(D_800D1580 | 1);
}

void func_15072360(void) {
    D_800D154C->unk94 &= ~D_800D1580;
}

void func_15072388(void) {
    D_800D154C->unk94 |= D_800D1580;
}

void func_150723AC(void) {
    struct127 *temp_v0 = func_15083E90(D_800D1583);
    if (temp_v0 != NULL) {
        func_15060F28(temp_v0, 0);
    }
}

void func_150723E0(void) {
    struct127 *temp_v0 = func_15083E90(D_800D1583);
    if ((temp_v0 != 0) && (temp_v0->unk65 != 0)) {
        func_15060F28(temp_v0, 0);
    }
}
extern u8 *D_800D210C;
struct127 *func_1505EEF4(s32 key);
void func_1505F188(struct127 *actor);
s32 func_15082A44(u8 *record, s32 index, s32 variant, s32 context, s32 requestedSlot);

/* Animation command 122. Replace the keyed actor unless bit 23 suppresses cleanup. */
void func_15072420(void) {
    struct127 *carried;
    s32 command;
    s32 parameter;
    s32 slot;
    s32 key;
    s32 passive;

    parameter = (D_800D1580 >> 8) & 0x7F;
    passive = (D_800D1580 >> 15) & 1;
    command = (D_800D1580 >> 16) & 0xFF;
    key = func_15083E0C(D_800D1580);
    if (key == -1) {
        return;
    }
    D_800D210C[key] = 0;
    if (!(command & 0x80)) {
        carried = func_1505EEF4(key);
        if (carried != NULL) {
            func_15060F28(carried, 0);
            func_1505F188(carried);
        }
    }
    ((u8 *)D_800D20FC)[key * 0x30 + 2] = 0;
    slot = func_15082A44(key * 0x30 + (u8 *)D_800D20FC, key, 0, 0, 0);
    if (slot != 0) {
        carried = &D_800CC2D0[slot - 1];
        if (carried != NULL) {
            carried->unk65 = (D_800D154C - D_800CC2D0) + 1;
            carried->unk5C = parameter;
            carried->unk101 = passive ? 0 : 4;
            carried->unk232 = command & 0x7F;
            carried->unk124 = D_800C3E78 + 1;
            carried->x_position = D_800D154C->x_position;
            carried->y_position = D_800D154C->y_position;
            carried->z_position = D_800D154C->z_position;
            if (D_800BE616 && D_800D154C->id == 0x53) {
                D_800D154C->unk222 = carried - D_800CC2D0;
            }
            if (D_800BE9F0 == 0x3F && carried->id == 0x16) {
                carried->unk94 |= 2;
            }
        }
    }
}

/* Initialize the carried actor from the packed command, then notify its owner. */
void func_1507266C(void) {
    s32 parameter;
    s32 command;
    struct127 *carried;

    if (D_800BE616 || D_800D154C->unk222) {
        carried = &D_800CC2D0[D_800D154C->unk222];
        parameter = D_800D1580 >> 16;
        command = D_800D1580;
        carried->unk65 = D_800C3E78 + 1;
        carried->unk5C = parameter;
        carried->unk101 = 4;
        carried->stunned = 0;
        carried->immune = 255;
        carried->unk218 = 0;
        carried->unkE4 = 0;
        carried->unkE6 = 0;
        carried->unk232 = command;
        carried->unkEC = 1.0f;
        carried->unkF0 = 1.0f;
        carried->unkDC = 1.0f;
        carried->unkE0 = 1.0f;
        func_151B5BA0(&D_800CC2D0[D_800C3E78],carried);
    }
}
void func_15072740(void) {
    s32 temp_v0;
    struct127 *temp_v1;

    temp_v0 = D_800D1580 >> 16;
    temp_v1 = &D_800CC2D0[D_800D154C->unk222];
    temp_v1->unk65 = D_800C3E78 + 1;
    temp_v1->unk5C = temp_v0;
    temp_v1->unk101 = 4;
}

void func_150727AC(void) {
    D_800D154C->animation_speed = D_800D1580 * D_80099F4C;
    D_800D154C->unk2D0->unk10 = D_800D154C->animation_speed;
}
/* Animation command 100. Retail visits slots 0 through 24 only. */
void func_150727F0(void) {
    s32 i;

    for (i = 0; i < 25; i++) {
        if (D_800CC2D0[i].interaction_state && D_800C3E78 + 1 == D_800CC2D0[i].unk65) {
            D_800CC2D0[i].unk218 = NULL;
            D_800CC2D0[i].unk232 = D_800D1580;
        }
    }
}

void func_15072918(void) {
    func_15060F28(D_800D154C, 0);
}

void func_15072940(void) {
    func_15060F28(D_800D154C, 1);
}

void func_15072968(void) {
    func_1505E650(D_800D154C, 44, 1.5f, 12.0f, 0.0f, 0.0f, 0);
    D_800D154C->disable_run = 25;
}

void func_150729B4(void) {
    D_800D154C->unk2E4 = D_800D1580;
}

void func_150729D0(void) {
    D_800D154C->unk31C->unk8 = (u16)1;
    func_1507EB4C(D_800D154C, 21);
    func_1506B82C();
}

void func_15072A14(void) {
    D_800D154C->unk31C->unk66 = (u16)0;
    func_1507F640();
}

void func_15072A40(void) {
    D_800D154C->unk31C->unk19B = (u8)0;
    D_800D154C->unk31C->unk78 = (u8)0;
    func_1507F640();
}

void func_15072A7C(void) {
    if (D_800D154C->unk31C != 0) {
        D_800D154C->unk31C->unk1A9++;
        if ((func_150ADA20() & 7) < (u32) D_800D154C->unk31C->unk1A9) {
            func_1505E650(D_800D154C, 394, 1.0f, 4.0f, 0.0f, 0.0f, 0);
        }
    }
}

void func_15072AF8(void) {
    func_1505E650(D_800D154C, D_800D154C->unk84.uh + 1, 1.0f, 6.0f, 0.0f, 0.0f, 0);
}
/* Animation completion callback, D_8008630C[42]. */
void func_15072B44(void) {
    s32 current = D_800D154C->unk84.uh;
    s32 next = -1;

    switch (current) {
    case 0x26F:
    case 0x270:
    case 0x271:
    case 0x272:
    case 0x273:
        next = current + 1;
        break;
    case 0x274:
        next = 0x26F;
        break;
    case 0x1D6:
        next = 0x1D7;
        break;
    case 0x1D7:
        next = 0x1D8;
        break;
    case 0x175:
        next = 0x177;
        break;
    case 0x176:
        next = 0x177;
        break;
    case 0x35:
        next = 0x3A;
        break;
    case 0x3F:
        next = 0x3A;
        break;
    case 0x1CD:
        next = 0x1CE;
        break;
    case 0x1CF:
        next = 0x1CE;
        break;
    case 0xFD:
        next = 0xFE;
        break;
    case 0x10A:
        next = 0x10A;
        break;
    case 0x12C:
        next = 0x12D;
        break;
    case 0x142:
        next = 0x12D;
        break;
    case 0x138:
        next = 0x3E;
        break;
    case 0x10C:
        if (D_800D154C->unk31C->pad196[1]) {
            next = 0x10A;
        } else {
            func_1507F640();
        }
        break;
    case 0x156:
        if (D_800D154C->unk31C->pad196[1]) {
            next = 0x157;
        } else {
            func_1507F640();
        }
        break;
    case 0x167:
        if (D_800D154C->unk31C->pad196[1]) {
            next = 0x165;
        } else {
            func_1507F640();
        }
        break;
    default:
        if (current == 0xBE ||
            (current == 0xC1 && !(D_800D154C->unk31C->unk38 & 0x2000))) {
            next = 0xBF;
        }
        break;
    }
    if (next != -1) {
        func_1505E650(D_800D154C, next, 1.0f, 4.0f, 0.0f, 0.0f, 0);
    }
}
void func_15072DA0(void) {
    D_800D154C->unk2F8 &= 0xFFF8;
    D_800D154C->unk2F8 |= D_800D1580;
}

void func_15072DD8(void) {
    func_15083568(D_800D154C, D_800D1580, 1.0f, 0);

    if ((D_800D154C->unk31C != 0) && (D_800D154C->unk31C->unk11A == 1)) {
        D_800D154C->unk31C->unk11A = (u8)2U;
    }
}

void func_15072E38(void) {
    func_150836CC(D_800D154C, D_800D1580);

    if (D_800D154C->unk31C != 0) {
        D_800D154C->unk31C->unk11A = (u8)0;
    }
}

void func_15072E7C(void) {
    D_800D154C->unk10C = (s16) D_800D1580;
}

void func_15072E98(void) {
    D_800D154C->unk2D0->unk10 *= D_800D1874;
}

void func_15072EC0(void) {
    struct197 *tmp;

    tmp = D_800D154C->unk2D0;
    if (tmp->unk10 < D_800D1874) {
        D_800D154C->unk10C = 0;
    }
}

void func_15072EF4(void) {
    D_800D154C->stunned = (s8) D_800D1580;
}
extern f32 D_8009A094;
s32 func_150E1570(struct127 *, f32, f32, f32, f32, f32, f32, s32, s32);
/* Advance the timer and submit a projected position. The independently
 * addressed no-op callback at 0x1507304C follows the return in retail. */
s32 func_15072F10(void) {
    f32 x, z, y;
    s32 pitch;
    struct127 *actor;
    u8 *state;
    actor = D_800D154C;
    pitch = (s16)(actor->unk1D1 * 200);
    state = (u8 *)actor->unk31C;
    *(s16 *)(state + 0x24) = *(s16 *)(state + 0x24) - 1;
    actor = D_800D154C;
    state = (u8 *)actor->unk31C;
    func_1505A184((u16)(actor->unk7A - *(s16 *)(state + 0x12)), 2000.0f,
                  (f32)pitch * 0.0054931640625f, &x, &z, &y);
    actor = D_800D154C;
    x = x * D_8009A094 + actor->x_position;
    z = z * D_8009A094 + actor->z_position;
    y = y * D_8009A094 + actor->y_position;
    return func_150E1570(actor, actor->x_position, actor->y_position + (f32)actor->unkD6,
                         actor->z_position, x, y, z, D_800C3E78, 18);
}

void func_15073054(void) {
    D_800D154C->unk22E = (s16) D_800D1580;
}

void func_15073070(void) {

}

void func_15073078(void) {
    func_1512D748(0, D_800D1580, 1);
}

void func_150730A4(void) {
    D_800D154C->unk1FF = (u8)3;
    D_800D154C->unk200 = (s8) D_800D1580;
}

void func_150730D0(void) {
    struct127 *temp_v0;

    if (D_800D1580 == 1) {
        temp_v0 = D_800D154C;
        temp_v0->unk2F8 |= 0x100;
    } else {
        temp_v0 = D_800D154C;
        temp_v0->unk2F8 &= 0xFEFF;
      }
}
extern f32 D_8009A098;

/* Spawn an effect at a transformed attachment point or at the parent origin. */
struct127 *func_15073118(struct127 *actor, s32 bone, s32 type, f32 x, f32 y, f32 z,
                         f32 angle, f32 speed, f32 rise, f32 gravity, s32 timer) {
    struct127 *effect;
    f32 converted[4][4];
    f32 *matrix;
    f32 px, py, pz;
    s32 i;

    effect = (struct127 *)func_1505ED34();
    effect->gravity = gravity;
    effect->y_velocity = rise;
    effect->xz_velocity = speed;
    effect->unk83 = timer;

    if (actor->unk1D4 && bone != -1) {
        matrix = (f32 *)((Mtx *)actor->unk1D4 + bone);
        if (D_800C3E90) {
            guMtxL2F(converted, (Mtx *)matrix);
            matrix = &converted[0][0];
        }
        func_150A7960(matrix, x, y, z, &px, &py, &pz);
    } else {
        px = actor->x_position;
        py = actor->y_position;
        pz = actor->z_position;
    }
    effect->x_position = px;
    effect->y_position = py;
    effect->z_position = pz;
    effect->unk76 = effect->unk7A = (u32)(actor->unk7A + angle * D_8009A098);
    effect->interaction_state = 33;
    effect->immune = 255U;
    effect->unkF8 = 2;
    if (type != 66) effect->unkF8 = 0x100E;
    ((u8 *)effect)[0x66] = ((u8 *)actor)[0x66] & 12;
    effect->unkE4 = 10;
    effect->unkE6 = 10;
    effect->unkEC = 1.0f;
    effect->unkF0 = 1.0f;
    effect->unkDC = 1.0f;
    effect->unkE0 = 1.0f;
    effect->xz_scale = 0.5f;
    effect->y_scale = 0.5f;
    if (type == 31) *(f32 *)&effect->padC8 = 10.0f;
    effect->unk278 = type;
    effect->unk5 = 5;
    effect->unique_id = 255U - (effect - D_800CC2D0);
    func_15083568(effect, type, 1.0f, 0);

    /* The player index is inclusive. Retail tests only the last allocation. */
    for (i = 0; i <= D_80082FA0; i++) {
        *(u8 **)((u8 *)effect + 0x304 + i * 4) = func_1515D480(1);
    }
    if (*(u8 **)((u8 *)effect + 0x300 + i * 4)) effect->unk301[0] = 1;
    *(u8 **)((u8 *)effect + 0x314) = func_1515D440();
    func_1514EC1C((s32)func_15158BD0((u8 *)effect, 1, 0), (s32)effect, 19);
    return effect;
}
extern f32 D_8009A09C, D_8009A0A0, D_8009A0A4, D_8009A0A8, D_8009A0AC;
extern f32 D_8009A0B0, D_8009A0B4, D_8009A0B8, D_8009A0BC;
extern f32 D_8009A0C0, D_8009A0C4, D_8009A0C8, D_8009A0CC, D_8009A0D0, D_8009A0D4;
s32 func_15037698(s32, s32, s32, f32, f32, f32, f32 *, f32, s32, s32);

#define EFFECT_SPREAD() ((s32)((u32)func_150ADA20() % 40) - 20)
/* Animation command at 0x80086604. Consume the random draws in retail order. */
void func_1507342C(void) {
    struct127 *effect;
    s32 yaw;
    f32 rise, speed;
    f32 output[8];
    struct108 *camera;
    s32 directed;
    f32 dx, dy, dz;
    f32 distance, heading, angle, spread;

    if (D_800D1580 == 0) {
        directed = 0;
        camera = D_800D154C->camera;
        if (func_15037698(D_800D154C - D_800CC2D0, 23, 23, camera->unk2F8, camera->unk2FC,
                          camera->unk300, output, 30.0f, 0, 0) && (u32)func_150ADA20() % 1000 < 200) {
            directed = 1;
        }
        effect = func_15073118(D_800D154C, 23, 31, 0.0f, 0.0f, 16.0f, 0.0f,
                               D_8009A09C, D_8009A0A0, D_8009A0A4, 100);
        effect->unkF8 |= 0x1000000;
        if (directed) {
            /* Aim at the camera with constant vertical velocity and a signed turn. */
            dx = camera->unk2F8 - effect->x_position;
            dy = camera->unk2FC - effect->y_position;
            dz = camera->unk300 - effect->z_position;
            heading = func_150484A0(dx, dz) * D_8009A0A8;
            angle = heading;
            if (heading > 180.0f) angle = heading - 360.0f;
            distance = sqrtf(dx * dx + dz * dz);
            rise = effect->xz_velocity * dy / distance;
            effect->gravity = 0.0f;
            effect->unk2E4 = 1;
            effect->y_velocity = rise;
            yaw = (s16)(s32)(angle * D_8009A0AC) - 0x4000;
            effect->unk76 = effect->unk7A = yaw;
            return;
        }
        effect->unk2E4 = 0;
        /* Keep the separate exit block so IDO schedules the flag clear in the likely slot. */
        goto finishAim;
finishAim:
        return;
    } else if (D_800D1580 == 1) {
        /* Randomize rise, speed and angle independently. */
        spread = D_800D154C->unk2E4 * D_8009A0B0;
        rise = EFFECT_SPREAD() * spread;
        rise = D_8009A0B4 + rise;
        speed = EFFECT_SPREAD() * spread;
        speed = D_8009A0B8 + speed;
        angle = EFFECT_SPREAD() * spread;
        func_15073118(D_800D154C, 14, 66, 0.0f, 0.0f, 16.0f, angle, speed, rise, D_8009A0BC, 100);
    } else if (D_800D1580 == 2) {
        effect = func_15073118(D_800D154C, 9, 53, 0.0f, D_8009A0C0, 0.0f, 180.0f,
                               D_8009A0C4, D_8009A0C8, 3.5f, 100);
        effect->unkB8 = 180.0f;
        effect->unkF8 |= 0x1000000;
    } else if (D_800D1580 == 3) {
        rise = EFFECT_SPREAD() * 10.0f;
        rise = D_8009A0CC + rise;
        speed = EFFECT_SPREAD() * 10.0f;
        speed = D_8009A0D0 + speed;
        angle = EFFECT_SPREAD() * 10.0f;
        func_15073118(D_800D154C, 14, 136, 0.0f, 0.0f, 16.0f, angle, speed, rise, D_8009A0D4, 100);
    }
}
#undef EFFECT_SPREAD
void func_150738E8(void) {
    u8 temp_v0 = (u8)(D_800D154C->unk13C - 100);

    if (D_800D154C->unk13C != 0) {
        D_800D154C->unk13C = 0U;
        D_800CC2D0[temp_v0].unkF8 = 0x8200;
        D_800CC2D0[temp_v0].unk13D = 0;
        D_800CC2D0[temp_v0].unk76 = D_800D154C->unk7A;
        D_800CC2D0[temp_v0].unk65 = 0;
        D_800CC2D0[temp_v0].unk232 = 6;
        D_800CC2D0[temp_v0].unk218 = 0;
        D_800CC2D0[temp_v0].stunned = 0;
        D_800CC2D0[temp_v0].unk7A = 0xE000;
        func_1505E650(D_800D154C, 0x97, 1.0f, 5.0f, 0.0f, 0.0f, 0);
    }
}

void func_150739A4(void) {
    D_800D154C->unk64 = (s8) D_800D1580;
}

void func_150739C0(void) {
    D_800D154C->unk64 -= D_800BE9A0;

    if (D_800D154C->unk64 >= 0) {
        D_800D1880 = 0;
        D_800D154C->unk138--;
        D_800D1878 = D_800D1580;
    }
}

void func_15073A28(void) {
    D_800D154C->unk44 = (f32) D_800D1580;
}
extern f32 D_8009A0D8;
s32 func_1505D024(struct127 *, s32, u16, s32);

/* Used by the Training Gargoyle at animation frame 106. */
/* Animation command 0x88 releases the carried object and sets its heading. */
void func_15073A50(void) {
    s32 releaseCommand;
    u8 slot = D_800D154C->unk124;
    struct127 *item = &D_800CC2D0[slot];

    if (item->unk65 != 0) {
        u32 payload = D_800D1580;
        D_800D154C->unk13C = 0;
        item->immune = 0;
        releaseCommand = D_800D1580 & 0x00FF00FF;
        func_1505D024(item, releaseCommand, 0, D_800C3E78);
        item->unk1CC = D_8009A0D8;
        if (payload & 0x40000000) {
            item->unk1CC = D_800D154C->y_position;
        }
        item->immune = 20;
        item->unk76 = D_800D154C->unk7A + payload;
    }
}

typedef struct {
    u8 pad[0xA8];
    f32 value;
    u8 mode;
    u8 flags;
} GameAttachedPackedState;
/* Decode the packed word into the currently attached object. */
void func_15073B38(void) {
    f32 value;
    f32 mode;
    value = (f32)(D_800D1580 & 0xFFFF);
    ((GameAttachedPackedState *)D_800D154C->unk31C)->value = value;
    mode = (f32)((D_800D1580 >> 16) & 0xFF);
    ((GameAttachedPackedState *)D_800D154C->unk31C)->mode = (u8)mode;
    ((GameAttachedPackedState *)D_800D154C->unk31C)->flags = (u16)(D_800D1580 >> 24);
}
void func_15073C28(void) {
    func_1507F640();
}

void func_15073C48(void) {

}

void func_15073C50(void) {
    D_800D154C->unk224 = (s32)(D_800CC2D0[D_800D154C->unk222].y_position + (f32)D_800D1580);
}

void func_15073CB8(void) {
    struct127 *tmp = func_1505F0AC(0x53);
    if ((tmp != 0) && ((u16)tmp->unk244 == 0x1F)) {
        tmp->unk21C = (u16)0;
    }
}

void func_15073CF4(void) {
    func_15062B1C(D_800D154C, (f32) D_800D1580);
}


void func_15073D34(void) {
    func_15062B50(D_800D154C, (f32) D_800D1580);
}

void func_15073D74(void) {
    struct127 *temp_v0;

    temp_v0 = func_15083E90(D_800D1583);
    if (temp_v0 != 0) {
        temp_v0->unk65 = (u8)0;
    }
}

void func_15073DA4(void) {
    s32 tmp;

    if (D_800D1580 != 0) {
        tmp = 18;
    } else {
        tmp = 2;
    }
    func_1506C460(D_800D154C->unk40, 150.0f, 0, 0, 100, tmp, 60.0f, 0.5f, 0, 0, 1);
}

void func_15073E2C(void) {
    func_1506C460(D_800D154C->unk40, 80.0f, 0, 0, 100, 11, 40.0f, 0.5f, 0, 14, 1);
}

void func_15073EA4(void) {
    func_1506C460(D_800D154C->unk40, 60.0f, 0, 0, 100, 12, 40.0f, 0.5f, 0, 14, 1);
}

void func_15073F1C(void) {
    struct126 *temp_v0 = func_1503195C(D_800D154C, 0x3C, 0);
    if (temp_v0 != NULL) {
        temp_v0->unk38 = 0x960;
    }
}

void func_15073F54(void) {
}

void func_15073F5C(void) {
    D_800D154C->unk2CB = (s8) D_800D1580;
}

void func_15073F78(void) {
    D_800D154C->unk10B &= ~D_800D1580;
}

extern f32 D_8009A0DC, D_8009A0E0, D_8009A0E4;
extern f32 D_800CC2E4, D_800CC2EC;
void func_151A3390(u8 *, u8);
void func_150F16DC(struct127 *, u8, u8, u8, s32);
s32 func_15033BDC(u8 *, s32 *, s32 *, s32 *, s32 *, s32 *, u16 *);
void func_100100E0(s32, s32, s32, s32, s32, s32);

/* Animation event 155 releases the projectile from the selected joint, or
 * above the owner when no compatible joint is available. */
void func_15073FA0(void) {
    s32 mode;
    s32 index;
    s32 fallback;
    s32 command;
    f32 speed;
    s32 slot;
    s32 joint;
    struct127 *shot;
    struct126 *sound;
    f32 x, z, y;
    f32 dx, dz, dy;
    s32 spread;
    s16 angle;
    struct127 *owner;
    f32 distance;
    s32 firstDraw;

    command = D_800D1580 & 0xFFFF;
    slot = func_15083E0C(command);
    if (slot == -1) return;
    mode = 1;
    D_800D210C[slot] = 0;
    index = func_15082A44(slot * 48 + (u8 *)D_800D20FC, slot, 0, 0, 0);
    if (!index) return;
    index--;
    shot = &D_800CC2D0[index];
    shot->unk124 = D_800C3E78 + 1;
    shot->unique_id = D_800C3E78 + 150;
    speed = 40.0f;
    owner = D_800D154C;
    fallback = 1;
    if (owner->unk1D4) {
        fallback = 0;
        switch (owner->id) {
        case 0x75:
        case 0x80:
            joint = 4;
            break;
        case 0x5A:
            joint = 19;
            break;
        case 0x7B:
            if (command == 16) joint = (D_800D1580 >> 16) & 255;
            else fallback = 1;
            break;
        default:
            fallback = 1;
            break;
        }
        if (!fallback) {
            func_15143134(NULL, &shot->x_position, (u8 *)owner->unk1D4 + joint * 64);
            owner = D_800D154C;
        }
    }
    if (fallback) {
        shot->x_position = owner->x_position;
        shot->y_position = owner->y_position + 100.0f;
        shot->z_position = owner->z_position;
    }

    if (D_800BE616) {
        /* Transfer the remaining fuse before clearing the thrower's state. */
        shot->unk2E4 = *(u16 *)owner->unk31C->pad19C;
        mode = 5;
        owner->unk31C->unk19B = 0;
        D_800D154C->unk31C->unk78 = 0;
        /* The spawn slot is dead. Bit 16 suppresses horizontal launch speed. */
        slot = (D_800D1580 >> 16) & 1;
        shot->gravity = 4;
        owner = D_800D154C;
        speed = (240 - *(u16 *)owner->unk31C->pad19C) * 60.0f / 240.0f;
        speed += 40.0f;
        if (slot) speed = 0.0f;
        if (owner->unk31C->unk198) {
            func_1505A184((s16)(s32)((45.0f - *(f32 *)&owner->unk31C->pad129[0x47]) * D_8009A0DC),
                          speed * 4.0f, 0.0f, &x, &z, &y);
            shot->y_velocity = -z;
            owner = D_800D154C;
        } else {
            shot->y_velocity = 50.0f;
        }
        if (owner->id == 0x75) sound = func_1503195C(owner, 100, 0);
        else sound = func_1503195C(owner, 44, 0);
        if (sound) {
            shot->unk8E = *(s32 *)sound->pad3C;
            func_100100E0((s32)func_15033BDC, (s32)sound, (s32)D_800D154C,
                          (s32)func_1000EE70, (s32)shot, shot->unique_id);
        }
        owner = D_800D154C;
    }

    angle = owner->unk7A;
    if (owner->unk31C) angle -= owner->unk31C->unk12;
    shot->unk7A = angle;
    shot->unk76 = angle;
    shot->xz_velocity = speed;
    shot->unk1CC = shot->y_position;
    if (owner->id == 0x4A) {
        mode = 5;
        shot->xz_velocity = 0.0f;
        func_151A3390((u8 *)shot, 255);
        ((s16 *)D_800D2104[shot->unk13F])[4] = (s32)D_800CC2E4;
        ((s16 *)D_800D2104[shot->unk13F])[6] = (s32)D_800CC2EC;
    } else if (owner->id == 0x7B) {
        if (command == 16) {
            mode = 7;
            ((s16 *)D_800D2104[shot->unk13F])[4] = (s32)D_800CC2E4;
            ((s16 *)D_800D2104[shot->unk13F])[5] = 980;
            ((s16 *)D_800D2104[shot->unk13F])[6] = (s32)D_800CC2EC;
            shot->unique_id = 255 - index;
            func_1506AC8C(shot, 12, NULL);
            /* Keep the two random draws in retail order. */
            firstDraw = func_150ADA20();
            slot = func_150ADA20();
            func_150F16DC(D_800D154C, firstDraw & 1, slot & 3, 255, 1);
        } else if (command == 10) {
            mode = 14;
            shot->y_position = owner->y_position;
        } else {
            mode = 4;
            shot->unique_id = 18;
            shot->y_position = 1040.0f;
            shot->xz_velocity = 0.0f;
        }
    } else if (owner->id == 0x9A) {
        spread = (func_150ADA20() & 0xFFF) - 2048;
        distance = (s16)((u32)func_150ADA20() % 800);
        mode = 7;
        func_1505A184(D_800D154C->unk76 + spread, 30.0f - distance * D_8009A0E0,
                      0.0f, &dx, &dz, &dy);
        shot->x_position -= dx;
        shot->z_position -= dz;
        owner = D_800D154C;
        shot->xz_velocity = owner->xz_velocity * D_8009A0E4 + 6.0f;
        shot->y_velocity = owner->y_velocity;
        shot->immune = 255;
        shot->y_position = owner->y_position - 40.0f;
        shot->unk222 = owner->unk222;
    }
    shot->health |= 0x80;
    shot->unk232 = mode;
}

void func_15074644(void) {
    D_800D154C->unk31C->unk11A = (s8) D_800D1580;
}

void func_15074664(void) {
    struct126 *attached;

    attached = D_800D154C->unk31C;
    if (attached != NULL) {
        if (D_800D1580 == 1) {
            func_10011FDC(5);
            attached = D_800D154C->unk31C;
        } else if ((u8)attached->unk94 == 1) {
            func_10011FDC(0);
            attached = D_800D154C->unk31C;
        }
        attached->unk94 = D_800D1580;
    }
}
/* Apply the command amount to the selected actor and submit its resulting effect. */
void func_150746F0(void) {
    struct127 *actor;

    actor = NULL;
    if (D_800BE616 != 0) {
        actor = D_800D154C;
    } else if (D_800D154C->unk13C != 0) {
        actor = D_800CC2D0;
    }
    if (actor != NULL) {
        if (actor->health <= D_800D1580) {
            actor->health = 0;
            D_800D154C->health = 0;
            if (actor->interaction_state == 1) {
                actor->immune = 0xFF;
                func_1507CD64(actor, 6);
            }
        } else {
            actor->health -= (u32)D_800D1580;
            /* Effect state exposes an enable byte at offset 0x197. */
            if ((actor->unk31C != NULL) && (actor->camera != NULL) && (((u8 *)actor->unk31C)[0x197] != 0)) {
                func_1517F488(0xFF, 0, 0, 0xB4, 0x14, actor->camera->unk23D);
            }
        }
    }
}
void func_150747E4(void) {
    struct127 *temp_a0;
    s32 index;
    s32 value;

    index = D_800D154C->unk65;
    if (index != 0) {
        index--;
        value = D_800D1580;
        temp_a0 = &D_800CC2D0[index];
        temp_a0->unk218 = NULL;
        temp_a0->unk232 = value;
    }
}

void func_15074840(void) {
    if (D_800D154C->unk31C != 0) {
        D_800D154C->unk31C->unk1AA += D_800D1580;
    }
}

void func_15074870(void) {
    D_800D154C->unk24F = (s8) D_800D1580;
}

void func_1507488C(void) {
    u8 temp_v0;
    s32 temp_v1;
    u8 temp_a0;
    u8 temp_a1;
    struct127 *temp_a2;

    temp_v1 = D_800D1580;
    temp_a2 = D_800D154C;
    temp_v0 = temp_v1 >> 16;
    temp_a0 = temp_v1 >> 8;
    temp_a1 = temp_v1;
    temp_a1 &= 1;

    if ((((s32 *)&temp_a2->unk2E4)[temp_v0] & temp_a0) != 0) {
        temp_a1 ^= 1;
    }

    if (temp_a1 != 0) {
        temp_a2->unk138 += temp_v1 >> 24;
    }
}

void func_150748F4(void) {
    D_800CC3D7 = (s8) D_800D1580;
}

void func_1507490C(void) {
    struct127 *tmp;
    u8 temp_v0 = (u8)(D_800D154C->unk13C - 100);

    if (D_800D154C->unk13C != 0) {
        tmp = &D_800CC2D0[temp_v0 & 0xFF];
        if (D_800CC2D0[temp_v0].unk13D >= 0x64) {
            D_800CC2D0[temp_v0].unk232 = D_800D1580;
            D_800CC2D0[temp_v0].unk218 = 0;
            D_800CC2D0[temp_v0].stunned = 0;
        }
    }
}
/* Set nearby actors' chase timers using the scaled distance threshold. */
void func_15074980(void) {
    s32 i;
    f32 threshold;
    struct126 *sub;

    threshold = (f32) (D_800D1580 * 8);
    if (D_8008FD8C > 0) {
        i = 0;
        do {
            if (func_1505A72C(D_800D154C, &D_800CC2D0[i]) < threshold) {
                sub = D_800CC2D0[i].unk31C;
                if (sub != 0) {
                    sub->chasing = 0x14;
                }
            }
            i++;
        } while (i < D_8008FD8C);
    }
}
void func_15074A44(void) {
    if (D_800D154C->unk31C != 0) {
        D_800D154C->unk31C->unk26 = (s8) D_800D1580;
    }
}

void func_15074A6C(void) {
    if (D_800D154C->unk13C == 0) {
        D_800D154C->unk138++;
    }
}

void func_15074A94(void) {
    f32 phi_f2;
    f32 temp_f0;

    temp_f0 = func_1505A72C(&D_800CC2D0, D_800D154C);

    if (D_800D154C->unk148 < D_8009A0E8) {
        D_800D154C->unk148 = D_800D154C->unk154;
    }

    if (temp_f0 < 200.0f) {
        phi_f2 = D_8009A0EC;
    } else if (D_8009A0F0 < temp_f0) {
        phi_f2 = D_800D154C->unk148;
    } else {
        f32 temp_f4 = temp_f0 - 200.0f;
        f32 temp_f18 = D_8009A0F4;
        phi_f2 = D_800D154C->unk148;
        phi_f2 = ((temp_f4 / D_8009A0F8) *
                  (phi_f2 - temp_f18)) + temp_f18;
    }
    D_800D154C->unk154 = D_800D154C->unk158 = phi_f2;
    D_800D154C->unk15C = D_8009A0FC;
}

void func_15074B7C(void) {
    D_800D1880 = 0;
    D_800D1878 = D_800D1580;

    if (D_800D1580 == 0) {
        D_800D1878 = D_8009A100;
        D_800D154C->unk1FC |= 4;
        D_800D154C->unk138 = 0;
    }
}

void func_15074BD8(s32 arg0, s32 arg1, s32 arg2) {
}

void func_15074BEC(s32 arg0, s32 arg1, s32 arg2) {
}

void func_15074C00(s32 arg0, struct127 *arg1, s32 arg2) {
    struct199 tmp; // is this actually 2 structs?

    if (((u8)arg1->unk239 & 0x7F) == 5) {
        func_1504715C(&tmp, arg1);
        tmp.unk24 = D_800CC2C0;
        tmp.unk28 = D_800CC2C4;
        tmp.unk2C = D_800CC2C8;
        func_150C04C0(&tmp.unk24, &tmp, 0x16, 1, 0xFF, 0);
    }
}
extern f32 D_8009A104;
void func_151942E8(s32, s32, s32);
u8 *func_150335C8(u8 *, u8 *, s32, s32, s32, s32);
void func_15166118(s32, s32, s32, s32, s32, s32, s32, s32, u8, s32);

/* Select the hit attachment and emit the type-25 directional effect. */
void func_15074C80(struct127 *actor, struct127 *other, u8 *context) {
    if ((u16)actor->unk278 == 0x11) {
        func_151942E8((s32)actor, (s32)other, (s32)context);
    }
    if ((u16)actor->unk278 == 2 || (u16)actor->unk278 == 0x12 ||
        (u16)actor->unk278 == 3 || (u16)actor->unk278 == 6) {
        if (!other->health) {
            s32 kind;

            if ((u16)actor->unk278 == 2) {
                kind = 0x2A;
            } else if ((u16)actor->unk278 == 0x12) {
                kind = 0x2F;
            } else if ((u16)actor->unk278 == 3) {
                kind = 0x39;
            } else {
                kind = 0x51;
            }
            func_150335C8((u8 *)actor, (u8 *)other, kind, 12, 1, 0);
        }
        actor->health = 0;
    }
    if (other->interaction_state == 0x19) {
        func_15166118(256.0f - func_150484A0(actor->y_velocity, actor->xz_velocity) * D_8009A104,
                      192 - (actor->unk76 >> 8),
                      actor->x_position, actor->y_position, actor->z_position,
                      16, 20, 0, 255, 0);
    }
}

void func_15074DEC(struct127 *arg0, s32 arg1, s32 arg2) {
    arg0->unk2E8 = 1;
}

s32 func_1518D1C0(void *, s16, s16, u8, u8, u8, void *);

void func_15074E04(s32 arg0, s32 arg1, s32 arg2) {
    func_1516FE1C((s32) (arg1 - (s32)&D_800CC2D0) / (s32) sizeof(struct127), 0xB4, 0xFF, 0);
    func_1518D1C0((void *)arg1, 0xB, 0, 1, 0xFF, 0, &D_80099C1C);
}

void func_15194794(struct127 *owner, struct127 *source, void *unusedContext);

void func_15074E80(struct127 *arg0, struct127 *arg1, s32 arg2) {
    s8 sp1F = 0;
    func_15194794(arg0, arg1, &sp1F);
    if (arg1->interaction_state == 1) {
        arg0->immune = (u8)0xFF;
        arg1->immune = (u8)0xC8;
        D_800D1580 = 0x60000; // 393216
        func_15072740();
    }
}

void func_15074EE8(struct127 *arg0, struct127 *arg1, s32 arg2) {
    if (arg1->interaction_state == 1) {
        arg0->immune = (u8)0xFF;
        arg1->immune = (u8)0xC8;
        D_800D1580 = 0x70000;
        func_15072740();
    }
}

void func_15074F30(struct127 *arg0, struct127 *arg1, s32 arg2) {
    arg0->unk232 = arg1->unk109;
    arg0->unk218 = 0;
}

void func_15074F48(struct127 *arg0, struct127 *arg1, s32 arg2) {
    f32 temp_f12 = D_8009A108 - arg0->x_position;
    f32 temp_f14 = arg0->z_position - D_8009A10C;

    arg1->unk76 = func_1505A630(temp_f12, temp_f14, 0);
    arg1->xz_velocity = sqrtf((temp_f12 * temp_f12) + (temp_f14 * temp_f14)) * D_8009A110;
    func_15194408(arg0, arg1);
}

void func_15074FD4(struct127 *arg0, struct127 *arg1, s32 arg2) {
    if (arg1->interaction_state == 1) {
        arg0->immune = (u8)0xFF;
        arg1->immune = (u8)0xC8;
        D_800D1580 = 0x60000;
        if (arg0->id == 0x8E) {
            D_800D1580 = 0x140000;
        }
        func_15072740();
    }
    func_151942B0(arg0, arg1, arg2);
}

void func_15075050(struct127 *arg0, s32 arg1, s32 arg2) {
    arg0->unkB8 = 5.0f;
    if (arg0->xz_velocity > 0.0f) {
        arg0->unkB8 = -5.0f;
    }
    arg0->gravity = 5.0f;
    arg0->y_velocity = 12.0f;
}

void func_150750A4(struct127 *arg0, s32 arg1, s32 arg2) {
    arg0->gravity = 5.0f;
}

void func_150750C4(struct127 *arg0, struct127 *arg1, u8 *arg2) {

    if ((arg1->id  == 0x88) && ((s32) arg0->unk107 < 0x37)) {
        arg0->unk138 += 3;
    }
    func_15194794(arg0, arg1, arg2);
    if (arg1->id != 0x53) {
        func_15145A50(arg1);
        arg1->health = (u8)0;
        func_1507CD64(arg1, 8);
        *arg2 = (u8)39;
    }
}
/* Return the first active actor linked to the owner's one-based slot. */
struct127 *func_1507515C(struct127 *owner) {
    struct127 *actor;
    s32 i;

    for (i = 0, actor = D_800CC2D0; i < 26; i++, actor++) {
        if (actor->interaction_state && actor->id != 0xFF &&
            actor->unk65 == (owner - D_800CC2D0) + 1) {
            return actor;
        }
    }
    return NULL;
}
