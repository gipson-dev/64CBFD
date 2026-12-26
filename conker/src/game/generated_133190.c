#include <ultra64.h>
#include "structs.h"

/* Sampled trails, linked point effects and related callbacks. */

extern void (*D_80088C18[])(u8 *);
extern void (*D_80088C28[])(u8 *, s32, u8);
extern void (* volatile D_80088C38[])(u8 *, s32, u8);

#include "game/map_trail.h"
typedef MapTrailPoint MapTrailPoint133190;
typedef MapTrailPacket MapTrailPacket133190;
typedef struct {
    u32 flags00, zero04;
    s16 code08, lifetime;
    u32 zero0C, zero10;
    u8 rgba14[4], rgba18[4];
    u8 value1C, paletteIndex;
    s16 value1E, value20, value22;
    f32 scale, extentX, extentY;
    MapTrailPoint133190 position, velocity, acceleration;
    f32 zero54;
    u32 flags58, zero5C;
    u8 value60, value61;
    s8 value62, value63, value64, value65;
    u8 value66, pad67;
    s16 zero68;
    u8 pad6A[2];
    f32 coefficient;
} MapTrailEffect133190;
typedef struct {
    u8 header[0x10];
    MapTrailPacket133190 packet;
    void *extra;
    f32 reciprocal;
    s16 timer;
    u16 reserved6A;
    void *children[2];
    u8 scratch[0x10];
    s32 segmentBytes;
} MapTrailRecord133190;
extern MapTrailPoint133190 D_800A5480;
extern f32 D_800A2410, D_800A2414;
void *func_15167A68(s32, s32, s32, s32, u8, u8);
s32 func_150ADA20(void);
void func_15106214(MapTrailRecord133190 *);
void func_15106610(MapTrailRecord133190 *);
void *func_15130280(MapTrailEffect133190 *, u8, void *, s32, u8, s32);
void *memcpy(void *, const void *, u32);

/* Allocate a sampled map trail and attach an effect at each endpoint. */
void *func_15105CE0(MapTrailPacket133190 *packet, s32 extraBytes, u8 priority, s32 context) {
    s32 pieces;
    s32 pointBytes;
    MapTrailRecord133190 *record;
    u32 firstFlag;
    MapTrailEffect133190 effect;
    u8 i;

    pieces = packet->pieces;
    pointBytes = (pieces + 2) * sizeof(MapTrailPoint133190);
    record = func_15167A68(0x40, context,
                          pieces * 0x34 + pointBytes + extraBytes + 0x88,
                          1, priority, 1);
    if (record == 0) {
        return 0;
    }
    memcpy(&record->packet, packet, sizeof(*packet));
    /* Each sampled segment occupies thirteen 32-bit words. */
    record->extra = (u8 *)record + (((u32)pieces * 13U) << 2) + pointBytes + 0x88;
    record->reciprocal = 1.0f / (f32)(packet->pieces + 1);
    record->timer = (u32)func_150ADA20() % (packet->maximum + 1) + packet->minimum;
    func_15106214(record);
    func_15106610(record);
    record->children[0] = 0;
    record->children[1] = 0;
    bzero(record->scratch, sizeof(record->scratch));
    record->segmentBytes = record->packet.pieces * 0x30 + 0x60;

    effect.paletteIndex = 0x2B;
    effect.code08 = 0x4404;
    effect.flags00 = 0x200005;
    effect.zero04 = 0;
    effect.lifetime = 300;
    effect.zero0C = 0;
    effect.zero10 = 0;
    effect.rgba14[0] = 0xFF;
    effect.rgba14[1] = 0xFF;
    effect.rgba14[2] = 0xFF;
    effect.rgba14[3] = 0xFF;
    effect.rgba18[0] = packet->red;
    effect.rgba18[1] = packet->green;
    effect.rgba18[2] = packet->blue;
    effect.rgba18[3] = packet->alpha;
    effect.value1C = 0xFF;
    effect.velocity = D_800A5480;
    effect.acceleration = D_800A5480;
    effect.value1E = 1;
    effect.value20 = 0xFF;
    effect.value22 = 1;
    effect.flags58 = 0xC000;
    effect.value60 = 6;
    effect.value61 = 6;
    effect.value62 = -1;
    effect.value63 = -1;
    effect.value64 = -1;
    effect.value65 = 0;
    effect.zero5C = 0;
    effect.value66 = 0xFF;
    effect.zero68 = 0;
    effect.zero54 = 0.0f;
    effect.scale = 1.0f;
    effect.coefficient = D_800A2410;
    effect.extentY = (packet->spread * D_800A2414) * 200.0f;
    effect.extentX = effect.extentY;
    for (i = 0; i < 2; i++) {
        effect.position = packet->points[i == 0 ? 0 : 3];
        firstFlag = func_150ADA20() != 0 ? 0x40 : 0;
        effect.flags58 = (func_150ADA20() != 0 ? 0x80 : 0) | firstFlag;
        record->children[i] = func_15130280(&effect, 0, 0, 0, priority, context);
    }
    return record;
}

typedef struct {
    u8 header[0x40];
    MapTrailPoint133190 position;
} MapTrailChild133190;
extern s32 (*D_80088C10[2])(u8 *, u8 *);
extern s32 D_800BE9E4;
void func_1516972C(struct102 *);

/* Update the trail curve, sample timer and both endpoint effects.
 * The registered callback takes struct102 *; casts expose trail-specific fields.
 */
void func_1510608C(struct102 *node) {
    s32 (*update)(u8 *, u8 *);
    u8 changed = 0;
    u32 random;

    if (((MapTrailRecord133190 *)node)->packet.flag != -1 &&
            (update = D_80088C10[((MapTrailRecord133190 *)node)->packet.flag]) != 0 &&
            update((u8 *)node, &changed) == 0) {
        func_1516972C(node);
    }
    if (((MapTrailRecord133190 *)node)->packet.enabled & 1) {
        ((MapTrailRecord133190 *)node)->packet.duration = (u32)(s32)((MapTrailRecord133190 *)node)->packet.duration - (u32)D_800BE9E4;
        if (((MapTrailRecord133190 *)node)->packet.duration < 0) {
            func_1516972C(node);
        }
    }
    if (changed != 0) {
        func_15106214((MapTrailRecord133190 *)node);
    }
    ((MapTrailRecord133190 *)node)->timer = (u32)(s32)((MapTrailRecord133190 *)node)->timer - (u32)D_800BE9E4;
    if (((MapTrailRecord133190 *)node)->timer < 0) {
        func_15106610((MapTrailRecord133190 *)node);
        random = (u32)func_150ADA20();
        ((MapTrailRecord133190 *)node)->timer = random % (((MapTrailRecord133190 *)node)->packet.maximum + 1) + ((MapTrailRecord133190 *)node)->packet.minimum;
    }
    if (((MapTrailRecord133190 *)node)->children[0] != 0) {
        ((MapTrailChild133190 *)((MapTrailRecord133190 *)node)->children[0])->position = ((MapTrailRecord133190 *)node)->packet.points[0];
    }
    if (((MapTrailRecord133190 *)node)->children[1] != 0) {
        ((MapTrailChild133190 *)((MapTrailRecord133190 *)node)->children[1])->position = ((MapTrailRecord133190 *)node)->packet.points[3];
    }
}

typedef struct {
    f32 parameter;
    MapTrailPoint133190 position, tangent, normal, binormal;
} MapTrailSegment133190;

MapTrailSegment133190 *func_151061E0(void *record) {
    return (MapTrailSegment133190 *)((u8 *)record + 0x88);
}

/* The point array follows the variable-length trail segments. */
u8 *func_151061EC(u8 *record) {
    u32 segmentBytes = ((MapTrailRecord133190 *)record)->packet.pieces;

    segmentBytes *= sizeof(MapTrailSegment133190);
    return record + segmentBytes + 0x88;
}

f32 func_151064B4(f32);
f32 func_151064DC(f32);
f32 func_15106510(f32);
f32 func_15106540(f32);
f32 func_15106558(f32);
f32 func_15106584(f32);
f32 func_151065BC(f32);
f32 func_151065EC(f32);
s32 func_15146078(MapTrailPoint133190 *, MapTrailPoint133190 *, MapTrailPoint133190 *);

/* Sample the cubic curve and construct a frame for each interior segment. */
void func_15106214(MapTrailRecord133190 *record) {
    f32 parameter, step;
    s32 i;
    MapTrailSegment133190 *segment, *first;
    f32 b0, b1, b2, b3, d0, d1, d2, d3;

    first = func_151061E0(record);
    step = record->reciprocal;
    parameter = step;
    i = 0;
    if (record->packet.pieces > 0) {
        do {
            segment = &first[i];
            segment->parameter = parameter;
            b0 = func_151064B4(parameter);
            b1 = func_151064DC(parameter);
            b2 = func_15106510(parameter);
            b3 = func_15106540(parameter);
            d0 = func_15106558(parameter);
            d1 = func_15106584(parameter);
            d2 = func_151065BC(parameter);
            d3 = func_151065EC(parameter);
            segment->position.x = record->packet.points[0].x * b0 + record->packet.points[1].x * b1 +
                record->packet.points[2].x * b2 + record->packet.points[3].x * b3;
            segment->position.y = record->packet.points[0].y * b0 + record->packet.points[1].y * b1 +
                record->packet.points[2].y * b2 + record->packet.points[3].y * b3;
            segment->position.z = record->packet.points[0].z * b0 + record->packet.points[1].z * b1 +
                record->packet.points[2].z * b2 + record->packet.points[3].z * b3;
            segment->tangent.x = record->packet.points[0].x * d0 + record->packet.points[1].x * d1 +
                record->packet.points[2].x * d2 + record->packet.points[3].x * d3;
            segment->tangent.y = record->packet.points[0].y * d0 + record->packet.points[1].y * d1 +
                record->packet.points[2].y * d2 + record->packet.points[3].y * d3;
            segment->tangent.z = record->packet.points[0].z * d0 + record->packet.points[1].z * d1 +
                record->packet.points[2].z * d2 + record->packet.points[3].z * d3;
            if (func_15146078(&segment->tangent, &segment->normal, &segment->binormal) == 0) {
                segment->normal.x = 0.0f;
                segment->normal.y = 0.0f;
                segment->normal.z = 0.0f;
                segment->binormal.x = 0.0f;
                segment->binormal.y = 0.0f;
                segment->binormal.z = 0.0f;
            }
            i++;
            parameter += step;
        } while (i < record->packet.pieces);
    }
}

f32 func_151064B4(f32 arg0) {
    f32 temp = 1.0f - arg0;

    return temp * temp * temp;
}

f32 func_151064DC(f32 arg0) {
    f32 temp = 1.0f - arg0;

    return 3.0f * arg0 * temp * temp;
}

f32 func_15106510(f32 arg0) {
    return 3.0f * arg0 * arg0 * (1.0f - arg0);
}

f32 func_15106540(register f32 arg0) {
    return arg0 * arg0 * arg0;
}

f32 func_15106558(f32 arg0) {
    f32 temp = 1.0f - arg0;

    return -3.0f * temp * temp;
}

f32 func_15106584(f32 arg0) {
    return 9.0f * arg0 * arg0 - 12.0f * arg0 + 3.0f;
}

f32 func_151065BC(f32 arg0) {
    return -9.0f * arg0 * arg0 + 6.0f * arg0;
}

f32 func_151065EC(f32 arg0) {
    return 3.0f * arg0 * arg0;
}

f32 func_150ADA68(void);
void func_15143874(s16, f32, f32 *, f32 *);

/* Offset each interior sample in its curve frame, retaining both endpoints. */
void func_15106610(MapTrailRecord133190 *record) {
    MapTrailSegment133190 *segments, *segment;
    MapTrailPoint133190 *points, *point;
    s32 random;
    s32 i;
    f32 second;
    f32 first;
    f32 sample;

    segments = func_151061E0(record);
    points = (MapTrailPoint133190 *)func_151061EC((u8 *)record);
    points[0] = record->packet.points[0];
    points[record->packet.pieces + 1] = record->packet.points[3];
    i = 1;
    if ((s32)((u32)record->packet.pieces + 1U) >= 2) {
        do {
            point = &points[i];
            segment = &segments[i - 1];
            random = func_150ADA20();
            sample = func_150ADA68();
            func_15143874((s16)(random & 255), sample * record->packet.width,
                          &first, &second);
            point->x = (segment->normal.x * first + segment->binormal.x * second) + segment->position.x;
            point->y = (segment->normal.y * first + segment->binormal.y * second) + segment->position.y;
            point->z = (segment->normal.z * first + segment->binormal.z * second) + segment->position.z;
            i++;
        } while (i <= record->packet.pieces);
    }
}

void func_15106E78(u8 *arg0) {
    void (*callback)(u8 *) = D_80088C18[arg0[0x5C]];

    if (callback != NULL) {
        callback(arg0);
    }
    if (*(u8 **)(arg0 + 0x6C) != NULL) {
        func_1516972C((struct102 *)*(u8 **)(arg0 + 0x6C));
    }
    if (*(u8 **)(arg0 + 0x70) != NULL) {
        func_1516972C((struct102 *)*(u8 **)(arg0 + 0x70));
    }
    func_151D5E30(arg0 + 0x74);
}

void func_15106EF8(u8 *arg0) {
    func_15106E78(arg0);
    func_15169804(arg0);
}

void func_15106F24(u8 *arg0) {
    func_15106E78(arg0);
    func_15169824(arg0);
}

void func_15106F50(u8 *arg0, s32 arg1, u8 arg2) {
    void (*callback)(u8 *, s32, u8) = D_80088C28[arg0[0x5C]];

    if (callback != NULL) {
        callback(arg0, arg1, arg2);
    }
}

typedef struct {
    f32 parameters[5];
    s16 duration, zero16, step, enabled, count;
    u16 reserved1E;
    s32 kind, mode;
    u8 red, green, blue, alpha, state;
    u8 reserved2D[3];
} EdgePacket15106F98;

typedef struct {
    s32 count, value04, value08;
    MapTrailPoint133190 *points;
    EdgePacket15106F98 packet;
    u8 mode, reserved41[3];
} EdgeState15106F98;

void *func_15149130(s16, s8, s8, s8, u8, u8, s32, u8, s32);
void func_151070F8(void *, s16, s16, f32);

/* A depth of n produces 2^n segments sharing their endpoints. */
void *func_15106F98(MapTrailPoint133190 *first, MapTrailPoint133190 *last, s32 depth,
                    EdgePacket15106F98 *packet, f32 width, u8 mode, u8 slot, s32 context) {
    u8 *effect;
    EdgeState15106F98 state;
    EdgeState15106F98 *edge;

    state.count = (1 << depth) + 1;
    state.value08 = 0;
    state.value04 = 0;
    state.packet = *packet;
    state.mode = mode;
    effect = func_15149130(0, -1, 0x3E, -1, 0, 0x30,
                           0x48 + state.count * sizeof(MapTrailPoint133190), slot, context);
    if (effect != NULL) {
        edge = (EdgeState15106F98 *)(effect + 0x28);
        memcpy(edge, &state, sizeof(state));
        /* The point array starts four bytes beyond the copied state. */
        edge->points = (MapTrailPoint133190 *)((u8 *)edge + 0x48);
        edge->points[0] = *first;
        edge->points[state.count - 1] = *last;
        func_151070F8(effect, 0, state.count - 1, width);
    }
    return effect;
}

/* Split the left interval recursively, then continue with the right interval. */
void func_151070F8(void *effect, s16 first, s16 last, f32 width) {
    EdgeState15106F98 *edge = (EdgeState15106F98 *)((u8 *)effect + 0x28);
    MapTrailPoint133190 *start;
    s16 middle;
    f32 dx, dy, dz, fraction;

    if (last - first < 2) {
        return;
    }

    middle = first + ((last - first) >> 1);
    start = &edge->points[first];
    dx = edge->points[last].x - edge->points[first].x;
    dy = edge->points[last].y - edge->points[first].y;
    dz = edge->points[last].z - edge->points[first].z;
    fraction = func_150ADA68() * (width + width) + (0.5f - width);
    edge->points[middle].x = start->x + dx * fraction;
    edge->points[middle].y = start->y + dy * fraction;
    edge->points[middle].z = start->z + dz * fraction;
    func_151070F8(effect, first, middle, width);
    func_151070F8(effect, middle, last, width);
}

typedef struct {
    f32 spreadBase, spreadRange, width, radiusBase, radiusRange;
    s16 angleRange, minimum, maximum, durationBase, durationRange;
    u8 reserved1E[2];
    s32 piecesBase, piecesRange;
    u8 red, green, blue, alphaBase, alphaRange;
    u8 reserved2D[3];
} TrailEmitterParameters151072BC;

typedef struct {
    s32 pointCount, index;
    MapTrailRecord133190 *active;
    MapTrailPoint *points;
    TrailEmitterParameters151072BC parameters;
} TrailEmitterState151072BC;

void func_15143794(s16, s16, f32, vertex *);

/* IDO draws heading, pitch and radius left to right. Other compilers
 * need explicit sequencing before reading the live parameter ranges. */
#if defined(__sgi) && !defined(__GNUC__)
#define drawTrailDirection(p, out) \
    func_15143794((s16)(func_150ADA20() & 255), \
                  (s16)((u32)func_150ADA20() % ((u32)(p)->angleRange + 1) - \
                        ((p)->angleRange >> 1) - 64), \
                  func_150ADA68() * (p)->radiusRange + (p)->radiusBase, (out))
#else
static void drawTrailDirection(TrailEmitterParameters151072BC *p, vertex *out) {
    u32 first = func_150ADA20();
    u32 second = func_150ADA20();
    f32 sample = func_150ADA68();

    func_15143794((s16)(first & 255),
                  (s16)(second % ((u32)p->angleRange + 1) - (p->angleRange >> 1) - 64),
                  sample * p->radiusRange + p->radiusBase, out);
}
#endif

/* Emit the next randomized trail between adjacent control points when idle. */
void func_151072BC(u8 *owner) {
    TrailEmitterState151072BC *state = (TrailEmitterState151072BC *)(owner + 0x28);
    MapTrailPacket packet;
    u8 *capturedOwner;
    vertex direction;
    TrailEmitterParameters151072BC *parameters;
#if !defined(__sgi) || defined(__GNUC__)
    f32 sample;
    u32 draw;
#endif

    if (state->active != NULL) return;
    if (state->index >= state->pointCount - 1) {
        *(s16 *)(owner + 0xE) = -1;
        owner[0xD] |= 1;
        return;
    }
    capturedOwner = owner;
    packet.enabled = 1;
    packet.flag = -1;
    parameters = &state->parameters;
#if defined(__sgi) && !defined(__GNUC__)
    packet.spread = func_150ADA68() * parameters->spreadRange + parameters->spreadBase;
#else
    sample = func_150ADA68();
    packet.spread = sample * parameters->spreadRange + parameters->spreadBase;
#endif
    packet.width = parameters->width;
    packet.minimum = parameters->minimum;
    packet.maximum = parameters->maximum;
    packet.points[0] = state->points[state->index];
    packet.points[3] = state->points[state->index + 1];
    drawTrailDirection(parameters, &direction);
    packet.points[1].x = packet.points[0].x + direction.x;
    packet.points[1].y = packet.points[0].y + direction.y;
    packet.points[1].z = packet.points[0].z + direction.z;
    drawTrailDirection(parameters, &direction);
    packet.points[2].x = packet.points[3].x + direction.x;
    packet.points[2].y = packet.points[3].y + direction.y;
    packet.points[2].z = packet.points[3].z + direction.z;
    packet.red = parameters->red;
    packet.green = parameters->green;
    packet.blue = parameters->blue;
#if defined(__sgi) && !defined(__GNUC__)
    packet.duration = (u32)func_150ADA20() % ((u32)parameters->durationRange + 1) + parameters->durationBase;
    packet.alpha = (u32)func_150ADA20() % ((u32)parameters->alphaRange + 1) + parameters->alphaBase;
    packet.state = 1;
    packet.pieces = (u32)func_150ADA20() % ((u32)parameters->piecesRange + 1) + parameters->piecesBase;
#else
    draw = func_150ADA20();
    packet.duration = draw % ((u32)parameters->durationRange + 1) + parameters->durationBase;
    draw = func_150ADA20();
    packet.alpha = draw % ((u32)parameters->alphaRange + 1) + parameters->alphaBase;
    packet.state = 1;
    draw = func_150ADA20();
    packet.pieces = draw % ((u32)parameters->piecesRange + 1) + parameters->piecesBase;
#endif
    state->active = func_15105CE0(&packet, 4, owner[0xC], owner[1]);
    if (state->active != NULL) memcpy(state->active->extra, &capturedOwner, 4);
    state->index++;
}


#ifdef drawTrailDirection
#undef drawTrailDirection
#endif

void func_15107604(u8 *arg0) {
    u8 *temp_v0 = *(u8 **)(arg0 + 0x60);
    u8 *temp_v1 = *(u8 **)temp_v0 + 0x28;

    *(s32 *)(temp_v1 + 8) = 0;
}

s32 func_1510761C(u8 *arg0) {
    u8 *temp_a1 = arg0;

    if (*(s32 volatile *)(temp_a1 + 0x30) != 0) {
        func_1516972C((struct102 *)*(s32 volatile *)(temp_a1 + 0x30));
    }
}

s32 func_1510764C(s32 arg0) {
    func_1510761C(arg0);
    func_1514933C(arg0);
}

s32 func_15107678(s32 arg0) {
    func_1510761C(arg0);
    func_15149368(arg0);
}

void func_151076A4(u8 *arg0, s32 arg1, u8 arg2) {
    void (* volatile *callbacks)(u8 *, s32, u8) = D_80088C38;

    if (callbacks[*(volatile u8 *)(arg0 + 0x68)] != NULL) {
        callbacks[*(volatile u8 *)(arg0 + 0x68)](arg0, arg1, arg2);
    }
}

/* Actor-linked trail factory with its recovered twelve-word input ABI. */
typedef struct {u8 bytes[4];} TrailColor15107700;

typedef struct {
    struct127 *actor;
    u8 selector, reserved05;
    s16 heading, pitch, reserved0A;
} TrailActorLink15107700;

typedef struct {
    u8 reserved00[8];
    MapTrailPoint hitPoint;
    u8 reserved14[0x45];
    u8 hit;
    u8 reserved5A[0xA];
} TrailTrace15107700;

void func_15107A20(struct127 *, s16, s16, vertex *, struct17 *);
void func_15107AE0(const f32 *, const f32 *, f32 *, f32 *);
void func_15081690(struct127 *, f32, f32, f32, f32, f32, f32,
                  TrailTrace15107700 *, f32, s32, s32, s32, s32, s32, s32);

/* Create an actor-linked trail ending at the traced collision point. */
void *func_15107700(struct127 *actor, s16 heading, s16 pitch, s16 duration,
                    s32 kind, f32 speed, f32 size, s16 mode, s16 count,
                    u8 *color, u8 priority, s32 context) {
    TrailActorLink15107700 link;
    MapTrailRecord133190 *record;
    MapTrailPacket packet;
    TrailTrace15107700 trace;
    struct17 origin;

    if (actor->unk1D4 == NULL) return NULL;
    link.actor = actor;
    link.selector = actor->unique_id;
    link.heading = heading;
    link.pitch = pitch;
    if (duration == -1) packet.duration = 300;
    else packet.duration = duration;
    {
        s32 enabled = duration == -1 ? 0 : 1;

        packet.enabled = enabled;
        packet.flag = 0;
        packet.pieces = kind;
        packet.width = speed;
        packet.spread = size;
        packet.minimum = mode;
        packet.maximum = count;
        /* Character aggregates retain the unaligned four-byte component copy. */
        *(TrailColor15107700 *)&packet.red = *(TrailColor15107700 *)color;
        packet.state = 2;
    }
    func_15107A20(actor, heading, pitch, (vertex *)&packet.points[0], &origin);
    func_15081690(actor, packet.points[0].x, packet.points[0].y, packet.points[0].z,
                  packet.points[0].x - origin.unk0,
                  packet.points[0].y - origin.unk4,
                  packet.points[0].z - origin.unk8,
                  &trace, 0.0f, 0, 1, 1, -1, 0, 0);
    if (trace.hit == 0) return NULL;
    packet.points[3] = trace.hitPoint;
    func_15107AE0((f32 *)&packet.points[0], (f32 *)&packet.points[3],
                  (f32 *)&packet.points[1], (f32 *)&packet.points[2]);
    record = func_15105CE0(&packet, 12, priority, context);
    if (record != NULL) memcpy(record->extra, &link, 12);
    return record;
}


void func_151078E4(u8 *arg0, s32 arg1, u8 arg2) {
    u8 *target = *(u8 **) (arg0 + 0x60);

    func_15169850(arg1, arg2, (s32) target, (s32) (target + 4), (s32) arg0);
}

void func_1515C244(struct127 *, struct17 *, f32 *, f32 *);
void func_15143794(s16, s16, f32, vertex *);
void func_15107A20(struct127 *, s16, s16, vertex *, struct17 *);
void func_15107AE0(const f32 *, const f32 *, f32 *, f32 *);

/* Update the linked actor point and rebuild its fractional points when changed. */
s32 func_15107924(u8 *owner, u8 *changed) {
    u8 *link = *(u8 **)(owner + 0x60);
    struct127 *actor = *(struct127 **)link;
    struct17 original;

    if (*(s32 *)actor == 0 || link[4] != *((u8 *)actor + 0x3B)) {
        return 0;
    }
    *changed = 0;
    original = *(struct17 *)(owner + 0x14);
    func_15107A20(actor, *(s16 *)(link + 6), *(s16 *)(link + 8),
                  (vertex *)(owner + 0x14), NULL);
    if (original.unk0 != *(f32 *)(owner + 0x14) ||
            original.unk4 != *(f32 *)(owner + 0x18) ||
            original.unk8 != *(f32 *)(owner + 0x1C)) {
        *changed = 1;
        func_15107AE0((f32 *)(owner + 0x14), (f32 *)(owner + 0x38),
                      (f32 *)(owner + 0x20), (f32 *)(owner + 0x2C));
    }
    return 1;
}
/* Apply the actor-scaled direction to its queried origin and optionally return that origin. */
void func_15107A20(struct127 *actor, s16 yaw, s16 pitch, vertex *point, struct17 *originOut) {
    struct17 origin;
    f32 radius;
    f32 otherScale;

    func_1515C244(actor, &origin, &radius, &otherScale);
    func_15143794(yaw, pitch, radius, point);
    point->y *= actor->unkF0;
    point->x += origin.unk0;
    point->y += origin.unk4;
    point->z += origin.unk8;
    if (originOut != NULL) {
        *originOut = origin;
    }
}

/* Write two fractional points, retaining the original deltas across stores. */
void func_15107AE0(const f32 start[3], const f32 end[3], f32 first[3], f32 second[3]) {
    f32 firstFraction = 0.333f;
    f32 secondFraction = 0.6667f;
    f32 dx = end[0] - start[0];
    f32 dy = end[1] - start[1];
    f32 dz = end[2] - start[2];

    first[0] = start[0] + dx * firstFraction;
    first[1] = start[1] + dy * firstFraction;
    first[2] = start[2] + dz * firstFraction;
    second[0] = start[0] + dx * secondFraction;
    second[1] = start[1] + dy * secondFraction;
    second[2] = start[2] + dz * secondFraction;
}

void func_151C329C(vertex *, u8, s32);

/* Project a point about the actor using its vertical scale. */
void func_15107B78(struct127 *actor, s16 yaw, s16 pitch, u8 slot, s32 context) {
    vertex point;
    struct17 origin;
    f32 radius;
    f32 otherScale;

    if (actor->unk1D4 != NULL) {
        func_1515C244(actor, &origin, &radius, &otherScale);
        func_15143794(yaw, pitch, radius, &point);
        point.y *= actor->unkF0;
        point.x += origin.unk0;
        point.y += origin.unk4;
        point.z += origin.unk8;
        func_151C329C(&point, slot, context);
    }
}

typedef struct {
    struct127 *actor;
    u8 selector;
    u8 reserved05[3];
    MapTrailPoint point;
    u8 attachment;
    u8 reserved15[3];
} MatrixTrailLink15107C1C;

void func_15107F54(u8 *, u8, u8 *, u8 *);

/* Create an attachment-linked trail, keeping a full-range endpoint on a miss. */
void *func_15107C1C(struct127 *actor, u8 attachment, MapTrailPoint *point,
                    s16 heading, s16 pitch, s16 duration, s32 pieces,
                    f32 width, f32 spread, s16 minimum, s16 maximum,
                    u8 *color, u8 priority, s32 context) {
    MatrixTrailLink15107C1C link;
    MapTrailRecord133190 *record;
    MapTrailPacket packet;
    TrailTrace15107700 trace;
    vertex direction;
    s32 enabled;

    if (actor->unk1D4 == NULL) return NULL;
    link.actor = actor;
    link.selector = actor->unique_id;
    link.point = *point;
    link.attachment = attachment;
    if (duration == -1) packet.duration = 300;
    else packet.duration = duration;
    enabled = duration == -1 ? 0 : 1;
    packet.enabled = enabled;
    packet.flag = 1;
    packet.pieces = pieces;
    packet.width = width;
    packet.spread = spread;
    packet.minimum = minimum;
    packet.maximum = maximum;
    *(TrailColor15107700 *)&packet.red = *(TrailColor15107700 *)color;
    packet.state = 3;
    func_15107F54((u8 *)actor, attachment, (u8 *)point, (u8 *)&packet.points[0]);
    func_15143794(heading, pitch, 1.0f, &direction);
    func_15081690(actor, packet.points[0].x, packet.points[0].y, packet.points[0].z,
                  direction.x, direction.y, direction.z, &trace,
                  300.0f, 0, 1, 1, -1, 0, 0);
    if (trace.hit == 0) {
        packet.points[3].x = packet.points[0].x + direction.x * 300.0f;
        packet.points[3].y = packet.points[0].y + direction.y * 300.0f;
        packet.points[3].z = packet.points[0].z + direction.z * 300.0f;
    } else {
        packet.points[3] = trace.hitPoint;
    }
    func_15107AE0((f32 *)&packet.points[0], (f32 *)&packet.points[3],
                  (f32 *)&packet.points[1], (f32 *)&packet.points[2]);
    record = func_15105CE0(&packet, 24, priority, context);
    if (record != NULL) memcpy(record->extra, &link, 24);
    return record;
}


void func_15107F54(u8 *, u8, u8 *, u8 *);

/* Transform a valid linked actor point and refresh its fractional points if moved. */
s32 func_15107E48(u8 *owner, u8 *changed) {
    u8 *link = *(u8 **)(owner + 0x60);
    u8 *actor = *(u8 **)link;
    struct17 original;

    if (*(s32 *)actor == 0 || link[4] != actor[0x3B]) {
        return 0;
    }
    if (*(s32 *)(actor + 0x1D4) == 0) {
        return 0;
    }
    *changed = 0;
    original = *(struct17 *)(owner + 0x14);
    func_15107F54(actor, link[0x14], link + 8, owner + 0x14);
    if (original.unk0 != *(f32 *)(owner + 0x14) ||
            original.unk4 != *(f32 *)(owner + 0x18) ||
            original.unk8 != *(f32 *)(owner + 0x1C)) {
        *changed = 1;
        func_15107AE0((f32 *)(owner + 0x14), (f32 *)(owner + 0x38),
                      (f32 *)(owner + 0x20), (f32 *)(owner + 0x2C));
    }
    return 1;
}

void func_15107F54(u8 *arg0, u8 arg1, u8 *arg2, u8 *arg3) {
    func_15143134(arg2, arg3, *(u32 *) (arg0 + 0x1D4) + (arg1 << 6));
}

void func_15107F98(u8 *arg0, s32 arg1, u8 arg2) {
    func_15169850(arg1, arg2, *(u8 **) (arg0 + 0x60), *(u8 **) (arg0 + 0x60) + 4, arg0);
}

/* Render a camera-facing strip through the sampled trail points.
 * The first point looks ahead. Later points look back, so the two
 * outer vertices swap signs to keep the strip winding consistent. */
extern u8 D_80090D70[];
extern u32 D_800A4AC8[][2], D_800D2C9C;
void func_151D5D60(void *, s16, s32, Vtx **, u8 *);
f32 *func_15144B34(s32);
Gfx *func_15142E24(Gfx *, u8 *, s32, s32, s32, s32, s32, u8, u8 *, u8 *, s32);
Gfx *func_15142C10(Gfx *, s32, s32, s32, s32, u8 *);
Gfx *func_15142B7C(Gfx *, u32, u32);
Gfx *func_1513F4E4(Gfx *, u8, u8 *);
Gfx *func_15142FBC(Gfx *, u32, u32, u8 *);
f32 sqrtf(f32);

#define TRAIL_SIDE(other, threshold) { \
    tangent.x = (other).x - point->x; \
    tangent.y = (other).y - point->y; \
    tangent.z = (other).z - point->z; \
    sight.x = point->x - eye[0]; \
    sight.y = point->y - eye[1]; \
    sight.z = point->z - eye[2]; \
    side.x = tangent.y * sight.z - sight.y * tangent.z; \
    side.y = tangent.z * sight.x - sight.z * tangent.x; \
    side.z = tangent.x * sight.y - sight.x * tangent.y; \
    lengthSq = side.x * side.x + side.y * side.y + side.z * side.z; \
    if (lengthSq > (threshold)) { \
        lengthSq = record->packet.spread / sqrtf(lengthSq); \
        side.x = side.x * lengthSq; \
        side.y = side.y * lengthSq; \
        side.z = side.z * lengthSq; \
    } else { \
        side.z = side.y = side.x = 0.0f; \
    } \
}

#define TRAIL_VERTEX(x, y, z, u) { \
    cursor->v.ob[0] = (x); \
    cursor->v.ob[1] = (y); \
    cursor->v.ob[2] = (z); \
    cursor->v.tc[0] = (u); \
    cursor->v.tc[1] = 0; \
    cursor += 1; \
}

/* Join each pair of samples with two camera-facing strips. */
Gfx *func_151067B8(Gfx *dl, u8 *raw, s16 view) {
    MapTrailRecord133190 *record = (MapTrailRecord133190 *)raw;
    f32 *eye;
    Vtx *cursor;
    MapTrailPoint tangent, sight, side;
    f32 lengthSq;
    u8 sync;
    MapTrailPoint *points;
    s32 i;
    MapTrailPoint previous;
    MapTrailPoint *point;

#ifndef __GNUC__
    u8 pad[8]; /* Keep the IDO vertex cursor at SP + 0xF4. */
#endif

    func_151D5D60(record->scratch, view, record->segmentBytes, &cursor, NULL);
    if (cursor == NULL) return dl;
    eye = func_15144B34(view);
    sync = 1;
    points = (MapTrailPoint *)func_151061EC(raw);
    dl = func_15142E24(dl, D_80090D70, 0, 0, 0, 0, 0x2C, 0, NULL, &sync, 3);
    dl = func_15142C10(dl, record->packet.red, record->packet.green, record->packet.blue, record->packet.alpha, &sync);
    dl = func_15142B7C(dl, 0x200005, 0x1F0600);
    dl = func_1513F4E4(dl, 0x44, &sync);
    dl = func_15142FBC(dl, D_800D2C9C | 0x82CA0, D_800A4AC8[1][0] | D_800A4AC8[1][1], &sync);

    point = points;
    TRAIL_SIDE(points[1], 0.0001f);
    TRAIL_VERTEX(point->x + side.x, point->y + side.y, point->z + side.z, 0);
    TRAIL_VERTEX(point->x, point->y, point->z, 512);
    TRAIL_VERTEX(point->x - side.x, point->y - side.y, point->z - side.z, 1024);
    previous = *point;
    for (i = 1; i < record->packet.pieces + 2; i++) {
        point = &points[i];
        TRAIL_SIDE(previous, 0.0001f);
        TRAIL_VERTEX(point->x - side.x, point->y - side.y, point->z - side.z, 0);
        TRAIL_VERTEX(point->x, point->y, point->z, 512);
        TRAIL_VERTEX(point->x + side.x, point->y + side.y, point->z + side.z, 1024);
        gSPVertex(dl++, cursor - 6, 6, 0);
        gSP1Triangle(dl++, 0, 1, 3, 0);
        gSP1Triangle(dl++, 1, 4, 3, 0);
        gSP1Triangle(dl++, 1, 2, 5, 0);
        gSP1Triangle(dl++, 1, 5, 4, 0);
        previous = *point;
    }
    return dl;
}

#undef TRAIL_VERTEX
#undef TRAIL_SIDE
