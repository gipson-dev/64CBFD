#include <ultra64.h>
#include <string.h>
#include "structs.h"

typedef struct { u8 *owner; u8 identity; u8 opaque5[3]; } EmbeddedOwnerLink;
typedef struct { u8 *before; u8 *after; u8 before_identity; u8 after_identity; u8 opaqueA[2]; } OwnerLinkEvent;

void func_1516972C(struct102 *);

/* Non-matching placeholders for the text-only asm slice asm/FB600.s. */

typedef struct {
    u8 active, callback, flags, reserved3;
    s16 duration;
    u8 category, reserved7;
} OwnerPayloadHeaderFB600;

typedef struct {
    u8 *owner;
    u8 identity, reserved5[3];
    /* Owner-space horizontal and vertical radii, scaled by reciprocal depth. */
    f32 first, second;
    s32 limit;
    u8 enabled, reserved15[3];
    s32 firstX, firstY, lastX, lastY;
    f32 projected[2];
    s16 sourceX[640];
    s16 sourceY[480];
} LargeOwnerPayloadFB600;

extern f32 D_800A07FC;
void *func_1515FF74(void *, s32, u8, s32);

/* Allocate an owner-linked record and copy its partially initialized payload. */
void *func_150CE150(u8 *owner, s16 duration, u8 selector, s32 category) {
    OwnerPayloadHeaderFB600 header;
    LargeOwnerPayloadFB600 payload;
    void *record;

    if (owner == NULL) {
        return NULL;
    }
    header.active = 1;
    header.callback = 1;
    header.flags = 0;
    header.duration = duration;
    header.category = 2;
    payload.first = D_800A07FC;
    payload.second = D_800A07FC;
    payload.limit = 10000;
    payload.enabled = 0;
    payload.owner = owner;
    payload.identity = owner[0x3B];
    record = func_1515FF74(&header, sizeof(payload), selector, category);
    if (record != NULL) {
        record = memcpy((u8 *)record + 0x18, &payload, sizeof(payload));
    }
    return record;
}

extern f32 D_800A07F0[3];
extern s32 D_80082FA4;
void func_15143134(f32 *, f32 *, u8 *);
s32 func_15144CEC(struct17 *, f32 *, f32 *, f32 *, f32 *, volatile u8);

/* The transform writes an array; projection reads the same float representations. */
typedef union {
    f32 coordinates[3];
    struct17 point;
} FrameProjectionPoint150CE200;

/* Validate the owner and project, clip or disable its framebuffer bounds. */
s32 func_150CE200(u8 *record) {
    LargeOwnerPayloadFB600 *payload;
    FrameProjectionPoint150CE200 transformed;
    f32 depth;
    f32 homogeneousW;
    f32 reciprocal;
    f32 halfWidth;
    f32 halfHeight;

    payload = (LargeOwnerPayloadFB600 *)(record + 0x18);
    if (((struct127 *)payload->owner)->interaction_state == 0) {
        return 0;
    }
    if (payload->identity != ((struct127 *)payload->owner)->unique_id) {
        return 0;
    }
    if (((struct127 *)payload->owner)->unk1D4 == NULL) {
        payload->enabled &= ~1;
    } else {
        func_15143134(D_800A07F0, transformed.coordinates, (u8 *)((struct127 *)payload->owner)->unk1D4 + 0xD00);
        if (func_15144CEC(&transformed.point, payload->projected, &depth,
                         &homogeneousW, &reciprocal, (u8)D_80082FA4) != 0) {
            halfWidth = payload->first * reciprocal;
            halfHeight = payload->second * reciprocal;
            payload->firstX = (s32)(payload->projected[0] - halfWidth);
            payload->firstY = (s32)(payload->projected[1] - halfHeight);
            payload->lastX = (s32)(payload->projected[0] + halfWidth);
            payload->lastY = (s32)(payload->projected[1] + halfHeight);
            /* 291.0f uses the retained retail literal at D_800A0800. */
            if (291.0f < (f32)payload->firstX ||
                (f32)payload->lastX < 0.0f ||
                (f32)payload->firstY > 215.0f ||
                (f32)payload->lastY < 0.0f) {
                payload->enabled &= ~1;
            } else {
                if ((f32)payload->firstX < 0.0f) {
                    payload->firstX = 0;
                }
                if ((f32)payload->firstY < 0.0f) payload->firstY = 0;
                if (291.0f < (f32)payload->lastX) payload->lastX = 291;
                if (215.0f < (f32)payload->lastY) payload->lastY = 215;
                payload->enabled |= 1;
                return 1;
            }
        } else {
            payload->enabled &= ~1;
        }
    }
    return 1;
}

typedef struct {
    u8 retained00[0x10];
    u32 step;
    u8 enabled;
    u8 retained15[3];
    s32 firstX;
    s32 firstY;
    s32 lastX;
    s32 lastY;
    u8 retained28[8];
    s16 sourceX[640];
    s16 sourceY[480];
} FrameRemapPayload150CE450;

struct FrameEffectNode1515FDA0;
extern s32 D_800BE620;

/* Build the fixed-point source maps, then resample the framebuffer backwards. */
void func_150CE450(struct FrameEffectNode1515FDA0 *record, void *framebuffer) {
    FrameRemapPayload150CE450 *payload =
        (FrameRemapPayload150CE450 *)((u8 *)record + 0x18);
    u16 *pixels = (u16 *)framebuffer;
    u32 fraction;
    u32 sample;
    u32 index;
    s32 row;
    s32 column;
    s16 *xMap;
    s16 *yMap;

    if ((payload->enabled & 1) == 0) {
        return;
    }
    xMap = payload->sourceX;
    yMap = payload->sourceY;
    fraction = 0;
    sample = payload->firstX;
    for (index = payload->firstX; index <= (u32)payload->lastX; index++) {
        xMap[index] = sample;
        fraction += payload->step;
        if (fraction >= 0x10000) {
            sample = index;
            fraction -= 0x10000;
        }
    }
    fraction = 0;
    sample = payload->firstY;
    for (index = payload->firstY; index <= (u32)payload->lastY; index++) {
        yMap[index] = sample;
        fraction += payload->step;
        if (fraction >= 0x10000) {
            sample = index;
            fraction -= 0x10000;
        }
    }
    for (row = payload->lastY; row >= payload->firstY; row--) {
        if (row != payload->lastY &&
            yMap[row + 1] == yMap[row]) {
            memcpy((u8 *)framebuffer + (row * D_800BE620 + payload->firstX) * 2,
                   (u8 *)framebuffer + ((row + 1) * D_800BE620 + payload->firstX) * 2,
                   (payload->lastX - payload->firstX) * 2 + 2);
        } else {
            for (column = payload->lastX; column >= payload->firstX; column--) {
                pixels[row * D_800BE620 + column] =
                    pixels[yMap[row] * D_800BE620 +
                           xMap[column]];
            }
        }
    }
}

/* Retarget an embedded owner reference or release a matching reference. */
void func_150CE694(u8 *owner, s32 eventAddress, u8 command) {
    EmbeddedOwnerLink *link = (EmbeddedOwnerLink *)(owner + 0x18);
    OwnerLinkEvent *event = (OwnerLinkEvent *)eventAddress;

    if (command == 0x2D) {
        u8 *current = link->owner;
        if (current == event->before) {
            link->owner = event->after;
            link->identity = event->after_identity;
        } else if (current == event->after) {
            link->owner = event->before;
            link->identity = event->before_identity;
        }
    } else if (command == 0) {
        u8 *first = event->before;
        if (first == link->owner || link->identity == ((u8 *)event)[4]) {
            func_1516972C((struct102 *)owner);
        }
    }
}

#pragma GLOBAL_ASM("asm/nonmatchings/game_FB600/func_150CE740.s")
