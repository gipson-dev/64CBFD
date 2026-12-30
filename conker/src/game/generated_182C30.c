#include <ultra64.h>
#include "structs.h"
extern u8 D_800C3E78;

typedef struct LookupNode15155FD4 {
    u8 pad0[8];
    struct LookupNode15155FD4 *next;
    u8 padC[4];
    u8 key;
    u8 state;
} LookupNode15155FD4;

typedef struct {
    u8 pad0[0x140];
    LookupNode15155FD4 *head;
    u8 pad144[0x5C];
} LookupOwner15155FD4;

extern LookupOwner15155FD4 D_800DCE50[];
extern u8 D_800CC37D;
void *func_15167A68(s32, s32, s32, s32, u8, u8);
s32 func_1518C900(s32);

/* Non-matching placeholders for the text-only asm slice asm/182C30.s. */

s32 func_15155FD4(s32 key);

void *func_15155780(s32 key, s32 selector) {
    u8 *record = func_15167A68(0x50, 0, 0xA0, 1, selector, 1);

    if (record == NULL) {
        return record;
    }

    record[0x10] = key;
    record[0x11] = 0;
    *(s32 *)(record + 0x14) = 0;
    *(f32 *)(record + 0x98) = 0.0f;
    func_1518C900(0xA6);

    return record;
}

void func_151557FC(s32 key, s32 timer, f32 value) {
    u8 *record = (u8 *)func_15155FD4(key);

    if (record == NULL) {
        record = func_15155780(key, 0xFF);
    }

    if (record != NULL) {
        *(f32 *)(record + 0x98) = value;
        if (*(&D_800CC37D + key * 0x32C) != 0) {
            *(s16 *)(record + 0xE) = 0;
            record[0x11] = 0;
        } else {
            record[0x11] = 3;
            *(s16 *)(record + 0xE) = timer;
        }
    }
}

typedef struct {
    u8 retained00[0xE];
    s16 x, y, z;
} AttachedChild1515589C;
typedef struct {
    u8 retained00[0xE];
    s16 timer;
    u8 actorSlot, state, phase;
    u8 retained13;
    AttachedChild1515589C *child;
    Mtx matrices[2];
    f32 height;
    u8 retained9C[4];
} AttachedEffect15155CFC;
extern struct127 D_800CC2D0[26];
extern s32 D_800BE9E4;
extern u8 D_800D2E68;
f32 func_15048A40(u8);
u16 func_10010F30(s32, u16, u8, s16, u8);
void func_1515F10C(void *);
AttachedChild1515589C *func_1515D5F8(s32, s32, s32, s32, s32, s32, s32, s32, s32, u8);

/* Advance the attached effect and keep its child at the actor's bobbing position. */
void func_1515589C(AttachedEffect15155CFC *owner) {
    struct126 *actorState;
    struct127 *actor;
    s32 actorSlot;
    s32 kind;
    s32 timer;
    f32 heightOffset;
    s32 state;
    f32 wave;

    actor = &D_800CC2D0[owner->actorSlot];
    actorSlot = owner->actorSlot;
    state = owner->state;
    switch (state) {
        case 0:
            actorState = D_800CC2D0[actorSlot].unk31C;
            kind = actorState != NULL ? actorState->unk75 : 0;
            if (!(kind & 0x80) && kind != 0x2A && kind != 0x2B &&
                (kind != 0x42 || !(D_800D2E68 & 4)) && kind != 0x2C &&
                *((u8 *)actorState + 0x197) == 0 && kind != 0 &&
                kind != 0x1F && actor->in_water == 0) {
                owner->state = 1;
                owner->timer = 120;
                func_10010F30(0x1EB, 0x7FFF, 0x40, 0, 0);
            } else if (owner->child != NULL) {
                func_1515F10C(owner->child);
                owner->child = NULL;
            }
            break;
        case 1:
            timer = owner->timer;
            timer = (u32)timer - (u32)D_800BE9E4;
            if (timer <= 0 || D_800CC2D0[actorSlot].unk31C->unk75 == 0) {
                owner->state = 2;
                timer = 0;
            }
            owner->timer = timer;
            owner->phase = (u32)owner->phase + ((u32)D_800BE9E4 << 1);
            if (owner->child != NULL) {
                heightOffset = D_800CC2D0[actorSlot].unk31C->unk75 == 5 ? 85.0f : 0.0f;
                owner->child->x = (s32)actor->x_position;
                wave = func_15048A40(owner->phase);
                owner->child->y = (s32)(wave * 15.0f + (actor->y_position + 160.0f + owner->height + heightOffset));
                owner->child->z = (s32)actor->z_position;
                /* Keep the final coordinate store ahead of the case exit in IDO. */
                goto childPositioned;
childPositioned:
                ;
            } else {
                owner->child = func_1515D5F8(0, 0, 0, 2, 255, 255, 255, 255, 0, 0);
            }
            break;
        case 2:
            if (D_800CC2D0[actorSlot].unk31C->unk75 == 0) {
                owner->state = 0;
            }
            if (owner->child != NULL) {
                func_1515F10C(owner->child);
                owner->child = NULL;
            }
            break;
        case 3:
            timer = owner->timer;
            timer = (u32)timer - (u32)D_800BE9E4;
            if (timer <= 0) {
                owner->state = 2;
                owner->timer = 0;
                break;
            }
            owner->timer = timer;
            owner->phase = (u32)owner->phase + ((u32)D_800BE9E4 << 1);
            if (owner->child != NULL) {
                owner->child->x = (s32)actor->x_position;
                /* Sequence the wave call and height update in one expression. */
                wave = func_15048A40(owner->phase),
                owner->child->y = (s32)(wave * 15.0f + (actor->y_position + 160.0f));
                owner->child->z = (s32)actor->z_position;
            } else {
                owner->child = func_1515D5F8(0, 0, 0, 2, 255, 255, 255, 255, 0, 0);
            }
            break;
    }
}

extern struct127 D_800CC2D0[26];
extern struct108 *D_800DBFF0;
extern u8 D_800BE9C0;
extern Gfx **D_800E03E0;
u8 *func_15096934(u8 *);
f32 func_15048A40(u8);
void func_15043D90(Mtx *, f32, f32, f32, f32, f32, f32, f32, f32, f32);

/* Draw the active attached effect above its actor with the live frame matrix. */
Gfx *func_15155CFC(Gfx *commands, AttachedEffect15155CFC *owner, s16 view) {
    u32 state;
    u32 actorSlot;
    f32 heading;
    struct127 *actor;
    f32 heightOffset;

    state = owner->state;
    actorSlot = owner->actorSlot;
    if (state == 1 || state == 3) {
        actor = &D_800CC2D0[actorSlot];
        heightOffset = actor->unk31C->unk75 == 5 ? 85.0f : 0.0f;
        heading = D_800DBFF0[view].unk380;
        commands = (Gfx *)func_15096934((u8 *)commands);
        func_15043D90(&owner->matrices[D_800BE9C0],
                     0.0f, heading, 0.0f, 2.25f, 2.25f, 2.25f,
                     actor->x_position,
                     func_15048A40(owner->phase) * 15.0f +
                         (actor->y_position + 160.0f + heightOffset + owner->height),
                     actor->z_position);
        gSPMatrix(commands++, &owner->matrices[D_800BE9C0],
                  G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
        gSPClearGeometryMode(commands++, G_ZBUFFER);
        gSPDisplayList(commands++, *D_800E03E0);
        gSPSetGeometryMode(commands++, G_ZBUFFER);
    }
    return commands;
}

void func_15155EF8(u8 *record) {
    u8 *timer = record;

    if (*(u8 **)(timer + 0x14) != NULL) {
        func_1515F10C(*(u8 **)(timer + 0x14));
    }
    func_15169804(timer);
    func_1518CA04(0xA6);
}

/* Step back one transition for the first record matching the current key. */
void func_15155F3C(void) {
    LookupNode15155FD4 *record = (LookupNode15155FD4 *)func_15155FD4(D_800C3E78);

    if (record != NULL) {
        s32 state = record->state;

        if (state == 2) {
            record->state = 0;
        } else if (state == 3) {
            record->state = 2;
        }
    }
}

void func_15155F90(void) {
    u8 *temp_v0 = (u8 *) func_15155FD4(D_800C3E78);

    if (temp_v0 != 0) {
        if (*(temp_v0 + 0x11) == 3) {
            *(temp_v0 + 0x11) = 1;
        }
    }
}

s32 func_15155FD4(s32 key) {
    LookupNode15155FD4 *node;
    s32 i;

    /* Owner order decides which node wins when both lists contain the key. */
    for (i = 0; i < 2; i++) {
        node = D_800DCE50[i].head;
        while (node != NULL) {
            if (node->key == key) {
                return (s32)node;
            }
            node = node->next;
        }
    }
    return 0;
}

extern struct127 D_800CC2D0[26];
void func_1516972C(struct102 *record);

/* Keep the record's actor slot in sync with removal and slot-swap events. */
void func_15156028(void *owner, s32 payload, u8 kind) {
    u8 *record = (u8 *)owner;
    u32 *event = (u32 *)payload;
    s32 first;
    s32 second;
    if (kind == 0) {
        first = (s32)(event[0] - (u32)D_800CC2D0) / 0x32C;
        if (first >= 0 && first < 25 && first == record[0x10]) {
            func_1516972C((struct102 *)record);
        }
    } else if (kind == 0x2D) {
        u32 left = event[0];
        u32 right = event[1];
        first = (s32)(left - (u32)D_800CC2D0) / 0x32C;
        second = (s32)(right - (u32)D_800CC2D0) / 0x32C;
        if (first >= 0 && first < 25 && second >= 0 && second < 25) {
            if (first == record[0x10]) {
                record[0x10] = second;
            } else if (second == record[0x10]) {
                record[0x10] = first;
            }
        }
    }
}
