#include <ultra64.h>
#include "structs.h"

extern struct127 D_800CC2D0[26];
extern u8 D_800D18A8;


/* Actor placement uses the existing SDK actor and linked-state layouts. */
typedef struct { f32 x, y, z; } PlayerSetupVector;
typedef struct { struct127 *actor; u8 identity; } ActorPlacementEvent;
extern struct127 *D_800D154C;
extern u8 D_800C3E78;
extern u8 D_800BE616;
f32 func_1506AD30(struct127 *, f32, u8);
void func_1507C3E0(struct127 *, u16 *, u16 *, u16 *);
void func_1505D6F0(struct127 *, s32);
void func_15005818(struct108 *, struct127 *, PlayerSetupVector *);
void func_15169040(s32, u8);

/* Actor placement and linked-state accessors from asm/B21B0.s. */

typedef struct {
    u8 pad[0x11B];
    u8 value;
} GeneratedB21B0Target;

typedef struct {
    u8 pad[0x31C];
    GeneratedB21B0Target *target;
} GeneratedB21B0Owner;

extern u8 D_8009D954[];
extern u8 *D_80087240[];

s32 func_15084D00(u8 *arg0) {
    s32 value = arg0[4];
    s32 group;
    s32 i;

    for (group = 0; group < 7; group++) {
        for (i = 0; i < D_8009D954[group]; i++) {
            if (value == D_80087240[group][i]) {
                return D_80087240[group][0];
            }
        }
    }

    return value;
}

extern f32 D_8009D960, D_8009D964;
typedef struct {
    s16 x, y, z;
    u8 heading, angle;
    f32 viewX, viewY, viewZ;
    u8 kind;
    s8 state, alternate;
} PlacementPoint;
extern PlacementPoint *D_800D212C;
extern s32 D_800BE9F0, D_800D2120, D_800D2124, D_800D2128;
extern u8 D_800BE616, D_800DDE38;
extern s8 D_8008FD8C, D_800E0BE3, *D_8008FDD4;
f32 func_150ADA68(void);
f32 sinf(f32);
f32 cosf(f32);
#define PLACEMENT_TEAM(a) (((u8 *)(a))[0x128])
#define PLACEMENT_SAVED(a) (((u8 *)(a)->unk31C)[0x11B])
#define PLACEMENT_PREVIOUS(a) (((s8 *)(a)->unk31C)[0x1B0])
/* Restore the saved spawn or choose an eligible team point. Retail keeps the
 * primary selection even when an alternate supplies the output coordinates. */
s32 func_15084D70(s32 slot, s32 selection, s32 useAlternate, s16 *pos, f32 *view, u8 *heading, u8 *angle,
                  s32 *kind, s32 *state, s32 flag, s32 *special) {
    s32 save = 1;
    s32 index, mask;
    s32 team, best, i;
    f32 nearest, score, dx, dz;
    s32 count, previous;
    s32 j;
    u8 candidates[32];
    f32 radians, shift;
    if (D_800BE9F0 == 43) {
        save = D_800D18A8 = 0;
    }
    if (D_800BE616 && !D_8008FDD4[66] && D_800E0BE3) {
        save = 0;
    }
    if (slot != 255) {
        if (selection == -1) {
            selection = PLACEMENT_SAVED(&D_800CC2D0[slot]);
        }
        if (save) {
            PLACEMENT_SAVED(&D_800CC2D0[slot]) = 0;
        }
    }
    selection &= 0xfff;
    if (selection >= D_800D2128 || selection < 0) {
        selection = 0;
    }
    if (D_800D212C != 0) {
        if (D_800BE616 && D_800D18A8) {

            team = PLACEMENT_TEAM(&D_800CC2D0[slot]);
            mask = team == 0 ? D_800D2120 : D_800D2124;
            /* Start the candidate scan after selecting the team mask. */
            best = count = 0;
            for (index = 0; index < D_800D2128; index++) {
                if ((1U << index) & mask) {
                    candidates[count++] = index;
                }
            }
            /* Maximize distance to the nearest opponent with a randomized bonus. */
            score = 0.0f;
            previous = PLACEMENT_PREVIOUS(&D_800CC2D0[slot]);
            for (i = 0; i < count; i++) {

                if (previous != candidates[i]) {
                    nearest = D_8009D960;
                    for (j = 0; j < D_8008FD8C; j++) {
                        if (team != PLACEMENT_TEAM(&D_800CC2D0[j])) {
                            dx = D_800CC2D0[j].x_position - D_800D212C[candidates[i]].x;
                            dz = D_800CC2D0[j].z_position - D_800D212C[candidates[i]].z;
                            dx = dx * dx + dz * dz;
                            if (dx < nearest) {
                                nearest = dx;
                            }
                        }
                    }
                    dx = func_150ADA68() * 500.0f;
                    nearest += dx * dx;
                    if (score < nearest) {
                        best = i;
                        score = nearest;
                    }
                }
            }
            if (D_8008FDD4[66] || !D_800E0BE3) {
                selection = candidates[best];
            }
            useAlternate = 0;
            PLACEMENT_PREVIOUS(&D_800CC2D0[slot]) = selection;
        }
        index = selection;
        if (useAlternate != 0 && D_800D212C[selection].alternate != 0) {
            index = D_800D212C[selection].alternate;
            if (index == -1 || index >= D_800D2128) {
                index = selection;
            }
            if (special) {
                if (D_800D212C[index].state >= 0) {
                    *special = 0;
                } else if (D_800D212C[index].state == -1) {
                    *special = 0;
                } else {
                    *special = 1;
                }
            }
        } else if (useAlternate && !D_800D212C[selection].alternate) {
            D_800DDE38 = 2;
        }
        view[0] = D_800D212C[index].viewX;
        view[1] = D_800D212C[index].viewY;
        view[2] = D_800D212C[index].viewZ;
        pos[0] = D_800D212C[index].x;
        pos[1] = D_800D212C[index].y;
        pos[2] = D_800D212C[index].z;
        *heading = D_800D212C[index].heading;
        *angle = D_800D212C[index].angle;
        *kind = D_800D212C[index].kind;
        *state = D_800D212C[index].state;
        if (D_800BE616 && !D_800D18A8) {
            /* Spread players laterally across the spawn heading. */
            radians = (u32)*angle * D_8009D964 / 128.0f;
            shift = func_150ADA68() * 80.0f - 40.0f;
            pos[0] += sinf(radians) * shift;
            pos[2] += cosf(radians) * shift;
        }
        if (slot != 255 && save) {
            PLACEMENT_SAVED(&D_800CC2D0[slot]) = selection;
        }
        return 0;
    }
    return 1;
}

#undef PLACEMENT_TEAM
#undef PLACEMENT_SAVED
#undef PLACEMENT_PREVIOUS


void func_15085410(GeneratedB21B0Owner *arg0, s32 arg1) {
    arg0->target->value = arg1;
}

u8 func_15085420(GeneratedB21B0Owner *arg0) {
    return arg0->target->value;
}

/* Place the actor, restore the current-actor context and refresh its view. */
void func_15085430(struct127 *actor, s32 setupMode, s32 flag) {
    s16 coordinates[3];
    PlayerSetupVector viewPosition;
    u8 heading;
    u8 movingAngle;
    s32 state;
    s32 unused;
    struct127 *previousActor;
    s32 previousSlot;
    ActorPlacementEvent event;
    s32 slot;

    func_15084D70((s32)actor->unk127, setupMode, (s32)D_800D18A8, coordinates,
        &viewPosition.x, &heading, &movingAngle, &unused, &state, flag, (s32 *)0);
    slot = actor - D_800CC2D0;
    previousActor = D_800D154C;
    previousSlot = D_800C3E78;
    D_800D154C = actor;
    D_800C3E78 = slot;
    func_1506AD30(actor, 800.0f, 1);
    D_800D154C = previousActor;
    D_800C3E78 = previousSlot;
    actor->x_position = (f32)coordinates[0];
    actor->y_position = (f32)coordinates[1];
    actor->z_position = (f32)coordinates[2];
    actor->old_x_position = actor->x_position;
    actor->old_y_position = actor->y_position;
    actor->old_z_position = actor->z_position;
    actor->unk7A = movingAngle << 8;
    actor->unk78 = actor->unk7A;
    actor->unk76 = actor->unk7A;
    actor->unk40 = (f32)(s16)(actor->unk7A + 0x4000) * 0.0054931640625f;
    actor->unkB8 = (f32)((heading * 360) >> 8);
    while (actor->unkB8 > 180.0f) {
        actor->unkB8 -= 360.0f;
    }
    actor->unk28 = 0.0f;
    actor->unk180 = actor->y_position;
    if (actor->unk31C != 0) {
        func_1507C3E0(actor, &actor->unk31C->unk114,
            &actor->unk31C->unk116, &actor->unk31C->unk118);
    }
    actor->unk1CC = actor->y_position;
    actor->unk2F8 &= ~0x10;
    actor->unk22C |= 0x200;
    actor->unk164 = 0.0f;
    actor->unk168 = 0.0f;
    actor->unk16C = 0.0f;
    actor->unk170 = 0.0f;
    if (actor->unk127 != 0xFF) {
        ((u8 *)actor->unk31C)[0x23] = state;
        if (D_800BE616 != 0 && D_800D18A8 != 0) {
            func_1505D6F0(actor, slot);
        }
        if (actor->unk31C->unk78 == 0 && actor->unk31C->unk19B != 4 &&
            actor->unk31C->unk19B != 7) {
            actor->unk83 = 0;
        }
    } else {
        actor->unk83 = 0;
    }
    if (actor->camera != 0) {
        func_15005818(actor->camera, actor, &viewPosition);
    }
    event.actor = actor;
    event.identity = actor->unique_id;
    func_15169040((s32)&event, 4);
}

/* The six field labels are offset views of 0x1C-byte status records. */
typedef struct { s32 value; u8 padding[24]; } StatusWordB21B0;
typedef struct { s8 value; u8 padding[27]; } StatusSignedByteB21B0;
typedef struct { u8 value; u8 padding[27]; } StatusUnsignedByteB21B0;
extern s16 D_800D2340;
extern StatusWordB21B0 D_800D213C[], D_800D2140[], D_800D2148[];
extern StatusSignedByteB21B0 D_800D2144[], D_800D2145[];
extern StatusUnsignedByteB21B0 D_800D2146[];

typedef struct {
    s32 word0;
    s32 word4;
    s8 byte8;
    s8 byte9;
    u8 byteA;
    u8 padB;
    s32 wordC;
    u8 padding[8];
} StatusFieldsB21B0;
typedef struct {
    u8 header[4];
    StatusFieldsB21B0 fields;
} StatusRecordB21B0;
extern StatusRecordB21B0 D_800D2138[];

extern u16 D_8008FDBC;
extern u8 D_800BE616;
extern s8 D_800E0C20;

/* Update one of twelve player-status fields, preserving signed byte wrap
 * before clamping. Retail narrows both selector words to signed halfwords. */
void func_15085710(s16 slot, s16 field, s32 value) {
    StatusFieldsB21B0 *status;

    if (slot >= 255) return;
    switch (field) {
        case 0:
            D_800D213C[slot].value = value;
            break;
        case 1:
            D_800D2140[slot].value = value;
            break;
        case 2:
            if (D_8008FDBC & 1) value = 6;
            D_800D2144[slot].value = value;
            break;
        case 3:
            status = (StatusFieldsB21B0 *)((u32)&D_800D2138 + (slot * 0x1C + 4));
            status->byte8 = (s8)((u32)(s32)status->byte8 + (u32)value);
            status->byte8 = status->byte8 > 100 ? 100 : status->byte8;
            break;
        case 4:
            if (!(D_8008FDBC & 1)) {
                status = (StatusFieldsB21B0 *)((u32)&D_800D2138 + (slot * 0x1C + 4));
                status->byte8 = (s8)((u32)(s32)status->byte8 - (u32)value);
            }
            break;
        case 5:
            D_800D2145[slot].value = value;
            break;
        case 6:
            status = (StatusFieldsB21B0 *)((u32)&D_800D2138 + (slot * 0x1C + 4));
            status->byte9 = (s8)((u32)(s32)status->byte9 + (u32)value);
            status->byte9 = status->byte9 > 99 ? 99 : status->byte9;
            break;
        case 7:
            status = (StatusFieldsB21B0 *)((u32)&D_800D2138 + (slot * 0x1C + 4));
            status->byte9 = (s8)((u32)(s32)status->byte9 - (u32)value);
            status->byte9 = status->byte9 < 0 ? 0 : status->byte9;
            break;
        case 8:
            D_800D2146[slot].value = value;
            break;
        case 9:
            D_800D2148[slot].value = value;
            break;
        case 10:
            if (!D_800BE616 || !D_800E0C20) {
                enum { STATUS_STRIDE = sizeof(StatusRecordB21B0) };

                status = (StatusFieldsB21B0 *)((u32)&D_800D2138 + (slot * STATUS_STRIDE + 4));
                status->wordC = (s32)((u32)(s32)status->wordC + (u32)value);
            }
            break;
        case 11:
            status = (StatusFieldsB21B0 *)((u32)&D_800D2138 + (slot * 0x1C + 4));
            status->wordC = (s32)((u32)(s32)status->wordC - (u32)value);
            status->wordC = status->wordC < 0 ? 0 : status->wordC;
            break;
    }
}

/* Read one of the seven status fields; slots at least 255 return zero. */
s32 func_150859AC(s16 slot, s16 field) {
    if (slot >= 255) return 0;
    switch (field) {
        case 0: return (u16)D_800D2340 & (1u << slot);
        case 1: return D_800D213C[slot].value;
        case 2: return D_800D2140[slot].value;
        case 3: return D_800D2144[slot].value;
        case 4: return D_800D2145[slot].value;
        case 5: return D_800D2146[slot].value;
        case 6: return D_800D2148[slot].value;
    }
    /* Other selectors have the retail routine's unspecified result. */
}

/* Publish each selected player's current health to its status record. */
void func_15085ABC(s16 mask) {
    s32 slot;

    if (!D_800D18A8) {
        for (slot = 0; slot < 4; slot++) {
            if ((1 << slot) & mask) {
                func_15085710((s16)slot, 5, D_800CC2D0[slot].health);
            }
        }
    }
}
