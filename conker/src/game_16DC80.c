#include <ultra64.h>

#include "functions.h"
#include "variables.h"

/* The retail list unlinker ignores the caller-provided actor context. */
void func_1517E134(void *record, void *unusedActor);

/* Generated placeholder declarations. */
u8 *func_151407D0(void *source, s32 size, u8 *descriptor, u8 kind, u8 mode,
                 u8 first, u8 variant, s8 selector, u8 channel, s32 context);
Vtx *func_151408A4(u8 *actor, s16 view);
void func_151412BC(void);
s32 func_15141478(u8 *actor);
s32 func_151415D4(u8 *actor);
void func_151416E8(u8 *actor, u8 *event, u8 command);
/* End generated placeholder declarations. */

void func_1514182C(u8 *actor, f32 *origin, f32 height, f32 scale, f32 angleX, f32 angleZ);
void func_150A7960(f32 *, f32, f32, f32, f32 *, f32 *, f32 *);

typedef struct {
    s32 first;
    s32 second;
} TwoWord16DC80;

typedef void (*ActorEventCallback16DC80)(u8 *, u8 *, u8);
extern ActorEventCallback16DC80 D_8008A02C[];

u8 *func_151407D0(void *source, s32 size, u8 *descriptor, u8 kind, u8 mode,
                       u8 first, u8 variant, s8 selector, u8 channel, s32 context) {
    u8 *result;
    u8 *payload;
    descriptor[1] = 3;
    *(u32 *)(descriptor + 0x40) |= 0x40400000;
    result = func_1513D524(descriptor, kind, mode, first, 1, variant, size, channel, context);
    if (result != NULL) {
        payload = result + 0x110;
        memcpy(payload, source, size);
        payload[0x59] = selector;
        *(s32 *)(payload + 0x44) = 0;
        goto finalize;
    }
    return NULL;
finalize:
    if (result != NULL) {
        *(u32 *)&D_800DC9F0 += 1;
    }
    return result;
}

typedef struct {
    f32 width, height, farWidth, farHeight;
    f32 offset, farOffset, alpha, farAlpha, falloff;
    s32 screenX[4], screenY[4];
    u8 *attachment;
    f32 scale;
    u16 depth[4];
    u8 visibility[4], subtype;
    s8 selector;
} BillboardData;

typedef struct { u32 shift, base; } BillboardDepth;
typedef s32 (*BillboardGate)(u8 *, s16);
extern BillboardGate D_80089F90[];
extern const BillboardDepth D_80089630[];
extern f32 D_800A51FC;
extern f32 sqrtf(f32);
#pragma intrinsic (sqrtf)
f32 *func_15144B34(s32);
s32 func_15144CEC(struct17 *, f32 *, f32 *, f32 *, f32 *, u8);
void func_151D5D60(void *, s16, s32, Vtx **, u8 *);

/* Build a view-facing quad, fading it according to alignment, range and depth. */
Vtx *func_151408A4(u8 *actor, s16 view) {
    Vtx *cursor, *first;
    f32 factor;
    f32 delta[3], axisZ[1], axisY, axisX, centerX, centerY[1], centerZ;
    f32 *eye;
    f32 weight, distance, width, height, offset, fade, inverse;
    f32 dx2, dz2, widthFactor, heightFactor, upX, upY, upZ, sideX, sideZ;
    f32 horizontal, projected[2], clipZ, clipW, reciprocal;
    s32 visible;
    u8 fresh;
    f32 directionZ, directionY, directionX, length;
    s32 clear, depth;
    u16 sample;
    s16 projectedDepth[1];
    BillboardData *data;
    u8 *camera;
    const BillboardDepth *range;
    s32 top, bottom;
    s16 opacity;

    data = (BillboardData *)(actor + 0x110);
    if (*(volatile s8 *)(actor + 0x169) != -1 &&
        !D_80089F90[*(volatile s8 *)(actor + 0x169)](actor, view)) return NULL;
    data->screenX[view] = data->screenY[view] = -1;
    if (!(*(u32 *)(actor + 0x58) & 2)) goto inactive;

    visible = func_15144CEC((struct17 *)(actor + 0x34), projected, &clipZ, &clipW, &reciprocal, view);
    if (!visible) goto reject;
    camera = (u8 *)D_800BE628 + (view * 3 << 7);
    if (projected[0] < *(f32 *)(camera + 0x2C) || projected[0] > *(f32 *)(camera + 0x30) ||
        projected[1] < *(f32 *)(camera + 0x24) || projected[1] > *(f32 *)(camera + 0x28)) {
reject:
        return NULL;
    }

    eye = func_15144B34(view);
    func_151D5D60(actor + 0x100, view, 64, &cursor, &fresh);
    first = cursor;
    if (cursor) {
        if (fresh) {
            memcpy(((Vtx **)(actor + 0x100))[view], actor + 0xC0, 64);
            memcpy(((Vtx **)(actor + 0x100))[view] + 4, actor + 0xC0, 64);
        }
    } else return NULL;
#define POS(i) (((f32 *)(actor + 0x34))[i])
#define END(i) (((f32 *)(actor + 0x40))[i])
    /* Reuse the up-vector temporaries for the origin until the quad is built. */
    if (!(*(u32 *)(actor + 0x58) & 4)) {
        directionX = END(0) - (upX = POS(0));
        directionY = END(1) - (upY = POS(1));
        directionZ = END(2) - (upZ = POS(2));
        length = directionX*directionX + directionY*directionY + directionZ*directionZ;
        if (length == 0.0f) END(2) = upZ + 500.0f;
        else {
            factor = 500.0f / sqrtf(length);
            END(0) = upX + directionX*factor;
            END(1) = upY + directionY*factor;
            END(2) = upZ + directionZ*factor;
        }
        *(u32 *)(actor + 0x58) |= 4;
    }
    delta[0] = eye[0] - (upX = POS(0));
    delta[1] = eye[1] - (upY = POS(1));
    delta[2] = eye[2] - (upZ = POS(2));
    axisX = END(0) - upX;
    axisY = END(1) - upY;
    axisZ[0] = END(2) - upZ;
    weight = axisX*delta[0] + axisY*delta[1] + axisZ[0]*delta[2];
    if (weight < 0) weight = 0.0f;
    if (weight == 0 && !(*(u32 *)(actor + 0x58) & 0x10000)) return NULL;
    /* Skip quads with no horizontal direction beyond the retail tolerance. */
    if (!(fabsf(delta[0]) > 0.0001f || fabsf(delta[2]) > 0.0001f)) goto inactive;
    dx2 = delta[0]*delta[0];
    dz2 = delta[2]*delta[2];
    distance = sqrtf(dx2 + delta[1]*delta[1] + dz2);
    fade = 1.0f - data->falloff*distance;
    if (!(fade > 0.0f)) goto inactive;

    /* Decode the sampled depth before applying the per-view visibility ramp. */
    clear = 1;
    sample = data->depth[view];
    range = &D_80089630[sample >> 13];
    depth = (range->base + (((sample >> 2) & 0x7FF) << range->shift)) >> 3;
    if (*(u32 *)(actor + 0x58) & 0x10) {
        if (visible) {
            data->screenX[view] = projected[0];
            data->screenY[view] = projected[1];
            camera = (u8 *)D_800BE628 + view * 384 + D_800BE9C0 * 16;
            projectedDepth[0] = (*(s16 *)(camera + 0x4C) + clipZ*reciprocal * *(s16 *)(camera + 0x44)) * 32.0f;
        } else {
            data->screenX[view] = data->screenY[view] = -1;
            clear = 0;
            projectedDepth[0] = 0;
        }
        if (projectedDepth[0] - depth >= 31) clear = 0;
        if (clear) data->visibility[view] += (255 - data->visibility[view]) >> 3;
        else data->visibility[view] -= data->visibility[view] >> 3;
    } else data->visibility[view] = 255;
    inverse = 1.0f / distance;
    horizontal = sqrtf(dx2 + dz2);
    weight *= fade * inverse * D_800A51FC;
    offset = data->farOffset + (data->offset - data->farOffset) * weight;
    centerX = POS(0) + offset * delta[0];
    centerY[0] = POS(1) + offset * delta[1];
    centerZ = POS(2) + offset * delta[2];
    width = (data->farWidth + (data->width - data->farWidth)*weight) * data->scale;
    height = (data->farHeight + (data->height - data->farHeight)*weight) * data->scale;
    /* Scale the two axes separately and keep the original corner winding. */
    factor = 1.0f / horizontal;
    widthFactor = width * factor;
    heightFactor = height * (factor * inverse);
    upX = -delta[0] * delta[1] * heightFactor;
    upY = height * horizontal * inverse;
    sideX = -delta[2] * widthFactor;
    upZ = -delta[2] * delta[1] * heightFactor;
    sideZ = -delta[0] * widthFactor;
    cursor->v.ob[0] = upX + sideX + centerX;
    cursor->v.ob[1] = top = upY + centerY[0];
    cursor->v.ob[2] = upZ - sideZ + centerZ;
    cursor->v.flag = 0;
    cursor++;
    cursor->v.ob[0] = upX - sideX + centerX;
    cursor->v.ob[1] = top;
    cursor->v.ob[2] = upZ + sideZ + centerZ;
    cursor->v.flag = 0;
    cursor++;
    cursor->v.ob[0] = -upX - sideX + centerX;
    cursor->v.ob[1] = bottom = centerY[0] - upY;
    cursor->v.ob[2] = -upZ + sideZ + centerZ;
    cursor->v.flag = 0;
    cursor++;
    cursor->v.ob[0] = -upX + sideX + centerX;
    cursor->v.ob[1] = bottom;
    cursor->v.ob[2] = -upZ - sideZ + centerZ;
    cursor->v.flag = 0;
    opacity = (data->farAlpha + (data->alpha - data->farAlpha)*weight)*255.0f;
    actor[0x5C] = (data->visibility[view]*opacity) >> 8;
    if (data->attachment) data->attachment[0x30] = (actor[0x5C]*actor[0x2B]) >> 8;
    return first;
inactive:
    return NULL;
#undef POS
#undef END
}

void func_151411A4(struct210 *arg0) {
    func_1513CA6C(arg0);
}

void func_151411C4(struct210 *arg0) {
    func_1513CAA0(arg0);
}

typedef void (*ActorReleaseCallback16DC80)(struct210 *);
/* Release the attachment, decrement the live count, then dispatch the actor subtype. */
void func_151411E4(struct210 *actor) {
    struct210 *object;
    object = actor;
    if (*(vertex *volatile *)((u8 *)object + 0x154) != NULL) {
        func_1517E134(*(vertex *volatile *)((u8 *)object + 0x154), object);
    }
    *(u32 *)&D_800DC9F0 -= 1;
    ((ActorReleaseCallback16DC80)D_80089F9C[*(u8 *)((u8 *)object + 0x168)])(object);
}

void func_15141250(struct210 *arg0) {
    if (*(vertex *volatile *)((u8 *)arg0 + 0x154) != NULL) {
        func_1517E134(*(vertex *volatile *)((u8 *)arg0 + 0x154), arg0);
    }
    D_800DC9F0--;
    D_80089FE4[*(u8 *)((u8 *)arg0 + 0x168)](arg0);
}

void func_151412BC(void) {
    u8 *row;
    u8 *node;
    u8 *payload;
    u8 bucket;
    s32 channel;
    s32 x;
    s32 y;
    u32 flags;
    for (row = D_800DCE50; ;) {
        for (bucket = 0; bucket < 4; bucket++) {
            node = ((u8 **)row)[((s32 *)&D_800A5168)[bucket]];
            if (node != NULL) {
                do {
                    flags = *(u32 *)(node + 0x58);
                    if (flags & 0x2000) {
                        *(s16 *)(node + 0x162) = 0;
                        *(s16 *)(node + 0x160) = 0;
                        *(s16 *)(node + 0x15E) = 0;
                        *(s16 *)(node + 0x15C) = 0;
                        if (flags & 0x10) {
                            channel = 0;
                            payload = node + 0x110;
                            if (D_80082FA0 >= 0) {
                                do {
                                    x = *(s32 *)(payload + 0x24 + channel * 4);
                                    if (x >= 0 && x < D_800BE620 &&
                                        (y = *(s32 *)(payload + 0x34 + channel * 4)) >= 0 && y < D_800BE624) {
                                        *(u16 *)(payload + 0x4C + channel * 2) = (*(u16 **)&D_800BE9C4)[y * D_800BE620 + x];
                                    } else {
                                        *(u16 *)(payload + 0x4C + channel * 2) = 0x7FFF;
                                    }
                                    channel = (u8)(channel + 1);
                                } while (channel <= D_80082FA0);
                            }
                        }
                    }
                    node = *(u8 **)(node + 8);
                } while (node != NULL);
            }
        }
        row += 0x1A0;
        if (row == (u8 *)&D_800DD190) {
            break;
        }
    }
}

void func_1514143C(struct210 *object) {
    u8 *record;
    vertex **destination;

    if (object->unk154 != NULL) {
        /* IDO folds both jumps, keeping the block calculation after the null branch
         * and the first pointer reload before the X load. */
        goto locateVertexBlock;
    locateVertexBlock:
        record = (u8 *)object + 0x110;
        goto locateVertexSlot;
    locateVertexSlot:
        destination = (vertex **)(record + 0x44);
        /* A store may overlap the pointer slot. Reload it for each component. */
        (*destination)->x = object->unk34;
        (*destination)->y = object->unk38;
        (*destination)->z = object->unk3C;
    }
}

s32 func_15141478(u8 *actor) {
    typedef struct {
        f32 pivot, lower, upper, target;
        f32 timer, interval, smoothing;
    } InterpolationState;
    typedef struct {
        u8 pad[0x48];
        f32 current;
    } InterpolationPayload;
    InterpolationState *runtime;
    InterpolationPayload *payload;

    payload = (InterpolationPayload *)(actor + 0x110);
    runtime = (InterpolationState *)(actor + 0x170);
    runtime->timer -= D_800BE9A4;
    if (runtime->timer < 0.0f) {
        /* IDO evaluates each draw before loading the live interval fields.
         * Sequence those reads explicitly on native builds. */
#if defined(__GNUC__) || defined(_MSC_VER)
        f32 sample;
        sample = func_150ADA68();
        runtime->timer = sample * runtime->interval;
        if (func_150ADA20() & 3) {
            sample = func_150ADA68();
            runtime->target = sample * (runtime->pivot - runtime->lower) + runtime->lower;
        } else {
            sample = func_150ADA68();
            runtime->target = sample * (runtime->upper - runtime->pivot) + runtime->pivot;
        }
#else
        runtime->timer = runtime->interval * func_150ADA68();
        if (func_150ADA20() & 3) {
            runtime->target = runtime->lower +
                (runtime->pivot - runtime->lower) * func_150ADA68();
        } else {
            runtime->target = runtime->pivot +
                (runtime->upper - runtime->pivot) * func_150ADA68();
        }
#endif
    }
    payload->current += (runtime->target - payload->current) * runtime->smoothing;
    return 1;
}

s32 func_15141564(u8 *actor) {
    /* Sample the current phase before advancing it for the next tick. */
    f32 angle = *(f32 *)(actor + 0x178);
    u8 *base = actor + 0x170;

    *(f32 *)(actor + 0x158) = (*(f32 *)(base + 4) * sinf(angle)) + *(f32 *)(base + 0);
    *(f32 *)(base + 8) += *(f32 *)(base + 0xC) * D_800BE9A4;
    *(f32 *)(base + 8) = func_15144B68(*(f32 *)(base + 8));
    return 1;
}

s32 func_151415D4(u8 *actor) {
    u8 *runtime;
    f32 period;
    /* Rise, hold and fall use strict boundaries. Wrap only after advancing time. */
    runtime = actor + 0x170;
    if (*(f32 *)(actor + 0x17C) < *(f32 *)(actor + 0x180)) {
        *(f32 *)(actor + 0x158) = *(f32 *)(runtime + 4);
    } else if (*(f32 *)(runtime + 0xC) < *(f32 *)(runtime + 0x14)) {
        f32 factor;
        factor = *(f32 *)(runtime + 0x20) * (*(f32 *)(runtime + 0xC) - *(f32 *)(runtime + 0x10));
        *(f32 *)(actor + 0x158) = *(f32 *)(runtime + 8) * factor + *(f32 *)(runtime + 4);
    } else if (*(f32 *)(runtime + 0xC) < *(f32 *)(runtime + 0x18)) {
        *(f32 *)(actor + 0x158) = *(f32 *)(runtime + 0);
    } else {
        f32 factor;
        factor = 1.0f - *(f32 *)(runtime + 0x20) * (*(f32 *)(runtime + 0xC) - *(f32 *)(runtime + 0x18));
        *(f32 *)(actor + 0x158) = *(f32 *)(runtime + 8) * factor + *(f32 *)(runtime + 4);
    }
    period = *(f32 *)(runtime + 0x1C);
    *(f32 *)(runtime + 0xC) += D_800BE9A4;
    while (period < *(f32 *)(runtime + 0xC)) {
        *(f32 *)(runtime + 0xC) -= period;
    }
    return 1;
}

void func_151416E8(u8 *actor, u8 *event, u8 command) {
    u8 *payload;
    if (D_8008A02C[*(volatile u8 *)(actor + 0x168)] != NULL) {
        D_8008A02C[*(volatile u8 *)(actor + 0x168)](actor, event, command);
    }
    if (command == 0x22 || command == 0x24 || command == 0x25) {
        /* Retain the retail payload base using unsigned N64 address arithmetic. */
        payload = (u8 *)((u32)actor - (u32)-0x110);
        if (event[0] == payload[0x58]) {
            switch (command) {
                case 0x22: func_1516972C((struct102 *)actor); break;
                case 0x24: *(s8 *)(payload + 0x59) = -1; break;
                case 0x25: *(s8 *)(payload + 0x59) = 2; break;
            }
        }
    }
}

void func_151417C4(u8 arg0, u8 arg1) {
    u8 byte[1];
    TwoWord16DC80 tmp;

    tmp = *(TwoWord16DC80 *) D_8008A074;
    byte[0] = arg0;
    func_15169260(&tmp, 2, (s32) byte, arg1);
}

s32 func_15141818(s32 arg0, s32 arg1) {
    return 0;
}

void func_1514182C(u8 *actor, f32 *origin, f32 height, f32 scale, f32 angleX, f32 angleZ) {
    f32 dx, dy, dz;
    f32 matrix[4][4];
    func_150A8050(matrix, angleX, 0.0f, angleZ);
    matrix[3][0] = origin[0];
    matrix[3][1] = origin[1];
    matrix[3][2] = origin[2];
    func_150A7960((f32 *)matrix, 0.0f, height, 0.0f,
        (f32 *)(actor + 0x34), (f32 *)(actor + 0x38), (f32 *)(actor + 0x3C));
    dx = (*(f32 *)(actor + 0x34) - origin[0]) * scale;
    dy = (*(f32 *)(actor + 0x38) - origin[1]) * scale;
    dz = (*(f32 *)(actor + 0x3C) - origin[2]) * scale;
    *(f32 *)(actor + 0x40) = *(f32 *)(actor + 0x34) + dx * 500.0f;
    *(f32 *)(actor + 0x44) = *(f32 *)(actor + 0x38) + dy * 500.0f;
    *(f32 *)(actor + 0x48) = *(f32 *)(actor + 0x3C) + dz * 500.0f;
}

s32 func_15141928(void *arg0) {
    void *temp_v0 = *(void **)((u8 *)arg0 + 0x178);
    func_1514182C((u8 *)arg0, (f32 *)((u8 *)arg0 + 0x17C),
        *(f32 *)((u8 *)arg0 + 0x170), *(f32 *)((u8 *)arg0 + 0x174),
        *(f32 *)temp_v0, *(f32 *)((u8 *)temp_v0 + 8));
    return 1;
}
