#include <ultra64.h>
#include "structs.h"

/* Actor callbacks and cleanup. */

void func_150D4C2C(u8 *);

extern s8 D_8008FD8C;
extern s32 D_800A09C0[4];
extern f32 D_800A09E8, D_800A09EC, D_800A09F0, D_800A09F4;
extern f32 D_800A09F8, D_800A09FC, D_800A0A00;
s32 func_1503195C(u8 *, s32, u32);
s32 func_150D4AE0(struct17 *, struct17 *, struct127 *, u8 *);
s32 func_150D5124(struct15 *, s32 *, s32 *, s32 *, s32 *, s32 *, u16 *);
u8 *func_15147A80(void *, s32, s32, s32, s32, s32, s32, s32, void *, u8, s32);
u8 *func_151407D0(void *, s32, u8 *, u8, u8, u8, u8, s8, u8, s32);
u16 func_1000FA64(u16, s16, s16, s16, s32, u16, s16, s32, void *, s32, s32, s32);
s32 func_150ADA20(void);
void *memcpy(void *, const void *, u32);

typedef struct {
    struct127 *actor;
    u8 identity, active, reserved06[2];
    s32 attachment;
    u8 *first, *second;
    f32 width, targetWidth;
} LinkedPair150D3360;

typedef struct {
    u8 kind, mode;
    u16 code, lifetime, reserved06;
    u32 zero08, zero0C;
    u8 rgba[4];
    f32 width, height;
    struct17 lower, upper, scale;
    u32 flags;
    u8 red, green, blue, variant;
    s32 zero48;
    u8 alpha, reserved4D[11];
} LinkDescriptor150D3360;

typedef struct {
    f32 width, height, farWidth, farHeight, offset, farOffset, alpha, farAlpha, falloff;
    s32 screenX[4], screenY[4];
    u8 *attachment;
    f32 scale;
    u16 depth[4];
    u8 visibility[4], subtype;
    s8 selector;
    u8 reserved5A[2];
} LinkBillboard150D3360;

/* The second 0x68-byte payload includes the first 12 bytes of firstDescriptor. */
typedef struct {
    LinkBillboard150D3360 second;
    LinkDescriptor150D3360 firstDescriptor;
    struct { LinkBillboard150D3360 params; u8 retained[4]; } first;
} LinkPayloads150D3360;

typedef struct {
    struct17 lower;
    u16 duration, flags;
    s32 callback;
    u8 active, count, reserved16[6];
} LinkRequest150D3360;

#define LINK_SOUND(id) func_1000FA64(id, links->actor->x_position, links->actor->y_position, \
    links->actor->z_position, 1000, 1000, 200, (s32)func_150D5124, links, id, 12, 0)

/* Attach two billboards to an actor and register their positional sounds. */
void func_150D3360(u8 *actor, u8 slot, s32 context) {
    LinkRequest150D3360 request;
    LinkedPair150D3360 initial;
    LinkedPair150D3360 *links;
    struct17 upper;
    LinkPayloads150D3360 data;
    LinkDescriptor150D3360 secondDescriptor;
    struct { s16 state, reserved; f32 scale; } extra;


    request.count = 25;
    request.duration = 300;
    request.flags = 0x12;
    request.callback = 15;
    request.active = 1;
    initial.width = initial.targetWidth = 20.0f;
    initial.active = 1;
    initial.second = initial.first = NULL;
    initial.actor = (struct127 *)actor;
    initial.identity = actor[0x3B];
    initial.attachment = func_1503195C(actor, actor[4] == 0x48 ? 0x7A : 0x79, 0);
    if (!initial.attachment) return;
    if (func_150D4AE0(&request.lower, &upper, (struct127 *)actor, (u8 *)initial.attachment)) {
        request.flags |= 4;
    } else {
        request.lower.unk8 = request.lower.unk4 = request.lower.unk0 = 0.0f;
        upper.unk8 = upper.unk0 = 0.0f;
        upper.unk4 = 500.0f;
    }
    /* The allocator returns an owner whose payload pointer is at 0x98. */
    links = (LinkedPair150D3360 *)func_15147A80(&request, 32, 20, 0, 13, 13, 0, 0, NULL, slot, context);
    if (!links) return;
    links = *(LinkedPair150D3360 **)((u8 *)links + 0x98);
    memcpy(links, &initial, sizeof(initial));
    if (D_8008FD8C < 5) LINK_SOUND(0x5B3);
    LINK_SOUND(0x5B4);
    if (D_8008FD8C < 7 || *(s32 *)(actor + 0x318)) LINK_SOUND(0x5BC);

    data.first.params.offset = D_800A09E8;
    data.first.params.farOffset = D_800A09E8;
    data.first.params.width = 200.0f;
    data.first.params.height = 40.0f;
    data.first.params.farWidth = 40.0f;
    data.first.params.farHeight = 40.0f;
#if defined(__sgi) && !defined(__GNUC__)
    data.first.params.alpha = 0.45f;
    data.first.params.farAlpha = 0.3f;
    data.first.params.falloff = 0.000001f;
#else
    data.first.params.alpha = D_800A09EC;
    data.first.params.farAlpha = D_800A09F0;
    data.first.params.falloff = D_800A09F4;
#endif
    data.first.params.screenX[0] = -1;
    data.first.params.screenY[0] = -1;
    data.first.params.screenX[1] = -1;
    data.first.params.screenY[1] = -1;
    data.first.params.screenX[2] = -1;
    data.first.params.screenY[2] = -1;
    data.first.params.screenX[3] = -1;
    data.first.params.screenY[3] = -1;
    data.first.params.attachment = NULL;
    data.first.params.scale = 1.0f;
    /* Clear all four slots before submission. IDO schedules slots 0-2 last. */
    data.first.params.depth[3] = 0;
    data.first.params.visibility[0] = 0;
    data.first.params.visibility[1] = 0;
    data.first.params.visibility[2] = 0;
    data.first.params.visibility[3] = 0;
    data.first.params.subtype = 0;
    data.first.params.depth[0] = 0;
    data.first.params.depth[1] = 0;
    data.first.params.depth[2] = 0;
    data.first.params.selector = -1;
    data.firstDescriptor.kind = 21;
    data.firstDescriptor.mode = 3;
    data.firstDescriptor.code = 0x5503;
    data.firstDescriptor.lifetime = 300;
    data.firstDescriptor.zero08 = 0;
    data.firstDescriptor.zero0C = 0;
    data.firstDescriptor.rgba[0] = 255;
    data.firstDescriptor.rgba[1] = 255;
    data.firstDescriptor.rgba[2] = 255;
    data.firstDescriptor.rgba[3] = 255;
    data.firstDescriptor.height = 100.0f;
    data.firstDescriptor.width = 100.0f;
    data.firstDescriptor.lower = request.lower;
    data.firstDescriptor.upper = upper;
    data.firstDescriptor.scale.unk0 = 1.0f;
    data.firstDescriptor.scale.unk4 = 1.0f;
    data.firstDescriptor.scale.unk8 = 1.0f;
    data.firstDescriptor.flags = 0xCD2006;
    data.firstDescriptor.red = 255;
    data.firstDescriptor.green = 255;
    data.firstDescriptor.variant = 6;
    data.firstDescriptor.zero48 = 0;
    data.firstDescriptor.alpha = 255;
    data.firstDescriptor.blue = 0;
    links->first = func_151407D0(&data.first, 0x60, (u8 *)&data.firstDescriptor,
                                  0, 0, 0, 0, -1, slot, context);

    extra.state = 0;
    extra.scale = 1.0f;
    data.second.height = 45.0f;
    data.second.width = 45.0f;
    data.second.farHeight = 25.5f;
    data.second.farWidth = 25.5f;
#if defined(__sgi) && !defined(__GNUC__)
    data.second.offset = 0.1f;
    data.second.farOffset = 0.1f;
    data.second.alpha = 1.0f;
    data.second.farAlpha = 0.8f;
    data.second.falloff = 0.000001f;
#else
    data.second.offset = D_800A09F8;
    data.second.farOffset = D_800A09F8;
    data.second.alpha = 1.0f;
    data.second.farAlpha = D_800A09FC;
    data.second.falloff = D_800A0A00;
#endif
    data.second.screenX[0] = -1;
    data.second.screenY[0] = -1;
    data.second.screenX[1] = -1;
    data.second.screenY[1] = -1;
    data.second.screenX[2] = -1;
    data.second.screenY[2] = -1;
    data.second.screenX[3] = -1;
    data.second.screenY[3] = -1;
    data.second.attachment = NULL;
    data.second.scale = 1.0f;
    data.second.depth[0] = 0;
    data.second.depth[1] = 0;
    data.second.depth[2] = 0;
    data.second.depth[3] = 0;
    data.second.visibility[0] = 0;
    data.second.visibility[1] = 0;
    data.second.visibility[2] = 0;
    data.second.visibility[3] = 0;
    data.second.subtype = 0;
    data.second.selector = -1;
    secondDescriptor.kind = D_800A09C0[func_150ADA20() & 3];
    secondDescriptor.mode = 3;
    secondDescriptor.code = 0x2203;
    secondDescriptor.lifetime = 300;
    secondDescriptor.zero08 = 0;
    secondDescriptor.zero0C = 0;
    secondDescriptor.rgba[0] = 255;
    secondDescriptor.rgba[1] = 255;
    secondDescriptor.rgba[2] = 255;
    secondDescriptor.rgba[3] = 255;
    secondDescriptor.width = 100.0f;
    secondDescriptor.height = 100.0f;
    secondDescriptor.lower = request.lower;
    secondDescriptor.upper = upper;
    secondDescriptor.scale.unk0 = 1.0f;
    secondDescriptor.scale.unk4 = 1.0f;
    secondDescriptor.scale.unk8 = 1.0f;
    secondDescriptor.flags = 0xCD2006;
    secondDescriptor.red = 255;
    secondDescriptor.green = 255;
    secondDescriptor.blue = 0;
    secondDescriptor.variant = 7;
    secondDescriptor.zero48 = 0;
    secondDescriptor.alpha = 255;
    links->second = func_151407D0(&data, 0x68, (u8 *)&secondDescriptor,
                                   0, 39, 0, 0, -1, slot, context);
    if (links->second) memcpy(links->second + 0x170, &extra, sizeof(extra));
}
#undef LINK_SOUND

extern s32 D_800BE9E4;
extern struct127 D_800CC2D0[];
extern s8 **D_800BE728;
extern f32 D_800A0A04, D_800A0A08, D_800A0A0C;
extern f32 D_800A5480[];
f32 func_15143E64(f32 *);
s32 func_1515C0F8(void *, f32 **);
void func_150D4D58(struct17 *, f32 *, f32, u8, s32);

typedef struct {
    struct17 position;
    f32 distance, scale;
} LinkSample150D3A68;

typedef struct {
    u8 reserved00, context, reserved02[10], slot, reserved0D[3];
    struct17 lower;
    u16 timer, flags;
    u8 reserved20[5], capacity, reserved26[6];
    s8 count, head, tail;
    u8 reserved2F[0x65];
    LinkSample150D3A68 *samples;
    LinkedPair150D3360 *links;
} LinkTrail150D3A68;

/* Slot 13 of D_8008A23C. Track the attachment and feed the trail ring.
 * The linked sound callback reads the same three activity states. */
s32 func_150D3A68(u8 *raw) {
#define TRAIL ((LinkTrail150D3A68 *)raw)
    LinkedPair150D3360 *links = TRAIL->links;
    LinkSample150D3A68 *samples = TRAIL->samples;
    struct127 *actor = links->actor;
    u8 *attachment = (u8 *)links->attachment;
    struct17 previous, delta;
    f32 distance;
    struct17 upper;
    u8 previousState;
    f32 *extra;
    u8 index;

    if (!actor->interaction_state || actor->unique_id != links->identity) return 0;
    if (D_800BE9E4 > 0) {
        previous = TRAIL->lower;
        switch (func_150D4AE0(&TRAIL->lower, &upper, actor, attachment)) {
            case 0:
                if (links->first) *(u32 *)(links->first + 0x58) &= ~2;
                if (links->second) *(u32 *)(links->second + 0x58) &= ~2;
                TRAIL->flags &= ~4;
                return 1;
            case 1:
                if (!(TRAIL->flags & 4)) previous = TRAIL->lower;
                TRAIL->flags |= 4;
                if (links->first) {
                    *(struct17 *)(links->first + 0x34) = TRAIL->lower;
                    *(struct17 *)(links->first + 0x40) = upper;
                    *(u32 *)(links->first + 0x58) &= ~4;
                    *(u32 *)(links->first + 0x58) |= 2;
                }
                if (links->second) {
                    *(struct17 *)(links->second + 0x34) = TRAIL->lower;
                    *(struct17 *)(links->second + 0x40) = upper;
                    *(u32 *)(links->second + 0x58) &= ~4;
                    *(u32 *)(links->second + 0x58) |= 2;
                }
                break;
            case 2:
                if (!(TRAIL->flags & 4)) previous = TRAIL->lower;
                TRAIL->flags |= 4;
                if (links->first) *(u32 *)(links->first + 0x58) &= ~2;
                if (links->second) *(u32 *)(links->second + 0x58) &= ~2;
                break;
        }
        delta.unk0 = TRAIL->lower.unk0 - previous.unk0;
        delta.unk4 = TRAIL->lower.unk4 - previous.unk4;
        delta.unk8 = TRAIL->lower.unk8 - previous.unk8;
        distance = func_15143E64(&delta.unk0);
        {
            LinkSample150D3A68 *sample = &samples[TRAIL->tail];
            sample->position = TRAIL->lower;
            sample->distance = distance;
            sample->scale = 100.0f;
            TRAIL->tail++;
            if (TRAIL->tail == TRAIL->capacity) TRAIL->tail = 0;
            TRAIL->count++;
            if (TRAIL->tail == TRAIL->head) {
                TRAIL->head++;
                if (TRAIL->head == TRAIL->capacity) TRAIL->head = 0;
                TRAIL->count--;
            }
        }

        if (actor->unk31C) {
            extra = links->second ? (f32 *)(links->second + 0x170) : NULL;
            previousState = links->active;
            if (*((u8 *)actor->unk31C + 0x84)) {
                if (actor->unk44 > 6.0f) links->active = 0;
                else if (actor->unk44 > 3.0f) links->active = 1;
                else links->active = 2;
            } else {
                index = actor - D_800CC2D0;
                if (index >= 4) links->active = 1;
                else if (D_800BE728[index][3] > 20) links->active = 0;
                else if (D_800BE728[index][3] < -20) links->active = 2;
                else links->active = 1;
            }

            if (links->active == 0) {
#if defined(__sgi) && !defined(__GNUC__)
                if (extra) extra[1] = 2.1f;
#else
                if (extra) extra[1] = D_800A0A04;
#endif
                {
                    f32 *motion;
                    links->targetWidth = 50.0f;
                    if (previousState != links->active) {
                        if (!func_1515C0F8(actor, &motion)) motion = D_800A5480;
                        func_150D4D58(&TRAIL->lower, motion, actor->unk40, TRAIL->slot, TRAIL->context);
                    }
                }
            } else if (links->active == 2) {
#if defined(__sgi) && !defined(__GNUC__)
                if (extra) extra[1] = 0.2f;
#else
                if (extra) extra[1] = D_800A0A08;
#endif
                links->targetWidth = 10.0f;
                if (previousState != links->active) {
                    /* Retail checks this transition without spawning an effect. */
                }
            } else {
                links->targetWidth = 20.0f;
                if (extra) extra[1] = 1.0f;
            }
        }
    }
#if defined(__sgi) && !defined(__GNUC__)
    links->width += (links->targetWidth - links->width) * 0.35000002f;
#else
    links->width += (links->targetWidth - links->width) * D_800A0A0C;
#endif
    return 1;
}
#undef TRAIL

extern u8 D_800C35EA;
extern struct108 *D_800DBFF0;
extern f32 D_800A0A10;

/* Slot 1 of D_8008A284. Clip the oldest segment at the speed-dependent
 * length limit, then taper the remaining samples toward the head. */
s32 func_150D3FD4(u8 *raw) {
#define TRAIL ((LinkTrail150D3A68 *)raw)
    /* Keep the scaled index first in both ring walks. */
#define NEWER_SAMPLE (newer + samples)
    LinkedPair150D3360 *links = TRAIL->links;
    LinkSample150D3A68 *samples = TRAIL->samples;
    f32 length, inverse;
    f32 *motion;
    f32 speed, limit;
    s32 index, newer;

#if !defined(__sgi) || defined(__GNUC__)
    /* The second pass is skipped whenever the first pass is skipped. */
    length = inverse = 0.0f;
#endif
    if (D_800C35EA != 1) {
        if (func_1515C0F8(links->actor, &motion)) {
            speed = func_15143E64(motion);
        } else {
            speed = 0.0f;
        }
    } else {
        speed = (D_800DBFF0->unk5F0 & 4) ? 0.0f : 128.0f;
    }
    if (speed < 10.0f) {
        limit = 0.0f;
    } else if (speed > 70.0f) {
        limit = 600.0f;
    } else {
#if defined(__sgi) && !defined(__GNUC__)
        limit = (speed - 10.0f) * 0.016666668f * 600.0f;
#else
        limit = (speed - 10.0f) * D_800A0A10 * 600.0f;
#endif
    }

    if (TRAIL->count >= 2) {
        length = 0.0f;
        index = TRAIL->tail - 1;
        if (index < 0) index = TRAIL->capacity - 1;
        while (index != TRAIL->head) {
            newer = index;
            if (--index < 0) index = TRAIL->capacity - 1;
            length += NEWER_SAMPLE->distance;
            if (length > limit) {
                if (NEWER_SAMPLE->distance) {
                    f32 fraction = (length - limit) / NEWER_SAMPLE->distance;
                    struct17 delta;
                    delta.unk0 = samples[index].position.unk0 - NEWER_SAMPLE->position.unk0;
                    delta.unk4 = samples[index].position.unk4 - NEWER_SAMPLE->position.unk4;
                    delta.unk8 = samples[index].position.unk8 - NEWER_SAMPLE->position.unk8;
                    samples[index].position.unk0 -= delta.unk0 * fraction;
                    samples[index].position.unk4 -= delta.unk4 * fraction;
                    samples[index].position.unk8 -= delta.unk8 * fraction;
                    NEWER_SAMPLE->distance *= 1.0f - fraction;
                }
                length = limit;
                while (TRAIL->head != index) {
                    TRAIL->head++;
                    if (TRAIL->head == TRAIL->capacity) TRAIL->head = 0;
                    TRAIL->count--;
                }
            }
        }
        inverse = length != 0.0f ? 1.0f / length : 0.0f;
    }

    if (TRAIL->count >= 2) {
        f32 remaining = length;
        f32 scale = links->width * inverse;
        newer = TRAIL->tail;
        do {
            if (--newer < 0) newer = TRAIL->capacity - 1;
            NEWER_SAMPLE->scale = remaining * scale;
            remaining -= NEWER_SAMPLE->distance;
        } while (newer != TRAIL->head);
    }
#undef NEWER_SAMPLE
    return 1;
}
#undef TRAIL

extern u8 D_80091100[];
extern u32 D_800A4AC8[][2], D_800D2C9C;
void func_151D5D60(void *, s16, s32, Vtx **, u8 *);
f32 *func_15144B34(s32);
Gfx *func_15142E24(Gfx *, u8 *, s32, s32, s32, s32, s32, u8, u8 *, u8 *, s32);
Gfx *func_15142C10(Gfx *, s32, s32, s32, s32, u8 *);
Gfx *func_15142B7C(Gfx *, u32, u32);
Gfx *func_1513F4E4(Gfx *, u8, u8 *);
Gfx *func_15142FBC(Gfx *, u32, u32, u8 *);
f32 sqrtf(f32);
#pragma intrinsic (sqrtf)

/* Emit the two edges and center of one camera-facing trail section.
 * Truncate the center and offset separately before combining them. */
#define TRAIL_SECTION(point, width) do { \
    s32 x, dx, y, z, dy, dz; \
    tangent.unk0 = newer.unk0 - older.unk0; \
    tangent.unk4 = newer.unk4 - older.unk4; \
    tangent.unk8 = newer.unk8 - older.unk8; \
    sight.unk0 = (point).unk0 - eye[0]; \
    sight.unk4 = (point).unk4 - eye[1]; \
    sight.unk8 = (point).unk8 - eye[2]; \
    side.unk0 = tangent.unk4 * sight.unk8 - sight.unk4 * tangent.unk8; \
    side.unk4 = tangent.unk8 * sight.unk0 - sight.unk8 * tangent.unk0; \
    side.unk8 = tangent.unk0 * sight.unk4 - sight.unk0 * tangent.unk4; \
    lengthSq = side.unk0 * side.unk0 + side.unk4 * side.unk4 + side.unk8 * side.unk8; \
    if (lengthSq != 0.0f) { \
        factor = (width) / sqrtf(lengthSq); \
        side.unk0 *= factor; \
        side.unk4 *= factor; \
        side.unk8 *= factor; \
    } else { \
        side.unk8 = side.unk4 = side.unk0 = 0.0f; \
    } \
    x = (s32)(point).unk0; \
    dx = (s32)side.unk0; \
    y = (s32)(point).unk4; \
    z = (s32)(point).unk8; \
    dy = (s32)side.unk4; \
    dz = (s32)side.unk8; \
    cursor->v.ob[0] = x + dx; \
    cursor->v.ob[1] = y + dy; \
    cursor->v.ob[2] = z + dz; \
    cursor++; \
    cursor->v.ob[0] = x; \
    cursor->v.ob[1] = y; \
    cursor->v.ob[2] = z; \
    cursor++; \
    cursor->v.ob[0] = x - dx; \
    cursor->v.ob[1] = y - dy; \
    cursor->v.ob[2] = z - dz; \
    cursor++; \
} while (0)

/* Slot 13 of D_8008A2A4. Walk backward through the clipped trail ring. */
u8 *func_150D4300(u8 *raw, u8 *commands, s16 view) {
#define TRAIL ((LinkTrail150D3A68 *)raw)
    LinkedPair150D3360 *links;
    struct17 older, newer;
    s32 index, next;
    f32 *eye;
    struct17 tangent, sight, side;
    f32 factor, lengthSq;
    u8 sync;
    f32 oldWidth, newWidth;
    LinkSample150D3A68 *samples;
    Vtx *cursor;
    u8 created;

    if (TRAIL->count < 2) return commands;
    links = TRAIL->links;
    samples = TRAIL->samples;
    if (!links->actor->unk1D4 || (links->actor->unk74 & 15) == 15) return commands;
    func_151D5D60(raw + 0x84, view, (TRAIL->capacity + 5) * 3 * sizeof(Vtx), &cursor, &created);
    /* Initialize the texture coordinates in both halves on first use. */
    if (created) {
        Vtx *v = ((Vtx **)(raw + 0x84))[view];
        s32 i;
        for (i = 0; i < TRAIL->capacity * 2 + 10; i++, v += 3) {
            v[0].v.tc[0] = 5;
            v[0].v.tc[1] = 0;
            v[0].v.flag = 0;
            v[1].v.tc[0] = 4090;
            v[1].v.tc[1] = 0;
            v[1].v.flag = 0;
            v[2].v.tc[0] = 8100;
            v[2].v.tc[1] = 0;
            v[2].v.flag = 0;
        }
    }

    eye = func_15144B34(view);
    sync = 1;
    commands = (u8 *)func_15142E24((Gfx *)commands, D_80091100, 0, 0, 0, 0, 120, 0, NULL, &sync, 62);
    commands = (u8 *)func_15142C10((Gfx *)commands, 255, 255, 255, 255, &sync);
    commands = (u8 *)func_15142B7C((Gfx *)commands, 0x200005, 0x1F0600);
    commands = (u8 *)func_1513F4E4((Gfx *)commands, 0x55, &sync);
    commands = (u8 *)func_15142FBC((Gfx *)commands, D_800D2C9C | 0x80000 | 0x2CA0, D_800A4AC8[3][0] | D_800A4AC8[3][1], &sync);

    index = TRAIL->tail - 1;
    if (index < 0) index = TRAIL->capacity - 1;
    next = index - 1;
    if (next < 0) next = TRAIL->capacity - 1;
    newer = samples[index].position;
    newWidth = samples[index].scale;
    older = samples[next].position;
    oldWidth = samples[next].scale;
    TRAIL_SECTION(newer, newWidth);
    do {
        Gfx *packet;
        /* Reuse the preceding three vertices for the other end of the strip. */
        TRAIL_SECTION(older, oldWidth);
        packet = (Gfx *)commands;
        commands += sizeof(Gfx);
        gSPVertex(packet, cursor - 6, 6, 0);
        packet = (Gfx *)commands;
        commands += sizeof(Gfx);
        gSP2Triangles(packet, 0, 1, 3, 0, 1, 4, 3, 0);
        packet = (Gfx *)commands;
        commands += sizeof(Gfx);
        gSP2Triangles(packet, 2, 1, 5, 0, 1, 4, 5, 0);
        index = next;
        if (--next < 0) next = TRAIL->capacity - 1;
        if (index != TRAIL->head) {
            newer = samples[index].position;
            older = samples[next].position;
            oldWidth = samples[next].scale;
        }
    } while (index != TRAIL->head);
    return commands;
#undef TRAIL
}
#undef TRAIL_SECTION

void func_1516972C(struct102 *);

typedef struct {
    u8 *actor;
    u8 identity;
    u8 reserved05[3];
    s32 attachment;
} ActorLink150D49C0;

typedef struct {
    u8 *first;
    u8 *second;
    u8 firstId;
    u8 secondId;
} ActorSwap150D49C0;

/* Slot 15 of D_8008A390. Refresh the attachment when linked actors swap. */
void func_150D49C0(u8 *owner, s32 payload, u8 command) {
    ActorLink150D49C0 *link = *(ActorLink150D49C0 **)(owner + 0x98);
    ActorSwap150D49C0 *swap = (ActorSwap150D49C0 *)payload;

    if (command == 0 || command == 0x2E || command == 3) {
        u8 *actor = *(u8 **)payload;
        if (actor == link->actor || link->identity == ((u8 *)payload)[4]) {
            func_1516972C((struct102 *)owner);
        }
    } else if (command == 0x2D) {
        if (link->actor == swap->first) {
            link->actor = swap->second;
            link->identity = swap->secondId;
            link->attachment = func_1503195C(link->actor, link->actor[4] == 0x48 ? 0x7A : 0x79, 0);
        } else if (link->actor == swap->second) {
            link->actor = swap->first;
            link->identity = swap->firstId;
            link->attachment = func_1503195C(link->actor, link->actor[4] == 0x48 ? 0x7A : 0x79, 0);
        }
    }
}

extern struct17 D_800A09D0, D_800A09DC;
s32 func_1514654C(struct127 *, u8 *, s32, struct17 **, struct17 **, s32);

/* Transform both attachment points, or use a vertical pair above the actor. */
s32 func_150D4AE0(struct17 *lower, struct17 *upper, struct127 *actor, u8 *descriptor) {
    struct17 *input[2];
    struct17 *output[2];

    if (actor->unk1D4 != NULL) {
        input[0] = &D_800A09D0;
        input[1] = &D_800A09DC;
        output[0] = lower;
        output[1] = upper;
        if (func_1514654C(actor, descriptor, 0, input, output, 2)) {
            return 1;
        }
        return 0;
    }
    lower->unk0 = actor->x_position;
    lower->unk4 = actor->y_position + 100.0f;
    lower->unk8 = actor->z_position;
    upper->unk0 = actor->x_position;
    upper->unk4 = actor->y_position + 100.0f + 500.0f;
    upper->unk8 = actor->z_position;
    return 2;
}

s32 func_150D4BD4(s32 arg0) {
    func_150D4C2C((u8 *)arg0);
    func_151478F4(arg0);
}

s32 func_150D4C00(s32 arg0) {
    func_150D4C2C((u8 *)arg0);
    func_15147928(arg0);
}

void func_1000FD38(s32, s32, s32);

/* Cancel the callback registrations before releasing the two linked actors. */
void func_150D4C2C(u8 *actor) {
    struct102 **links = *(struct102 ***)(actor + 0x98);

    if (D_8008FD8C < 5) {
        func_1000FD38((s32)func_150D5124, (s32)links, 0x5B3);
    }
    func_1000FD38((s32)func_150D5124, (s32)links, 0x5B4);
    func_1000FD38((s32)func_150D5124, (s32)links, 0x5BC);
    if (links[3] != NULL) {
        func_1516972C(links[3]);
    }
    if (links[4] != NULL) {
        func_1516972C(links[4]);
    }
}

extern s32 D_800A09C0[];
extern f32 D_800A0A14;
s32 func_150ADA20(void);

typedef struct {
    u8 pad00[0x48];
    f32 value;
    u8 pad4C[0x14];
    s16 timer;
    u8 pad62[2];
    f32 target;
} State150D4CC4;

typedef struct {
    u8 pad00[0x18];
    u8 entry;
    u8 pad19[0xF7];
    State150D4CC4 state;
} Actor150D4CC4;

/* D_80089D60[0x27]. Pick a new entry on timer underflow and ease toward the target each tick. */
s32 func_150D4CC4(u8 *record) {
    Actor150D4CC4 *actor = (Actor150D4CC4 *)record;
    State150D4CC4 *state = &actor->state;

    actor->state.timer -= D_800BE9E4;
    if (actor->state.timer < 0) {
        actor->entry = D_800A09C0[func_150ADA20() & 3];
        actor->state.timer = (func_150ADA20() & 7) + 3;
    }
#if defined(__sgi) && !defined(__GNUC__)
    state->value += (actor->state.target - state->value) * 0.65000004f;
#else
    state->value += (actor->state.target - state->value) * D_800A0A14;
#endif
    return 1;
}

f32 func_150ADA68(void);
void func_15143794(s16, s16, f32, struct17 *);
void *func_15130280(void *, u8, void *, s32, u8, s32);

typedef struct {
    u32 flags, zero04;
    s16 code, lifetime;
    u32 zero0C, zero10;
    u8 primary[4], secondary[4], opacity, palette;
    s16 value1E, value20, value22;
    f32 scale, extentX, extentY;
    struct17 position, velocity, acceleration;
    f32 parameter;
    u32 renderFlags, zero5C;
    u8 value60, value61;
    s8 value62, value63, value64, value65;
    u8 value66, retained67[9];
} TrailSpray150D4D58;

/* Scatter particles behind the moving attachment on entry to state zero. */
void func_150D4D58(struct17 *position, f32 *motion, f32 heading, u8 slot, s32 context) {
    TrailSpray150D4D58 packet;
    s32 count = (u32)func_150ADA20() % 11U + 10;
    s32 baseAngle;
    f32 factor, spread;
    u32 firstDraw, secondDraw;

    packet.code = 0x2203;
    packet.flags = 0x200005;
    packet.zero04 = 0;
    packet.zero0C = 0;
    packet.zero10 = 0;
    packet.primary[0] = 255;
    packet.primary[1] = 255;
    packet.primary[2] = 255;
    packet.primary[3] = 255;
    packet.secondary[0] = 255;
    packet.secondary[1] = 255;
    packet.secondary[2] = 255;
    packet.opacity = 255;
    packet.position = *position;
    packet.velocity = *(struct17 *)D_800A5480;
    packet.value1E = 10;
    packet.value20 = 25;
    packet.scale = 1.0f;
    packet.value61 = 7;
    packet.value62 = -1;
    packet.renderFlags = 0x4C207;
    packet.value22 = 1;
    packet.value60 = 0;
    packet.value63 = -1;
    packet.value64 = -1;
    packet.value65 = 0;
    packet.zero5C = 0;
    packet.value66 = 255;
    /* Truncate to a signed 16-bit turn before taking its high byte. */
    baseAngle = (s16)(((s16)(s32)(heading * 182.04445f) >> 8) + 64);
    spread = 0.223f;
    factor = 0.80500007f;

    do {
        /* Retail reuses the heading register for horizontal drag. */
        heading = func_150ADA68() * spread + factor;
        packet.palette = D_800A09C0[func_150ADA20() & 3];
        packet.lifetime = (u32)func_150ADA20() % 18U + 27;
        packet.secondary[3] = (u32)func_150ADA20() % 156U + 100;
        packet.extentX = packet.extentY = func_150ADA68() * 233.0f + 199.0f;
        firstDraw = func_150ADA20();
        secondDraw = func_150ADA20();
        func_15143794(firstDraw % 130U + baseAngle, (s32)(secondDraw % 81U) - 64,
                      func_150ADA68() * 10.0f + 5.0f, &packet.acceleration);
        packet.acceleration.unk0 -= motion[0] * heading;
        packet.acceleration.unk8 -= motion[2] * heading;
        packet.parameter = func_150ADA68() * 0.646f + (-0.794f);
        packet.renderFlags &= ~0xC0;
        firstDraw = (func_150ADA20() & 1) ? 0x80 : 0;
        secondDraw = (func_150ADA20() & 1) ? 0x40 : 0;
        packet.renderFlags = packet.renderFlags | (secondDraw | firstDraw);
        func_15130280(&packet, 1, NULL, 0, slot, context);
    } while (--count > 0);
}

void func_100111C8(u16);

/* Positional sound callback for the linked billboard pair. The mixer supplies
 * the current volume separately from the gain used for the next update. */
s32 func_150D5124(struct15 *record, s32 *callbackValue, s32 *volume, s32 *pan,
                  s32 *cents, s32 *fx, u16 *soundId) {
    u32 active;
    LinkedPair150D3360 *links = (LinkedPair150D3360 *)record->unk18;
    s32 targetGain = 0;
    s32 targetCents = 0;
    s32 gain = record->unkC;
    s32 pitch = *cents;
    s32 id = record->unk1C;

    if (id == 0x5B3) {
        if (links->actor) {
            targetGain = links->actor->unk28 * 25.0f;
            if (targetGain > 5000) {
                targetGain = 5000;
            } else if (targetGain < 500) {
                targetGain = 0;
            }
            targetCents += links->actor->unk28 * 5.0f;
            if (targetCents > 1000) targetCents = 1000;
        }
        active = links->active;
        if (active == 2) {
            targetGain += 7000;
        } else if (links->active == 1) {
            targetCents = 400;
            targetGain += 7000;
        } else {
            targetCents = 400;
            if (targetGain) gain = targetGain;
        }
    } else if (id == 0x5BC) {
        if (!links->active) {
            gain = targetGain = 24000;
        } else {
            targetGain = 400;
        }
    } else if (id == 0x5B4) {
        if (!links->active) {
            targetGain = 16000;
            targetCents = 400;
            gain = targetGain;
        } else if (links->active == 1 || D_8008FD8C >= 5) {
            targetGain = 12000;
        } else {
            targetCents = 400;
        }
    }

    if (gain != targetGain) {
        if (gain < targetGain) {
            gain += (u32)D_800BE9E4 << 8;
            if (gain > targetGain) gain = targetGain;
        } else {
            gain -= (u32)D_800BE9E4 << 8;
            if (gain < targetGain) gain = targetGain;
        }
    }
    if (pitch != targetCents) {
        if (pitch < targetCents) {
            pitch += (u32)D_800BE9E4 << 8;
            if (pitch > targetCents) pitch = targetCents;
        } else {
            pitch -= (u32)D_800BE9E4 << 3;
            if (pitch < targetCents) pitch = targetCents;
        }
    }

    if (gain < 500) {
        gain = 0;
    } else if (!*soundId) {
        *soundId = *(u16 *)&record->unk0 = id;
    }
    *(s16 *)((u8 *)record + 2) = links->actor->x_position;
    *(s16 *)((u8 *)record + 4) = links->actor->y_position;
    *(s16 *)((u8 *)record + 6) = links->actor->z_position;
    if (D_800C35EA == 1) {
        record->unkC = gain >> 1;
        *volume = (u32)*volume >> 1;
    } else {
        record->unkC = gain;
    }
    *cents = *(s16 *)&record->unk20 = pitch;
    if (!*volume) {
        if (record->unk24) {
            func_100111C8(record->unk24);
            record->unk24 = 0;
        }
        *soundId = 0;
    }
    return 0;
}
