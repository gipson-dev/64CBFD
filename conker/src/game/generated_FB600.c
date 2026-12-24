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

extern u8 D_800BE616, D_800C3E78;
extern s8 D_8008FD8C;
extern u16 D_800BE648[], D_800BE710[];
extern s32 D_800CC268, D_800CC280, D_800CC288;
extern struct49 *D_800CC284;
extern struct108 *D_800DBFF0;
extern struct127 D_800CC2D0[26];
extern u8 D_800A080F[], D_800A0818[][2];
extern f32 D_800A0820, D_800A0824, D_800A0828;

void func_1504C854(struct127 *);
u16 func_1505A630(f32, f32, s32);
f32 func_1505A5CC(struct49 *);
s32 func_150ADA20(void);
void func_15052590(struct127 *);
void func_15052F9C(struct127 *, f32, s32, s32, s32, s32, s32, s32, s32, s32);
void func_1505327C(struct127 *, f32, f32, s32, s32);
void func_15063168(struct127 *);

/* Interaction 31 shares its controller with secondary dispatch slot 33. */
void func_150CE740(struct127 *actor) {
    struct127 *controller;
    u16 heading;
    u16 previous;
    u8 special;
    u8 action;
    s16 turn;
    s16 gait;
    u8 multi;

    previous = actor->unk7A;
    special = 0;
    if (actor->id == 0x21) special = 1;
    if (actor->unk13C || (multi = D_800BE616)) {
        action = 0;
        if (D_800BE616) {
            if (actor->unk31C->unk84) {
                func_1504C854(actor);
            } else {
                D_800CC288 = D_800BE710[D_800C3E78];
            }
        } else {
            D_800CC288 = D_800BE648[actor->unk13C];
        }
        if ((D_800CC288 & 0x8000) && !actor->disable_jump && actor->unk28 == 0.0f) {
            action = 1;
        }
        if ((D_800CC288 & 0x6000) && actor->unk28 == 0.0f) {
            if ((special && actor->disable_run != 255) || !actor->disable_run) action = 2;
        }
        if (action) {
            if (special) action += 4;
            if (D_800BE616) action += 2;
            actor->disable_run = 180;
            actor->unk232 = D_800A080F[action];
            actor->unk218 = NULL;
            if (actor->unk232 == 0x22 && !actor->unk2E4) {
                actor->unk31C->unk1AA++;
            }
        }
        /* Retail resets the slot before reading the single-player controller. */
        actor->unk124 = 0;
        if (!actor->disable_run && (!D_800BE616 || !actor->unk31C->unk84)) {
            if (D_800BE616) {
                D_800CC280 = (s32)(D_800DBFF0[D_800C3E78].unk37C * D_800A0820);
                heading = func_1505A630(D_800CC284->unk2, D_800CC284->unk3, 0) + D_800CC280;
                actor->unk44 = func_1505A5CC(D_800CC284);
            } else {
                controller = &D_800CC2D0[actor->unk124];
                actor->unk44 = controller->unk44 * 1.75f;
                heading = controller->unk31C->unk4C;
            }
            if (actor->unk223 == 13) actor->unk44 = 0.0f;
            if (special) {
                if (actor->unk44 < 5.0f) {
                    heading = func_150ADA20();
                    actor->unk44 = (u32)func_150ADA20() % 60 + 20.0f;
                }
                actor->unk78 = (u32)func_150ADA20() % 10000 + heading - 5000;
                actor->unk44 = actor->unk44 * 0.5f + 22.0f;
                if ((u8)(((actor->unk76 - actor->unk78) >> 8) - 80) < 96) {
                    actor->unk218 = NULL;
                    actor->unk232 = 16;
                }
            } else if (actor->unk44 < 5.0f) {
                actor->unk44 = 0.0f;
                if (actor->unk232 != 5) actor->unk78 = actor->unk76;
            } else {
                actor->unk78 = heading;
                if (actor->unk223 == 1) {
                    gait = 3;
                    if (actor->xz_velocity < 35.0f) gait = 4;
                    actor->unk1E5 = actor->unk1E6 = gait;
                    if ((u8)(((actor->unk76 - actor->unk78) >> 8) - 80) < 96) {
                        if (actor->xz_velocity > 35.0f) actor->unk232 = 4;
                        else actor->unk232 = 5;
                    } else {
                        actor->unk232 = 3;
                    }
                    actor->unk218 = NULL;
                }
            }
        }
        multi = D_800BE616;
    }
    if (!multi || D_800C3E78 >= D_8008FD8C || !actor->unk31C->unk120) {
        func_15052590(actor);
    }
    if (D_800CC2D0[0].unk31C->unk27 &&
        (actor->unk232 != D_800A0818[0][special] || actor->stunned)) {
        D_800CC2D0[0].unk31C->unk27 = 0;
        D_800CC2D0[0].disable_run = 0;
        D_800CC2D0[0].unk83 = 0;
        D_800CC2D0[0].immune = 0;
        actor->unk232 = 17;
    }
    if (!D_800BE616) {
        if (actor->unk232 == D_800A0818[0][special]) {
            func_15052F9C(actor, 156.0f, D_800A0818[2][special], 4, 0,
                          D_800A0818[1][special], 255, 0, 0, 0);
        } else if ((D_800CC268 & 1) && !D_800CC2D0[actor->unk124].unk65 && (actor->unk25C & 0x400)) {
            actor->unk124 = 0;
            func_1505327C(actor, 50.0f, 3.0f, D_800A0818[0][special], D_800A0818[2][special]);
        }
    }
    turn = 0;
    if ((special && actor->xz_velocity > 5.0f) || (!special && actor->unk84.uh == 10)) {
        turn = actor->unk76 - actor->unk78;
        if (turn > 0x3000) turn = 0x3000;
        if (turn < -0x3000) turn = -0x3000;
        if (special && !actor->unk13C) turn >>= 1;
    }
    actor->unkC4 += (turn * D_800A0824 - actor->unkC4) * D_800A0828;
    if (special) {
        actor->unk2E4 += ((s16)((previous - actor->unk7A) * 4) - (s16)actor->unk2E4) / 8;
        actor->unk2E8 += (-turn - actor->unk2E8) / 8;
    }
    if (D_800BE616 && D_800CC268 && actor->unk31C && ((u8 *)actor->unk31C)[0x1AC]) {
        func_15063168(actor);
    }
}
