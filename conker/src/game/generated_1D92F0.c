#include <ultra64.h>
#include "structs.h"
void func_151D9B8C(u8, f32, u8, s16 *, f32 *, s16, u8, u8, u8, u8, s32);
void func_151DAB58(u8, f32, u8, void *, u8, u8, s32);

extern f32 D_800A9D70;
s32 func_15045800(f32 *, u16, f32, void *);
u16 func_10010FFC(s32, s32, u16, s16, u8, void *);
extern f32 D_800A9D84, D_800A9D88;
f32 func_150ADA68(void);
void *func_151AE984(void *, f32, f32, f32, u8, u8);
void func_151AEAB4(f32 *position, s32 mode, s32 channel);

/* Recovered routines and remaining placeholders for asm/1D92F0.s. */

void func_151AE3A8(u8 *input);
void func_151AE0E4(u8 *actor, u8 key);
void func_151AE264(struct127 *actor);

extern f32 D_800BE9A4;

/* Each five-byte row selects two angular effects and an optional trail.
 * The intervening bytes select presets for the angular callbacks. */
typedef struct {
    f32 radius;
    s16 count;
    u16 range;
} AngularPreset1D92F0;

typedef struct {
    f32 size;
    s16 lifetime;
    f32 scale;
} TrailPreset1D92F0;

typedef struct {
    void *descriptor;
    s32 context;
    u8 color;
} AngularContext1D92F0;

typedef struct { s8 first, firstStyle, second, secondStyle, trail; } EffectRow1D92F0;
extern EffectRow1D92F0 D_800A9020[];
extern AngularPreset1D92F0 D_800A9040[], D_800A9158[];
extern TrailPreset1D92F0 D_800A925C[];
u8 func_151D8E20(void);
s32 func_150ADA20(void);
void func_1514C678(f32, f32, f32, f32, s16, s16, s16, u8, s32, f32, void *, u8);
typedef struct { f32 x, y, z; } TrailPosition151DA6F8;
void func_151DBE80(u8, f32, f32, s16, TrailPosition151DA6F8 *, void *, u8, u8, u8, s32);

void func_151ABE40(f32 *position, void *descriptor, s32 kind, u8 channel, s32 context) {
    EffectRow1D92F0 *row;
    u8 color;

    color = func_151D8E20();
    if (descriptor != NULL) {
        row = &D_800A9020[kind];
        if (row->first != -1) {
            AngularContext1D92F0 args;

            args.descriptor = descriptor;
            args.context = context;
            args.color = color;
            {
                AngularPreset1D92F0 *preset = &D_800A9040[row->first];

                func_1514C678(position[0], position[1], position[2], preset->radius, 0, 255,
                              (u32)func_150ADA20() % (preset->range + 1) + preset->count,
                              11, kind, 0.0f, &args, channel);
            }
        }
        if (row->second != -1) {
            AngularContext1D92F0 args;

            args.descriptor = descriptor;
            args.context = context;
            args.color = color;
            {
                AngularPreset1D92F0 *preset = &D_800A9158[row->second];

                func_1514C678(position[0], position[1], position[2], preset->radius, 0, 255,
                              (u32)func_150ADA20() % (preset->range + 1) + preset->count,
                              12, kind, 0.0f, &args, channel);
            }
        }
        if (row->trail != -1 && (((u8 *)descriptor)[0x1C] & 1)) {
            TrailPreset1D92F0 *trail = &D_800A925C[row->trail];

            func_151DBE80(color, trail->size, trail->scale, trail->lifetime,
                          (TrailPosition151DA6F8 *)position, (u8 *)descriptor + 4, 150, 0, channel, context);
        }
    }
}

typedef struct {
    u8 start, range;
    s16 pitch;
    u16 pitchRange;
    f32 speed, speedRange;
    s32 style, styleRange;
    s16 lifetime;
    u16 lifetimeRange;
    f32 scale, scaleRange, delta, deltaRange, chance;
} ArcPreset1D92F0;

extern s8 D_800A9021[];
extern ArcPreset1D92F0 D_800A9068[];
extern u8 D_800AB3F4[], D_800AB404[];
f32 func_151423D8(u8);
u8 *func_15147DA0(void *, void *, s32, s32, s32, s32, s32, s32, s32,
                  s32, s32, void *, s32, u8, s32);

/* Arc selector 11. Draw the optional effect before sampling the launch vector. */
s32 func_151AC078(s32 mode, s16 index, f32 x, f32 y, f32 z, f32 cx, f32 cy, f32 cz,
                  s32 yaw, s32 start, f32 radius, s32 kind, f32 scale, s32 context, u8 channel) {
    ArcPreset1D92F0 *preset = &D_800A9068[D_800A9021[kind * 5]];
    struct {
        s32 pad[2];
        f32 side, forward;
        struct {
            s32 zero, enabled, flags, count, width, alpha, height;
            u8 layer, type;
            s32 reserved;
        } render;
        struct {
            f32 scale, vx, vy, vz, delta, y;
            u8 flags, color, alpha, value;
        } motion;
        s32 reserved;
        struct {
            f32 x, y, z;
            s16 lifetime, count;
            s32 active;
            u8 unused, style;
        } request;
    } local;

    f32 speed;
    s16 pitch;
    struct {
        s32 reserved, first, second;
        s32 pad;
        f32 pitchSide, pitchValue;
    } launch;

    local.forward = func_151423D8(yaw);
    local.side = func_151423D8(yaw - 64);
    local.render.zero = 0;
    local.render.enabled = 1;
    local.render.flags = 0x160600;
    local.render.count = 1;
    local.render.width = 16;
    local.render.alpha = 128;
    local.render.height = 32;
    local.render.layer = 0;
    local.render.type = 9;
    local.request.active = 1;
    local.request.count = 1;
    local.request.x = x;
    local.motion.y = local.request.y = y;
    local.request.z = z;
    local.motion.color = D_800AB3F4[((AngularContext1D92F0 *)context)->color];
    local.motion.alpha = 255;
    local.motion.flags = (D_800AB404[((AngularContext1D92F0 *)context)->color] ? 32 : 0) | 8;

#ifndef __GNUC__
    /* Keep the flags store before the random call's delay slot in IDO. */
drawEffect:
#endif
    if (func_150ADA68() < preset->chance) {
        local.motion.flags |= 3;
        launch.second = 6;
        launch.first = 2;
    } else {
        local.motion.flags &= ~3;
        launch.second = 0;
        launch.first = 0;
    }
    local.motion.value = (u32)func_150ADA20() % (preset->range + 1) + preset->start;
    pitch = (u32)func_150ADA20() % (preset->pitchRange + 1) + preset->pitch;
    launch.pitchValue = func_151423D8(pitch);
    launch.pitchSide = func_151423D8(pitch - 64);
    speed = func_150ADA68() * preset->speedRange + preset->speed;
    local.motion.vx = speed * launch.pitchValue * local.side;
    local.motion.vy = -speed * launch.pitchSide;
    local.motion.vz = speed * launch.pitchValue * local.forward;
    local.request.style = (u32)func_150ADA20() % (preset->styleRange + 1) + preset->style;
    local.request.lifetime = (u32)func_150ADA20() % (preset->lifetimeRange + 1) + preset->lifetime;
    local.motion.scale = func_150ADA68() * preset->scaleRange + preset->scale;
    local.motion.delta = func_150ADA68() * preset->deltaRange + preset->delta;
    func_15147DA0(&local.request, &local.motion, 0, 1, 8, 0, launch.second, launch.first,
                  0, 0, 0, &local.render, (s32)((AngularContext1D92F0 *)context)->descriptor, channel, ((AngularContext1D92F0 *)context)->context);
    return 1;
}

s32 func_151AC3CC(u8 *arg0) {
    u8 *temp_v0 = *(u8 **) (arg0 + 0x98);
    s32 temp_v1 = *(s16 *) (arg0 + 0x1C) << 3;

    if (temp_v1 >= 0x100) {
        temp_v1 = 0xFF;
    }
    if (temp_v1 < *(temp_v0 + 0x1B)) {
        *(temp_v0 + 0x1B) = temp_v1;
    }
    return 1;
}

typedef struct { f32 x, y, z, velocityY, other; } ImpactMotionRecord;
u8 func_151D8E20(void);
s32 func_150ADA20(void);

/* Submit one of two impact effects and mark the captured payload handled. */
s32 func_151AC408(u8 *actor, f32 previousX, f32 previousY, f32 previousZ,
                  f32 height, void *result) {
    u8 *payload = *(u8 **)(actor + 0x98);
    ImpactMotionRecord *records = *(ImpactMotionRecord **)(actor + 0x94);
    f32 position[3];
    u8 selector;
    position[0] = records[*(s8 *)(actor + 0x2D)].x;
    position[1] = height;
    position[2] = records[*(s8 *)(actor + 0x2D)].z;
    selector = func_151D8E20();
    if (func_150ADA20() & 1) {
        func_151D9B8C(selector, *(f32 *)payload * 6.0f, payload[0x1B],
                      (s16 *)result, position, (u32)func_150ADA20() % 41u + 80,
                      1, 1, 0, actor[0xC], actor[1]);
    } else {
        func_151DAB58(selector, *(f32 *)payload * 1.5f, payload[0x1B],
                      position, 1, actor[0xC], actor[1]);
    }
    payload[0x20] = 4;
    return 1;
}

u8 func_151D8E20(void);
void func_151DBCBC(u8, f32, s16, s32, void *, u8, s32);


/* Submit the impact effect, then mark the captured payload as handled. */
s32 func_151AC550(u8 *actor, f32 previousX, f32 previousY, f32 previousZ,
                  f32 height, void *result) {
    u8 *payload = *(u8 **)(actor + 0x98);
    ImpactMotionRecord *records = *(ImpactMotionRecord **)(actor + 0x94);
    f32 position[3];
    u8 selector;

    position[0] = records[*(s8 *)(actor + 0x2D)].x;
    position[1] = height;
    position[2] = records[*(s8 *)(actor + 0x2D)].z;
    selector = func_151D8E20();
    func_151DBCBC(selector, *(f32 *)payload * 7.0f, payload[0x1B],
                  (s32)result, position, actor[0xC], actor[1]);
    payload[0x20] = 4;
    return 1;
}

typedef struct {
    s16 field00, field02;
    s16 pitch;
    u16 pitchRange;
    f32 speed, speedRange;
    s16 lifetime;
    u16 lifetimeRange;
    u8 alpha, alphaRange;
    f32 size, sizeRange, angle, angleRange, probability;
} SprayPreset;
typedef struct { s32 surface, context; u8 selector; } SpraySource;
extern SprayPreset D_800A9180[];
extern s8 D_800A9023[];
void func_15143794(s16, s16, f32, vertex *);
void *func_151D9014(void *, f32 *, u8, f32, s16, u8, f32, u8,
                    f32, f32, u8, s32, u8, u8, u8, s32);

/* Emit a wide spray particle using the selected motion and appearance preset. */
s32 func_151AC61C(s32 mode, s16 index, f32 x, f32 y, f32 z, f32 dx, f32 dy, f32 dz,
                  s16 yaw, u8 start, f32 radius, s32 kind, f32 scale, s32 context, u8 channel) {
#if defined(__sgi) && !defined(__GNUC__)
    /* Preserve the retail frame slots on either side of the vectors. */
    s32 frameTop;
#endif
    SpraySource *source = (SpraySource *)context;
    SprayPreset *preset = &D_800A9180[D_800A9023[kind * 5]];
    vertex point, velocity;
#if defined(__sgi) && !defined(__GNUC__)
    s32 frameBottom;
#else
    u32 pitchDraw, lifetimeDraw, alphaDraw;
    f32 speedDraw, angleDraw, sizeDraw, variantDraw;
#endif

    point.x = x;
    point.y = y;
    point.z = z;
#if defined(__sgi) && !defined(__GNUC__)
    func_15143794(yaw, (u32)func_150ADA20() % (preset->pitchRange + 1) + preset->pitch,
                  func_150ADA68() * preset->speedRange + preset->speed, &velocity);
    func_151D9014(&point, &velocity.x, source->selector,
                  func_150ADA68() * preset->angleRange + preset->angle,
                  (u32)func_150ADA20() % (preset->lifetimeRange + 1) + preset->lifetime,
                  (u32)func_150ADA20() % (preset->alphaRange + 1) + preset->alpha,
                  func_150ADA68() * preset->sizeRange + preset->size,
                  func_150ADA68() < preset->probability,
                  1.0f, 1.0f, 1, source->surface, 1, 0, channel, source->context);
#else
    /* Keep the IDO draw order across compilers with different argument evaluation. */
    pitchDraw = func_150ADA20();
    speedDraw = func_150ADA68();
    func_15143794(yaw, pitchDraw % (preset->pitchRange + 1) + preset->pitch,
                  speedDraw * preset->speedRange + preset->speed, &velocity);
    angleDraw = func_150ADA68();
    lifetimeDraw = func_150ADA20();
    alphaDraw = func_150ADA20();
    sizeDraw = func_150ADA68();
    variantDraw = func_150ADA68();
    func_151D9014(&point, &velocity.x, source->selector, angleDraw * preset->angleRange + preset->angle,
                  lifetimeDraw % (preset->lifetimeRange + 1) + preset->lifetime,
                  alphaDraw % (preset->alphaRange + 1) + preset->alpha,
                  sizeDraw * preset->sizeRange + preset->size, variantDraw < preset->probability,
                  1.0f, 1.0f, 1, source->surface, 1, 0, channel, source->context);
#endif
    return 1;
}

extern f32 D_800DD1D8[], D_800DD1E8[];
void func_151D5D60(void *, s16, s32, Vtx **, u8 *);
/* Generate four view-facing vertices, initializing both buffers when fresh. */
Vtx *func_151AC810(u8 *actor, s16 view) {
    Vtx *cursor, *first;
    f32 width, height, forward, side;
    u8 fresh;
    func_151D5D60(actor + 0x100, view, 0x40, &cursor, &fresh);
    first = cursor;
    if (cursor != NULL) {
        if (fresh) {
            memcpy(*(u8 **)(actor + 0x100 + view * 4), actor + 0xC0, 0x40);
            memcpy(*(u8 **)(actor + 0x100 + view * 4) + 0x40, actor + 0xC0, 0x40);
        }
    } else {
        return NULL;
    }
    width = *(f32 *)(actor + 0x4C) * *(f32 *)(actor + 0x2C);
    height = *(f32 *)(actor + 0x50) * *(f32 *)(actor + 0x30);
    forward = D_800DD1D8[view] * width;
    side = D_800DD1E8[view] * width;
    cursor[0].v.flag = 0; cursor[1].v.flag = 0; cursor[2].v.flag = 0; cursor[3].v.flag = 0;
    cursor[0].v.ob[0] = cursor[3].v.ob[0] = (s32)(*(f32 *)(actor + 0x34) + side);
    cursor[0].v.ob[1] = cursor[1].v.ob[1] = (s32)*(f32 *)(actor + 0x38);
    cursor[0].v.ob[2] = cursor[3].v.ob[2] = (s32)(*(f32 *)(actor + 0x3C) - forward);
    cursor[1].v.ob[0] = cursor[2].v.ob[0] = (s32)(*(f32 *)(actor + 0x34) - side);
    cursor[2].v.ob[1] = cursor[3].v.ob[1] = (s32)(*(f32 *)(actor + 0x38) + height);
    cursor[1].v.ob[2] = cursor[2].v.ob[2] = (s32)(*(f32 *)(actor + 0x3C) + forward);
    return first;
}

s32 func_151AC9EC(f32 *arg0) {
    f32 delta = arg0[0x4C / 4] * D_800BE9A4;

    arg0[0x2C / 4] += delta;
    arg0[0x30 / 4] += delta;
    return 1;
}

s32 func_151ACA20(u8 *arg0) {
    s32 temp_v0 = 0xFF;
    s32 temp_v1 = *(s16 *) (arg0 + 0x1C);

    if (temp_v1 < 0x10) {
        temp_v0 = (s16) (temp_v1 << 4);
    }
    if (temp_v0 < *(arg0 + 0x5C)) {
        *(arg0 + 0x5C) = temp_v0;
    }
    return 1;
}

extern u8 D_800CC2D0[];
void *func_15167A68(s32, s32, s32, s32, u8, u8);
s32 func_151ACB38(u8 *, u8 *);
void func_1516979C(void *);

/* Allocate an admitted owner record and return its 32-bit address handle. */
s32 func_151ACA60(u8 *owner, f32 scale, s32 payloadSize) {
    u8 *record;

    if (owner == NULL) {
        return 0;
    }
    record = func_15167A68(0x30, 0, (s32)((u32)payloadSize + 0x30U), 1, 0xFF, 1);
    if (record == NULL) {
        return 0;
    }
    if (func_151ACB38(owner, record + 0x18) == 0) {
        func_1516979C(record);
        return 0;
    }
    *(u8 **)(record + 0x1C) = owner;
    record[0x20] = owner[0x3B];
    *(s32 *)(record + 0x24) = (s32)((u32)owner - (u32)D_800CC2D0) / 0x32C;
    *(f32 *)(record + 0x28) = scale;
    *(s32 *)(record + 0x10) = 1;
    *(s32 *)(record + 0x14) = 0;
    return (s32)record;
}

s32 func_151ACB38(u8 *arg0, u8 *arg1) {
    s32 result = 0;

    if (arg0[0x3B] == 1) {
        *arg1 = 1;
        result = 1;
    }
    return result;
}

// Matched with guarded call-delay argument home.
void func_151ACB60(u8 *arg0) {
    s32 temp_v0 = *(s32 *) (*(u32 *) (*(u32 *) (arg0 + 0x1C) + 0x31C) + 0x9C);

    if (temp_v0 != 0) {
        func_151AE3A8(arg0);
    }
}

void func_151ACB94(u8 *arg0, s32 arg1, u8 arg2) {
    func_15169850(arg1, arg2, (s32) (arg0 + 0x1C), (s32) (arg0 + 0x20), (s32) arg0);
}

typedef struct { f32 position[3], velocity[3]; } StripPoint151ACBD4;
typedef struct {
    u8 header[0x10];
    u8 kind, padding11[3];
    f32 startX, startY, startZ, endX, endY, endZ, scale;
    s8 flags;
    u8 padding31[3];
    f32 reciprocal;
    StripPoint151ACBD4 *points;
    f32 spacing;
    u16 texture;
    u8 count, padding43;
    u32 state;
    Vtx *vertices;
    f32 time;
    u8 direction, motion;
    s16 status;
    u8 padding54[4];
} StripRecord151ACBD4;
typedef struct { u8 prefix[6]; u16 width, height; u8 tail[2]; } StripTexture151ACBD4;
extern s32 D_800BE9F0;
extern StripTexture151ACBD4 D_80090B60[];
void *allocate_memory(s32, s32, s32, s32);

/* Construct twenty motion samples and two banks of twenty four-vertex strips. */
s32 func_151ACBD4(void *descriptor, s32 extraBytes) {
    StripRecord151ACBD4 *record;

    record = func_15167A68(D_800BE9F0 == 0x2C ? 0x4E : 0x2F,
                          0, (s32)((u32)extraBytes + 0x58U), 1, 255, 1);
    if (record == NULL) {
        return 0;
    }
    memcpy((u8 *)record + 0x10, descriptor, 0x24);
    record->reciprocal = 1.0f / record->scale;
    record->state = 0;
    record->status = 0;
    record->points = allocate_memory(0x1E0, 1, 0, 0);
    {
    s32 x, y, z, endY, delta, i, count;
    x = (s32)record->startX;
    y = (s32)record->startY;
    z = (s32)record->startZ;
    endY = (s32)record->endY;
    count = record->count = 20;
    delta = (s32)((u32)y - (u32)endY);
    i = 0;
    if (count & 1) {
        record->points[i].position[0] = (f32)x;
        record->points[i].position[1] = (f32)(s32)((u32)((s32)((u32)delta * (u32)i) / 19) + (u32)endY);
        record->points[i].position[2] = (f32)z;
        record->points[i].velocity[0] = 0.0f;
        record->points[i].velocity[1] = 0.0f;
        record->points[i].velocity[2] = 0.0f;
        i++;
    }
    for (; i < count; i += 2) {
        record->points[i].position[0] = (f32)x;
        record->points[i].position[1] = (f32)(s32)((u32)((s32)((u32)delta * (u32)i) / 19) + (u32)endY);
        record->points[i].position[2] = (f32)z;
        record->points[i].velocity[0] = 0.0f;
        record->points[i].velocity[1] = 0.0f;
        record->points[i].velocity[2] = 0.0f;
        record->points[i + 1].position[0] = (f32)x;
        record->points[i + 1].position[1] = (f32)(s32)((u32)((s32)((u32)delta * (u32)(i + 1)) / 19) + (u32)endY);
        record->points[i + 1].position[2] = (f32)z;
        record->points[i + 1].velocity[0] = 0.0f;
        record->points[i + 1].velocity[1] = 0.0f;
        record->points[i + 1].velocity[2] = 0.0f;
    }
    record->spacing = (f32)(s32)((u32)y - (u32)endY) / (f32)(count - 1);
    }
    record->vertices = allocate_memory(0xA00, 1, 2, 0);
    {
    s32 i, bank, textureStep, textureHeight, shift, u1, u2, u3;
    u8 red, green, blue;
    if (D_800BE9F0 == 0xB) {
        record->texture = 55;
        shift = 4;
    } else {
        record->texture = 54;
        shift = 5;
    }
    red = green = blue = 255;
    if (D_800BE9F0 == 0x39) {
        red = 0x58;
        green = 0x4B;
        blue = 0x2C;
    }
    textureStep = D_80090B60[record->texture].width >> 2;
    textureHeight = D_80090B60[record->texture].height - 1;
    u1 = (0x100 + textureStep) << 5;
    u2 = (0x100 + textureStep * 2) << 5;
    u3 = (0x100 + textureStep * 3) << 5;
    for (bank = 0; bank < 2; bank++) {
        for (i = 0; i < 20; i++) {
            record->vertices[bank * 80 + i * 4].v.flag = 0;
            record->vertices[bank * 80 + i * 4].v.tc[0] = 0x2000;
            record->vertices[bank * 80 + i * 4].v.tc[1] = (0x100 + i * textureHeight) << shift;
            record->vertices[bank * 80 + i * 4].v.cn[0] = red;
            record->vertices[bank * 80 + i * 4].v.cn[1] = green;
            record->vertices[bank * 80 + i * 4].v.cn[2] = blue;
            record->vertices[bank * 80 + i * 4].v.cn[3] = 255;
            record->vertices[bank * 80 + i * 4 + 1].v.flag = 0;
            record->vertices[bank * 80 + i * 4 + 1].v.tc[0] = u1;
            record->vertices[bank * 80 + i * 4 + 1].v.tc[1] = (0x100 + i * textureHeight) << shift;
            record->vertices[bank * 80 + i * 4 + 1].v.cn[0] = red;
            record->vertices[bank * 80 + i * 4 + 1].v.cn[1] = green;
            record->vertices[bank * 80 + i * 4 + 1].v.cn[2] = blue;
            record->vertices[bank * 80 + i * 4 + 1].v.cn[3] = 255;
            record->vertices[bank * 80 + i * 4 + 2].v.flag = 0;
            record->vertices[bank * 80 + i * 4 + 2].v.tc[0] = u2;
            record->vertices[bank * 80 + i * 4 + 2].v.tc[1] = (0x100 + i * textureHeight) << shift;
            record->vertices[bank * 80 + i * 4 + 2].v.cn[0] = red;
            record->vertices[bank * 80 + i * 4 + 2].v.cn[1] = green;
            record->vertices[bank * 80 + i * 4 + 2].v.cn[2] = blue;
            record->vertices[bank * 80 + i * 4 + 2].v.cn[3] = 255;
            record->vertices[bank * 80 + i * 4 + 3].v.flag = 0;
            record->vertices[bank * 80 + i * 4 + 3].v.tc[0] = u3;
            record->vertices[bank * 80 + i * 4 + 3].v.tc[1] = (0x100 + i * textureHeight) << shift;
            record->vertices[bank * 80 + i * 4 + 3].v.cn[0] = red;
            record->vertices[bank * 80 + i * 4 + 3].v.cn[1] = green;
            record->vertices[bank * 80 + i * 4 + 3].v.cn[2] = blue;
            record->vertices[bank * 80 + i * 4 + 3].v.cn[3] = 255;
        }
    }
    }
    record->time = 0.0f;
    return (s32)record;
}

extern s32 D_800BE9E4;
extern f32 D_800A9278, D_800A927C, D_800A9280, D_800A9284;
extern f64 D_800A9288;
f32 fabsf(f32);
#pragma intrinsic(fabsf)
f32 func_150489B0(u8);
f32 func_15048A40(u8);
s32 func_1000F3D0(u16);
/* Full call-site words; coordinate narrowing occurs in the sound provider. */
u16 func_10010E78(s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);

/* Advance strip samples, constrain adjacent positions and submit movement audio. */
void func_151AD174(u8 *record) {
    f32 gravitySquared;
    u8 *owner, *effect;
    s32 last, selected;
    f32 position[3], velocity[3];
    f32 positions[20][3], velocities[20][3];
    f32 amplitude, trig;
    f32 smoothing[3], force[3];
    f32 movement = 0.0f;
    f32 dx, dy, dz, length;
    f32 damping, ceiling;
    f64 smoothingScale;
    s32 sample, angle;

    if (*(s16 *)(record + 0x52) != 0) {
        *(s16 *)(record + 0x52) = (s16)((u32)*(s16 *)(record + 0x52) - (u32)D_800BE9E4);
        if (*(s16 *)(record + 0x52) < 0) {
            *(s16 *)(record + 0x52) = 0;
        }
    }
    last = ((StripRecord151ACBD4 *)record)->count - 1;
    owner = (u8 *)((StripRecord151ACBD4 *)record)->state;
    if (owner != NULL) {
        effect = *(u8 **)(owner + 0x31C);
        selected = effect[0xAE];
        angle = (effect[0xAC] + (*(u16 *)(owner + 0x76) >> 8)) & 255;
        amplitude = *(f32 *)(effect + 0xA8) * D_800A9278;
        trig = func_150489B0(angle);
        ((StripRecord151ACBD4 *)record)->points[selected].velocity[0] += amplitude * trig;
        trig = func_15048A40(angle);
        ((StripRecord151ACBD4 *)record)->points[selected].velocity[2] -= amplitude * trig;
        owner = (u8 *)((StripRecord151ACBD4 *)record)->state;
        angle = (*(u16 *)(owner + 0x76) >> 8) & 255;
        amplitude = *(f32 *)(owner + 0x3C) * 19.0f;
        trig = func_150489B0(angle);
        ((StripRecord151ACBD4 *)record)->points[selected].velocity[0] += amplitude * trig;
        trig = func_15048A40(angle);
        ((StripRecord151ACBD4 *)record)->points[selected].velocity[2] -= amplitude * trig;
        ((StripRecord151ACBD4 *)record)->points[selected].velocity[1] -= 1000.0f;
        effect = *(u8 **)((u8 *)((StripRecord151ACBD4 *)record)->state + 0x31C);
        angle = effect[0xAD] - 1;
        if (angle <= 0) {
            *(f32 *)(effect + 0xA8) = 0.0f;
            angle = 0;
            effect = *(u8 **)((u8 *)((StripRecord151ACBD4 *)record)->state + 0x31C);
        }
        effect[0xAD] = angle;
    }
    if (((StripRecord151ACBD4 *)record)->time != 0.0f) {
        trig = func_150489B0(record[0x50]);
        ((StripRecord151ACBD4 *)record)->points[record[0x51]].velocity[0] -= ((StripRecord151ACBD4 *)record)->time * trig;
        trig = func_15048A40(record[0x50]);
        ((StripRecord151ACBD4 *)record)->points[record[0x51]].velocity[2] += ((StripRecord151ACBD4 *)record)->time * trig;
        ((StripRecord151ACBD4 *)record)->time *= D_800A927C;
    }
    for (sample = 0; sample < last + 1; sample++) {
        for (angle = 0; angle < 3; angle++) {
            positions[sample][angle] = ((StripRecord151ACBD4 *)record)->points[sample].position[angle];
            velocities[sample][angle] = ((StripRecord151ACBD4 *)record)->points[sample].velocity[angle];
        }
    }
    sample = last - 1;
    if (sample >= 0) {
    f32 square;
    amplitude = 9.0f;
    gravitySquared = amplitude * amplitude;
    damping = D_800A9280;
    ceiling = D_800A9284;
    smoothingScale = D_800A9288;
    do {
        for (angle = 0; angle < 3; angle++) {
            position[angle] = positions[sample][angle];
            force[angle] = position[angle] - positions[sample + 1][angle];
            velocity[angle] = ((StripRecord151ACBD4 *)record)->points[sample].velocity[angle];
        }
        dx = position[0] - positions[sample + 1][0];
        dy = position[1] - positions[sample + 1][1];
        dz = position[2] - positions[sample + 1][2];
        length = sqrtf((dx * dx + dy * dy) + dz * dz);
        trig = sqrtf(dx * dx + dz * dz);
        if (length == 0.0f) length = 1.0f;
        trig /= length;
        trig = amplitude * trig;
        square = trig * trig;
        trig = gravitySquared - square;
        if (square <= gravitySquared) trig = sqrtf(trig);
        else trig = 0.0f;
        length = trig / length;
        dx = dx * length;
        dy = dy * length;
        dz = dz * length;
        dx = 0.0f - dx;
        dy = -amplitude - dy;
        dz = 0.0f - dz;
        force[0] = dx;
        force[1] = dy;
        force[2] = dz;
        for (angle = 0; angle < 3; angle++) {
            velocity[angle] += force[angle];
            velocity[angle] *= damping;
            if (sample != 0) {
                smoothing[angle] = (positions[sample - 1][angle] + positions[sample + 1][angle]) * 0.5f - position[angle];
                velocity[angle] += (f64)smoothing[angle] * smoothingScale;
            }
            position[angle] += velocity[angle];
            if (D_800BE9F0 == 0x39 && ceiling < position[0]) position[0] = ceiling;
        }
        dz = position[2] - ((StripRecord151ACBD4 *)record)->points[sample + 1].position[2];
        dx = position[0] - ((StripRecord151ACBD4 *)record)->points[sample + 1].position[0];
        dy = position[1] - ((StripRecord151ACBD4 *)record)->points[sample + 1].position[1];
        dx = dx * dx;
        movement += fabsf(velocity[0]);
        dy = dy * dy;
        dz = dz * dz;
        movement += fabsf(velocity[2]);
        length = dx + dy;
        length = dz + length;
        length = sqrtf(length);
        if (length != 0.0f) length = ((StripRecord151ACBD4 *)record)->spacing / length;
        else length = 1.0f;
        for (angle = 0; angle < 3; angle++) {
            trig = position[angle] - ((StripRecord151ACBD4 *)record)->points[sample + 1].position[angle];
            trig *= length;
            trig += ((StripRecord151ACBD4 *)record)->points[sample + 1].position[angle];
            ((StripRecord151ACBD4 *)record)->points[sample].position[angle] = trig;
            ((StripRecord151ACBD4 *)record)->points[sample].velocity[angle] = ((StripRecord151ACBD4 *)record)->points[sample].position[angle] - positions[sample][angle];
        }
    } while (--sample >= 0);
    }
    if (movement > 250.0f && (*(u16 *)(record + 0x54) == 0 || func_1000F3D0(*(u16 *)(record + 0x54)) == 0)) {
        *(u16 *)(record + 0x54) = func_10010E78(0, (u32)func_150ADA20() % 9U + 0x507,
            30000, 0, 0, 0, (s32)position[0], (s32)position[1], (s32)position[2], 250, -0x7E0C);
    }
}


extern u8 D_800BE9C0;
extern u32 D_800D2C9C;
/* The texture helper's complete 12-byte source and eleven-word o32 interface. */
typedef struct {
    u32 unk0;
    u8 unk4, pad5;
    u16 unk6, unk8;
    u8 unkA, unkB;
} structC1D70Source;
s32 func_15094FE8(s32, structC1D70Source *, s32, u8 *,
                  s32, s32, s32, s32, s32, s32, s32);

/* Build each sample's crossed quad, then emit the textured strip display list. */
Gfx *func_151AD92C(Gfx *output, u8 *record, s32 viewport) {
    u32 width;
    u8 count;
    s32 heightMinusOne, textureShift;
    s32 sample, startT;
    f32 x, dx, dy, dz;
    f32 currentYZ[2];
    f32 negativeY, squareY, length;
    f32 normalX, normalY, normalZ;

    count = ((StripRecord151ACBD4 *)record)->count;
    heightMinusOne = D_80090B60[((StripRecord151ACBD4 *)record)->texture].height - 1;
    width = D_80090B60[((StripRecord151ACBD4 *)record)->texture].width;
    if (((StripRecord151ACBD4 *)record)->texture == 0x36) textureShift = 5;
    else textureShift = 4;
    if (count > 0) {
        sample = 0;
        do {
            StripPoint151ACBD4 *point;
            point = &((StripRecord151ACBD4 *)record)->points[sample];
            dy = point->position[1];
            currentYZ[1] = dy;
            normalX = point->position[0];
            x = normalX;
            dz = point->position[2];
            currentYZ[0] = dz;
            if (count != sample + 1) {
                dx = point[1].position[0] - normalX;
                dy = point[1].position[1] - dy;
                dz = point[1].position[2] - dz;
            } else {
                dx = 0.0f;
                dy = 1.0f;
                dz = 0.0f;
            }
            negativeY = -dy;
            squareY = negativeY * negativeY;
            length = sqrtf(dz * dz + squareY);
            if (length != 0.0f) {
                normalX = 0.0f;
                length = 1.0f / length;
                normalY = dz * length;
                normalZ = negativeY * length;
            } else {
                normalX = 100.0f;
                normalY = 0.0f;
                normalZ = 0.0f;
            }
            normalX *= 4.0f;
            normalY *= 4.0f;
            normalZ *= 4.0f;
            ((StripRecord151ACBD4 *)record)->vertices[((s32)D_800BE9C0 * count + sample) * 4].v.ob[0] = (s16)(s32)(x + normalX);
            ((StripRecord151ACBD4 *)record)->vertices[((s32)D_800BE9C0 * count + sample) * 4].v.ob[1] = (s16)(s32)(currentYZ[1] + normalY);
            ((StripRecord151ACBD4 *)record)->vertices[((s32)D_800BE9C0 * count + sample) * 4].v.ob[2] = (s16)(s32)(currentYZ[0] + normalZ);
            ((StripRecord151ACBD4 *)record)->vertices[((s32)D_800BE9C0 * count + sample) * 4 + 2].v.ob[0] = (s16)(s32)(x - normalX);
            ((StripRecord151ACBD4 *)record)->vertices[((s32)D_800BE9C0 * count + sample) * 4 + 2].v.ob[1] = (s16)(s32)(currentYZ[1] - normalY);
            length = sqrtf(squareY + dx * dx);
            ((StripRecord151ACBD4 *)record)->vertices[((s32)D_800BE9C0 * count + sample) * 4 + 2].v.ob[2] = (s16)(s32)(currentYZ[0] - normalZ);
            if (length != 0.0f) {
                normalZ = 0.0f;
                length = 1.0f / length;
                normalX = negativeY * length;
                normalY = dx * length;
            } else {
                normalX = 1.0f;
                normalZ = 1.0f;
                normalY = 0.0f;
            }
            normalX *= 4.0f;
            normalY *= 4.0f;
            normalZ *= 4.0f;
            ((StripRecord151ACBD4 *)record)->vertices[((s32)D_800BE9C0 * count + sample) * 4 + 1].v.ob[0] = (s16)(s32)(x + normalX);
            ((StripRecord151ACBD4 *)record)->vertices[((s32)D_800BE9C0 * count + sample) * 4 + 1].v.ob[1] = (s16)(s32)(currentYZ[1] + normalY);
            ((StripRecord151ACBD4 *)record)->vertices[((s32)D_800BE9C0 * count + sample) * 4 + 1].v.ob[2] = (s16)(s32)(currentYZ[0] + normalZ);
            ((StripRecord151ACBD4 *)record)->vertices[((s32)D_800BE9C0 * count + sample) * 4 + 3].v.ob[0] = (s16)(s32)(x - normalX);
            ((StripRecord151ACBD4 *)record)->vertices[((s32)D_800BE9C0 * count + sample) * 4 + 3].v.ob[1] = (s16)(s32)(currentYZ[1] - normalY);
            ((StripRecord151ACBD4 *)record)->vertices[((s32)D_800BE9C0 * count + sample) * 4 + 3].v.ob[2] = (s16)(s32)(currentYZ[0] - normalZ);
        } while (++sample != count);
    }
    gSPSetGeometryMode(output++, G_CULL_BACK);
    gSPClearGeometryMode(output++, G_CULL_FRONT);
    gSPTexture(output++, 0xFFFF, 0xFFFF, 0, G_TX_RENDERTILE, G_ON);
    gDPPipeSync(output++);
    output = (Gfx *)func_15094FE8((s32)output,
        (structC1D70Source *)&D_80090B60[((StripRecord151ACBD4 *)record)->texture],
        0, NULL, 0, 0, 0, 0, 0x100, 0x100, 0x3E);
    gDPSetCombineMode(output++, G_CC_MODULATEIA, G_CC_MODULATEIA);
    gDPSetOtherMode(output++, D_800D2C9C | 0x80000 | 0x2C0F, 0x552078);
    if (count - 1 > 0) {
        width = (u32)(width + 0x100) << 21;
        startT = 0x100;
        for (sample = 0; sample < count - 1; sample++) {
            gSPVertex(output++, &((StripRecord151ACBD4 *)record)->vertices[((s32)D_800BE9C0 * count + sample) * 4], 8, 0);
            gSP1Triangle(output++, 0, 1, 4, 0);
            gSP1Triangle(output++, 1, 5, 4, 0);
            gSP1Triangle(output++, 1, 2, 5, 0);
            gSP1Triangle(output++, 2, 6, 5, 0);
            gSP1Triangle(output++, 2, 3, 7, 0);
            gSP1Triangle(output++, 2, 7, 6, 0);
            gSPModifyVertex(output++, 0, G_MWO_POINT_ST, width | ((u32)startT << textureShift));
            gSPModifyVertex(output++, 4, G_MWO_POINT_ST, width | ((u32)(startT + heightMinusOne) << textureShift));
            gSP1Triangle(output++, 3, 0, 7, 0);
            gSP1Triangle(output++, 0, 4, 7, 0);
            if (sample == 0) {
                gSP1Triangle(output++, 2, 1, 0, 0);
                gSP1Triangle(output++, 3, 2, 0, 0);
            }
            startT += heightMinusOne;
        }
    }
    return output;
}


void func_151AE06C(u8 *arg0, u8 *arg1) {
    u8 admission;
    u8 requested;
    s32 current;

    if (func_151ACB38(arg0, &admission) != 0) {
        requested = arg1[0x1B];
        current = (*(u8 **)(arg0 + 0x31C))[0x98];
        if (current == 0) {
            func_151AE0E4(arg0, requested);
            return;
        }
        /* Both selectors are bytes. XOR keeps the retail branch operand order. */
        if ((requested ^ current) == 0) {
            return;
        }
        func_151AE264((struct127 *)arg0);
        func_151AE0E4(arg0, requested);
    }
}

typedef struct {
    u8 reserved00[4];
    f32 value;
    u8 reserved08[0x10];
} CurveKnot1D92F0;
typedef struct {
    u8 reserved00[0x38];
    CurveKnot1D92F0 *knots;
    u8 reserved3C[6];
    u8 count;
} CurveProgress1D92F0;

struct LookupNode1D92F0;
struct LookupNode1D92F0 *func_151AE590(u8 key);
void func_151AE2BC(f32 *, CurveProgress1D92F0 *, f32, f32, f32);
extern f32 D_800A9290;

/* Attach an eligible actor to the nearby selected motion-sample strip. */
void func_151AE0E4(u8 *actor, u8 key) {
    StripRecord151ACBD4 *record;
    f32 position[3];
    f32 dx, dy, dz;
    s32 index;

    record = (StripRecord151ACBD4 *)func_151AE590(key);
    if (record == NULL) {
        for (;;) {
        }
    }
    if (record->status == 0 && actor[0x1CA] != 0 && actor[0x104] == 0) {
        func_151AE2BC((f32 *)(*(u8 **)(actor + 0x31C) + 0xA0),
                     (CurveProgress1D92F0 *)record,
                     *(f32 *)(actor + 0x14), *(f32 *)(actor + 0x18),
                     *(f32 *)(actor + 0x1C));
        index = (s32)(*(f32 *)(*(u8 **)(actor + 0x31C) + 0xA0)
                     * (f32)(record->count - (s32)(140.0f / record->spacing) - 1));
        position[0] = record->points[index].position[0];
        position[1] = record->points[index].position[1];
        position[2] = record->points[index].position[2];
        dx = position[0] - *(f32 *)(actor + 0x14);
        dy = position[1] - *(f32 *)(actor + 0x18);
        dz = position[2] - *(f32 *)(actor + 0x1C);
        if (!(D_800A9290 < dz * dz + (dx * dx + dy * dy))) {
            (*(u8 **)(actor + 0x31C))[0x98] = key;
            actor[0x8A] = 0x12;
            *(StripRecord151ACBD4 **)(*(u8 **)(actor + 0x31C) + 0x9C) = record;
            record->state = (u32)actor;
        }
    }
}


extern f32 D_800A9294;

/* Preserve the motion on the strip before detaching the actor. */
void func_151AE264(struct127 *actor) {
    StripRecord151ACBD4 *strip = *(StripRecord151ACBD4 **)((u8 *)actor->unk31C + 0x9C);

    f32 speed = actor->xz_velocity * D_800A9294;
    strip->time = speed;
    strip->direction = actor->unk76 >> 8;
    strip->motion = ((u8 *)actor->unk31C)[0xAE];
    strip->status = 20;
    strip->state = 0;
    ((u8 *)actor->unk31C)[0x98] = 0;
    *(StripRecord151ACBD4 **)((u8 *)actor->unk31C + 0x9C) = NULL;
}

/* Locate the height segment and publish its normalized curve progress. */
void func_151AE2BC(f32 *output, CurveProgress1D92F0 *curve,
                  f32 x, f32 height, f32 z) {
    s32 count = curve->count;
    s32 index = 0;
    CurveKnot1D92F0 *knot;

    if ((count - 1) > 0) {
        knot = curve->knots;
        do {
            if (height <= knot->value) break;
            index++;
            knot++;
        } while (index < (count - 1));
    }
    if (index >= count - 2) {
        *output = 1.0f;
        return;
    }
    if (index == 0) {
        *output = 0.0f;
        return;
    }
    {
        f32 fraction;
        knot = &curve->knots[index];
        fraction = knot->value - knot[-1].value;
        if (fraction != 0.0f) fraction = (height - knot[-1].value) / fraction;
        else fraction = 0.0f;
        *output = (f32)(index - 1) / (f32)(count - 3) + fraction / (f32)(count - 1);
    }
}

s32 func_15143E08(u8 *actor);
f32 func_151423D8(u8 angle);

/* Follow the attached strip segment and apply the heading-relative offset. */
void func_151AE3A8(u8 *input) {
    /* Preserve the sample snapshots and values captured across providers. */
    struct {
        f32 next[3];
        f32 first[3];
        u8 reserved18[0x14];
        f32 side;
        u8 reserved30[3];
        u8 angle;
        StripRecord151ACBD4 *record;
        u8 *actor;
        u8 reserved3C[0x10];
        f32 newY;
        u8 reserved50[8];
        f32 oldY, oldZ;
    } local;
    f32 forward, along, scale, oldX, progress;
    f32 baseX, baseZ, offsetX, offsetZ;
    u8 *child, *actor;
    StripRecord151ACBD4 *record;
    s32 steps, index, byteOffset;

    local.actor = *(u8 **)(input + 0x1C);
    local.record = *(StripRecord151ACBD4 **)(*(u8 **)(local.actor + 0x31C) + 0x9C);
    local.angle = func_15143E08(local.actor) - 0x80;
    local.side = func_151423D8((local.angle - 0x40) & 0xFF);
    forward = func_151423D8(local.angle);
    actor = local.actor;
    record = local.record;
    child = *(u8 **)(actor + 0x31C);
    local.oldY = *(f32 *)(actor + 0x18);
    oldX = *(f32 *)(actor + 0x14);
    scale = *(f32 *)(input + 0x28);
    progress = *(f32 *)(child + 0xA0);
    local.oldZ = *(f32 *)(actor + 0x1C);
    steps = (s32)(140.0f / record->spacing);
    index = (s32)((f32)(record->count - steps - 1) * progress);
    child[0xAE] = index;
    byteOffset = index * 24;
    local.first[0] = *(f32 *)((u8 *)record->points + byteOffset);
    along = (f32)(record->count - steps - 1) * progress - (f32)index;
    local.first[1] = *(f32 *)((u8 *)record->points + byteOffset + 4);
    local.first[2] = *(f32 *)((u8 *)record->points + byteOffset + 8);
    local.next[0] = *(f32 *)((u8 *)record->points + byteOffset + 24);
    local.next[1] = *(f32 *)((u8 *)record->points + byteOffset + 28);
    local.next[2] = *(f32 *)((u8 *)record->points + byteOffset + 32);
    baseX = (local.next[0] - local.first[0]) * along + local.first[0];
    local.newY = (local.next[1] - local.first[1]) * along + local.first[1];
    baseZ = (local.next[2] - local.first[2]) * along + local.first[2];
    offsetX = scale * local.side;
    offsetZ = scale * forward;
    baseX += offsetX;
    baseZ += offsetZ;
    *(f32 *)(actor + 0x14) = (baseX - oldX) + oldX;
    *(f32 *)(actor + 0x18) = (local.newY - local.oldY) + local.oldY;
    *(f32 *)(actor + 0x1C) = (baseZ - local.oldZ) + local.oldZ;
}


/* Only selected head cells and the node's link/key prefix are known here. */
typedef struct LookupNode1D92F0 LookupNode1D92F0;
struct LookupNode1D92F0 {
    u8 reserved00[8];
    LookupNode1D92F0 *next;
    u8 reserved0C[4];
    u8 key;
};
typedef struct {
    LookupNode1D92F0 *cells[104];
} LookupRow1D92F0;

extern u8 D_800DCE50[0x340];
extern s32 D_800A9270[2];

/* Search selected columns first, scanning both rows before the next column. */
LookupNode1D92F0 *func_151AE590(u8 key) {
    LookupNode1D92F0 *node, *next;
    u8 outer, row;
    s32 column;

    outer = 0;
    do {
        column = D_800A9270[outer];
        row = 0;
        do {
            node = ((LookupRow1D92F0 *)D_800DCE50)[row].cells[column];
            while (node != NULL) {
                next = node->next;
                if (key == node->key) return node;
                node = next;
            }
            row++;
        } while (row < 2);
        outer++;
    } while (outer < 2);
    return NULL;
}

/* Clear or exchange the tracked slot when the event matches it. */
void func_151AE640(u8 *owner, s32 *event, u8 command) {
    s32 value;

    if (command == 0) {
        value = event[0];
        if (value != *(s32 *)(owner + 0x44)) {
            goto clearDone;
        }
        *(s32 *)(owner + 0x44) = 0;
    clearDone:
        return;
    } else if (command == 0x2D) {
        value = event[0];
        if (value == *(s32 *)(owner + 0x44)) {
            *(s32 *)(owner + 0x44) = event[1];
            return;
        } else if (event[1] == *(s32 *)(owner + 0x44)) {
            *(s32 *)(owner + 0x44) = value;
        }
    }
}

/* Probe below the attached actor, submit an effect, and start its hit sound. */
void func_151AE6B0(u8 *input) {
    u8 *owner = input;
    f32 position[3];
    u8 *actor;

    actor = *(u8 **)(owner + 0x18);
    position[0] = *(f32 *)(actor + 0x14);
    if (D_800A9D70 < *(f32 *)(actor + 0x118)) {
        position[1] = *(f32 *)(actor + 0x118) + 100.0f;
    } else {
        position[1] = *(f32 *)(actor + 0x18) + 150.0f;
    }
    position[2] = *(f32 *)(actor + 0x1C);
    if (func_15045800(position, 0, position[1] - 300.0f, owner + 0x34)) {
        position[1] = *(f32 *)(owner + 0x34);
        func_151ABE40(position, owner + 0x34, 5, owner[0xC], owner[1]);
        func_10010FFC(0, 0x11, 0x5208, 0, 0, actor);
    }
}

typedef struct {
    u32 zero0, zero4;
    u8 ownerIdentity, reserved09[3];
    u8 *owner;
    u8 attachment, reserved11[3];
    f32 vector[3];
    f32 value20, value24;
    s16 duration;
    u8 flags, kind;
    s8 callback;
    u8 mode;
} OwnerEffectDescriptor1D92F0;

extern f32 D_800A9DCC, D_800A9DD0;
void func_1516962C(s32, void *, u8);
void *func_1513418C(void *, s32, u8, s32);

extern f32 D_800A9D80;

/* Notify the owner, then submit an attached effect with the selected lifetime. */
void *func_151AE7B0(u8 *owner, f32 scale, s16 duration, u8 selector, s32 category) {
    void *created;
    OwnerEffectDescriptor1D92F0 descriptor;

    if (owner == NULL) {
        return NULL;
    }
    func_1516962C(40, owner, 17);
    descriptor.zero0 = 0;
    descriptor.zero4 = 0;
    descriptor.ownerIdentity = owner[0x3B];
    descriptor.owner = owner;
    descriptor.attachment = 1;
    descriptor.vector[0] = 0.0f;
    descriptor.vector[1] = 0.0f;
    descriptor.vector[2] = 0.0f;
    descriptor.value20 = D_800A9D80;
    descriptor.value24 = scale;
    descriptor.flags = 2;
    if (duration != 0) {
        descriptor.duration = duration;
        descriptor.flags = 6;
    } else {
        descriptor.duration = 300;
    }
    descriptor.kind = 6;
    descriptor.callback = -1;
    descriptor.mode = 5;
    created = func_1513418C(&descriptor, 0, selector, category);
    return created;
}

/* Route a position and raw effect payload through a random constructor. */
void func_151AE890(f32 x, f32 y, f32 z, f32 effectX,
                   f32 effectY, f32 effectZ, u8 *actor) {
    f32 position[3];
    f32 sample;

    position[0] = x;
    position[1] = y;
    position[2] = z;
    sample = func_150ADA68();
    if (sample < D_800A9D84) {
        return;
    }
    if (sample < 0.25f) {
        s32 flag = 0.0f < func_150ADA68() ? 1 : 0;
        func_151AEAB4(position, flag, actor[0xC]);
    } else {
        s32 flag = D_800A9D88 < func_150ADA68() ? 1 : 0;
        func_151AE984(position, effectX, effectY,
                      effectZ, flag, actor[0xC]);
    }
}

extern f32 D_800A9D8C, D_800A9D90, D_800A9D94;
s32 func_150ADA20(void);

/* Construct a randomized effect from three incoming floating-point values. */
void *func_151AE984(void *position, f32 x, f32 y, f32 z,
                    u8 mode, u8 selector) {
    f32 velocity[3];
    f32 first, second;
    u32 firstValue, secondValue;

    velocity[0] = -x * D_800A9D8C;
    velocity[1] = -y * D_800A9D8C;
    velocity[2] = -z * D_800A9D8C;
    first = func_150ADA68();
    firstValue = func_150ADA20();
    secondValue = func_150ADA20();
    second = func_150ADA68();
    return func_151D9014(position, velocity, 0,
        first * D_800A9D90 + D_800A9D94,
        firstValue % 31U + 60, secondValue % 101U + 155,
        second * 219.0f + 77.0f, mode, 1.0f, 1.0f,
        0, 0, 1, 0, selector, 1);
}

extern f32 D_800A9D98, D_800A9D9C, D_800A9DA0, D_800A9DA4;
u8 *func_151DA6F8(void *, void *, f32, s16, u8, f32, s32, u8,
                    f32, f32, u8, u8, s32, s16, s16, s32, u8, s32);

/* Emit a trail effect with randomized direction, speed and lifetime. */
void func_151AEAB4(f32 *position, s32 mode, s32 channel) {
    /* Retain captured random values and the submitted velocity snapshot. */
    struct {
        f32 firstSample;
        u32 firstValue, secondValue;
        f32 secondSample;
        u8 reserved10[4];
        f32 pitchQuarter, pitchValue, azimuthQuarter, azimuthValue;
        u8 reserved24[6];
        u8 pitch, azimuth;
        f32 velocity[3];
    } local;
    u32 lastValue;
    f32 speed, horizontal;

    local.azimuth = func_150ADA20();
    local.pitch = ((u32)func_150ADA20() & 0x7F) - 0x3F;
    local.azimuthValue = func_151423D8(local.azimuth);
    local.azimuthQuarter = func_151423D8((local.azimuth - 0x40) & 0xFF);
    local.pitchValue = func_151423D8(local.pitch);
    local.pitchQuarter = func_151423D8((local.pitch - 0x40) & 0xFF);
    speed = (func_150ADA68() * 80.0f + 20.0f) * D_800A9D98;
    horizontal = speed * local.pitchValue;
    local.velocity[0] = horizontal * local.azimuthQuarter;
    local.velocity[1] = -speed * local.pitchQuarter;
    local.velocity[2] = horizontal * local.azimuthValue;
    local.firstSample = func_150ADA68();
    local.firstValue = func_150ADA20();
    local.secondValue = func_150ADA20();
    local.secondSample = func_150ADA68();
    lastValue = func_150ADA20();
    func_151DA6F8(position, local.velocity,
        local.firstSample * D_800A9D9C + D_800A9DA0,
        local.firstValue % 41U + 60, local.secondValue % 101U + 155,
        local.secondSample * 4.0f + D_800A9DA4, lastValue % 5U + 3,
        (u8)mode, 1.0f, 1.0f, 0, 0, 0, 0x10, 0xF, 0, (u8)channel, 1);
}


typedef struct HeightResult71820 {
    f32 height; s16 vertices[9]; s16 pad16; u32 metadata;
    u8 flags, state; u16 pad1E; s32 value;
} HeightResult71820;
typedef struct HeightActor71820 HeightActor71820;
typedef struct { s16 firstAngleBase, firstAngleRange, secondAngleBase, secondAngleRange; } ActorTrailAngles151B01B8;
typedef struct {
    f32 position[3], timeBase, timeRange, scaleBase, scaleRange, radiusBase, radiusRange;
    s16 countBase, countRange, requestSelectorBase, requestSelectorRange;
    s16 durationBase, durationRange, modeBase, modeRange;
    u8 selector, private35[3]; f32 opaqueChance; s16 firstValue, secondValue; s32 requestValue;
} ActorTrail151B01B8;
void func_1504715C(HeightResult71820 *, HeightActor71820 *);
void func_15153F18(void *, void *, s32, s32, s32);
void func_15143874(s16, f32, f32 *, f32 *);
s32 func_15046C80(f32 *, u16, f32, HeightResult71820 *);
void *func_15136698(f32, f32, u8, u8, s16, s16 *, vertex *, s32, s32, u8, s32);

extern f32 D_800A9DA8, D_800A9DAC, D_800A9DB0, D_800A9DB4, D_800A9DB8;
extern f32 D_800A9DBC, D_800A9DC0, D_800A9DC4, D_800A9DC8;

/* Scatter impacts around the actor, stopping at the first rejected surface. */
void func_151AECA0(struct127 *actor, u8 slot, s32 context) {
    HeightResult71820 ground;
    ActorTrail151B01B8 trail;
    ActorTrailAngles151B01B8 angles;
    s32 reserved;
    vertex probe, point, center;
    vertex centerProbe;
    s32 count;
    u8 pad[52]; /* Retain the retail outgoing argument and spill layout. */

    if (actor == NULL) return;
    func_1504715C(&ground, (HeightActor71820 *)actor);
    trail.position[0] = actor->x_position;
    trail.position[1] = actor->y_position;
    trail.position[2] = actor->z_position;
    trail.timeBase = D_800A9DA8;
    trail.timeRange = D_800A9DAC;
    trail.scaleBase = D_800A9DB0;
    trail.scaleRange = D_800A9DB4;
    trail.radiusBase = 18.0f;
    trail.radiusRange = D_800A9DB8;
    trail.countBase = 10;
    trail.countRange = 0;
    angles.firstAngleBase = 0;
    angles.firstAngleRange = 255;
    angles.secondAngleBase = -63;
    angles.secondAngleRange = 45;
    trail.requestSelectorBase = 3;
    trail.requestSelectorRange = 2;
    trail.durationBase = 40;
    trail.durationRange = 20;
    trail.modeBase = 155;
    trail.modeRange = 100;
    trail.opaqueChance = 0.5f;
    trail.firstValue = 16;
    trail.secondValue = 15;
    trail.requestValue = 0;
    trail.selector = 0;
    func_15153F18(&angles, &trail, (s32)&ground, 255, 1);

    count = (u32)func_150ADA20() % 6U + 7;
    probe.y = actor->y_position + 100.0f;
    while (count) {
        {
            u32 angle = func_150ADA20();
            func_15143874(angle & 255, func_150ADA68() * 59.0f + 90.0f, &point.x, &point.z);
        }
        point.x += actor->x_position;
        point.z += actor->z_position;
        probe.x = point.x;
        probe.z = point.z;
        if (!func_15046C80(&probe.x, 0, actor->y_position - 500.0f, &ground) || ground.state == 3) return;
        point.y = ground.height + 10.0f;
        if (func_150ADA20() & 1) {
            f32 draw = func_150ADA68();
            func_151D9B8C(0, draw * 4.5f + 15.0f, (u8)(func_150ADA68() * 100.0f + 155.0f),
                          ground.vertices, &point.x, 100, 0, 1, 0, slot, context);
        } else {
            f32 draw = func_150ADA68();
            func_151DAB58(0, draw * D_800A9DBC + D_800A9DC0, (u8)(func_150ADA68() * 100.0f + 155.0f),
                          &point, 1, slot, context);
        }
        count--;
    }

    center.x = actor->x_position;
    center.y = actor->y_position;
    center.z = actor->z_position;
    centerProbe.x = center.x;
    centerProbe.y = center.y + 100.0f;
    centerProbe.z = center.z;
    if (!func_15046C80(&centerProbe.x, 0, center.y - 500.0f, &ground) || ground.state == 3) return;
    center.y = ground.height + 10.0f;
    /* Draw size, growth, colors and lifetime in retail order. */
    {
        f32 size = func_150ADA68();
        f32 growth = func_150ADA68();
        u32 red = func_150ADA20();
        u32 green = func_150ADA20();
        u32 duration = func_150ADA20();
        func_15136698((size * 30.0f + 90.0f) * D_800A9DC4,
                      (growth * 103.0f + 103.0f) * D_800A9DC8,
                      red % 101U + 155, green % 101U + 100,
                      duration % 56U + 70, ground.vertices, &center, 0, 1, slot, context);
    }
}

/* Notify the owner before constructing its attached effect descriptor. */
void *func_151AF270(u8 *owner, u8 selector, s32 category) {
    void *created;
    OwnerEffectDescriptor1D92F0 descriptor;

    if (owner == NULL) {
        return NULL;
    }
    func_1516962C(40, owner, 22);
    descriptor.zero0 = 0;
    descriptor.zero4 = 0;
    descriptor.ownerIdentity = owner[0x3B];
    descriptor.owner = owner;
    descriptor.attachment = 1;
    descriptor.vector[0] = 0.0f;
    descriptor.vector[1] = 0.0f;
    descriptor.vector[2] = 0.0f;
    descriptor.value20 = D_800A9DCC;
    descriptor.value24 = D_800A9DD0;
    descriptor.flags = 6;
    descriptor.duration = 320;
    descriptor.kind = 10;
    descriptor.callback = -1;
    descriptor.mode = 9;
    created = func_1513418C(&descriptor, 0, selector, category);
    return created;
}

void *func_151AF388(f32 *, f32, f32, f32, u8);

void func_151AF338(f32 arg0, f32 arg1, f32 arg2, f32 arg3, f32 arg4,
                   f32 arg5, u8 *arg6) {
    f32 position[3];

    position[0] = arg0;
    position[1] = arg1;
    position[2] = arg2;
    func_151AF388(position, arg3, arg4, arg5, arg6[0xC]);
}

extern f32 D_800A9DD4, D_800A9DD8, D_800A9DDC, D_800A9DE0;
/* Spawn an effect using a reversed velocity and five ordered random samples. */
void *func_151AF388(f32 *position, f32 x, f32 y, f32 z, u8 selector) {
    f32 size;
    f32 velocity[3];
    f32 scale = D_800A9DD4;
    f32 second;
    u32 alpha, duration;
    f32 first;
    u8 variant;
    velocity[0] = -x * scale;
    velocity[1] = -y * scale;
    velocity[2] = -z * scale;
    if (func_150ADA20() & 1) {
        variant = 1;
    } else {
        variant = 0;
    }
    first = func_150ADA68();
    duration = (u32)func_150ADA20();
    alpha = (u32)func_150ADA20();
    second = func_150ADA68();
    size = D_800A9DD8;
    return func_151D9014(position, velocity, 0,
        first * D_800A9DDC + D_800A9DE0,
        (duration & 15U) + 10, alpha % 45U + 137,
        second * 202.0f + 142.0f, variant,
        size, size, 0, 0, 1, 0, selector, 1);
}

/* Note 362: original ROM blood effect and dependencies. */
typedef struct {
    u8 joint;
    u8 reserved[3];
    f32 first[3];
    f32 second[3];
} JointPair151AF4D0;

extern JointPair151AF4D0 D_800A9DF0[];
extern f32 D_800AA0E4;
void func_15143134(f32 *, f32 *, u8 *);
void func_15135DD0(f32 *, f32 *, f32, u8, s32);

/* Transform the selected pair through the same joint before sampling the effect multiplier. */
void func_151AF4D0(u8 *actor, u8 index, u8 channel, s32 context) {
    f32 first[3];
    f32 second[3];
    u8 *matrix;
    u8 (*palette)[64];
    JointPair151AF4D0 *pair;

    if (actor != NULL && (palette = *(u8 (**)[64])(actor + 0x1D4)) != NULL && (actor[0x74] & 15) != 15) {
        pair = &D_800A9DF0[index];
        matrix = palette[pair->joint];
        func_15143134(pair->first, first, matrix);
        func_15143134(pair->second, second, matrix);
        func_15135DD0(first, second, (func_150ADA68() * 170.0f + 71.0f) * D_800AA0E4, channel, context);
    }
}
