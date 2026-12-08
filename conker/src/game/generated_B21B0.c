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
f32 func_1506AD30(struct127 *, f32, s32);
void func_1507C3E0(struct127 *, u16 *, u16 *, u16 *);
s32 func_1505D6F0(s32, s32);
void func_15005818(struct108 *, struct127 *, PlayerSetupVector *);
void func_15169040(s32, u8);

/* Non-matching placeholders for the text-only asm slice asm/B21B0.s. */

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

/* The original 11-word placement boundary is qualified; its unfinished
 * provider body remains unchanged. Explicit SDK word/pointer casts at its
 * call preserve the promoted parameter types of this legacy declaration. */
s32 func_15084D70() {
    return 0;
}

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
            func_1505D6F0((s32)actor, slot);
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
                status = (StatusFieldsB21B0 *)((u32)&D_800D2138 + (slot * 0x1C + 4));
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
