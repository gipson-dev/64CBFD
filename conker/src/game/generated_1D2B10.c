#include <ultra64.h>
#include "structs.h"
void func_100111C8(u16 arg0);
void func_151A5D2C();

/* Region effects and actor callbacks from asm/1D2B10.s. */

typedef struct {
    f32 height;
    s16 vertices[9], reserved16;
    u32 metadata;
    u8 flags, state;
    u16 reserved1E;
    s32 value;
} RegionHeight151A5660;
typedef struct { f32 x, y, z; } RegionPosition151A5660;
/* Partial source view: the producer also reads flags/index through +0x1B. */
typedef struct {
    s16 x, y, z, radius, height, secondRadius;
    u8 reserved0C[4];
    f32 angle;
    u8 disabled, mode, reserved16[2];
} RegionSource151A5660;
typedef struct {
    RegionSource151A5660 *source;
    f32 rate, scale, accumulator, value10;
    f32 horizontalBase, horizontalRange, verticalBase, verticalRange;
    s16 lifetimeBase, lifetimeRange;
    f32 value28, range2C, value30, range34, value38, range3C;
    u8 queryHeight, byteBase, byteRange, reserved43;
    u8 reserved44[4];
    RegionHeight151A5660 heightResult;
    s16 *viewMask;
} RegionState151A5660;
typedef struct {
    RegionPosition151A5660 position;
    f32 value0C, value10, value14, value18, value1C;
    u16 field20, field22;
    s16 lifetime;
    u8 field26, field27, field28, field29;
    s16 field2A;
    u8 value2C, field2D, field2E, field2F;
    u32 field30;
    u8 field34, reserved35[3];
    f32 value38, value3C, value40, value44;
} RegionPacket151A5660;
extern f32 D_800BE9A4, D_800A8D80, D_800A8D84, D_800A8D88;
extern f32 D_800A8D8C, D_800A8D90, D_800A8D94;
u8 func_151464B8(s16 *);
s32 func_150ADA20(void);
f32 func_150ADA68(void);
f32 func_151423D8(u8);
s32 func_15046C80(RegionPosition151A5660 *, u16, f32, RegionHeight151A5660 *);
void *func_15149550(RegionPacket151A5660 *, u8, u8, s32, u8, s32);

/* Sample a region and emit repeatedly while its accumulator exceeds one. */
void func_151A5660(u8 *owner) {
    s32 heightAccepted;
    RegionPacket151A5660 packet;
    RegionState151A5660 *state = (RegionState151A5660 *)(owner + 0x28);
    f32 lower, upper, cosine2, sine2, firstOffset2, secondOffset;
    f32 cosine0, sine0, radius0, cosine1, sine1, radius1;
    f32 horizontal, vertical;
    u8 angle;
    s32 randomWord;
    RegionPosition151A5660 query;

    if (state->source == NULL) {
        *(s16 *)(owner + 0xE) = -1;
        return;
    }
    if (state->source->disabled == 1) return;
    if (state->viewMask != NULL && func_151464B8(state->viewMask)) return;
    state->accumulator += (state->scale * state->rate) * D_800BE9A4;
    if (1.0f < state->accumulator) {
        packet.field20 = 0x6231;
        packet.field22 = 0x1A4D;
        packet.field26 = 0;
        packet.field27 = 0;
        packet.field28 = 0;
        packet.field29 = 255;
        packet.field2A = 1;
        packet.field2D = 255;
        packet.field30 = 0;
        packet.field2E = 0;
        packet.field2F = 0;
        packet.field34 = 16;
        packet.value3C = state->value10;
        do {
            switch (state->source->mode & 3) {
            case 2:
                angle = (u8)(u32)(state->source->angle * D_800A8D80);
                cosine2 = func_151423D8((u8)(angle - 64));
                sine2 = func_151423D8((u8)angle);
                /* IDO reloads each radius after its draw. Sequence those loads explicitly on other compilers. */
#if defined(__sgi) && !defined(__GNUC__)
                firstOffset2 = func_150ADA68() * ((f32)state->source->radius + (f32)state->source->radius) + (f32)-state->source->radius;
                secondOffset = func_150ADA68() * ((f32)state->source->secondRadius + (f32)state->source->secondRadius) + (f32)-state->source->secondRadius;
#else
                firstOffset2 = func_150ADA68();
                firstOffset2 = firstOffset2 * ((f32)state->source->radius + (f32)state->source->radius) + (f32)-state->source->radius;
                secondOffset = func_150ADA68();
                secondOffset = secondOffset * ((f32)state->source->secondRadius + (f32)state->source->secondRadius) + (f32)-state->source->secondRadius;
#endif
                packet.position.x = (f32)state->source->x + (firstOffset2 * sine2 + secondOffset * cosine2);
                packet.position.z = (f32)state->source->z + (secondOffset * sine2 - firstOffset2 * cosine2);
                /* Keep the query flag read in the branch delay slot after both bounds. */
                upper = (f32)(state->source->y + state->source->height);
                lower = (f32)(state->source->y - state->source->height);
                goto finishBoxBounds;
finishBoxBounds:
                break;
            case 0:
                angle = (u32)func_150ADA20() & 255;
                cosine0 = func_151423D8((u8)(angle - 64));
                sine0 = func_151423D8((u8)angle);
                radius0 = func_150ADA68() * (f32)state->source->radius;
                packet.position.x = (f32)state->source->x + radius0 * sine0;
                packet.position.z = (f32)state->source->z - radius0 * cosine0;
                upper = (f32)(state->source->y + state->source->height);
                lower = (f32)state->source->y;
                goto finishBaseBounds;
finishBaseBounds:
                break;
            case 1:
                angle = (u32)func_150ADA20() & 255;
                cosine1 = func_151423D8((u8)(angle - 64));
                sine1 = func_151423D8((u8)angle);
                radius1 = func_150ADA68() * (f32)state->source->radius;
                packet.position.x = (f32)state->source->x + radius1 * sine1;
                packet.position.z = (f32)state->source->z - radius1 * cosine1;
                upper = (f32)(state->source->y + state->source->height);
                lower = (f32)(state->source->y - state->source->height);
                break;
            default:
                packet.position.x = (f32)state->source->x;
                packet.position.z = (f32)state->source->z;
                upper = (f32)(state->source->y + state->source->height);
                lower = (f32)(state->source->y - state->source->height);
                break;
            }
            if (state->queryHeight) {
                query.x = packet.position.x;
                query.y = upper;
                query.z = packet.position.z;
                heightAccepted = func_15046C80(&query, 0, lower, &state->heightResult);
                if (heightAccepted) {
                    packet.position.y = state->heightResult.height;
                } else {
                    packet.position.y = lower;
                    /* Store the fallback before branching past the no-query path. */
                    goto finishFallback;
finishFallback:
                    ;
                }
            } else {
                packet.position.y = lower;
            }
            horizontal = func_150ADA68() * state->horizontalRange + state->horizontalBase;
            vertical = func_150ADA68() * state->verticalRange + state->verticalBase;
            packet.value0C = D_800A8D84 * horizontal;
            packet.value14 = D_800A8D88 * horizontal;
            packet.value10 = D_800A8D8C * vertical;
            packet.value18 = D_800A8D90 * vertical;
            packet.value1C = D_800A8D94 * vertical;
            /* Keep the full draw for the unsigned remainder. */
            randomWord = func_150ADA20();
            packet.lifetime = (u32)randomWord % (state->lifetimeRange + 1) + state->lifetimeBase;
            packet.value38 = func_150ADA68() * state->range2C + state->value28;
            packet.value40 = func_150ADA68() * state->range34 + state->value30;
            packet.value44 = func_150ADA68() * state->range3C + state->value38;
            randomWord = func_150ADA20();
            packet.value2C = (u32)randomWord % (state->byteRange + 1) + state->byteBase;
            func_15149550(&packet, 10, 0, 0, owner[0xC], owner[1]);
            state->accumulator -= 1.0f;
        } while (1.0f < state->accumulator);
    }
}


void func_151A5CAC(u8 *arg0) {
    if (*(volatile u16 *) (arg0 + 0x6C) != 0) {
        func_151A5D2C(*(volatile u16 *) (arg0 + 0x6C));
    }
    func_1514933C(arg0);
}

void func_151A5CEC(u8 *arg0) {
    if (*(volatile u16 *) (arg0 + 0x6C) != 0) {
        func_151A5D2C(*(volatile u16 *) (arg0 + 0x6C));
    }
    func_15149368(arg0);
}

void func_151A5D2C(arg0)
u16 arg0;
{
    func_100111C8(arg0);
}

struct210 *func_1513C650(s32, u8, u8, s32, f32, f32, f32, f32, f32,
                        u8, u8, s32, s32, s32, u8, s32);

typedef struct {
    u32 flags;
    s16 lifetime;
    u8 category, field07;
    s32 field08, step;
    u8 color[4];
    u8 field14, field15, field16, field17;
    s32 resource, reserved1C;
    u8 field20, reserved21;
    s16 field22, field24;
} RegionBurst1D2B10;

/* Submit a region burst only for a positive duration. */
void *func_151A5D58(f32 scale, u8 intensity, void *effect, f32 *position,
                    s16 duration, u8 alternate, u8 variant, u8 selector, s32 context) {
    s32 resourceIndex;
    RegionBurst1D2B10 burst;
#if !defined(__sgi) || defined(__GNUC__)
    s32 first, second, third;
#endif

    if (duration <= 0) {
        return NULL;
    }
    burst.field22 = 20;
    burst.field24 = 12;
    burst.category = 56;
    burst.field07 = 0;
    /* Retail keeps the -1 defaults even though the entry check excludes them. */
    burst.flags = (duration == -1 ? 0 : 1) | (alternate ? 0x400 : 0) |
                  0x100 | 0x200 | 0x1000 | 0x2000 | 0x8000 | 0x20000;
    burst.lifetime = duration == -1 ? 300 : duration + 20;
    burst.field08 = 0;
    burst.step = duration == -1 ? 0 : 0x140000 / (duration + 20);
    burst.color[0] = intensity;
    burst.color[1] = 255;
    burst.color[2] = 255;
    burst.color[3] = 131;
    burst.field14 = 30;
    burst.field15 = 255;
    resourceIndex = variant ? 2 : 3;
    burst.resource = 0x440000 + resourceIndex;
    burst.field16 = 0;
    burst.field17 = 6;
    burst.field20 = 255;

    /* IDO draws left to right here. Sequence the calls explicitly on hosts
     * so the third draw always supplies the high variant bit. */
#if !defined(__sgi) || defined(__GNUC__)
    first = func_150ADA20();
    second = func_150ADA20();
    third = func_150ADA20();
#endif
    return func_1513C650((s32)&burst, 0, 0, (s32)effect,
                        position[0], position[1], position[2], scale, scale,
#if defined(__sgi) && !defined(__GNUC__)
                        func_150ADA20() & 255,
                        (func_150ADA20() & 1) + ((func_150ADA20() & 1) << 1),
#else
                        first & 255, (second & 1) + ((third & 1) << 1),
#endif
                        alternate ? 3 : 0, alternate ? 255 : 0, 0, selector, context);
}

typedef struct {
    s32 count;
    u8 *ids;
    u32 value;
} RegionEvent151A5F70;

typedef struct {
    RegionSource151A5660 *source;
    u8 id;
    u8 reserved05[3];
    u32 parameter;
    u8 flags;
    u8 reserved0D[3];
    u32 value;
} RegionLink151A5F70;

void func_151A6068(RegionSource151A5660 *, u32, u8, u8, u8, s32);

/* Dispatch slot 44. Clear the source flag only after a matching region event. */
void func_151A5F70(struct260 *record, s32 payload, u8 command) {
    RegionLink151A5F70 *link;
    s32 index;
    RegionEvent151A5F70 *event = (RegionEvent151A5F70 *)payload;
    s32 found;

    if (command == 0x35) {
        link = (RegionLink151A5F70 *)((u8 *)record + 0x28);
        index = 0;
        found = 0;
        while (index < event->count && !found) {
            if (link->id == event->ids[index]) {
                found = 1;
            } else {
                index++;
            }
        }
        if (found && link->source->disabled == 1) {
            func_151A6068(link->source, link->parameter, link->flags & 1, link->flags & 2,
                          ((u8 *)record)[0xC], ((u8 *)record)[1]);
            /* The callback can replace the source and update the event value. */
            link->source->disabled = 0;
            link->value = event->value;
        }
    }
}

typedef struct {
    RegionSource151A5660 *source;
    f32 age, offset, rate;
    struct225 *effect;
    u8 phase, speed, alpha, mode;
    f32 accumulator;
} RegionPayload151A6068;

typedef struct {
    u8 kind, update;
    s16 flags, duration;
    u8 reserved06[2];
    u32 field08, field0C;
    u8 color[4];
    f32 radius, height;
    RegionPosition151A5660 position, velocity, scale;
    u32 field40;
    u8 field44, field45, field46, field47;
    u32 parameter;
    u8 field4C, reserved4D[11];
} RegionRequest151A6068;

extern f32 D_800A8D98, D_800A8D9C;
extern s32 D_800A4AA0;
void *func_1513D2F0(void *, s32, u8, u8, u8, u8, u8, s32, s32, s32, u8, s32);
void *memcpy(void *, const void *, u32);
struct225 *func_1516284C(Header *, s32, s32, s32, s32, u8, u8, s32, u8, u8, s32);
s32 func_1000EF40(struct57 *, struct57 *, s32 *, s32, s32, s32, u16 *);
u16 func_1000FA64(u16, s16, s16, s16, s32, u16, s16, s32, void *, s32, s32, s32);

/* Attach a region effect when allocation succeeds. The sound follows the
 * source independently, even when the actor could not be allocated. */
void func_151A6068(RegionSource151A5660 *source, u32 parameter, u8 active, u8 mode, u8 slot, s32 context) {
    RegionRequest151A6068 request;
    RegionPayload151A6068 payload;
    u8 *actor;
    RegionPayload151A6068 *state;

    payload.source = source;
    payload.age = 0.0f;
    payload.offset = func_150ADA68() * 80.0f + (-380.0f);
    payload.rate = func_150ADA68() * D_800A8D98 + D_800A8D9C;
    payload.effect = NULL;
    payload.phase = func_150ADA20() & 255;
    payload.speed = (func_150ADA20() & 3) + 4;
    payload.alpha = 255;
    payload.accumulator = 0.0f;
    payload.mode = mode;

    request.kind = 0x6B;
    request.update = 10;
    request.flags = 0x4C03;
    request.duration = 240;
    request.field08 = 0;
    request.field0C = 0;
    request.color[0] = 255;
    request.color[1] = 255;
    request.color[2] = 255;
    request.color[3] = 255;
    request.radius = source->radius;
    request.height = source->height;
    request.position.x = source->x;
    request.position.y = source->y;
    request.position.z = source->z;
    request.velocity.x = 0.0f;
    request.velocity.y = 0.0f;
    request.velocity.z = 0.0f;
    request.scale.x = 1.0f;
    request.scale.y = 1.0f;
    request.scale.z = 1.0f;
    request.field40 = 0x1EC0009;
    request.field44 = 255;
    request.field45 = 255;
    request.field46 = 0;
    request.field47 = 0;
    request.parameter = parameter;
    request.field4C = 255;
    actor = func_1513D2F0(&request, (s32)&D_800A4AA0, 0, 40, 0, 32, 0, 0, 0, sizeof(payload), slot, context);
    if (actor != NULL) {
        state = (RegionPayload151A6068 *)(actor + 0x110);
        memcpy(state, &payload, sizeof(payload));
        if (active) {
            Header header;
            Header2 position;

            position.unk0 = source->x;
            position.unk4 = source->y + (source->height >> 1);
            position.unk8 = source->z;
            header.unk0 = 2;
            header.unk1 = 2;
            header.unk2 = 300;
            header.unk4 = 6;
            state->effect = func_1516284C(&header, (s32)&position, 255, 121, 0, 255, 0, 0, 14, slot, context);
        }
    }
    if (active) {
        func_1000FA64(0x1AA, source->x, source->y, source->z, 0x4000, 1000, 750,
                      (s32)func_1000EF40, source, 0, 8, func_150ADA20() & 0x300);
    }
}

typedef struct {
    u8 reserved00[0x2C];
    f32 radius, height;
    RegionPosition151A5660 position;
    u8 reserved40[0x20];
    s16 *viewMask;
    u8 reserved64[0x5C];
    Vtx vertexTemplate[4];
    u8 *buffers[4];
    RegionPayload151A6068 payload;
} RegionActor151A6350;

extern f32 D_800DD1D8[], D_800DD1E8[];
void func_151D5D60(void *, s16, s32, Vtx **, u8 *);

/* Vertex callback 32. Fade the upper edge of the view-facing region quad. */
Vtx *func_151A6350(u8 *record, s16 view) {
#define REGION_ACTOR ((RegionActor151A6350 *)record)
    Vtx *cursor, *first;
    f32 dx, dz;
    s32 start;
    s32 end;
    u8 fresh;

    func_151D5D60(REGION_ACTOR->buffers, view, 0x40, &cursor, &fresh);
    first = cursor;
    if (cursor != NULL) {
        if (fresh) {
            memcpy(REGION_ACTOR->buffers[view], REGION_ACTOR->vertexTemplate, 0x40);
            memcpy(REGION_ACTOR->buffers[view] + 0x40, REGION_ACTOR->vertexTemplate, 0x40);
        }
    } else {
        return NULL;
    }

    {
        s16 edge;

        edge = 0x7C0;
        start = (s16)(s32)REGION_ACTOR->payload.age;
        end = (s16)(s32)(REGION_ACTOR->payload.age + REGION_ACTOR->payload.rate);

        dx = D_800DD1D8[view] * REGION_ACTOR->radius;
        dz = D_800DD1E8[view] * REGION_ACTOR->radius;
        cursor->v.ob[0] = (s32)(REGION_ACTOR->position.x + dz);
        cursor->v.ob[1] = (s32)REGION_ACTOR->position.y;
        cursor->v.ob[2] = (s32)(REGION_ACTOR->position.z - dx);
        cursor->v.tc[0] = start;
        cursor->v.tc[1] = edge;
        cursor->v.cn[3] = REGION_ACTOR->payload.alpha;
        (cursor++)->v.flag = 0;

        cursor->v.ob[0] = (s32)(REGION_ACTOR->position.x - dz);
        cursor->v.ob[1] = (s32)REGION_ACTOR->position.y;
        cursor->v.ob[2] = (s32)(REGION_ACTOR->position.z + dx);
        cursor->v.tc[0] = start;
        cursor->v.tc[1] = 0;
        cursor->v.cn[3] = REGION_ACTOR->payload.alpha;
        (cursor++)->v.flag = 0;

        cursor->v.ob[0] = (s32)(REGION_ACTOR->position.x - dz);
        cursor->v.ob[1] = (s32)(REGION_ACTOR->position.y + REGION_ACTOR->height);
        cursor->v.ob[2] = (s32)(REGION_ACTOR->position.z + dx);
        cursor->v.tc[0] = end;
        cursor->v.tc[1] = 0;
        cursor->v.cn[3] = 0;
        (cursor++)->v.flag = 0;

        cursor->v.ob[0] = (s32)(REGION_ACTOR->position.x + dz);
        cursor->v.ob[1] = (s32)(REGION_ACTOR->position.y + REGION_ACTOR->height);
        cursor->v.ob[2] = (s32)(REGION_ACTOR->position.z - dx);
        cursor->v.tc[0] = end;
        cursor->v.tc[1] = edge;
        cursor->v.cn[3] = 0;
        cursor->v.flag = 0;
    }
#undef REGION_ACTOR
    return first;
}

typedef struct {
    u32 flags, field04;
    u16 code;
    s16 lifetime;
    u32 field0C, field10;
    u8 color[7], alpha, reserved1C, palette;
    s16 field1E, field20, field22;
    f32 scale, extentX, extentY;
    RegionPosition151A5660 position;
    f32 velocity[3];
    vertex acceleration;
    f32 parameter;
    u32 flags58, reserved5C;
    u8 field60, field61;
    s8 field62, field63, field64, field65;
    u8 reserved66[10];
} RegionParticle151A6600;

extern s32 D_800BE9E4;
extern f32 D_800A8DA0, D_800A8DA4;
void func_1508B20C(f32, f32, f32, f32);
f32 func_15144528(f32, f32, f32);
void func_15143874(s16, f32, f32 *, f32 *);
void func_15143794(s16, s16, f32, vertex *);
void *func_15130280(void *, u8, void *, s32, u8, s32);

/* Update slot 40. Scroll and pulse the quad even when no view sees it. */
s32 func_151A6600(u8 *record) {
#define REGION_ACTOR ((RegionActor151A6350 *)record)
    RegionPayload151A6068 *state;
    RegionParticle151A6600 particle;
    s32 angle, directionDraw;

    state = &REGION_ACTOR->payload;
    if (state->mode) {
        func_1508B20C(REGION_ACTOR->position.x, REGION_ACTOR->position.y, REGION_ACTOR->position.z, 500.0f);
    }
    state->age += state->offset * D_800BE9A4;
    state->age = func_15144528(state->age, 2048.0f, 0.0f);
    state->phase += state->speed * D_800BE9E4;
    state->alpha = (u32)(func_151423D8((u8)(state->phase - 64)) * 63.0f + 192.0f);
    if (!func_151464B8(REGION_ACTOR->viewMask)) {
        state->accumulator += (D_800A8DA0 + func_150ADA68() * D_800A8DA4) * D_800BE9A4;
        if (state->accumulator > 1.0f) {
            particle.palette = 40;
            particle.code = 0x2203;
            particle.flags = 0x200005;
            particle.field04 = 0x1F0600;
            particle.field0C = 0;
            particle.field10 = 0;
            particle.color[0] = 255;
            particle.color[1] = 255;
            particle.color[2] = 255;
            particle.color[3] = 255;
            particle.color[4] = 255;
            particle.color[5] = 255;
            particle.color[6] = 255;
            particle.field1E = 12;
            particle.field20 = 21;
            particle.field22 = 1;
            particle.scale = 1.0f;
            particle.velocity[0] = 0.0f;
            particle.velocity[1] = 0.0f;
            particle.velocity[2] = 0.0f;
            particle.flags58 = 0xC207;
            particle.field60 = 6;
            particle.field61 = 8;
            particle.field62 = -1;
            particle.field63 = -1;
            particle.field64 = -1;
            particle.field65 = 0;
            /* Emit only whole units above the strict threshold. */
            do {
                directionDraw = func_150ADA20();
                func_15143874((s16)(directionDraw & 255), func_150ADA68() * state->source->radius,
                              &particle.position.x, &particle.position.z);
                particle.position.x += state->source->x;
                particle.position.y = state->source->y;
                particle.position.z += state->source->z;
                particle.lifetime = (func_150ADA20() & 15) + 25;
                particle.alpha = (u32)func_150ADA20() % 101 + 100;
                particle.extentX = particle.extentY = func_150ADA68() * 205.0f + 98.0f;
                angle = func_150ADA20();
                directionDraw = func_150ADA20();
                func_15143794((s16)(angle & 255), (s16)((u32)directionDraw % 35 - 64),
                              func_150ADA68() * 10.0f + 10.0f, &particle.acceleration);
                particle.parameter = func_150ADA68() * 0.284f + (-0.91f);
                func_15130280(&particle, 1, NULL, 0, record[0xC], record[1]);
                state->accumulator -= 1.0f;
            } while (state->accumulator > 1.0f);
        }
    }
#undef REGION_ACTOR
    return 1;
}

void func_1000FD38(s32, s32, s32);
void func_1516972C(struct102 *);

/* Mark the sound source inactive and remove the optional attached effect. */
void func_151A6AB8(u8 *actor) {
    (*(u8 **)(actor + 0x110))[0x14] = 1;
    func_1000FD38((s32)func_1000EF40, *(s32 *)(actor + 0x110), 0);
    if (*(struct102 **)(actor + 0x120) != NULL) {
        func_1516972C(*(struct102 **)(actor + 0x120));
    }
}

s32 func_151A6B10(s32 arg0) {
    func_151A6AB8((u8 *)arg0);
    func_1513CA6C(arg0);
}

s32 func_151A6B3C(s32 arg0) {
    func_151A6AB8((u8 *)arg0);
    func_1513CAA0(arg0);
}

extern struct127 D_800CC2D0[26];
u8 *func_151A6BD8(void *);
s32 func_1505D024(struct127 *, s32, u16, s32);

/* Report the linked object's pool index, or -1 if the lookup has no object. */
void func_151A6B68(struct127 *object, void *source) {
    u8 *entry;
    struct127 *linked = NULL;

    entry = func_151A6BD8(source);

    if (entry != NULL) {
        linked = *(struct127 **)(entry + 0x38);
    }
    func_1505D024(object, 0x60034, *(u16 *)((u8 *)object + 0x7A),
                  linked != NULL ? linked - D_800CC2D0 : -1);
}

extern s32 D_800A5770[2];
extern u8 *D_800DCE50[2][104];

/* Search each selected effect list in row order for the first matching source. */
u8 *func_151A6BD8(void *source) {
    u8 i, row;
    u8 *entry;

    for (i = 0; i < 2; i++) {
        for (row = 0; row < 2; row++) {
            entry = D_800DCE50[row][D_800A5770[i]];
            while (entry != NULL) {
                if (entry[0x13] != 0x2C || *(void **)(entry + 0x28) != source) {
                    goto nextEntry;
                }
                return entry;
nextEntry:
                entry = *(u8 **)(entry + 8);
            }
        }
    }
    return NULL;
}

typedef struct { f32 x, y, z; } BurstPosition1A6C90;
typedef struct {
    s16 count;
    u8 pad2[2];
    BurstPosition1A6C90 position;
    s16 duration;
    u8 pad12[2];
    f32 radius;
    s16 angle0, range0, angle1, range1;
    f32 speed, speedRange;
    f32 unk28, unk2C;
    f32 direction[3];
    f32 scale, scaleRange;
    f32 unk44, unk48, unk4C, unk50;
    u8 unk54, unk55;
    s16 unk56, unk58;
    u8 pad5A[2];
} ActorBurstPacket1A6C90;

extern f32 D_800A8DB0;
void func_151A6F00(ActorBurstPacket1A6C90 *, u8, u8, s32);
void func_151D5334(BurstPosition1A6C90 *, f32, f32, f32, s32, s32, s32);
void func_151D3FF4(BurstPosition1A6C90 *, u8, s32);
void func_151D5514(BurstPosition1A6C90 *, u8, s32);
void *func_151541B8(BurstPosition1A6C90 *, f32, f32, f32, f32, u8, s32);
void func_151D5404(BurstPosition1A6C90 *, f32, f32, f32, s32, s32, s32, s32);

/* Snapshot the actor position and submit the complete burst effect sequence. */
void func_151A6C90(u8 *actor, u8 slot, s32 context) {
    BurstPosition1A6C90 position;
    ActorBurstPacket1A6C90 packet;
    u32 random;
    f32 sample;

    /* Retail snapshots these coordinates before its later null branch. */
    position.x = *(f32 *)(actor + 0x14);
    position.y = *(f32 *)(actor + 0x18);
    position.z = *(f32 *)(actor + 0x1C);
    if (actor != NULL) {
        packet.count = ((u32)func_150ADA20() & 3) + 6;
        packet.position = position;
        packet.duration = 80;
        packet.radius = 60.0f;
        packet.angle0 = 0;
        packet.range0 = 255;
        packet.angle1 = -63;
        packet.range1 = 80;
        packet.speed = 0;
        packet.speedRange = 35.0f;
        packet.unk28 = 10.0f;
        packet.unk2C = 40.0f;
        packet.direction[0] = 0.0f;
        packet.direction[1] = 0.0f;
        packet.direction[2] = 0.0f;
        packet.scale = D_800A8DB0;
        packet.scaleRange = 0.5f;
        packet.unk44 = -1.0f;
        packet.unk48 = -1.0f;
        packet.unk4C = -2.0f;
        packet.unk50 = 4.0f;
        packet.unk54 = 0;
        packet.unk55 = 0;
        packet.unk56 = 50;
        packet.unk58 = 25;
        func_151A6F00(&packet, 0, slot, context);
        func_151D5334(&position, 506.0f, 1013.0f, 0.000987166888f, 5, slot, context);
        func_151D3FF4(&position, slot, context);
        func_151D5514(&position, slot, context);
        sample = func_150ADA68();
        random = func_150ADA20();
        func_151541B8(&position, sample * 4.0f + 12.0f, 1.64099991f,
            (f32)(random % 56 + 200), 0.0f, slot, context);
        func_151D5404(&position, 1502.0f, 3000.0f, 0.00033333333f, 12, 15, 255, 0);
    }
}

