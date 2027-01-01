#include <ultra64.h>
#include "structs.h"
void func_15145740(s32, f32 *, f32 *, s32, f32);
extern f32 D_800A0B44;
extern f32 D_800A0B40;
extern u8 D_800BE616;

/* Motion trail creation, integration, clipping and contact effects. */

s32 func_15131828();
void func_100111C8(u16 arg0);
s32 func_15131958();

void func_150D8B10(f32 *arg0, f32 *arg1) {
    arg1[0] = arg0[5];
    arg1[1] = arg0[6] + 20.0f;
    arg1[2] = arg0[7];
}

void func_150D8B3C(s32 arg0, s32 arg1) {
    f32 spA[3];
    f32 spB[3];
    func_15145740(arg0, spA, spB, arg1, (D_800BE616 != 0) ? D_800A0B40 : D_800A0B44);
}

extern s32 D_800BE9F0;
extern f32 D_800A0B48;
void func_1000D96C(s32, s32, s32);
s32 func_151EF610(void);
u16 func_10010F88(s32, u16, s16, u8, s32, s16, s16, s16, s16, s16);
u8 *func_15147A80(void *, s32, s32, s32, s32, s32, s32, s32, void *, u8, s32);
void *memcpy(void *, const void *, u32);

typedef struct {
    struct17 position;
    s16 lifetime, flags;
    s32 mode;
    u8 type, entryCount;
    s32 value18;
} MotionRequest105FC0;

typedef struct {
    struct127 *owner;
    u8 identity;
    struct17 position, previous, velocity;
    f32 elapsed;
    u16 sound;
    f32 pendingSamples, value38, scale;
    struct17 offset;
    u8 flags;
    s8 ticks;
} MotionPayload105FC0;

/* Start the actor's motion effect with both samples at the same position. */
void func_150D8B88(struct127 *actor) {
    MotionRequest105FC0 request;
    u8 *created;
    MotionPayload105FC0 payload;
    struct17 origin;

    if (actor->unk31C == NULL) {
        return;
    }
    if (D_800BE9F0 == 10) {
        func_1000D96C(10, 55, 0);
    }
    func_150D8B10((f32 *)actor, &request.position.unk0);
    payload.ticks = 0;
    payload.flags = 1;
    payload.owner = actor;
    payload.identity = actor->unique_id;
    origin = request.position;
    payload.position = origin;
    payload.previous = origin;
    func_150D8B3C((s32)actor, (s32)&payload.velocity);
    payload.scale = D_800A0B48;
    /* The signed remainder also permits sound 437 for negative odd values. */
    payload.sound = func_10010F88(438 + func_151EF610() % 2, 0x7FFF, 0, 0, 0, 0, 0, 0, 500, 5000);
    payload.pendingSamples = 0.0f;
    payload.elapsed = 0.0f;
    payload.offset.unk0 = 0.0f;
    payload.offset.unk4 = 0.0f;
    payload.offset.unk8 = 0.0f;
    payload.value38 = -16384.0f;
    if (actor->unk31C != NULL && actor->unk31C->unk84 != 0) {
        payload.flags &= ~1;
    }
    request.entryCount = 50;
    request.lifetime = 300;
    request.flags = 54;
    request.mode = 2;
    request.type = 5;
    request.value18 = 0;
    created = func_15147A80(&request, sizeof(payload), 0x24, 14, 1, 17, 3, 255, NULL, 255, 1);
    if (created != NULL) {
        memcpy(*(void **)(created + 0x98), &payload, sizeof(payload));
    }
}

typedef struct {
    f32 x, y, z;
} MotionVector150D8D84;

extern f32 D_800A0B4C, D_800A0B50;

/* Integrate position from the velocity at the start of this step. */
void func_150D8D84(MotionVector150D8D84 *position, MotionVector150D8D84 *velocity, f32 dt) {
    MotionVector150D8D84 initial = *velocity;

    velocity->y += D_800A0B4C * dt;
    position->x += initial.x * dt;
    position->y += initial.y * dt + D_800A0B50 * dt * dt;
    position->z += initial.z * dt;
}

void func_150D8E1C(u8 *arg0) {
    *(u16 *) (arg0 + 0x1E) &= 0xFFFD;
    *(arg0 + 0x30) = 0;
    *(u16 *) (arg0 + 0x1E) |= 8;
    *(u16 *) (arg0 + 0x1E) |= 1;
    *(s16 *) (arg0 + 0x1C) = 0x28;
}

typedef struct {
    MotionVector150D8D84 position, velocity;
    f32 distance;
    u8 alpha, reserved1D[3];
    f32 value20;
} MotionSample150D8E4C;

typedef struct {
    u8 *owner;
    u8 reserved04[0x49];
    s8 ticks;
} MotionTimer150D8E4C;

extern f32 D_800BE9A4;
extern s32 D_800BE9E4;

/* Integrate the active samples backwards through the ring, including the head. */
s32 func_150D8E4C(u8 *actor) {
    MotionTimer150D8E4C *timer = *(MotionTimer150D8E4C **)(actor + 0x98);
    MotionSample150D8E4C *samples = *(MotionSample150D8E4C **)(actor + 0x94);
    u8 *owner;
    u8 *state;

    if (*(s8 *)(actor + 0x2C) < 2 && (*(u16 *)(actor + 0x1E) & 8)) {
        return 0;
    }
    {
        s32 index;
        index = *(s8 *)(actor + 0x2E);
        while (index != *(s8 *)(actor + 0x2D)) {
            if (--index < 0) {
                index = actor[0x25] - 1;
            }
            func_150D8D84(&samples[index].position, &samples[index].velocity, D_800BE9A4);
        }
    }
    if (*(s8 *)(actor + 0x2C) > 0) {
        *(MotionVector150D8D84 *)(actor + 0x54) = samples[*(s8 *)(actor + 0x2D)].position;
    } else {
        *(f32 *)(actor + 0x54) = 0.0f;
        *(f32 *)(actor + 0x58) = 0.0f;
        *(f32 *)(actor + 0x5C) = 0.0f;
    }
    timer->ticks += D_800BE9E4;
    if (timer->ticks > 60) {
        owner = timer->owner;
        if (owner && (state = *(u8 **)(owner + 0x31C))) {
            (*(s16 *)(state + 0x1AA))++;
        }
        timer->ticks = 0;
    }
    return 1;
}

extern f32 D_800A0B54, D_800A0B58, D_800A0B5C, D_800A0B60, D_800A0B64;

/* Interpolate samples between the previous and current owner poses. */
s32 func_150D8FAC(u8 *actor) {
    MotionPayload105FC0 *payload;
    struct127 *owner;
    MotionSample150D8E4C *samples;
    struct17 position, velocity;
    f32 inverse, elapsed;
    u16 input;
    f32 step;
    struct17 delta, change, point, direction;
    struct17 advance;

    payload = *(MotionPayload105FC0 **)(actor + 0x98);
    samples = *(MotionSample150D8E4C **)(actor + 0x94);
    owner = payload->owner;
    if (owner->unk31C->unk78 != 3 || owner->health <= 0) {
        func_150D8E1C(actor);
    }
    if (!owner->interaction_state || owner->unique_id != payload->identity) {
        return 0;
    }
    func_150D8B10((f32 *)owner, &position.unk0);
    func_150D8B3C((s32)owner, (s32)&velocity);
    *(struct17 *)(actor + 0x10) = position;
    if (payload->flags & 1) {
        f32 limit;

        input = owner->unk31C->unk8A;
        if (input & 0x2000) {
            limit = D_800A0B54;
            payload->scale += D_800A0B58 * D_800BE9A4;
            if (payload->scale > limit) payload->scale = limit;
        } else {
            limit = D_800A0B5C;
            payload->scale -= D_800A0B60 * D_800BE9A4;
            if (payload->scale < limit) payload->scale = limit;
        }
    }
    payload->pendingSamples += D_800A0B64 * D_800BE9A4;
    if (payload->pendingSamples > 1.0f) {
        f32 pending = payload->pendingSamples;

        elapsed = payload->elapsed + D_800BE9A4;
        inverse = 1.0f / pending;
        point = payload->previous;
        direction = payload->velocity;
        delta.unk0 = position.unk0 - payload->previous.unk0;
        delta.unk4 = position.unk4 - payload->previous.unk4;
        delta.unk8 = position.unk8 - payload->previous.unk8;
        change.unk0 = velocity.unk0 - payload->velocity.unk0;
        change.unk4 = velocity.unk4 - payload->velocity.unk4;
        change.unk8 = velocity.unk8 - payload->velocity.unk8;
        step = elapsed * inverse;
        advance.unk0 = delta.unk0 * inverse;
        advance.unk4 = delta.unk4 * inverse;
        advance.unk8 = delta.unk8 * inverse;
        do {
            MotionSample150D8E4C *sample = &samples[*(s8 *)(actor + 0x2E)];
            *(struct17 *)&sample->position = point;
            sample->velocity.x = payload->scale * direction.unk0;
            sample->velocity.y = payload->scale * direction.unk4;
            sample->velocity.z = payload->scale * direction.unk8;
            sample->distance = 0.0f;
            sample->alpha = 255;
            sample->value20 = 0.0f;
            func_150D8D84(&sample->position, &sample->velocity, elapsed);
            elapsed -= step;
            (*(s8 *)(actor + 0x2E))++;
            if (actor[0x25] == *(s8 *)(actor + 0x2E)) *(s8 *)(actor + 0x2E) = 0;
            (*(s8 *)(actor + 0x2C))++;
            /* Keep one slot empty by advancing the oldest sample on collision. */
            if (*(s8 *)(actor + 0x2D) == *(s8 *)(actor + 0x2E)) {
                (*(s8 *)(actor + 0x2D))++;
                if (actor[0x25] == *(s8 *)(actor + 0x2D)) *(s8 *)(actor + 0x2D) = 0;
                (*(s8 *)(actor + 0x2C))--;
            }
            point.unk0 += advance.unk0;
            point.unk4 += advance.unk4;
            point.unk8 += advance.unk8;
            direction.unk0 += change.unk0 * inverse;
            direction.unk4 += change.unk4 * inverse;
            direction.unk8 += change.unk8 * inverse;
            payload->pendingSamples -= 1.0f;
        } while (payload->pendingSamples > 1.0f);
        payload->previous = point;
        payload->velocity = direction;
        payload->elapsed = elapsed;
    }
    return 1;
}

typedef struct { s16 v[9]; } TrailVertices105FC0;
typedef struct {
    u8 *surface;
    f32 distance;
    MotionVector150D8D84 position;
    u8 reserved14[0x30];
    TrailVertices105FC0 vertices;
    u8 reserved56[3], state;
    u16 pad5A;
    s32 value;
    u32 metadata;
} TrailContact105FC0;

typedef struct {
    u8 reserved00[0x10];
    MotionVector150D8D84 position;
    u16 reserved1C, flags;
    u8 reserved20[5], capacity, reserved26[6];
    s8 count, head, tail;
    u8 reserved2F[0x65];
    MotionSample150D8E4C *samples;
    MotionPayload105FC0 *payload;
} MotionTrail105FC0;

extern f32 D_800A0B68, D_800A0B6C, D_800A0B70, D_800A0B74;
extern f32 D_800A0B78, D_800A0B7C, D_800A0B80, D_800A0B84;
extern f32 D_800A0B88, D_800A0B8C, D_800A0B90, D_800A0B94, D_800A0B98, D_800A0B9C;
extern struct127 D_800CC2D0[];
f32 sqrtf(f32);
f32 func_15143E64(f32 *);
void func_15081690(struct127 *, f32, f32, f32, f32, f32, f32, TrailContact105FC0 *,
                   f32, s32, s32, s32, s8, s32, s32);
void func_150DA67C(u8 *, TrailContact105FC0 *, MotionVector150D8D84 *);
void func_1505A250(f32, f32, f32, f32 *, f32 *);
f32 func_150484A0(f32, f32);
s32 func_1505D024(struct127 *, s32, u16, s32);
void func_1000F91C(u16, u16, s16, u8, s32, s16, s16, s16, s16, s16);
f32 func_15144528(f32, f32, f32);

/* Slot 5 of D_8008A284. Clip the ring at its first contact or length limit,
 * then update the scrolling coordinate and fade the oldest samples. */
s32 func_150D942C(u8 *raw) {
#define TRAIL ((MotionTrail105FC0 *)raw)
    MotionPayload105FC0 *payload = TRAIL->payload;
    MotionSample150D8E4C *samples = TRAIL->samples;
    f32 total;
    struct127 *owner = payload->owner;

#if !defined(__sgi) || defined(__GNUC__)
    total = 0.0f;
#endif
    if (TRAIL->count >= 2) {
        s32 index;
        MotionSample150D8E4C *sample;
        MotionVector150D8D84 delta;
        MotionVector150D8D84 *previous;
        f32 inverse;
        MotionVector150D8D84 direction;
        f32 fraction;
        TrailContact105FC0 hit;
        f32 limit;
        u32 reserved[4]; /* Preserve the retail stack layout for IDO. */
        (void)sizeof(reserved);
#if !defined(__sgi) || defined(__GNUC__)
        /* The two retail inverse sentinels both contain -9999.0f. */
        direction.x = direction.y = direction.z = 0.0f;
#endif

        total = 0.0f;
        index = TRAIL->tail;
        if (TRAIL->flags & 2) {
            previous = &TRAIL->position;
        } else {
            if (--index < 0) index = TRAIL->capacity - 1;
            previous = &samples[index].position;
        }
        limit = D_800A0B68;
        do {
            inverse = D_800A0B6C;
            if (--index < 0) index = TRAIL->capacity - 1;
            sample = &samples[index];
            delta.x = sample->position.x - previous->x;
            delta.y = sample->position.y - previous->y;
            delta.z = sample->position.z - previous->z;
            sample->distance = func_15143E64(&delta.x);
            total += sample->distance;
            if (total > limit) {
                if (sample->distance) {
                    inverse = 1.0f / sample->distance;
                    direction.x = delta.x * inverse;
                    direction.y = delta.y * inverse;
                    direction.z = delta.z * inverse;
                    fraction = (total - limit) * inverse;
                    sample->position.x -= delta.x * fraction;
                    sample->position.y -= delta.y * fraction;
                    sample->position.z -= delta.z * fraction;
                    sample->distance *= 1.0f - fraction;
                }
                total = limit;
                while (index != TRAIL->head) {
                    TRAIL->head++;
                    if (TRAIL->head == TRAIL->capacity) TRAIL->head = 0;
                    TRAIL->count--;
                }
            }
            if (sample->distance != 0.0f) {
                if (inverse == D_800A0B70) {
                    inverse = 1.0f / sample->distance;
                    direction.x = delta.x * inverse;
                    direction.y = delta.y * inverse;
                    direction.z = delta.z * inverse;
                }
                func_15081690(owner, previous->x, previous->y, previous->z,
                              direction.x, direction.y, direction.z, &hit,
                              sample->distance, 0, 0, 1, -1, 0, 0);
                if (hit.state) {
                    struct127 *target;

                    func_150DA67C(raw, &hit, &direction);
                    if (hit.state >= 2) {
                        target = (struct127 *)hit.surface;
                        target->unk2EC = 1;
                        if (target->id == 0x3A) {
                            target->unk232 = 10;
                            target->unk218 = NULL;
                        } else if (target->id == 0x10 && target->unk251 == 1) {
                            func_1505A250(target->x_position - hit.position.x, target->z_position - hit.position.z,
                                          (1.0f - (total - 50.0f) * D_800A0B74) * D_800A0B78 + D_800A0B7C,
                                          &target->unk164, &target->unk168);
                            if (target->unk232 == 15) target->unk218 = NULL;
                        } else if (target->id == 0x10) {
                            f32 dx = sample->position.x - owner->x_position;
                            f32 dz = sample->position.z - owner->z_position;

                            if (target->unk232 == 16) {
                                f32 scale;
                                target->xz_velocity *= D_800A0B80;
                                scale = 1.0f / (sqrtf(dx * dx + dz * dz) * D_800A0B84);
                                func_1505A250(dx * scale, dz * scale, 0.7f, &target->unk164, &target->unk168);
                            }
                            if (!target->immune) {
                                target->unk232 = 15;
                                target->unk218 = NULL;
                            }
                        } else if (target->id == 0x91) {
                            target->unk232 = 3;
                            target->unk218 = NULL;
                        } else if (target->id == 0x90) {
                            target->unk232 = 44;
                            target->unk218 = NULL;
                        } else {
#if defined(__sgi) && !defined(__GNUC__)
                            func_1505D024(target, 0xE0036,
                                          ((u16)(func_150484A0(direction.x, direction.z) * D_800A0B88) - 0x4000) | 1,
                                          owner - D_800CC2D0);
#else
                            f32 angle = func_150484A0(direction.x, direction.z) * D_800A0B88;
                            u32 heading = angle > -1.0f && angle < 4294967296.0f ? (u32)angle : 0xFFFFFFFFU;
                            func_1505D024(target, 0xE0036, (heading - 0x4000U) | 1U, owner - D_800CC2D0);
#endif
                        }
                    }
                    sample->position = hit.position;
                    total -= sample->distance;
                    sample->distance = hit.distance;
                    total += sample->distance;
                    while (index != TRAIL->head) {
                        TRAIL->head++;
                        if (TRAIL->head == TRAIL->capacity) TRAIL->head = 0;
                        TRAIL->count--;
                    }
                    if (payload->sound) {
                        func_1000F91C(payload->sound, 0x7FFF, 0, 0, 0, sample->position.x,
                                      sample->position.y, sample->position.z, 500, 5000);
                    }
                }
            }
            previous = &sample->position;
        } while (index != TRAIL->head);
    }
    if (TRAIL->count >= 2) {
        s32 index;
        f32 distance;
        MotionSample150D8E4C *sample;

        payload->value38 += D_800A0B8C * D_800BE9A4;
        payload->value38 = func_15144528(payload->value38, D_800A0B90, -16384.0f);
        distance = 0.0f;
        index = TRAIL->tail;
        do {
            if (--index < 0) index = TRAIL->capacity - 1;
            sample = &samples[index];
            distance += sample->distance;
            sample->value20 = func_15144528(payload->value38 + distance * D_800A0B94, D_800A0B98, -16384.0f);
        } while (index != TRAIL->head);
    }
    if (TRAIL->count >= 2) {
        f32 start = total * D_800A0B9C;
        f32 span = total - start;
        f32 inverse = 1.0f / span;
        f32 distance = 0.0f;
        s32 index = TRAIL->tail;
        MotionSample150D8E4C *sample;

        do {
            if (--index < 0) index = TRAIL->capacity - 1;
            sample = &samples[index];
            distance += sample->distance;
            if (distance > start) {
                f32 opacity = (span - (distance - start)) * inverse * 155.0f;
#if defined(__sgi) && !defined(__GNUC__)
                sample->alpha = (u32)opacity;
#else
                /* IDO's unsigned conversion yields all ones for an invalid result. */
                sample->alpha = opacity > -1.0f && opacity < 4294967296.0f ? (u8)(u32)opacity : 255;
#endif
            } else {
                sample->alpha = 155;
            }
        } while (index != TRAIL->head);
    }
    return 1;
#undef TRAIL
}

extern u8 D_80091238[];
extern u32 D_800A4AC8[][2], D_800D2C9C;
void func_151D5D60(void *, s16, s32, Vtx **, u8 *);
f32 *func_15144B34(s32);
Gfx *func_15142E24(Gfx *, u8 *, s32, s32, s32, s32, s32, u8, u8 *, u8 *, s32);
Gfx *func_15142B7C(Gfx *, u32, u32);
Gfx *func_1513F4E4(Gfx *, u8, u8 *);
Gfx *func_15142FBC(Gfx *, u32, u32, u8 *);

/* Offset both edges four units along the camera-facing perpendicular.
 * A segment parallel to the sight line collapses to its center. */
#define TRAIL_SECTION(point, coord) { \
    tangent.x = newer.x - older.x; \
    tangent.y = newer.y - older.y; \
    tangent.z = newer.z - older.z; \
    sight.x = (point).x - eye[0]; \
    sight.y = (point).y - eye[1]; \
    sight.z = (point).z - eye[2]; \
    side.x = tangent.y * sight.z - sight.y * tangent.z; \
    side.y = tangent.z * sight.x - sight.z * tangent.x; \
    side.z = tangent.x * sight.y - sight.x * tangent.y; \
    scale = side.x * side.x + side.y * side.y + side.z * side.z; \
    if (scale != 0.0f) { \
        scale = 4.0f / sqrtf(scale); \
        side.x *= scale; \
        side.y *= scale; \
        side.z *= scale; \
    } else { \
        side.z = side.y = side.x = 0.0f; \
    } \
    cursor->v.ob[0] = (point).x + side.x; \
    cursor->v.ob[1] = (point).y + side.y; \
    cursor->v.ob[2] = (point).z + side.z; \
    cursor->v.tc[0] = (coord); \
    cursor->v.tc[1] = 1024; \
    cursor->v.cn[0] = 255; \
    cursor->v.cn[1] = 255; \
    cursor->v.cn[2] = 255; \
    cursor->v.cn[3] = alpha; \
    cursor->v.flag = 0; \
    cursor++; \
    cursor->v.ob[0] = (point).x - side.x; \
    cursor->v.ob[1] = (point).y - side.y; \
    cursor->v.ob[2] = (point).z - side.z; \
    cursor->v.tc[0] = (coord); \
    cursor->v.tc[1] = 0; \
    cursor->v.cn[0] = 255; \
    cursor->v.cn[1] = 255; \
    cursor->v.cn[2] = 255; \
    cursor->v.cn[3] = alpha; \
    cursor->v.flag = 0; \
    cursor++; \
}

/* Draw slot 17. Adjacent quads reuse the two vertices at their shared end. */
u8 *func_150D9C7C(u8 *raw, u8 *commands, s16 view) {
#define TRAIL ((MotionTrail105FC0 *)raw)
    MotionPayload105FC0 *payload;
    MotionVector150D8D84 older, newer;
    s32 index, next;
    f32 *eye;
    MotionVector150D8D84 tangent, sight, side;
    Gfx *packet;
    f32 scale;
    u8 sync;
    f32 oldCoord, newCoord;
    Vtx *cursor;
    MotionSample150D8E4C *samples;
    u8 alpha;

    if (TRAIL->count < 2) return commands;
    payload = TRAIL->payload;
    samples = TRAIL->samples;
    func_151D5D60(raw + 0x84, view, (TRAIL->capacity + 5) * 2 * sizeof(Vtx), &cursor, NULL);
    if (!cursor) return commands;

    eye = func_15144B34(view);
    sync = 1;
    commands = (u8 *)func_15142E24((Gfx *)commands, D_80091238, 0, 0, 0, 0, 0x92, 0, NULL, &sync, 3);
    commands = (u8 *)func_15142B7C((Gfx *)commands, 0x220005, 0x1D0600);
    commands = (u8 *)func_1513F4E4((Gfx *)commands, 0x4E, &sync);
    commands = (u8 *)func_15142FBC((Gfx *)commands, D_800D2C9C | 0x80000 | ALPHA_CVG_SEL | ZMODE_DEC | CLR_ON_CVG | Z_UPD,
        D_800A4AC8[3][0] | D_800A4AC8[3][1], &sync);

    if (TRAIL->flags & 2) {
        next = TRAIL->tail - 1;
        if (next < 0) next = TRAIL->capacity - 1;
        newer = TRAIL->position;
        newCoord = payload->value38;
    } else {
        index = TRAIL->tail - 1;
        if (index < 0) index = TRAIL->capacity - 1;
        next = index - 1;
        if (next < 0) next = TRAIL->capacity - 1;
        newer = samples[index].position;
        newCoord = samples[index].value20;
    }
    older = samples[next].position;
    alpha = samples[next].alpha;
    oldCoord = samples[next].value20;
    TRAIL_SECTION(newer, newCoord);
    do {
        TRAIL_SECTION(older, oldCoord);
        packet = (Gfx *)commands;
        commands += sizeof(Gfx);
        gSPVertex(packet, cursor - 4, 4, 0);
        packet = (Gfx *)commands;
        commands += sizeof(Gfx);
        gSP1Triangle(packet, 0, 1, 2, 0);
        packet = (Gfx *)commands;
        commands += sizeof(Gfx);
        gSP1Triangle(packet, 1, 3, 2, 0);
        if (oldCoord < newCoord) {
            /* Duplicate the edge before shifting the preceding quad across the texture seam. */
            memcpy(cursor, cursor - 2, 2 * sizeof(Vtx));
            cursor[-2].v.tc[0] -= 0x8000;
            cursor++;
            cursor[-2].v.tc[0] -= 0x8000;
            cursor++;
        }
        index = next;
        if (--next < 0) next = TRAIL->capacity - 1;
        newer = samples[index].position;
        older = samples[next].position;
        newCoord = samples[index].value20;
        alpha = samples[next].alpha;
        oldCoord = samples[next].value20;
    } while (index != TRAIL->head);
    return commands;
#undef TRAIL
}
#undef TRAIL_SECTION

void func_150DA484(arg0, arg1)
u8 *arg0;
s32 arg1;
{
    u8 *temp_v0 = *(u8 **) (arg0 + 0x98);

    arg1 = *(u16 *) (temp_v0 + 0x30);
    if (arg1 != 0) {
        func_100111C8(arg1);
    }
}

s32 func_150DA4B4(s32 arg0) {
    func_150DA484(arg0);
    func_151478F4(arg0);
}

s32 func_150DA4E0(s32 arg0) {
    func_150DA484(arg0);
    func_15147928(arg0);
}

void func_1516972C(struct102 *owner);

/* Slot 2 of D_8008A390. Match the current reference or swap its endpoints. */
void func_150DA50C(u8 *owner, s32 payload, u8 command) {
    u8 *state = *(u8 **)(owner + 0x98);
    u8 *event = (u8 *)payload;

    if (command == 0x44) {
        if (*(s32 *)state == *(s32 *)event || state[4] == event[4]) {
            *(f32 *)(state + 0x3C) = *(f32 *)(event + 8);
            /* Keep the float store before the common return branch in IDO. */
            goto valueStored;
valueStored:
            ;
        }
        return;
    }
    if (command == 0) {
        s32 key = *(s32 *)event;
        if (key == *(s32 *)state || event[4] == state[4]) {
            func_1516972C((struct102 *)owner);
        }
    } else if (command == 0x2D) {
        if (*(s32 *)event == *(s32 *)state) {
            *(s32 *)state = *(s32 *)(event + 4);
            state[4] = event[9];
        } else if (*(s32 *)(event + 4) == *(s32 *)state) {
            *(s32 *)state = *(s32 *)event;
            state[4] = event[8];
        }
    }
}

void func_150DA5EC(u8 *arg0, f32 arg1) {
    struct {
        u8 *target;
        u8 code;
        f32 value;
    } rec;

    rec.target = arg0;
    rec.code = *(arg0 + 0x3B);
    rec.value = arg1;
    func_15147D64(&rec, 0x44);
}

s32 func_150DA628(u8 *arg0, s32 arg1) {
    u8 *temp_a2 = arg0 + 0xA8;

    func_15131828(arg0, arg0 + 0xAC, temp_a2, arg0 + 0xAA);
    func_15131958(arg0 + 0x58, *(s32 *) (temp_a2 + 0xC));
    return 1;
}

typedef struct {
    u32 flags00, zero04;
    s16 code08, lifetime;
    u32 zero0C, zero10;
    u8 rgba14[4], rgba18[4];
    u8 value1C, paletteIndex;
    s16 value1E, value20, value22;
    f32 scale, extentX, extentY;
    MotionVector150D8D84 position, velocity, acceleration;
    f32 parameter;
    u32 flags58, reserved5C;
    u8 value60, value61, value62;
    s8 value63, value64, value65;
    u8 reserved66[2];
    s16 reserved68;
    u8 reserved6A[2];
    f32 reserved6C;
} RandomParticleDefinition105FC0;

typedef struct {
    u8 first, second, width, height;
    f32 offsetX, offsetY, depth;
} RandomParticleExtra105FC0;

typedef struct {
    MotionVector150D8D84 position;
    f32 timeBase, timeRange, scaleBase, scaleRange, radiusBase, radiusRange;
    s16 countBase, countRange, selectorBase, selectorRange;
    s16 durationBase, durationRange, modeBase, modeRange;
    u8 selector;
    f32 opaqueChance;
    s16 firstValue, secondValue;
    s32 requestValue;
} TrailInput105FC0;

typedef struct {
    u8 kind;
    MotionVector150D8D84 direction, first, second;
    f32 range;
} TrailDirection105FC0;

typedef struct {
    MotionVector150D8D84 direction;
    TrailVertices105FC0 vertices;
    f32 range;
} TrailTriangle105FC0;

typedef struct { u8 reserved00[0x40]; f32 surface, trail, particles; } TrailRates105FC0;
extern MotionVector150D8D84 D_800A5480;
extern f32 D_800A0BA0, D_800A0BA4, D_800A0BA8, D_800A0BAC;
extern f32 D_800A0BB0, D_800A0BB4, D_800A0BB8, D_800A0BBC;
extern f32 D_800A0BC0, D_800A0BC4, D_800A0BC8, D_800A0BCC;
extern f32 D_800A0BD0, D_800A0BD4, D_800A0BD8, D_800A0BDC;
s32 func_150ADA20(void);
f32 func_150ADA68(void);
u8 *func_15130280(void *, u8, void *, s32, u8, s32);
void func_150472C0(void *, void *);
void func_15153CCC(void *, void *, void *, s32, s32);
void func_15153C84(void *, void *, void *, u8, s32);
void func_151D9B8C(u8, f32, u8, s16 *, MotionVector150D8D84 *, s16, u8, u8, u8, u8, s32);

/* Accumulate contact effects separately for special surfaces, trails and ground hits. */
void func_150DA67C(u8 *record, TrailContact105FC0 *contact, MotionVector150D8D84 *velocity) {
    u8 *surface;
    TrailRates105FC0 *rates;
    RandomParticleDefinition105FC0 p;
    RandomParticleExtra105FC0 extra;
    u8 *effect;
    TrailInput105FC0 input;
    u32 height[9]; /* HeightResult71820 filled by func_150472C0. */
    TrailDirection105FC0 direction;
    TrailTriangle105FC0 triangle;

    rates = *(TrailRates105FC0 **)(record + 0x98);
    surface = contact->surface;
    if (contact->state == 0) return;
    if (contact->state >= 2 && (surface[4] == 0x33 || surface[4] == 0x3A)) {
        rates->particles += (D_800A0BA0 + func_150ADA68() * D_800A0BA4) * D_800BE9A4;
        if (rates->particles > 1.0f) {
            p.velocity.x = 0.0f;
            p.velocity.y = 0.0f;
            p.velocity.z = 0.0f;
            extra.depth = D_800A0BA8;
            p.paletteIndex = 0x6C;
            p.code08 = 0x5103;
            p.flags00 = 0x200005;
            p.value1E = 46;
            p.value20 = 5;
            p.flags58 = 0x90DE07;
            p.value60 = 8;
            p.value61 = 6;
            p.zero04 = 0;
            p.zero0C = 0;
            p.zero10 = 0;
            p.value62 = 36;
            p.value63 = -1;
            p.value64 = -1;
            p.value65 = 0;
            p.value22 = 46;
            p.rgba14[0] = 221;
            p.rgba14[1] = 211;
            p.rgba14[2] = 205;
            p.rgba14[3] = 255;
            p.rgba18[0] = 87;
            p.rgba18[1] = 85;
            p.rgba18[2] = 90;
            p.value1C = 255;
            p.scale = D_800A0BAC;
            p.position = contact->position;
            p.acceleration = D_800A5480;
            do {
                extra.first = (u32)func_150ADA20() % 256U;
                extra.second = (u32)func_150ADA20() % 256U;
                extra.width = func_150ADA20() % 5U + 4;
                extra.height = func_150ADA20() % 5U + 4;
                extra.offsetX = func_150ADA68() * 10.0f;
                extra.offsetY = func_150ADA68() * 10.0f;
                p.parameter = func_150ADA68() * D_800A0BB0 + D_800A0BB4;
                p.flags58 &= ~0xC0U;
                /* Preserve IDO's draw order on compilers with different operand evaluation. */
#if defined(__sgi) && !defined(__GNUC__)
                p.flags58 |= ((func_150ADA20() & 1U) ? 0x40 : 0) | ((func_150ADA20() & 1U) ? 0x80 : 0);
#else
                if (func_150ADA20() & 1U) p.flags58 |= 0x80;
                if (func_150ADA20() & 1U) p.flags58 |= 0x40;
#endif
                p.rgba18[3] = func_150ADA20() % 101U + 100;
                p.lifetime = func_150ADA20() % 11U + 70;
                p.extentX = p.extentY = func_150ADA68() * 116.0f + 131.0f;
                effect = func_15130280(&p, 1, NULL, sizeof(extra), record[12], record[1]);
                if (effect) memcpy(effect + 0xA8, &extra, sizeof(extra));
                rates->particles -= 1.0f;
            } while (rates->particles > 1.0f);
        }
    } else {
        rates->trail += (D_800A0BB8 + func_150ADA68() * D_800A0BB8) * D_800BE9A4;
        if (rates->trail > 1.0f) {
            func_150472C0(height, contact);
            input.position = contact->position;
            input.timeBase = D_800A0BBC;
            input.timeRange = D_800A0BC0;
            input.scaleBase = D_800A0BC4;
            input.scaleRange = D_800A0BC8;
            input.radiusBase = D_800A0BCC;
            input.radiusRange = D_800A0BD0;
            input.countBase = 1;
            input.countRange = 2;
            input.selectorBase = 3;
            input.selectorRange = 1;
            input.durationBase = 20;
            input.durationRange = 10;
            input.modeBase = 200;
            input.modeRange = 55;
            input.firstValue = 16;
            input.secondValue = 15;
            input.requestValue = 0;
            input.selector = 3;
            input.opaqueChance = D_800A0BD4;
            if (contact->state >= 2) {
                MotionVector150D8D84 basis;

                direction.kind = 1;
                direction.direction.x = -velocity->x;
                direction.direction.y = -velocity->y;
                direction.direction.z = -velocity->z;
                basis = D_800A5480;
                direction.second = basis;
                direction.first = basis;
                direction.range = 300.0f;
                do {
                    func_15153CCC(&direction, &input, height, record[12], record[1]);
                    rates->trail -= 1.0f;
                } while (rates->trail > 1.0f);
            } else {
                triangle.direction.x = -velocity->x;
                triangle.direction.y = -velocity->y;
                triangle.direction.z = -velocity->z;
                triangle.vertices = contact->vertices;
                triangle.range = 300.0f;
                do {
                    func_15153C84(&triangle, &input, height, record[12], record[1]);
                    rates->trail -= 1.0f;
                } while (rates->trail > 1.0f);
            }
        }
    }
    if (contact->state == 1) {
        rates->surface += (D_800A0BD8 + func_150ADA68() * D_800A0BDC) * D_800BE9A4;
        while (rates->surface > 1.0f) {
#if defined(__sgi) && !defined(__GNUC__)
            func_151D9B8C(3, func_150ADA68() * 30.0f + 15.0f, func_150ADA20() % 101U + 100,
#else
            f32 scale = func_150ADA68() * 30.0f + 15.0f;
            u8 alpha = func_150ADA20() % 101U + 100;
            func_151D9B8C(3, scale, alpha,
#endif
                          contact->vertices.v, &contact->position, func_150ADA20() % 81U + 60,
                          1, 1, 1, record[12], record[1]);
            rates->surface -= 1.0f;
        }
    }
}
