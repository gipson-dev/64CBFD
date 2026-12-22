#include <ultra64.h>
#include "structs.h"

typedef struct {
    u8 retained00[0x18];
    u8 *object;
    u8 objectId;
    u8 flags;
    s16 timer;
    struct17 current;
    struct17 previous;
    struct17 velocity;
} ObjectFollowUpdate1515BFA8;

extern f32 D_800BE9A8;

typedef struct {
    u8 retained00[0x14];
    f32 x;
    f32 y;
    f32 z;
} RequestedObject1515BE50;

typedef struct {
    RequestedObject1515BE50 *object;
    u8 uniqueId;
    u8 retained05;
    u16 size;
} ObjectRequest1515BE50;

typedef struct {
    u8 retained00[0x10];
    s32 active;
    s32 state;
    ObjectRequest1515BE50 request;
    f32 currentX;
    f32 currentY;
    f32 currentZ;
    f32 previousX;
    f32 previousY;
    f32 previousZ;
    f32 velocityX;
    f32 velocityY;
    f32 velocityZ;
    s32 listState;
    s32 listIndex;
} ObjectFollowRecord1515BE50;

void *func_15167A68(s32, s32, s32, s32, u8, u8);


typedef struct {
    u8 retained00[0x10];
    u8 mode;
    u8 flags;
    u8 command;
    u8 retained13;
    s16 timer;
    u8 retained16[2];
    s32 cursor;
    s32 packet;
    u8 retained20[0x18];
    s8 updateCallback;
    s8 removeCallback;
} TimedPacketRecord1515BAE0;
typedef s32 (*TimedPacketCallback1515BAE0)(void *);
extern TimedPacketCallback1515BAE0 D_8008B078[];
extern TimedPacketCallback1515BAE0 D_8008B07C[];
extern s32 D_800BE9E4;
s32 func_1514401C(u8, s32 *, s32 *, u8);
void func_1516972C(void *);

typedef struct ResetNode {
    u8 pad0[8];
    struct ResetNode *next;
    u8 padC[0x38];
    s32 value44;
    s32 value48;
} ResetNode;

typedef struct {
    u8 pad0[0xC8];
    ResetNode *head;
    u8 padCC[0xD4];
} ResetRow;

extern ResetRow D_800DCE50[];
extern ResetRow D_800DD190[];

/* Non-matching placeholders for the text-only asm slice asm/188F90.s. */

/* Advance a timed packet and remove it when its callbacks request completion. */
void func_1515BAE0(TimedPacketRecord1515BAE0 *record) {
    s32 remove = 0;
    s8 callbackIndex;

    if ((record->flags & 1) != 0) {
        record->timer -= D_800BE9E4;
        if (record->timer < 0) {
            remove = 1;
        }
    }
    if (remove == 0) {
        callbackIndex = record->updateCallback;
        if (callbackIndex != -1) {
            if (D_8008B078[callbackIndex](record) == 0) {
                remove = 1;
            }
        }
        if (record->packet != 0) {
            remove = func_1514401C(record->mode, &record->packet,
                                  &record->cursor, record->command) & 0xFF;
        }
    }
    if (remove != 0) {
        callbackIndex = record->removeCallback;
        if (callbackIndex != -1) {
            if (D_8008B07C[callbackIndex](record) != 0) {
                func_1516972C(record);
            }
        } else {
            func_1516972C(record);
        }
    }
}

typedef struct
#ifdef __GNUC__
__attribute__((__may_alias__))
#endif
{
    u8 header[0x10];
    u8 texture, flags, command, retained13;
    s16 timer;
    u8 retained16[2];
    s32 packedTexture;
    u32 retained1C;
    u8 inputColor[4], directColor[4];
    u8 colorScale, environmentMode, primitiveMode, renderMode, material;
    u8 retained2D[3];
    u32 renderFlags0, renderFlags1;
    u8 retained38[0x18];
    Vtx vertices[4];
} PacketRenderRecord1515BBF0;
extern u8 D_80090B60[][12];
extern u32 D_800A4AC8[], D_800D2C9C;
void func_151441A4(s16 *, s16 *, s16 *, s16 *,
    u8, u8, u8, u8, u8, u8, u8, u8, u8, u8);
void func_151442FC(s16 *, s16 *, s16 *, s16 *,
    u8, u8, u8, u8, u8, u8, u8, u8, u8, u8);
Gfx *func_15142B7C(Gfx *, u32, u32);
Gfx *func_15142C10(Gfx *, s32, s32, s32, s32, u8 *);
Gfx *func_15142CF0(Gfx *, s32, s32, s32, s32, s32, s32, u8 *);
Gfx *func_15142E24(Gfx *, void *, s32, s32, s32, s32, s32, u8, void *, u8 *, s32);
Gfx *func_1513F4E4(Gfx *, u8, u8 *);
Gfx *func_15142FBC(Gfx *, u32, u32, u8 *);

/* Apply the packet's colors and texture, then draw its four-vertex quad. */
Gfx *func_1515BBF0(Gfx *output, PacketRenderRecord1515BBF0 *record, s16 view) {
    s32 retained; /* Four-byte gap in the measured retail local layout. */
    u8 sync = 1;
    s16 environmentR, environmentG, environmentB, environmentA;
    s16 primitiveR, primitiveG, primitiveB, primitiveA;
    u32 additionalMode;

    func_151441A4(&environmentR, &environmentG, &environmentB, &environmentA,
        record->inputColor[0], record->inputColor[1], record->inputColor[2], record->inputColor[3],
        record->directColor[0], record->directColor[1], record->directColor[2], record->directColor[3],
        record->colorScale, record->environmentMode);
    func_151442FC(&primitiveR, &primitiveG, &primitiveB, &primitiveA,
        record->inputColor[0], record->inputColor[1], record->inputColor[2], record->inputColor[3],
        record->directColor[0], record->directColor[1], record->directColor[2], record->directColor[3],
        record->colorScale, record->primitiveMode);
    output = func_15142B7C(output, record->renderFlags0, record->renderFlags1);
    output = func_15142C10(output, primitiveR, primitiveG, primitiveB, primitiveA, &sync);
    output = func_15142CF0(output, 0, 0, environmentR, environmentG, environmentB, environmentA, &sync);
    output = func_15142E24(output, D_80090B60[record->texture], record->packedTexture,
        0, 0, 0, record->texture, 0, NULL, &sync, 3);
    output = func_1513F4E4(output, record->material, &sync);
    additionalMode = (record->flags & 2) ? 0x100000 : 0;
    output = func_15142FBC(output, additionalMode | 0x80000 | D_800D2C9C | 0x2CA0,
        D_800A4AC8[record->renderMode * 2 + 1] | D_800A4AC8[record->renderMode * 2], &sync);
    gSPVertex(output, record->vertices, 4, 0);
    gSP1Triangle(output + 1, 0, 1, 2, 0);
    gSP1Triangle(output + 2, 0, 2, 3, 0);
    return output + 3;
}

/* Allocate a tracking record for an object request and seed both positions. */
ObjectFollowRecord1515BE50 *func_1515BE50(ObjectRequest1515BE50 *request,
                                          s32 extraBytes, u8 channel,
                                          s32 context) {
    ObjectFollowRecord1515BE50 *record;

    if (request->object == NULL) {
        return NULL;
    }
    record = func_15167A68(0x32, context, extraBytes + 0x50, 1, channel, 1);
    if (record == NULL) {
        return NULL;
    }
    memcpy(&record->request, request, sizeof(*request));
    record->currentX = request->object->x;
    record->currentY = request->object->y;
    record->currentZ = request->object->z;
    record->previousX = request->object->x;
    record->previousY = request->object->y;
    record->previousZ = request->object->z;
    record->listState = 0;
    record->listIndex = -1;
    record->active = 1;
    record->state = 0;
    record->velocityX = 0.0f;
    record->velocityY = 0.0f;
    record->velocityZ = 0.0f;
    return record;
}

s32 func_1515BF50(u8 *arg0) {
    func_1514EDF0(arg0, *(s32 *)(arg0 + 0x18));
    func_15169804(arg0);
}

s32 func_1515BF7C(u8 *arg0) {
    func_1514EDF0(arg0, *(s32 *)(arg0 + 0x18));
    func_15169824(arg0);
}

/* Track the live object's position and reverse displacement, or retire a stale record. */
void func_1515BFA8(ObjectFollowUpdate1515BFA8 *record) {
    s32 remove = 0;
    u8 *object;

    if ((record->flags & 1) != 0) {
        record->timer = (s16)((u32)record->timer - (u32)D_800BE9E4);
        if (record->timer < 0) {
            remove = 1;
        }
    }
    object = record->object;
    if (*(s32 *)object == 0 || record->objectId != object[0x3B]) {
        remove = 1;
    }
    if (remove == 0) {
        record->previous = record->current;
        object = record->object;
        record->current.unk0 = *(f32 *)(object + 0x14);
        record->current.unk4 = *(f32 *)(object + 0x18);
        record->current.unk8 = *(f32 *)(object + 0x1C);
        record->velocity.unk0 = (record->previous.unk0 - record->current.unk0) * D_800BE9A8;
        record->velocity.unk4 = (record->previous.unk4 - record->current.unk4) * D_800BE9A8;
        record->velocity.unk8 = (record->previous.unk8 - record->current.unk8) * D_800BE9A8;
    }
    if (remove != 0) {
        func_1516972C(record);
    }
}

void func_1515C0B8(u8 *arg0, s32 arg1, u8 arg2) {
    func_15169850(arg1, arg2, (s32) (arg0 + 0x18), (s32) (arg0 + 0x1C), (s32) arg0);
}

struct GameListNode;
s32 func_1514ECE0(struct GameListNode *, s16, struct GameListNode **);

/* Only publish the motion vector when the owner's key 0x16 is present. */
s32 func_1515C0F8(void *owner, f32 **motion) {
    struct GameListNode *node;
    u8 *record;

    if (owner == NULL) {
        return 0;
    }
    if (func_1514ECE0(*(struct GameListNode **)((u8 *)owner + 0x2F4), 0x16, &node)) {
        record = *(u8 **)((u8 *)node + 0x10);
        *motion = (f32 *)(record + 0x38);
        return 1;
    }
    return 0;
}

void func_1515C158(void) {
    ResetRow *row;
    ResetNode *node;

    row = D_800DCE50;
    do {
        node = row->head;
        row++;
        if (node != NULL) {
            do {
                node->value44 = 0;
                node->value48 = -1;
                node = node->next;
            } while (node != NULL);
        }
    } while (row != D_800DD190);
}

void func_1515C1A0(struct127 *arg0, struct17 *arg1, f32 *arg2, f32 *arg3) {
    if (arg0->id < 0xBB && arg0->id != 0xFF) {
        *arg2 = arg0->unkD2;
        *arg3 = arg0->unkD4;
        arg1->unk0 = arg0->x_position;
        arg1->unk4 = arg0->y_position + arg0->unkD6;
        arg1->unk8 = arg0->z_position;
    } else {
        *arg2 = 1.0f;
        *arg3 = 1.0f;
        arg1->unk0 = arg0->x_position;
        arg1->unk4 = arg0->y_position;
        arg1->unk8 = arg0->z_position;
    }
}

void func_1515C244(struct127 *arg0, struct17 *arg1, f32 *arg2, f32 *arg3) {
    if (arg0->id < 0xBB && arg0->id != 0xFF) {
        *arg2 = arg0->unkE4;
        *arg3 = arg0->unkE6;
        arg1->unk0 = arg0->x_position;
        arg1->unk4 = arg0->y_position + (s16)arg0->unkE8;
        arg1->unk8 = arg0->z_position;
    } else {
        *arg2 = 1.0f;
        *arg3 = 1.0f;
        arg1->unk0 = arg0->x_position;
        arg1->unk4 = arg0->y_position;
        arg1->unk8 = arg0->z_position;
    }
}
