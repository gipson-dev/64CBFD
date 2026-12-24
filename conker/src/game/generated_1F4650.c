#include <ultra64.h>
#include "game/effect_preset.h"
#include "structs.h"
extern struct124 *D_800D1C90[187];
void func_1507C3E0(struct127 *, u16 *, u16 *, u16 *);
s32 func_15145128(struct17 *, struct17 *, f32 *, f32 *);
s32 func_151451F0(struct17 *, struct17 *, struct17 *, f32, f32,
    struct17 *, struct17 *, f32 *, f32 *);
s32 func_151C87E0(u8 *actor, u8 *owner);
void func_151C899C(u8 *actor, u8 *owner);
extern f32 D_800AAC70, D_800AAC74, D_800AAC78;
u8 *func_151407D0(void *, s32, u8 *, u8, u8, u8, u8, s8, u8, s32);
void *memcpy(void *, const void *, size_t);

typedef struct {
    u8 model, mode;
    s16 parameter, lifetime;
    u8 reserved06[2];
    s32 zero08, zero0C;
    u8 color[4];
    f32 zero14, zero18;
    struct17 position, endpoint;
    f32 scale[3];
    u32 flags;
    u8 channel0, channel1, zero46, kind;
    s32 leaf;
    u8 reserved4C[12];
} SegmentDescriptor151C8FCC;

typedef struct {
    f32 width0, width1, height0, height1;
    f32 parameter0, parameter1, weight0, weight1, parameter2;
    u8 reserved24[36];
    f32 unit;
    u8 reserved4C[8];
    u8 zero54, zero55, zero56, zero57, behavior;
    u8 reserved59[3];
} SegmentSource151C8FCC;

/* Non-matching placeholders for the text-only asm slice asm/1F4650.s. */

extern u8 D_8008CD00;
void func_1516972C(u8 *arg0);
void func_1504715C(void *arg0, u8 *arg1);
void func_151ABE40(f32 *arg0, void *arg1, s32 arg2, u8 arg3, s32 arg4);
f32 func_151CC1D4(u8 *arg0);

typedef struct {
    u8 pad0[0xD];
    u8 mode;
    u8 padE[0xA];
    f32 offset;
    u8 pad1C[4];
    f32 scale;
} Func151CD224Record;

typedef struct {
    s16 x, y, z, pad6, height, padA;
    f32 angleX, angleY;
    u8 mode, pad15[3];
    u32 flags, color, scales;
} TracePairSource;

extern f32 D_800AAC38, D_800AAC3C;
void func_150A8050(f32 [4][4], f32, f32, f32);
void func_150A7960(f32 [4][4], f32, f32, f32, f32 *, f32 *, f32 *);
s32 func_150AC9C0(f32, f32, f32, f32, f32, f32, s32, void *,
                  f32 *, f32 *, f32 *, f32 *, s32 *, s32, f32);

typedef struct {
    u8 model, mode;
    s16 parameter, lifetime;
    u8 reserved06[2];
    s32 zero08, zero0C;
    u8 color[4];
    f32 zero14, zero18;
    struct17 position, endpoint;
    struct17 delta;
    u32 flags;
    u8 channel0, channel1, zero46, kind;
    s32 leaf;
    u8 reserved4C[12];
} TraceSegmentDescriptor;

typedef struct {
    s16 v[9];
} TraceTriangle;

typedef struct {
    f32 phase0, phase1, initial0, initial1;
    f32 speed0, speed1, angle0, angle1, rate0, rate1;
    TracePairSource *owner;
    struct225 *light;
    u8 reserved30[4];
    u8 *children[2];
    u8 *surfaces[6];
    f32 elapsed;
    u8 status;
    TraceTriangle hits[2];
    s16 timing0, timing1, timing2, period;
    u8 flags;
    TracePairSource *source;
    u8 *leaf[2];
    u8 variant;
    f32 scaleX, scaleY;
} TraceSegmentState;

extern f32 D_800AAC40, D_800AAC44, D_800AAC48, D_800AAC4C;
extern s32 D_800A4AA0, D_800BE9F0;
void func_1510F800(s32);
u8 *func_1510FD20(s32, s32);
f32 func_150ADA68(void);
u32 func_150ADA20(void);
void func_151C9198(u8 **, struct17 *, s16 *, struct17 *, void *, u8, u8, u8, s32);
struct225 *func_1516284C(Header *, s32, s32, s32, s32, u8, u8, s32, u8, u8, s32);
void *func_1513D4B8(void *, s32, u8, u8, u8, u8, u8, s32, u8, s32);
u8 *func_151C8FCC(u8 *, struct17 *, struct17 *, u8, u8, u8, s32, u8, u8, s32);
s32 func_151C87AC(u8 *, u8, u8, u8, s32, s32, u16 *);
u16 func_1000FA64(u16, s16, s16, s16, s32, u16, s16, s32, void *, s32, s32, s32);

/* Build a linked segment from two surface hits, with optional light and end pieces. */
u8 *func_151C756C(struct17 *start, void *first, struct17 *end, void *second,
                  TracePairSource *source, TracePairSource *owner,
                  u8 r, u8 g, u8 b, u8 flag24, s16 a, s16 c, s16 d,
                  u8 flag25, u8 flag26, u8 flag27, u8 flag29, u8 flag30,
                  u8 flag28, f32 scaleX, f32 scaleY, u8 flag31, u8 alpha, s32 count) {
    u8 *actor;
    TraceSegmentDescriptor descriptor;
    TraceSegmentState state;
    Header2 middle;
    struct17 reverse;
    Header header;
    TraceSegmentState *live;
    struct17 direction;
    f32 length, inverse;
    struct17 near0, far0, near1, far1;

    func_1510F800(0);
    state.leaf[0] = func_1510FD20(start->unk0, start->unk8);
    state.leaf[1] = func_1510FD20(end->unk0, end->unk8);
    if (!state.leaf[0] || !state.leaf[1]) return NULL;

    state.source = source;
    state.flags = (flag25 ? 1 : 0) | (flag26 ? 0 : 2) | (flag27 ? 4 : 0)
                | (flag28 ? 8 : 0) | (flag31 ? 16 : 0);
    if (!flag31) source->mode = 1;
    state.scaleX = scaleX;
    state.scaleY = scaleY;
    state.variant = flag30;
    state.hits[0] = *(TraceTriangle *)first;
    state.hits[1] = *(TraceTriangle *)second;
    state.timing0 = a;
    state.timing1 = c;
    state.timing2 = d;
    state.period = a + c;
    state.phase0 = state.initial0 = func_150ADA68() * 1024.0f + -2560.0f + 2048.0f;
    state.phase1 = state.initial1 = func_150ADA68() * 1024.0f + 1536.0f + 2048.0f;
    state.speed0 = func_150ADA68() * 768.0f + 768.0f;
    state.speed1 = func_150ADA68() * 768.0f + 768.0f;
    state.angle0 = func_150ADA68() * D_800AAC40;
    state.angle1 = func_150ADA68() * D_800AAC44;
    state.rate0 = (func_150ADA68() * 80.0f + 50.0f) * D_800AAC48;
    state.rate1 = (func_150ADA68() * 80.0f + 50.0f) * D_800AAC4C;

    descriptor.delta.unk0 = end->unk0 - start->unk0;
    descriptor.delta.unk4 = end->unk4 - start->unk4;
    descriptor.delta.unk8 = end->unk8 - start->unk8;
    reverse.unk0 = -descriptor.delta.unk0;
    reverse.unk4 = -descriptor.delta.unk4;
    reverse.unk8 = -descriptor.delta.unk8;
    func_151C9198(state.surfaces, start, first, &reverse, state.leaf[0], r < b, flag27, alpha, 0);
    func_151C9198(state.surfaces + 3, end, second, &descriptor.delta,
                  state.leaf[1], r < b, flag27, alpha, 0);
    /* Each surface helper constructs a trio. Release any partial result. */
    if (!state.surfaces[0] || !state.surfaces[1] || !state.surfaces[2] ||
        !state.surfaces[3] || !state.surfaces[4] || !state.surfaces[5]) {
        if (state.surfaces[0]) func_1516972C(state.surfaces[0]);
        if (state.surfaces[1]) func_1516972C(state.surfaces[1]);
        if (state.surfaces[2]) func_1516972C(state.surfaces[2]);
        if (state.surfaces[3]) func_1516972C(state.surfaces[3]);
        if (state.surfaces[4]) func_1516972C(state.surfaces[4]);
        if (state.surfaces[5]) func_1516972C(state.surfaces[5]);
        return NULL;
    }

    state.status = 0;
    state.elapsed = 0.0f;
    state.owner = owner;
    if (flag24) {
        middle.unk0 = start->unk0 + descriptor.delta.unk0 * 0.5f;
        middle.unk4 = start->unk4 + descriptor.delta.unk4 * 0.5f;
        middle.unk8 = start->unk8 + descriptor.delta.unk8 * 0.5f;
        header.unk0 = 2;
        header.unk1 = 2;
        header.unk2 = 300;
        header.unk4 = 0;
        state.light = func_1516284C(&header, (s32)&middle, r, g, b, 255, 0, 0, 16, alpha, count);
    } else {
        state.light = NULL;
    }
    descriptor.model = 89;
    descriptor.mode = 6;
    descriptor.parameter = 0x5A03;
    descriptor.lifetime = 300;
    descriptor.zero08 = 0;
    descriptor.zero0C = 0;
    descriptor.color[0] = r;
    descriptor.color[1] = g;
    descriptor.color[2] = b;
    descriptor.color[3] = 255;
    descriptor.zero14 = 0.0f;
    descriptor.zero18 = 20.0f;
    descriptor.position = *start;
    descriptor.endpoint = *end;
    descriptor.flags = (D_800BE9F0 == 0x36 ? 0 : 0x02000000) | 0x006C0000 | 0x40000000;
    descriptor.channel0 = 255;
    descriptor.channel1 = 255;
    descriptor.zero46 = 0;
    descriptor.kind = 6;
    actor = func_1513D4B8(&descriptor, (s32)&D_800A4AA0, 26, 0, 0, 24, 0, sizeof(state), alpha, count);
    /* Retail transfers the state only when the parent allocation succeeds. */
    if (actor) {
        live = (TraceSegmentState *)(actor + 0x110);
        memcpy(live, &state, sizeof(state));
        direction = descriptor.delta;
        if (func_15145128(&direction, &direction, &length, &inverse) && flag29) {
            near0.unk0 = start->unk0 + direction.unk0 * 20.0f;
            near0.unk4 = start->unk4 + direction.unk4 * 20.0f;
            near0.unk8 = start->unk8 + direction.unk8 * 20.0f;
            far0.unk0 = direction.unk0 * 500.0f + near0.unk0;
            far0.unk4 = direction.unk4 * 500.0f + near0.unk4;
            far0.unk8 = direction.unk8 * 500.0f + near0.unk8;
            near1.unk0 = end->unk0 - direction.unk0 * 20.0f;
            near1.unk4 = end->unk4 - direction.unk4 * 20.0f;
            near1.unk8 = end->unk8 - direction.unk8 * 20.0f;
            far1.unk0 = near1.unk0 - direction.unk0 * 500.0f;
            far1.unk4 = near1.unk4 - direction.unk4 * 500.0f;
            far1.unk8 = near1.unk8 - direction.unk8 * 500.0f;
            live->children[0] = func_151C8FCC(actor, &near0, &far0, r, g, b,
                                             (s32)state.leaf[0], flag27, alpha, count);
            live->children[1] = func_151C8FCC(actor, &near1, &far1, r, g, b,
                                             (s32)state.leaf[1], flag27, alpha, count);
        } else {
            live->children[0] = NULL;
            live->children[1] = NULL;
        }
        if (live->light) {
            func_1000FA64(0x4D0, middle.unk0, middle.unk4, middle.unk8, 8000, 250, 100,
                          (s32)func_151C87AC, live, 0, 8, func_150ADA20() & 255);
        }
    }
    return actor;
}

/* Trace in both directions from the midpoint of the rotated segment. */
s32 func_151C71A0(TracePairSource *source) {
    struct17 origin, end, delta, unused, middle; /* Preserve the original local vector layout. */
    f32 matrix[4][4];
    s32 firstHit, secondHit;
    u32 first[5], second[5];
    struct17 startPoint, endPoint;
    f32 startDistance, endDistance;
    s32 startIndex, endIndex;

    s32 flag27, flag29, flag30, flag31;

    if (source->mode == 1) {
        return 1;
    }
    origin.unk0 = source->x;
    origin.unk4 = source->y;
    origin.unk8 = source->z;
    func_150A8050(matrix, source->angleX, source->angleY, 0.0f);
    func_150A7960(matrix, 0.0f, source->height, 0.0f, &end.unk0, &end.unk4, &end.unk8);
    end.unk0 += origin.unk0;
    end.unk4 += origin.unk4;
    end.unk8 += origin.unk8;
    delta.unk0 = end.unk0 - origin.unk0;
    delta.unk4 = end.unk4 - origin.unk4;
    delta.unk8 = end.unk8 - origin.unk8;
    middle.unk0 = delta.unk0 * 0.5f + origin.unk0;
    middle.unk4 = delta.unk4 * 0.5f + origin.unk4;
    middle.unk8 = delta.unk8 * 0.5f + origin.unk8;
    firstHit = func_150AC9C0(middle.unk0, middle.unk4, middle.unk8,
        -delta.unk0, -delta.unk4, -delta.unk8, 0, first,
        &startPoint.unk0, &startPoint.unk4, &startPoint.unk8, &startDistance, &startIndex, 0, 0.0f);
    secondHit = func_150AC9C0(middle.unk0, middle.unk4, middle.unk8,
        delta.unk0, delta.unk4, delta.unk8, 0, second,
        &endPoint.unk0, &endPoint.unk4, &endPoint.unk8, &endDistance, &endIndex, 0, 0.0f);
    if (!firstHit || !secondHit) {
        return 1;
    }

    flag27 = ((source->flags & 0x08000000) >> 27) == 0;
    flag29 = ((source->flags & 0x20000000) >> 29) == 0;
    flag30 = ((source->flags & 0x40000000) >> 30) ? 1 : 0;
    flag31 = ((source->flags & 0x80000000) >> 31) == 0;

    func_151C756C(&startPoint, first, &endPoint, second, source, source,
        source->color & 255, (source->color & 0xff00) >> 8, (source->color & 0xff0000) >> 16,
        (source->flags & 0x1000000) >> 24, source->flags & 255, (source->flags & 0xff00) >> 8,
        (source->flags & 0xff0000) >> 16, (source->flags & 0x2000000) >> 25, (source->flags & 0x4000000) >> 26,
        flag27, flag29, flag30, (source->flags & 0x10000000) >> 28,
        (source->scales & 255) * D_800AAC38, ((source->scales & 0xff00) >> 8) * D_800AAC3C,
        flag31, 255, 1);
    return 1;
}

void func_151D5D60(void *, s16, s32, Vtx **, u8 *);
f32 *func_15144B34(s32);
void func_15145548(struct17 *, struct17 *, struct17 *, struct17 *, f32 *);
f32 sqrtf(f32);

/* Build a camera-facing strip with independent texture coordinates at each end. */
Vtx *func_151C7E98(u8 *actor, s16 view) {
    Vtx *cursor, *first;
    f32 *camera;
    struct17 delta, closest;
    struct17 ray, offset;
    f32 magnitude, scale;
    u8 fresh;
    u8 *state = actor + 0x110;

    if (!(state[0x86] & 2)) return NULL;
    if ((state[0x86] & 4) && !((*(s16 **)(state + 0x8C))[1] & (1 << view)) &&
        !((*(s16 **)(state + 0x90))[1] & (1 << view))) return NULL;

    func_151D5D60(actor + 0x100, view, 0x40, &cursor, &fresh);
    first = cursor;
    if (cursor != NULL) {
        if (fresh) {
            memcpy(((Vtx **)(actor + 0x100))[view], actor + 0xC0, 0x40);
            memcpy(((Vtx **)(actor + 0x100))[view] + 4, actor + 0xC0, 0x40);
        }
    } else {
        return NULL;
    }

    camera = func_15144B34(view);
    delta.unk0 = *(f32 *)(actor + 0x40) - *(f32 *)(actor + 0x34);
    delta.unk4 = *(f32 *)(actor + 0x44) - *(f32 *)(actor + 0x38);
    delta.unk8 = *(f32 *)(actor + 0x48) - *(f32 *)(actor + 0x3C);
    func_15145548((struct17 *)(actor + 0x34), &delta, (struct17 *)camera, &closest, NULL);
    ray.unk0 = closest.unk0 - camera[0];
    ray.unk4 = closest.unk4 - camera[1];
    ray.unk8 = closest.unk8 - camera[2];
    offset.unk0 = delta.unk4 * ray.unk8 - ray.unk4 * delta.unk8;
    offset.unk4 = delta.unk8 * ray.unk0 - ray.unk8 * delta.unk0;
    offset.unk8 = delta.unk0 * ray.unk4 - ray.unk0 * delta.unk4;
    magnitude = offset.unk0 * offset.unk0 + offset.unk4 * offset.unk4 + offset.unk8 * offset.unk8;
    if (magnitude == 0.0f) {
        offset.unk0 = 0.0f;
        offset.unk4 = 0.0f;
        offset.unk8 = 0.0f;
    } else {
        scale = *(f32 *)(actor + 0x30) / sqrtf(magnitude);
        offset.unk0 = offset.unk0 * scale;
        offset.unk4 = offset.unk4 * scale;
        offset.unk8 = offset.unk8 * scale;
    }

    cursor->v.ob[0] = *(f32 *)(actor + 0x40) - offset.unk0;
    cursor->v.ob[1] = *(f32 *)(actor + 0x44) - offset.unk4;
    cursor->v.ob[2] = *(f32 *)(actor + 0x48) - offset.unk8;
    cursor->v.tc[0] = *(f32 *)(state + 0);
    cursor->v.flag = 0;
    cursor++;

    cursor->v.ob[0] = *(f32 *)(actor + 0x34) - offset.unk0;
    cursor->v.ob[1] = *(f32 *)(actor + 0x38) - offset.unk4;
    cursor->v.ob[2] = *(f32 *)(actor + 0x3C) - offset.unk8;
    cursor->v.tc[0] = *(f32 *)(state + 4);
    cursor->v.flag = 0;
    cursor++;

    cursor->v.ob[0] = *(f32 *)(actor + 0x34) + offset.unk0;
    cursor->v.ob[1] = *(f32 *)(actor + 0x38) + offset.unk4;
    cursor->v.ob[2] = *(f32 *)(actor + 0x3C) + offset.unk8;
    cursor->v.tc[0] = *(f32 *)(state + 4);
    cursor->v.flag = 0;
    cursor++;

    cursor->v.ob[0] = *(f32 *)(actor + 0x40) + offset.unk0;
    cursor->v.ob[1] = *(f32 *)(actor + 0x44) + offset.unk4;
    cursor->v.ob[2] = *(f32 *)(actor + 0x48) + offset.unk8;
    cursor->v.tc[0] = *(f32 *)(state + 0);
    cursor->v.flag = 0;
    return first;
}

typedef struct {
    u8 pad00[0x60];
    u32 flags;
} PulsePart151C82D0;
typedef struct {
    u8 pad00[0x14];
    u8 *state;
} PulseLink151C82D0;
typedef struct {
    f32 offset[2], base[2], range[2], angle[2], rate[2];
    u32 pad28;
    PulseLink151C82D0 *link;
    u8 pad30[0x10];
    PulsePart151C82D0 *parts[5];
    f32 elapsed;
    u8 alternate, pad59[0x25];
    s16 duration, pad80, timer, period;
    u8 flags, pad87;
    u8 *attached;
    u8 pad8C[12];
    f32 phase, phaseRate;
} PulseState151C82D0;
extern s32 D_800BE9E4;
extern f32 D_800BE9A4, D_800AAC50, D_800AAC54;
f32 func_15144B68(f32);
f32 func_150AD78C(f32);

/* The timer gates movement. Only active intervals toggle the paired part flags.
 * The optional phase animation runs independently of that gate. */
s32 func_151C82D0(u8 *record) {
    PulseState151C82D0 *state = (PulseState151C82D0 *)(record + 0x110);

    if (state->flags & 1) {
        state->timer += D_800BE9E4;
        while (state->timer >= state->period) {
            state->timer -= state->period;
        }
        if (state->timer < state->duration) {
            state->flags |= 2;
        } else {
            state->flags &= ~2;
        }
    }
    if (state->flags & 2) {
        state->angle[0] += state->rate[0] * D_800BE9A4;
        state->angle[1] += state->rate[1] * D_800BE9A4;
        state->angle[0] = func_15144B68(state->angle[0]);
        state->angle[1] = func_15144B68(state->angle[1]);
        state->offset[0] = state->base[0] + state->range[0] * func_150AD78C(state->angle[0]);
        state->offset[1] = state->base[1] + state->range[1] * func_150AD78C(state->angle[1]);
        if (state->link != NULL) state->link->state[9] = 0;
        if (state->attached != NULL && (state->flags & 0x10)) state->attached[0x14] = 0;
    } else {
        if (state->link != NULL) state->link->state[9] = 1;
        if (state->attached != NULL) state->attached[0x14] = 1;
    }
    state->elapsed += D_800AAC50 * D_800BE9A4;
    while (state->elapsed > 1.0f) {
        if (state->flags & 2) state->alternate ^= 1;
        state->elapsed -= 1.0f;
    }
    if (state->alternate) {
        state->parts[0]->flags &= ~0x20000;
        state->parts[1]->flags |= 0x20000;
        state->parts[3]->flags &= ~0x20000;
        state->parts[4]->flags |= 0x20000;
    } else {
        state->parts[0]->flags |= 0x20000;
        state->parts[1]->flags &= ~0x20000;
        state->parts[3]->flags |= 0x20000;
        state->parts[4]->flags &= ~0x20000;
    }
    if (state->flags & 8) {
        record[0x5C] = func_150AD78C(state->phase) * 112.5f + D_800AAC54;
        state->phase = func_15144B68(state->phase + state->phaseRate * D_800BE9A4);
    }
    return 1;
}

void func_151C8674(s32 arg0, s32 arg1) {
    struct {
        s32 a;
        s32 b;
    } rec;

    if (arg0 != 0) {
        rec.a = arg0;
        rec.b = arg1;
        func_151403A8(&rec, 0x20);
    }
}

/* Apply owner state events and forward matching action requests. */
void func_151C86AC(u8 *owner, u8 *event, u8 eventCode) {
    u8 **ownerHome;
    u8 selector;
    u8 *state;

    ownerHome = &owner;
    switch (eventCode) {
    case 0x20:
        state = *ownerHome + 0x110;
        if ((state[0x86] & 0x10) &&
                *(s32 *)(state + 0x28) == *(s32 *)(event + 4) &&
                func_151C87E0((u8 *)*(s32 *)event, *ownerHome) != 0) {
            func_151C899C((u8 *)*(s32 *)event, *ownerHome);
            return;
        }
        return;
    case 0x3A:
        state = *ownerHome + 0x110;
        if (*(s32 *)(state + 0x28) == *(s32 *)event) {
            selector = event[4];
            switch (selector) {
            case 0:
                state[0x86] |= 2;
                return;
            case 1:
                state[0x86] &= 0xFFFD;
                return;
            case 2:
                func_151C899C(NULL, *ownerHome);
                break;
            }
        }
        break;
    }
}

s32 func_151C87AC(u8 *arg0, u8 arg1, u8 arg2, u8 arg3, s32 arg4, s32 arg5, u16 *arg6) {
    u8 *temp_v0 = *(u8 **) (arg0 + 0x18);

    if (!(*(temp_v0 + 0x86) & 2)) {
        *arg6 = 0;
    }
    return 0;
}

/* Test the owner's segment against the actor's height-scaled sphere. */
s32 func_151C87E0(u8 *actor, u8 *owner) {
    f32 actorHeight;
    f32 radius;
    f32 halfHeight;
    struct17 center;
    f32 scale;
    struct17 origin;
    struct17 endpoint;
    struct17 direction;
    f32 length;
    struct17 firstPoint;
    struct17 secondPoint;
    f32 firstDistance;
    f32 secondDistance;
    s16 height;
    s16 baseRadius;
    s16 objectRadius;
    f32 reciprocal;

    if (actor[4] < 0xBB && actor[4] != 0xFF) {
        radius = *(f32 *)(actor + 0x14C) * D_800D1C90[actor[4]]->unk1A;
    } else {
        radius = 50.0f;
    }
    func_1507C3E0((struct127 *)actor, (u16 *)&height, (u16 *)&baseRadius, (u16 *)&objectRadius);
    actorHeight = height;
    if (actorHeight == 0.0f) {
        return 0;
    }
    halfHeight = actorHeight * 0.5f;
    center.unk0 = *(f32 *)(actor + 0x14);
    center.unk4 = *(f32 *)(actor + 0x18) + halfHeight;
    center.unk8 = *(f32 *)(actor + 0x1C);
    scale = radius / halfHeight;
    origin.unk0 = *(f32 *)(owner + 0x34);
    origin.unk4 = (*(f32 *)(owner + 0x38) - center.unk4) * scale + center.unk4;
    origin.unk8 = *(f32 *)(owner + 0x3C);
    endpoint.unk0 = *(f32 *)(owner + 0x40);
    endpoint.unk4 = (*(f32 *)(owner + 0x44) - center.unk4) * scale + center.unk4;
    endpoint.unk8 = *(f32 *)(owner + 0x48);
    direction.unk0 = endpoint.unk0 - origin.unk0;
    direction.unk4 = endpoint.unk4 - origin.unk4;
    direction.unk8 = endpoint.unk8 - origin.unk8;
    if (!func_15145128(&direction, &direction, &length, &reciprocal)) {
        return 0;
    }
    if (func_151451F0(&origin, &direction, &center, radius, length,
            &firstPoint, &secondPoint, &firstDistance, &secondDistance)) {
        return 1;
    }
    return 0;
}

f32 func_150ADA68(void);
u32 func_150ADA20(void);
void func_150E7FEC(f32, u8, s16 *, void *, s16, u8, u8, u8, u8, u8, u8, s32);
u16 func_10010F88(s32, u16, s16, u8, s32, s16, s16, s16, s16, s16);
typedef struct { s16 vertices[9]; } ContactVertices;
typedef struct { u8 pad[90]; ContactVertices first,second; u8 gap[22],index; } SegmentState151C899C;
typedef struct {
    struct17 direction;
    ContactVertices surface;
    f32 radius;
    s32 kind, count;
    struct17 point;
    f32 params[6];
    s32 steps, variants;
    f32 values[4];
    s16 settings[6];
    u8 flags;
} ContactBurst;
typedef struct { u8 kind, pad; s16 duration; u8 mode, active; s8 index; } ContactCue;
extern f32 D_800AAC58,D_800AAC5C,D_800AAC60,D_800AAC64,D_800AAC68,D_800AAC6C;
extern s32 D_800AAC30[];
void func_1514FBFC(ContactBurst *, u8, s32);
struct225 *func_151602C0(Header *, Header2 *, s32, s32, s32, s32, u8, u8, s32, u8, s32);
u8 *func_151D8868(u8 *, s32, u8, s32);
s32 func_1505D024(struct127 *, s32, u16, s32);
s32 func_1000EC24(struct251 *, s32, s32 *, struct11 *, struct04 *, s32 *, u16 *);
u16 func_1000FA64(u16,s16,s16,s16,s32,u16,s16,s32,void *,s32,s32,s32);

/* Emit paired surface effects and positional sounds as the segment expires. */
void func_151C899C(u8 *actor, u8 *owner) {
    SegmentState151C899C *const state = (SegmentState151C899C *)(owner + 0x110);
    ContactBurst burst;
    Header2 point;
    Header flash;
    ContactCue cue;

    burst.radius = D_800AAC58;
    burst.params[0] = D_800AAC5C;
    burst.params[1] = D_800AAC60;
    burst.params[2] = 30.0f;
    burst.params[3] = 83.0f;
    burst.kind = 5;
    burst.count = 3;
    burst.steps = 5;
    burst.variants = 4;
    burst.settings[0] = 18;
    burst.settings[1] = 9;
    burst.settings[2] = 100;
    burst.settings[3] = 100;
    burst.settings[4] = 12;
    burst.settings[5] = 15;
    burst.flags = 0;
    burst.params[4] = 211.0f;
    burst.params[5] = 150.0f;
    burst.values[0] = 21.0f;
    burst.values[1] = D_800AAC64;
    burst.values[2] = D_800AAC68;
    burst.values[3] = D_800AAC6C;
    burst.point = *((struct17 *)(owner + 0x34));
    burst.direction = *(struct17 *)(owner + 0x4C);
    burst.surface = *(ContactVertices *)(owner + 0x16A);
    func_1514FBFC(&burst, owner[12], owner[1]);
    burst.point = *((struct17 *)(owner + 0x40));
    burst.direction.unk0 = -*(f32 *)(owner + 76);
    burst.direction.unk4 = -*(f32 *)(owner + 80);
    burst.direction.unk8 = -*(f32 *)(owner + 84);
    burst.surface = state->second;
    func_1514FBFC(&burst, owner[12], owner[1]);

    point.unk0 = *(f32 *)(owner + 52);
    point.unk4 = *(f32 *)(owner + 56);
    point.unk8 = *(f32 *)(owner + 60);
    flash.unk0 = 3;
    flash.unk1 = -1;
    flash.unk2 = func_150ADA20() % 9 + 17;
    flash.unk4 = 0;
    func_151602C0(&flash, &point, func_150ADA20() % 9 + 5, 255, 89, 0, 255, 0, 0, owner[12], owner[1]);

    point.unk0 = *(f32 *)(owner + 64);
    point.unk4 = *(f32 *)(owner + 68);
    point.unk8 = *(f32 *)(owner + 72);
    func_151602C0(&flash, &point, func_150ADA20() % 9 + 5, 255, 89, 0, 255, 0, 0, owner[12], owner[1]);
    func_150E7FEC(func_150ADA68() * 101.0f + 55.0f, func_150ADA20() % 66 + 190,
                  state->first.vertices, &((struct17 *)(owner + 0x34))->unk0, -1, 1, 1, 0, 0, 0, owner[12], 0);
    func_150E7FEC(func_150ADA68() * 101.0f + 55.0f, func_150ADA20() % 66 + 190,
                  state->second.vertices, &((struct17 *)(owner + 0x40))->unk0, -1, 1, 1, 0, 0, 0, owner[12], 0);

    if (actor) {
        func_15164F0C(2, (*(u8 **)(actor + 792))[573], 0, owner[12], owner[1]);
        cue.kind = 1;
        cue.duration = 40;
        cue.active = 1;
        cue.mode = 8;
        cue.index = -1;
        func_151D8868((u8 *)&cue, 0, 255, 0);
    }
    if (actor) func_1505D024((struct127 *)actor, D_800AAC30[state->index], 0, -1);

    func_10010F88(757, 32767, func_150ADA20() % 500, 0, 0,
                  *(f32 *)(owner + 52), *(f32 *)(owner + 56), *(f32 *)(owner + 60), 2000, 2200);
    func_1000FA64(758, *(f32 *)(owner + 64), *(f32 *)(owner + 68), *(f32 *)(owner + 72),
                  32767, 2200, 2000, (s32)func_1000EC24, (void *)5, 0, 0, func_150ADA20() % 500);
    func_1516972C(owner);
}

/* Construct a segment child and attach its owner on success. */
u8 *func_151C8FCC(u8 *owner, struct17 *point0, struct17 *point1,
        u8 red, u8 green, u8 blue, s32 leaf, u8 flag, u8 channel, s32 context) {
    u8 *result;
    SegmentSource151C8FCC source;
    SegmentDescriptor151C8FCC descriptor;
    u8 *ownerValue = owner;

    descriptor.position = *point0;
    descriptor.endpoint = *point1;
    source.width0 = D_800AAC70;
    source.width1 = D_800AAC70;
    source.height0 = 40.0f;
    source.height1 = 40.0f;
    source.weight0 = 1.0f;
    source.parameter0 = 0.0f;
    source.parameter1 = 0.0f;
    descriptor.model = 0x15;
    descriptor.parameter = 0x3403;
    descriptor.lifetime = 300;
    descriptor.zero08 = 0;
    descriptor.zero0C = 0;
    descriptor.color[0] = red;
    descriptor.color[3] = 255;
    descriptor.zero14 = 0.0f;
    descriptor.zero18 = 0.0f;
    descriptor.scale[0] = 1.0f;
    descriptor.scale[1] = 1.0f;
    descriptor.scale[2] = 1.0f;
    source.weight1 = D_800AAC74;
    descriptor.color[1] = green;
    descriptor.color[2] = blue;
    descriptor.flags = (flag ? 0x01000000 : 0) | 0x024D2006 | 0x40000000;
    descriptor.channel1 = 255;
    descriptor.channel0 = 255;
    descriptor.zero46 = 0;
    descriptor.kind = 6;
    descriptor.mode = 3;
    source.zero54 = 0;
    source.zero55 = 0;
    source.zero56 = 0;
    source.zero57 = 0;
    source.unit = 1.0f;
    source.behavior = 0;
    descriptor.leaf = leaf;
    source.parameter2 = D_800AAC78;
    result = func_151407D0(&source, 100, (u8 *)&descriptor, 0, 0, 0, 0, 1, channel, context);
    if (result != NULL) {
        memcpy(result + 0x170, &ownerValue, 4);
    }
    return result;
}

extern f32 D_800AAC7C;
s32 func_15144E80(s16 *, struct17 *, struct17 *, struct17 *);
void func_15145974(struct17 *, f32 *, f32 *);
void *func_15132A4C(void *, s32, s32, s32, u8, s32);
s32 func_15133760(u8 *, u8 *);

typedef struct {
    f32 field00, field04, width, height;
    f32 rotation[3], scale[3];
    struct17 position;
    f32 velocity[3], field40[3], field4C;
    u32 flags;
    s16 duration, resource;
    u8 field58, pad59[3];
    void *leaf;
    u8 alpha, field61, field62, field63, field64, field65, field66, field67, mode;
    signed char kind;
    u8 field6A, pad6B;
    u32 field6C;
    u8 field70, pad71;
    s16 field72, field74;
    u8 pad76[2];
    u32 field78;
} SurfaceRequest151C9198;

typedef struct {
    u8 count, pad01[3];
    struct {
        s16 resource;
        u8 frame, pad03;
        s32 value;
    } items[2];
} SurfacePair151C9198;

/* Orient three effects to the triangle and attach a resource pair to each overlay. */
void func_151C9198(u8 **out, struct17 *position, s16 *triangle, struct17 *unused,
                   void *leaf, u8 variant, u8 extraFlag, u8 slot, s32 context) {
    struct17 first, second, normal;
    SurfaceRequest151C9198 d;
    s32 i;
    SurfacePair151C9198 pair;

    if (func_15144E80(triangle, &first, &second, &normal)) {
        func_15145974(&normal, &d.rotation[1], &d.rotation[0]);
        d.field00 = 1.0f;
        d.field04 = 1.0f;
        d.scale[0] = 1.0f;
        d.scale[1] = 1.0f;
        d.scale[2] = 1.0f;
        d.height = D_800AAC7C;
        d.rotation[0] += 90.0f;
        d.width = D_800AAC7C;
        d.rotation[2] = 0.0f;
        d.position = *position;
        d.velocity[0] = 0.0f;
        d.velocity[1] = 0.0f;
        d.velocity[2] = 0.0f;
        d.field40[0] = 0.0f;
        d.field40[1] = 0.0f;
        d.field40[2] = 0.0f;
        d.field4C = 0.0f;
        d.flags = (extraFlag ? 0x400 : 0) | 0x100 | 0x800 | 0x10000 | 0x4000 | 0x40000 | 0x80000;
        d.duration = 300;
        d.resource = 0x36;
        d.field58 = 0;
        d.leaf = leaf;
        d.alpha = 255;
        d.field61 = 0;
        d.field62 = 0;
        d.field63 = 0;
        d.field64 = 0;
        d.field65 = 0;
        d.field66 = 0;
        d.field67 = 0;
        d.mode = 2;
        d.field6A = 0;
        d.field6C = 0;
        d.field70 = 0;
        d.field72 = 1;
        d.field74 = 255;
        d.kind = -1;
        out[0] = func_15132A4C(&d, 3, 255, 0, slot, context);
        if (out[0]) {
            for (i = 0; i < 2; i++) {
                func_15133760(out[0] + i * 0x40 + 0x90, out[0]);
            }
        }

        d.kind = 2;
        pair.count = 2;
        pair.items[0].frame = 4;
        pair.items[1].frame = 6;
        pair.items[0].value = 62;
        pair.items[1].value = 62;
        if (variant) {
            pair.items[0].resource = 135;
            pair.items[1].resource = 136;
        } else {
            pair.items[0].resource = 139;
            pair.items[1].resource = 140;
        }
        d.resource = 0x37;
        d.mode = 0;
        out[1] = func_15132A4C(&d, 3, 255, sizeof(pair), slot, context);
        if (out[1]) {
            for (i = 0; i < 2; i++) {
                func_15133760(out[1] + i * 0x40 + 0x90, out[1]);
            }
            memcpy(out[1] + 0x170, &pair, sizeof(pair));
        }
        d.resource = 0x38;
        if (variant) {
            pair.items[0].resource = 137;
            pair.items[1].resource = 138;
        } else {
            pair.items[0].resource = 141;
            pair.items[1].resource = 142;
        }
        out[2] = func_15132A4C(&d, 3, 255, sizeof(pair), slot, context);
        if (out[2]) {
            for (i = 0; i < 2; i++) {
                func_15133760(out[2] + i * 0x40 + 0x90, out[2]);
            }
            memcpy(out[2] + 0x170, &pair, sizeof(pair));
        }
    }
}

/* Release callback-owned resources from their live slots, then destroy the owner. */
void func_151C94D4(u8 *owner) {
    u8 *state = owner + 0x110;
    void *resource;

    if (*(void **)(owner + 0x13C) != NULL) {
        func_1516972C(*(u8 **)(state + 0x2C));
        func_1000FD38(func_151C87AC, state, 0);
    }

    resource = *(void **)(owner + 0x144);
    state = owner + 0x110;
    if (resource != NULL) {
        func_1516972C(resource);
    }
    resource = *(void **)(state + 0x38);
    if (resource != NULL) {
        func_1516972C(resource);
    }
    resource = *(void **)(state + 0x3C);
    if (resource != NULL) {
        func_1516972C(resource);
    }
    resource = *(void **)(state + 0x40);
    if (resource != NULL) {
        func_1516972C(resource);
    }
    resource = *(void **)(state + 0x44);
    if (resource != NULL) {
        func_1516972C(resource);
    }
    resource = *(void **)(state + 0x48);
    if (resource != NULL) {
        func_1516972C(resource);
    }
    resource = *(void **)(state + 0x4C);
    if (resource != NULL) {
        func_1516972C(resource);
    }
    resource = *(void **)(state + 0x50);
    if (resource != NULL) {
        func_1516972C(resource);
    }
    func_1513CA6C(owner);
}

/* Twin cleanup callback for the alternate owner finalizer. */
void func_151C95D8(u8 *owner) {
    u8 *state = owner + 0x110;
    void *resource;

    if (*(void **)(owner + 0x13C) != NULL) {
        func_1516972C(*(u8 **)(state + 0x2C));
        func_1000FD38(func_151C87AC, state, 0);
    }

    resource = *(void **)(owner + 0x144);
    state = owner + 0x110;
    if (resource != NULL) {
        func_1516972C(resource);
    }
    resource = *(void **)(state + 0x38);
    if (resource != NULL) {
        func_1516972C(resource);
    }
    resource = *(void **)(state + 0x3C);
    if (resource != NULL) {
        func_1516972C(resource);
    }
    resource = *(void **)(state + 0x40);
    if (resource != NULL) {
        func_1516972C(resource);
    }
    resource = *(void **)(state + 0x44);
    if (resource != NULL) {
        func_1516972C(resource);
    }
    resource = *(void **)(state + 0x48);
    if (resource != NULL) {
        func_1516972C(resource);
    }
    resource = *(void **)(state + 0x4C);
    if (resource != NULL) {
        func_1516972C(resource);
    }
    resource = *(void **)(state + 0x50);
    if (resource != NULL) {
        func_1516972C(resource);
    }
    func_1513CAA0(owner);
}

s32 func_151C96DC(u8 *arg0, u8 arg1) {
    u8 *ptr = *(u8 **) (arg0 + 0x170) + 0x110;

    if (*(ptr + 0x86) & 2) {
        return 1;
    }
    return 0;
}

void func_151C970C(s32 arg0, s32 arg1) {
    struct {
        s32 value;
        u8 code;
    } rec;

    rec.value = arg1;
    rec.code = arg0;
    func_151403A8(&rec, 0x3A);
}

typedef struct {
    f32 height;
    s16 vertices[9], pad16;
    u32 metadata;
    u8 flags, state;
    u16 pad1E;
    s32 value;
} BurstHeight;

s32 func_15046C80(f32 *, u16, f32, BurstHeight *);
f32 func_150ADA68(void);
u32 func_150ADA20(void);
void func_150E7FEC(f32, u8, s16 *, void *, s16, u8, u8, u8, u8, u8, u8, s32);
void func_151D5404(f32 *, f32, f32, f32, s32, s32, u8, s32);
void func_151D5334(f32 *, f32, f32, f32, s32, u8, s32);
void func_151D5514(f32 *, u8, s32);
void func_151D3FF4(f32 *, u8, s32);
void func_150E83AC(f32 *, s16, u8, s32);
u8 *func_151541B8(f32 *, f32, f32, f32, f32, u8, s32);
s32 func_15136C3C(u8 *, u8, u8, u8, u8, u8, u8, s32);
u16 func_10010F88(s32, u16, s16, u8, s32, s16, s16, s16, s16, s16);
void func_151C9AC0(u8 *, u8, s32);

/* Elevated burst with an alternate follow-up when the actor's offset is nonzero. */
void func_151C9740(u32 actor, u8 slot, s32 context) {
    f32 position[3];
    f32 contact[3];
    u8 hit;
    u8 alternate;
    f32 probe[3];
    BurstHeight result;

    if (actor != 0) {
        position[0] = *(f32 *)(actor + 0x14);
        position[1] = *(f32 *)(actor + 0x18) + 135.0f;
        position[2] = *(f32 *)(actor + 0x1C);
        hit = 0;
        {
            u8 *probeActor = (u8 *)actor;
            alternate = *(f32 *)(probeActor + 0x2D8) != 0.0f;
            if (!alternate) {
                probe[0] = position[0];
                probe[1] = position[1];
                probe[2] = position[2];
                func_1504715C(&result, probeActor);
                if (func_15046C80(probe, 0, position[1] - 200.0f, &result) && (result.flags & 1)) {
                    contact[0] = probe[0];
                    contact[1] = result.height;
                    contact[2] = probe[2];
                    hit = 1;
                    /* Preserve IDO draw order on hosts with different argument evaluation order. */
#if defined(__sgi) && !defined(__GNUC__)
                    func_150E7FEC(func_150ADA68() * 125.0f + 204.0f, func_150ADA20() % 101 + 155,
                                  result.vertices, contact, func_150ADA20() % 302 + 500, 0, 1, 0, 0, 0, slot, 0);
#else
                    {
                        f32 sample = func_150ADA68();
                        u32 shade = func_150ADA20();
                        func_150E7FEC(sample * 125.0f + 204.0f, shade % 101 + 155,
                                      result.vertices, contact, func_150ADA20() % 302 + 500, 0, 1, 0, 0, 0, slot, 0);
                    }
#endif
                }
            }
        }
        func_151D5404(position, 506.0f, 1013.0f, 0.0009871669f, 15, 20, slot, context);
        func_151D5334(position, 506.0f, 1013.0f, 0.0009871669f, 5, slot, context);
        func_151D5514(position, slot, context);
        func_151D3FF4(position, slot, context);
        func_150E83AC(hit ? contact : position, func_150ADA20() % 62 + 120, slot, context);
        /* Preserve IDO draw order on hosts with different argument evaluation order. */
#if defined(__sgi) && !defined(__GNUC__)
        func_151541B8(position, func_150ADA68() * 2.0f + 8.0f, 2.4641099f, func_150ADA20() % 56 + 200,
                      0.0f, slot, context);
#else
        {
            f32 sample = func_150ADA68();
            func_151541B8(position, sample * 2.0f + 8.0f, 2.4641099f, func_150ADA20() % 56 + 200,
                          0.0f, slot, context);
        }
#endif
        if (!alternate) {
            func_15136C3C((u8 *)actor, 0, 0, 1, 0, 0, slot, context);
        }
        func_10010F88(0x60D, 32000, 0, 0, 0, position[0], position[1], position[2], 500, 1000);
        if (alternate) {
            func_151C9AC0((u8 *)actor, slot, context);
        }
    }
}

void func_151C9AC0(u8 *arg0, u8 arg1, s32 arg2) {
    f32 position[3];
    u8 descriptor[0x24];

    position[0] = *(f32 *) (arg0 + 0x14);
    position[1] = *(f32 *) (arg0 + 0x180) + 2.0f;
    position[2] = *(f32 *) (arg0 + 0x1C);
    func_1504715C(descriptor, arg0);
    func_151ABE40(position, descriptor, 2, arg1, arg2);
}

s32 func_151C9B30(u8 *arg0) {
    u8 *temp_v0 = *(u8 **) (arg0 + 0x18);

    if (*(temp_v0 + 0x6F) == 0) {
        *(u8 *) (*(u8 **) (arg0 + 0x14) + 9) = 0;
    } else {
        *(u8 *) (*(u8 **) (arg0 + 0x14) + 9) = 1;
    }
    return 1;
}

s32 func_151C9B64(u8 *arg0, u8 *arg1) {
    u8 *temp_v0 = *(u8 **) (arg0 + 0x188);

    if (*(temp_v0 + 0x6F) == 0) {
        *arg1 = 1;
    } else {
        *(u32 *) (arg0 + 0x58) &= ~2;
        *arg1 = 0;
    }
    return 1;
}

extern struct127 D_800CC2D0[26];
extern s32 D_800BE9F0;
extern s32 D_80082FA0;
void func_151C9ED4(void *);
void func_151C9F38(void *, u8, u8, s8, u8);
void func_151CA6A0(struct108 *, u8);
void func_151CAD28(struct108 *, u8);
void func_151CCE94(struct108 *);
void func_151C9DE8(void *, u8, s8, u8, s32);
void func_151CC524(struct108 *, u8, u8, u8, u8, u8);
void func_151CC840(struct108 *, u8, u8, u8, u8, u8);
void func_151CCD1C(struct108 *, u8, u8, u8);
void func_151CB5FC(struct108 *, u8, u8, s8, u8);
void func_151CAB78(struct108 *, u8);

/* Reset tagged effects, then dispatch using the live attached-actor kind. */
void func_151C9BA0(struct108 *owner, s32 command) {
    s32 slot;
    s32 kind;

    func_151C9ED4(owner);
    slot = owner->unk3D0->unk65;
    if (slot != 0) {
        kind = D_800CC2D0[slot - 1].id;
        if (kind == 0x23 || kind == 0x8A) {
            command = 27;
        }
    }
    switch (command) {
    case 35:
        func_151C9F38(owner, 1, 1, -1, 255);
        func_151CA6A0(owner, 0);
        break;
    case 31:
    case 41:
        func_151C9F38(owner, 2, 1, -1, 255);
        func_151CAD28(owner, 0);
        break;
    case 12:
    case 22:
        func_151CAD28(owner, 0);
        func_151CCE94(owner);
        break;
    case 27:
        if (D_800BE9F0 == 0x27) {
            func_151C9DE8(owner, 1, -1, 255, 1);
        } else {
            if (D_80082FA0 == 0) {
                func_151CC524(owner, 255, 0, 0, 1, 255);
                func_151CC840(owner, 255, 0, 0, 1, 255);
            } else {
                func_151CCD1C(owner, 255, 0, 0);
            }
            func_151C9F38(owner, 3, 1, -1, 255);
            func_151CB5FC(owner, 1, 1, -1, 255);
        }
        break;
    case 36:
        func_151C9F38(owner, 0, 1, -1, 255);
        func_151CA6A0(owner, 0);
        break;
    case 9:
    default:
        func_151CAB78(owner, 0);
        break;
    case 18:
    case 24:
    case 56:
    case 59:
        break;
    }
}

extern s32 D_800BE9F0;
void func_151C9F38(void *, u8, u8, s8, u8);
void func_151CC524(struct108 *, u8, u8, u8, u8, u8);
void func_151CC840(struct108 *, u8, u8, u8, u8, u8);
void func_151CCF08(u8 *owner, u8 slot, s8 kind, u8 channel);
void func_150BDE90(void *, u8, s32);
void func_151CB5FC(struct108 *, u8, u8, s8, u8);

/* Submit the ordered effect suite and mark category 0x27 after the helpers. */
void func_151C9DE8(void *owner, u8 slot, s8 kind, u8 selector, s32 value) {
    func_151C9F38(owner, 4, slot, kind, selector);
    func_151CC524(owner, 0, 50, 255, slot, selector);
    func_151CC840(owner, 0, 50, 255, slot, selector);
    func_151CCF08(owner, slot, kind, selector);
    func_150BDE90(owner, selector, value);
    func_151CB5FC(owner, 2, slot, kind, selector);
    if (D_800BE9F0 == 0x27) {
        D_8008CD00 = 1;
    }
}

void func_15160274(s32, u8);
void func_1515572C(void *, u8);
void func_151A561C(s32, u8);
void func_151494E0(s32, u8);

/* All four handlers share the same record. Only the second takes a pointer
 * directly, so convert the N64 address back to its declared pointer type. */
void func_151C9ED4(void *owner) {
    void *value = owner;

    func_15160274((s32)&value, 0x21);
    func_1515572C((void *)(s32)&value, 0x21);
    func_151A561C((s32)&value, 0x21);
    func_151494E0((s32)&value, 0x21);
    D_8008CD00 = 0;
}

typedef struct {
    f32 x, y, width, height;
    u8 resource, pad11;
    u16 lifetime, flags, value16, alpha;
    u8 style, red, green, blue, value1E, color[5];
    u32 zero24, mask, mode, value30, value34, value38, value3C;
    u8 zero40, value41, pad42[2], slot, pad45[3];
    f32 scaleX, scaleY, offsetX, offsetY;
} CornerSprite151CAD28;
typedef struct {
    struct108 *owner;
    f32 initial, range;
    u8 first, second, tail[74];
} CornerState151CAD28;
void *func_1515548C(u8 *, s32, s32 *, s32, s32, u8, s32);
extern f32 D_800AAE8C, D_800AAE90, D_800AAE94, D_800AAE98;

typedef struct {
    f32 red, green, blue, alpha;
} MarkerColor151C9F38;

typedef struct {
    void *owner;
    f32 initial, range;
    u8 flags, layers, reserved0E[10];
    f32 lower, upper, scale, reserved24, previous;
    MarkerColor151C9F38 start, target;
    f32 height, remaining;
    s8 kind;
    u8 reserved55[3];
} MarkerState151C9F38;

extern MarkerColor151C9F38 D_800AAC80, D_800AAC90[], D_800AACE0[];
extern f32 D_800AAD30[], D_800AAD44[], D_800AAD58[];
extern f32 D_800AAD6C[][2], D_800AAD94[][2], D_800AAE88;

/* Submit the animated marker and its larger backing sprite independently. */
void func_151C9F38(void *owner, u8 mode, u8 alternate, s8 kind, u8 selector) {
    CornerSprite151CAD28 desc;
    u8 *sprite;
    MarkerState151C9F38 state;

    state.start = D_800AAC80;
    state.target = D_800AAC90[mode];
    state.height = D_800AAD44[mode] - 1.0f;
    state.owner = owner;
    state.initial = 0.0f;
    state.range = 130.0f;
    state.layers = 0;
    /* Keep the empty base mask explicit so IDO joins before the byte store. */
    state.flags = (kind == -1 ? 0 : 4) | 0;
    state.kind = kind;

    desc.lifetime = 300;
    desc.value16 = 1;
    desc.alpha = 255;
    desc.style = 7;
    desc.color[0] = 255;
    desc.color[1] = 255;
    desc.color[2] = 255;
    desc.color[3] = 255;
    desc.color[4] = 255;
    desc.zero24 = 0;
    desc.mask = 0x200004;
    desc.mode = 0x1F0601;
    desc.value38 = 128;
    desc.value3C = 32;
    desc.zero40 = 0;
    desc.value41 = 10;
    desc.slot = ((struct108 *)owner)->unk23D;
    desc.x = D_800AAD58[mode];
    desc.y = 0.0f;
    desc.width = D_800AAD30[mode];
    desc.height = D_800AAD44[mode];
    desc.resource = 255;
    desc.flags = (alternate ? 0x40 : 0) | 0x10 | (1U << (((struct108 *)owner)->unk23D + 11));
    desc.value30 = 8;
    desc.value34 = 84;

    state.previous = D_800AAE88;
    state.lower = D_800AAD6C[mode][D_80082FA0 == 1];
    state.upper = 0.0f;
    state.scale = D_800AAD94[mode][D_80082FA0 == 1];
    state.layers = 3;
    desc.red = D_800AAC90[mode].red;
    desc.green = D_800AAC90[mode].green;
    desc.blue = D_800AAC90[mode].blue;
    desc.value1E = D_800AAC90[mode].alpha;
    sprite = func_1515548C((u8 *)&desc, 8, NULL, 0, sizeof(state), selector, 1);
    if (sprite != NULL) {
        memcpy(sprite + 0x70, &state, sizeof(state));
    }

    state.layers = 0;
    desc.width = D_800AAD30[mode] + 2.0f;
    desc.height = D_800AAD44[mode] + 2.0f;
    desc.red = D_800AACE0[mode].red;
    desc.green = D_800AACE0[mode].green;
    desc.blue = D_800AACE0[mode].blue;
    desc.value1E = D_800AACE0[mode].alpha;
    sprite = func_1515548C((u8 *)&desc, 0, NULL, 0, sizeof(state), selector, 0);
    if (sprite != NULL) {
        memcpy(sprite + 0x70, &state, sizeof(state));
    }
}

typedef struct {
    struct108 *owner;
    f32 initial, range;
    u8 first, second, reserved0E[10];
    f32 lower, upper, scale, angle, limit;
    u8 reserved2C[44];
} OrbitState151CA6A0;

/* Place four green corners, then twelve markers spaced by one twelfth of a turn. */
void func_151CA6A0(struct108 *owner, u8 alternate) {
    CornerSprite151CAD28 desc;
    u8 *sprite;
    OrbitState151CA6A0 state;
    s32 i;
    u8 reserved[8]; /* Preserve the descriptor and state offsets in the 0xF8-byte frame. */
    (void)sizeof(reserved);

    state.owner = owner;
    state.initial = 0.0f;
    state.range = 130.0f;
    state.second = 0;
    state.first = 0;
    desc.height = 25.0f;
    desc.width = 25.0f;
    if (D_80082FA0 > 0) {
        desc.resource = 115;
    } else {
        desc.resource = 93;
    }
    desc.lifetime = 300;
    desc.flags = (1U << (owner->unk23D + 11)) | 0x50;
    desc.value16 = 1;
    desc.alpha = 255;
    desc.style = 7;
    desc.red = 0;
    desc.green = 255;
    desc.blue = 0;
    desc.value1E = 130;
    desc.color[0] = 255;
    desc.color[1] = 255;
    desc.color[2] = 255;
    desc.color[3] = 255;
    desc.color[4] = 255;
    desc.zero24 = 0;
    desc.mask = 0x200004;
    desc.mode = 0x1F0601;
    desc.value30 = 8;
    desc.value34 = 68;
    desc.value38 = 128;
    desc.value3C = 32;
    desc.zero40 = 0;
    desc.value41 = 10;
    desc.slot = owner->unk23D;

    /* Bits 1 and 2 select the orientation for each corner. */
    desc.flags &= 0xFFF9;
    desc.flags |= 6;
    desc.x = 25.0f;
    desc.y = 25.0f;
    sprite = func_1515548C((u8 *)&desc, (u8)(alternate ? 4 : 0), NULL, 0, sizeof(state), 255, 1);
    if (sprite != NULL) {
        memcpy(sprite + 0x70, &state, sizeof(state));
    }

    desc.flags &= 0xFFF9;
    desc.flags |= 4;
    desc.x = -25.0f;
    desc.y = 25.0f;
    sprite = func_1515548C((u8 *)&desc, (u8)(alternate ? 4 : 0), NULL, 0, sizeof(state), 255, 1);
    if (sprite != NULL) {
        memcpy(sprite + 0x70, &state, sizeof(state));
    }

    desc.flags &= 0xFFF9;
    desc.flags |= 0;
    desc.x = -25.0f;
    desc.y = -25.0f;
    sprite = func_1515548C((u8 *)&desc, (u8)(alternate ? 4 : 0), NULL, 0, sizeof(state), 255, 1);
    if (sprite != NULL) {
        memcpy(sprite + 0x70, &state, sizeof(state));
    }

    desc.flags &= 0xFFF9;
    desc.flags |= 2;
    desc.x = 25.0f;
    desc.y = -25.0f;
    sprite = func_1515548C((u8 *)&desc, (u8)(alternate ? 4 : 0), NULL, 0, sizeof(state), 255, 1);
    if (sprite != NULL) {
        memcpy(sprite + 0x70, &state, sizeof(state));
    }

    /* Advance the angle even if a marker allocation fails. */
    desc.height = 3.0f;
    desc.width = 3.0f;
    desc.x = 0.0f;
    desc.y = 0.0f;
    desc.resource = 153;
    desc.flags = (1U << (owner->unk23D + 11)) | 0x50;
    desc.value30 = 8;
    desc.value34 = 68;
    state.limit = D_800AAE8C;
    state.lower = D_80082FA0 == 1 ? -62.0f : -50.0f;
    state.upper = 0.0f;
    state.scale = D_80082FA0 == 1 ? D_800AAE90 : D_800AAE94;
    i = 0;
    state.angle = 0.0f;
    do {
        sprite = func_1515548C((u8 *)&desc, 7, NULL, 0, sizeof(state), 255, 1);
        if (sprite != NULL) {
            memcpy(sprite + 0x70, &state, sizeof(state));
        }
        state.angle += D_800AAE98;
        i++;
    } while (i < 12);
}

extern void (*D_8008FC10[])(u8 *, u8 *, u8);

/* Release a matching owner before dispatching the event to the selected effect. */
void func_151CAACC(u8 *resource, s32 eventAddress, u8 command) {
    u8 *event = (u8 *)eventAddress;
    void (*callback)(u8 *, u8 *, u8);

    if (command == 0x21) {
        u8 **owner = (u8 **)event;

        if (*(u8 **)(resource + 0x70) == *owner) {
            func_1516972C(resource);
        }
    } else if (command == 0) {
        u8 *actor = *(u8 **)event;

        if (*(u8 **)(resource + 0x70) == *(u8 **)(actor + 0x318)) {
            func_1516972C(resource);
        }
    }
    callback = D_8008FC10[resource[0x7D]];
    if (callback != NULL) {
        callback(resource, event, command);
    }
}

typedef struct {
    u8 pad[52];
    f32 x, y;
    u8 tail[324];
} CornerView151CAD28;
typedef struct {
    struct108 *owner;
    u8 *center;
    u16 *tile;
    s32 column, rowOffset;
} Lens151CB110;
typedef struct {
    s8 kind, slot, mode, pad;
    u16 lifetime;
    u8 active, reserved;
} CornerHeader151CAD28;

extern u8 D_800BE616;
extern s32 D_800BE620;
extern CornerView151CAD28 *D_800BE628;
void *func_1515FF74(void *, s32, u8, s32);

/* Create the centered marker at 12 or 24 units per side. */
void func_151CAB78(struct108 *owner, u8 alternate) {
    CornerSprite151CAD28 desc;
    u8 *sprite;
    CornerState151CAD28 state;

    state.owner = owner;
    state.initial = 0.0f;
    state.range = 130.0f;
    state.second = 0;
    state.first = 0;
    desc.width = desc.height = (D_80082FA0 > 0 ? 2.0f : 1.0f) * 12.0f;
    desc.resource = 100;
    desc.lifetime = 300;
    desc.flags = (1U << (owner->unk23D + 11)) | 0x50;
    desc.value16 = 1;
    desc.alpha = 255;
    desc.style = 7;
    desc.red = 255;
    desc.green = 200;
    desc.blue = 0;
    desc.value1E = 130;
    desc.color[0] = 255;
    desc.color[1] = 255;
    desc.color[2] = 255;
    desc.color[3] = 255;
    desc.color[4] = 255;
    desc.zero24 = 0;
    desc.mask = 0x200004;
    desc.mode = 0x1F0601;
    desc.value30 = 8;
    desc.value34 = 68;
    desc.value38 = 128;
    desc.value3C = 32;
    desc.zero40 = 0;
    desc.value41 = 10;
    desc.x = 0.0f;
    desc.y = 0.0f;
    desc.slot = owner->unk23D;

    sprite = func_1515548C((u8 *)&desc, (u8)(alternate ? 4 : 0), NULL, 0, sizeof(state), 255, 1);
    if (sprite != NULL) {
        memcpy(sprite + 0x70, &state, sizeof(state));
    }
}

/* Place four corner sprites and optionally reserve the 24 by 24 lens tile. */
void func_151CAD28(struct108 *owner, u8 alternate) {
    CornerSprite151CAD28 desc;
    u8 *sprite;
    CornerState151CAD28 state;
    CornerHeader151CAD28 header;

    state.owner = owner;
    state.initial = 0.0f;
    state.range = 130.0f;
    state.second = 0;
    state.first = 0;
    desc.height = 25.0f;
    desc.width = 25.0f;
    if (D_80082FA0 > 0) {
        desc.resource = 114;
    } else {
        desc.resource = 101;
    }
    desc.lifetime = 300;
    desc.flags = (1U << (owner->unk23D + 11)) | 0x50;
    desc.value16 = 1;
    desc.alpha = 255;
    desc.style = 7;
    desc.red = 0;
    desc.green = 255;
    desc.blue = 0;
    desc.value1E = 130;
    desc.color[0] = 255;
    desc.color[1] = 255;
    desc.color[2] = 255;
    desc.color[3] = 255;
    desc.color[4] = 255;
    desc.zero24 = 0;
    desc.mask = 0x200004;
    desc.mode = 0x1F0601;
    desc.value30 = 8;
    desc.value34 = 68;
    desc.value38 = 128;
    desc.value3C = 32;
    desc.zero40 = 0;
    desc.value41 = 10;
    desc.slot = owner->unk23D;

    /* Bits 1 and 2 select the orientation for each corner. */
    desc.flags &= 0xFFF9;
    desc.flags |= 6;
    desc.x = 25.0f;
    desc.y = 25.0f;
    sprite = func_1515548C((u8 *)&desc, (u8)(alternate ? 4 : 0), NULL, 0, sizeof(state), 255, 1);
    if (sprite != NULL) {
        memcpy(sprite + 0x70, &state, sizeof(state));
    }

    desc.flags &= 0xFFF9;
    desc.flags |= 4;
    desc.x = -25.0f;
    desc.y = 25.0f;
    sprite = func_1515548C((u8 *)&desc, (u8)(alternate ? 4 : 0), NULL, 0, sizeof(state), 255, 1);
    if (sprite != NULL) {
        memcpy(sprite + 0x70, &state, sizeof(state));
    }

    desc.flags &= 0xFFF9;
    desc.flags |= 0;
    desc.x = -25.0f;
    desc.y = -25.0f;
    sprite = func_1515548C((u8 *)&desc, (u8)(alternate ? 4 : 0), NULL, 0, sizeof(state), 255, 1);
    if (sprite != NULL) {
        memcpy(sprite + 0x70, &state, sizeof(state));
    }

    desc.flags &= 0xFFF9;
    desc.flags |= 2;
    desc.x = 25.0f;
    desc.y = -25.0f;
    sprite = func_1515548C((u8 *)&desc, (u8)(alternate ? 4 : 0), NULL, 0, sizeof(state), 255, 1);
    if (sprite != NULL) {
        memcpy(sprite + 0x70, &state, sizeof(state));
    }

    /* Framebuffer callback func_151CB110 uses the tile after the link. */
    if (!D_800BE616) {
        Lens151CB110 link;
        u8 *record;

        link.owner = owner;
        link.center = (u8 *)&D_800BE628[owner->unk23D];
        link.column = (s32)(((CornerView151CAD28 *)link.center)->x - 12.0f);
        link.rowOffset = (s32)(((CornerView151CAD28 *)link.center)->y - 12.0f) * D_800BE620;
        header.kind = 14;
        header.slot = -1;
        header.mode = 1;
        header.lifetime = 300;
        header.active = 1;
        record = func_1515FF74(&header, 0x498, 255, 1);
        if (record != NULL) {
            link.tile = (u16 *)(record + 0x30);
            memcpy(record + 0x18, &link, sizeof(link));
        }
    }
}

extern f32 fabsf(f32);
#if defined(__sgi) && !defined(__GNUC__)
#pragma intrinsic (fabsf)
#endif
extern u8 D_800BEAC0, D_800BEAC1, D_800BEAC2;
f32 func_15145A0C(f32, f32, f32);

typedef struct FrameEffectNode1515FDA0 FrameEffectNode1515FDA0;

/* Framebuffer callback 1. Snapshot the tile before writing any mirrored samples. */
void func_151CB110(FrameEffectNode1515FDA0 *node, void *framebuffer) {
    Lens151CB110 *lens;
    u8 *center;
    s32 i, offset, source;
    f32 y, x, radius, scale;

    struct { s32 x, y; } dst[2];
    struct { s32 x, y; } uv[2];
    f32 dx, dy;

    if (D_800BEAC0 || D_800BEAC1 || D_800BEAC2) {
        return;
    }
    lens = (Lens151CB110 *)((u8 *)node + 0x18);
    center = lens->center;
    i = 0;
    source = lens->column + lens->rowOffset;
    for (offset = 0; i < 24; i++, offset += 24) {
        memcpy(lens->tile + offset, (u16 *)framebuffer + source, 48);
        source += D_800BE620;
    }
    for (y = -1.0f; y < 0; y += (1.0f / 12.0f)) {
        radius = func_15145A0C(fabsf(y), 1.0f, 1.0f);
        if (radius != 0.0f) {
            dst[0].y = (s32)(*(f32 *)(center + 0x38) + y * 12.0f) * D_800BE620;
            dst[1].y = (s32)(*(f32 *)(center + 0x38) - y * 12.0f) * D_800BE620;
            for (x = -radius; x < 0; x += (1.0f / 12.0f)) {
                /* Keep both subtractions to preserve single-precision rounding. */
                scale = 1.0f - func_15145A0C(fabsf(x), radius, 1.0f / radius) *
                    (1.0f - (1.0f - radius * 0.6693121791f));
                dst[0].x = (s32)(*(f32 *)(center + 0x34) + x * 12.0f);
                dst[1].x = (s32)(*(f32 *)(center + 0x34) - x * 12.0f);
                dx = x * scale * 12.0f;
                dy = y * scale * 12.0f;
                uv[0].x = dx + 12.0f;
                uv[0].y = (s32)(dy + 12.0f) * 24;
                uv[1].x = 12.0f - dx;
                uv[1].y = (s32)(12.0f - dy) * 24;
                *((u16 *)framebuffer + dst[0].y + dst[0].x) = *(lens->tile + uv[0].x + uv[0].y);
                *((u16 *)framebuffer + dst[0].y + dst[1].x) = *(lens->tile + uv[1].x + uv[0].y);
                *((u16 *)framebuffer + dst[1].y + dst[1].x) = *(lens->tile + uv[1].x + uv[1].y);
                *((u16 *)framebuffer + dst[1].y + dst[0].x) = *(lens->tile + uv[0].x + uv[1].y);
            }
        }
    }
}

void func_151CB49C(u8 *arg0, u8 **arg1, u8 arg2) {
    if (arg2 == 0x21) {
        if (*(s32 *)(arg0 + 0x18) == *(s32 *)arg1) {
            func_1516972C(arg0);
        }
    } else if (arg2 == 0) {
        u8 *target = *arg1;

        if (*(s32 *)(arg0 + 0x18) == *(s32 *)(target + 0x318)) {
            func_1516972C(arg0);
        }
    }
}

typedef struct {u8 reserved[0x19E];u16 gate;} ConditionalBlendPeer;
typedef struct {
    u8 reserved00[0x36C];
    u16 *flags;
    u8 reserved370[0x64];
    ConditionalBlendPeer *peer;
} ConditionalBlendOwner;
typedef struct {ConditionalBlendOwner *owner;f32 current,target;} ConditionalBlendState;
typedef struct {u8 reserved00[0x2E];u8 output;u8 reserved2F[0x41];ConditionalBlendState blend;} ConditionalByteBlend;
extern f32 D_800AAEA8;
/* Smooth the enabled target and publish the low byte of its unsigned conversion. */
ConditionalBlendState *func_151CB510(ConditionalByteBlend *record) {
    ConditionalBlendState *blend = &record->blend;
    ConditionalBlendOwner *owner = blend->owner;
    f32 target;
    if ((*owner->flags & 0x2000) && owner->peer->gate == 0) {
        target = blend->target;
    } else {
        target = 0.0f;
    }
    blend->current += (target - blend->current) * D_800AAEA8;
    record->output = (u32)blend->current;
    return blend;
}

typedef struct {
    struct108 *view;
    f32 initial, range;
    u8 flags, mode, side, reserved0F;
    f32 phase, alpha, lower, upper, scale;
    u8 reserved24[0x30];
    s8 index;
} MarkerFade151CB970;

extern f32 D_800AAD84[], D_800AADAC[];

/* Give each side two sprites with complementary opacity in update slot 5. */
void func_151CB5FC(struct108 *owner, u8 mode, u8 alternate, s8 index, u8 selector) {
    CornerSprite151CAD28 desc;
    u8 *sprite;
    MarkerFade151CB970 state;

    state.view = owner;
    state.initial = 255.0f;
    state.range = 255.0f;
    state.mode = mode;
    /* Keep the zero flag term so IDO selects a register before storing the byte. */
    state.flags = (index == -1 ? 0 : 4) | 0;
    state.index = index;
    state.phase = 0.0f;
    state.alpha = 255.0f;
    desc.width = 49.0f;
    desc.height = 18.0f;
    desc.lifetime = 300;
    desc.flags = (alternate ? 0x40 : 0) | 0x32 | (1U << (owner->unk23D + 11));
    desc.value16 = 1;
    desc.alpha = 255;
    desc.style = 7;
    desc.red = 255;
    desc.green = 255;
    desc.blue = 255;
    desc.color[0] = 255;
    desc.color[1] = 255;
    desc.color[2] = 255;
    desc.color[3] = 255;
    desc.color[4] = 255;
    desc.zero24 = 0;
    desc.mask = 0x200004;
    desc.mode = 0x1F0601;
    desc.value30 = 7;
    desc.value34 = 34;
    desc.value38 = 128;
    desc.value3C = 32;
    desc.zero40 = 0;
    desc.value41 = 7;
    desc.slot = owner->unk23D;
    state.side = 0;
    desc.value1E = 255;
    desc.resource = 123;
    desc.x = 88.0f;
    desc.y = 91.0f;
    state.lower = D_800AAD84[D_80082FA0 == 1];
    state.upper = 0.0f;
    state.scale = D_800AADAC[D_80082FA0 == 1];
    sprite = func_1515548C((u8 *)&desc, 5, NULL, 0, sizeof(state), selector, 0);
    if (sprite != NULL) {
        memcpy(sprite + 0x70, &state, sizeof(state));
    }

    desc.value1E = 0;
    desc.resource = 124;
    sprite = func_1515548C((u8 *)&desc, 5, NULL, 0, sizeof(state), selector, 0);
    if (sprite != NULL) {
        memcpy(sprite + 0x70, &state, sizeof(state));
    }

    desc.flags &= ~2;
    desc.x = -88.0f;
    desc.y = 91.0f;
    desc.value1E = 255;
    desc.resource = 123;
    state.side = 1;
    sprite = func_1515548C((u8 *)&desc, 5, NULL, 0, sizeof(state), selector, 0);
    if (sprite != NULL) {
        memcpy(sprite + 0x70, &state, sizeof(state));
    }

    desc.value1E = 0;
    desc.resource = 124;
    sprite = func_1515548C((u8 *)&desc, 5, NULL, 0, sizeof(state), selector, 0);
    if (sprite != NULL) {
        memcpy(sprite + 0x70, &state, sizeof(state));
    }
}

typedef struct {
    struct108 *view;
    u8 reserved04[8];
    u8 flags, reserved0D, selector, reserved0F;
    f32 first, second;
} EffectResetState;

typedef struct {
    u8 selector;
    u8 reserved01[3];
    struct108 *view;
} EffectResetEvent;

/* Reset both accumulators only for the selected view and channel. */
void func_151CB918(u8 *resource, u8 *payload, u8 command) {
    EffectResetEvent *event = (EffectResetEvent *)payload;
    EffectResetState *state = (EffectResetState *)(resource + 0x70);

    if (command == 0x37 && state->selector == event->selector && state->view == event->view) {
        state->second = state->first = 0.0f;
        state->flags |= 1;
    }
}

extern f32 D_800AAEAC, D_800AAEB0, D_800AAEB4;
f32 sinf(f32);

/* Slide the marker into its sampled position and crossfade the paired sprites. */
s32 func_151CB970(u8 *resource) {
    MarkerFade151CB970 *state = (MarkerFade151CB970 *)(resource + 0x70);
    f32 sample = func_151CC1D4(resource);
    u8 alpha;
    f32 offset = (1.0f - (sample - state->lower) * state->scale) * 75.0f;
    f32 target;
    f32 start;

    if (state->flags & 1) {
        target = 91.0f + offset;
        start = 112.0f + offset;
        *(f32 *)(resource + 0x14) = sinf(state->phase) * (start - target) + target;
        state->phase += D_800AAEAC * D_800BE9A4;
        if (state->phase >= D_800AAEB0) {
            *(f32 *)(resource + 0x14) = target;
            state->flags &= ~1;
        }
    } else {
        *(f32 *)(resource + 0x14) = 91.0f + offset;
    }
    if (state->mode == 2) {
        *(f32 *)(resource + 0x14) -= 20.0f;
    }
    alpha = (u32)state->alpha;
    if (resource[0x20] == 0x7C) {
        resource[0x2E] = 255 - alpha;
    } else {
        resource[0x2E] = alpha;
    }
    state->alpha += (255.0f - state->alpha) * D_800AAEB4;
    return 1;
}

/* Release the resource when the event identifies its owner or linked actor. */
void func_151CBB6C(u8 *resource, u8 **owner, u8 event) {
    if (event == 0x21) {
        if (*(u8 **)(resource + 0x20) == *owner) {
            func_1516972C(resource);
        }
    } else if (event == 0) {
        u8 *actor = *owner;
        if (*(u8 **)(resource + 0x20) == *(u8 **)(actor + 0x318)) {
            func_1516972C(resource);
        }
    }
}

extern f32 D_800AAEB8;
void func_1514373C(f32, f32, f32 *, f32 *);

typedef struct {
    u8 reserved[0x18];
    f32 offset, unused, scale, base, previous;
} SampleRotation;

/* Recompute the radius-55 offset only when the sampled value changes. */
s32 func_151CBBE0(u8 *resource) {
    f32 angle;
    SampleRotation *state = (SampleRotation *)(resource + 0x70);
    f32 sample = func_151CC1D4(resource);

    if (sample != state->previous) {
        state->previous = sample;
        angle = (sample - state->offset) * state->scale * D_800AAEB8;
        func_1514373C(state->base + angle, 55.0f,
                      (f32 *)(resource + 0x10), (f32 *)(resource + 0x14));
    }
    return 1;
}

typedef struct {
    u8 reserved00[0xC];
    u8 flags, reserved0D[0xB];
    f32 lower, upper, scale, reserved24, previous;
    f32 start[4], target[4];
    f32 height, remaining;
} MarkerTint151CBC60;

/* Update slot 8 scales the marker height and fades its color over 35 ticks. */
s32 func_151CBC60(u8 *resource) {
    MarkerTint151CBC60 *state = (MarkerTint151CBC60 *)(resource + 0x70);
    f32 sample = func_151CC1D4(resource);

    if (sample != state->previous) {
        state->previous = sample;
        *(f32 *)(resource + 0x1C) = state->height - (sample - state->lower) * state->scale * state->height + 1.0f;
    }
    if (state->flags & 2) {
        state->remaining -= D_800BE9A4;
        if (state->remaining <= 0.0f) {
            resource[0x2B] = state->target[0];
            resource[0x2C] = state->target[1];
            resource[0x2D] = state->target[2];
            resource[0x2E] = state->target[3];
            state->flags &= ~2;
        } else {
            resource[0x2B] = (state->start[0] - state->target[0]) *
                             (state->remaining * (1.0f / 35.0f)) + state->target[0];
            resource[0x2C] = (state->start[1] - state->target[1]) *
                             (state->remaining * (1.0f / 35.0f)) + state->target[1];
            resource[0x2D] = (state->start[2] - state->target[2]) *
                             (state->remaining * (1.0f / 35.0f)) + state->target[2];
            resource[0x2E] = (state->start[3] - state->target[3]) *
                             (state->remaining * (1.0f / 35.0f)) + state->target[3];
        }
    }
    return 1;
}

typedef struct {
    u8 reserved[0x28];
    f32 percent;
    u8 tail[0x18];
} EffectPercent;

typedef struct {
    struct108 *view;
    u8 reserved04[8];
    u8 flags;
    u8 reserved0D[11];
    f32 lower, upper;
    u8 reserved20[0x34];
    s8 index;
} EffectSample;

extern EffectPercent *D_800C3958[];
extern f32 D_800AAEC0;

/* Clamp either a percentage interpolation or the midpoint of two view values. */
f32 func_151CC1D4(u8 *resource) {
    EffectSample *state = (EffectSample *)(resource + 0x70);
    f32 value;

    if (state->flags & 4) {
        f32 fraction = D_800C3958[0][state->index].percent * D_800AAEC0;
        value = state->lower + (state->upper - state->lower) * fraction;
    } else {
        value = (state->view->unk19C + state->view->unk1A0) * 0.5f;
    }
    if (value < state->lower) {
        value = state->lower;
    } else if (value > state->upper) {
        value = state->upper;
    }
    return value;
}

typedef struct {
    struct108 *owner;
} MarkerOwnerEvent151CC2BC;

void func_151CC290(void *arg0) {
    MarkerOwnerEvent151CC2BC value;

    value.owner = arg0;

    func_1515572C(&value, 0x46);
}

typedef struct {
    struct108 *owner;
    u8 reserved04[8];
    u8 flags;
    u8 reserved0D[0x1F];
    f32 red, green, blue, alpha;
    u8 reserved3C[0x14];
    f32 timer;
} MarkerFlash151CC2BC;

/* Restore the saved color on event 0x46 for this marker's owner. */
void func_151CC2BC(u8 *resource, u8 *event, u8 command) {
    MarkerFlash151CC2BC *state = (MarkerFlash151CC2BC *)(resource + 0x70);

    if (command == 0x46 && state->owner == ((MarkerOwnerEvent151CC2BC *)event)->owner) {
        state->flags |= 2;
        state->timer = 35.0f;
        resource[0x2B] = (u32)state->red;
        resource[0x2C] = (u32)state->green;
        resource[0x2D] = (u32)state->blue;
        resource[0x2E] = (u32)state->alpha;
    }
}

extern f32 D_800AAEC4, D_800AAEC8, D_800AAECC, D_800AAED0;

/* Create the vertical and horizontal arms independently. */
void func_151CC524(struct108 *owner, u8 red, u8 green, u8 blue, u8 alternate, u8 selector) {
    CornerSprite151CAD28 desc;
    u8 *sprite;
    CornerState151CAD28 state;

    state.owner = owner;
    state.initial = 0.0f;
    state.range = 130.0f;
    state.second = 0;
    state.first = 0;
    desc.offsetX = 0.0f;
    desc.offsetY = 0.0f;
    desc.lifetime = 300;
    desc.flags = (alternate ? 0x40 : 0) | 0x10 | 0x80 | 0x100 | 0x200 | (1U << (owner->unk23D + 11));
    desc.value16 = 1;
    desc.alpha = 255;
    desc.style = 7;
    desc.red = red;
    desc.green = green;
    desc.blue = blue;
    desc.value1E = 130;
    desc.color[0] = 255;
    desc.color[1] = 255;
    desc.color[2] = 255;
    desc.color[3] = 255;
    desc.color[4] = 255;
    desc.zero24 = 0;
    desc.mask = 0x200004;
    desc.mode = 0x1F0601;
    desc.value30 = 8;
    desc.value34 = 68;
    desc.value38 = 128;
    desc.value3C = 32;
    desc.zero40 = 0;
    desc.value41 = 10;
    desc.slot = owner->unk23D;
    desc.scaleX = D_800AAEC4;
    desc.scaleY = 1.0f;
    desc.resource = 154;
    desc.width = 28.0f;
    desc.height = D_800AAEC8;
    desc.x = 0.0f;
    desc.y = -37.0f;
    sprite = func_1515548C((u8 *)&desc, 9, NULL, 0, sizeof(state), selector, 1);
    if (sprite != NULL) {
        memcpy(sprite + 0x70, &state, sizeof(state));
    }

    desc.scaleX = 1.0f;
    desc.scaleY = D_800AAECC;
    desc.resource = 155;
    desc.width = D_800AAED0;
    desc.height = 28.0f;
    desc.x = -37.0f;
    desc.y = 0.0f;
    sprite = func_1515548C((u8 *)&desc, 9, NULL, 0, sizeof(state), selector, 1);
    if (sprite != NULL) {
        memcpy(sprite + 0x70, &state, sizeof(state));
    }
}

extern f32 D_800AAED4, D_800AAED8;

/* Project one of the camera target's angles onto the effect axis. */
s32 func_151CC77C(u8 *effect) {
    struct108 *camera = *(struct108 **)(effect + 0x70);
    struct127 *target = camera->unk3D0;
    struct126 *data;
    struct17 *direction;
    f32 first, second;
    f32 offset;

    if (target == NULL) return 0;
    data = target->unk31C;
    if (data == NULL) return 0;
    direction = (struct17 *)((u8 *)data + 0x130);
    func_15145974(direction, &first, &second);
    if (effect[0x20] == 0x9A) {
        offset = -(first * D_800AAED4 * 2560.0f);
        *(f32 *)(effect + 0x60) = offset + offset;
    } else {
        offset = second * D_800AAED8 * 2560.0f;
        *(f32 *)(effect + 0x64) = offset + offset;
    }
    return 1;
}

/* Build the center, four axis markers and four diagonal markers in order. */
void func_151CC840(struct108 *owner, u8 red, u8 green, u8 blue, u8 alternate, u8 selector) {
    CornerSprite151CAD28 desc;
    u8 *sprite;
    CornerState151CAD28 state;

    state.owner = owner;
    state.initial = 0.0f;
    state.range = 130.0f;
    state.second = 0;
    state.first = 0;
    desc.lifetime = 300;
    desc.flags = (alternate ? 0x40 : 0) | 0x10 | (1U << (owner->unk23D + 11));
    desc.value16 = 1;
    desc.alpha = 255;
    desc.style = 7;
    desc.red = red;
    desc.green = green;
    desc.blue = blue;
    desc.value1E = 180;
    desc.color[0] = 255;
    desc.color[1] = 255;
    desc.color[2] = 255;
    desc.color[3] = 255;
    desc.color[4] = 255;
    desc.zero24 = 0;
    desc.mask = 0x200004;
    desc.mode = 0x1F0601;
    desc.value30 = 8;
    desc.value34 = 68;
    desc.value38 = 128;
    desc.value3C = 32;
    desc.zero40 = 0;
    desc.value41 = 10;
    desc.x = 0.0f;
    desc.y = 0.0f;
    desc.slot = owner->unk23D;
    desc.resource = 100;
    desc.height = 12.0f;
    desc.width = 12.0f;
    sprite = func_1515548C((u8 *)&desc, 0, NULL, 0, sizeof(state), selector, 1);
    if (sprite != NULL) {
        memcpy(sprite + 0x70, &state, sizeof(state));
    }

    /* Bits 1 and 2 select orientation. Explicit zero orientations preserve IDO scheduling. */
    desc.resource = 157;
    desc.flags &= 0xFFF9;
    desc.flags |= 0;
    desc.height = 7.0f;
    desc.width = 7.0f;
    desc.x = 55.0f;
    desc.y = 0.0f;
    sprite = func_1515548C((u8 *)&desc, 0, NULL, 0, sizeof(state), selector, 1);
    if (sprite != NULL) {
        memcpy(sprite + 0x70, &state, sizeof(state));
    }

    desc.flags &= 0xFFF9;
    desc.flags |= 2;
    desc.x = -55.0f;
    desc.y = 0.0f;
    sprite = func_1515548C((u8 *)&desc, 0, NULL, 0, sizeof(state), selector, 1);
    if (sprite != NULL) {
        memcpy(sprite + 0x70, &state, sizeof(state));
    }

    desc.resource = 156;
    desc.flags &= 0xFFF9;
    desc.flags |= 4;
    desc.x = 0.0f;
    desc.y = 55.0f;
    sprite = func_1515548C((u8 *)&desc, 0, NULL, 0, sizeof(state), selector, 1);
    if (sprite != NULL) {
        memcpy(sprite + 0x70, &state, sizeof(state));
    }

    desc.flags &= 0xFFF9;
    desc.flags |= 0;
    desc.x = 0.0f;
    desc.y = -55.0f;
    sprite = func_1515548C((u8 *)&desc, 0, NULL, 0, sizeof(state), selector, 1);
    if (sprite != NULL) {
        memcpy(sprite + 0x70, &state, sizeof(state));
    }

    desc.resource = 158;
    desc.flags &= 0xFFF9;
    desc.flags |= 6;
    desc.height = 6.0f;
    desc.width = 6.0f;
    desc.x = 44.0f;
    desc.y = 44.0f;
    sprite = func_1515548C((u8 *)&desc, 0, NULL, 0, sizeof(state), selector, 1);
    if (sprite != NULL) {
        memcpy(sprite + 0x70, &state, sizeof(state));
    }

    desc.flags &= 0xFFF9;
    desc.flags |= 4;
    desc.x = -44.0f;
    desc.y = 44.0f;
    sprite = func_1515548C((u8 *)&desc, 0, NULL, 0, sizeof(state), selector, 1);
    if (sprite != NULL) {
        memcpy(sprite + 0x70, &state, sizeof(state));
    }

    desc.flags &= 0xFFF9;
    desc.flags |= 0;
    desc.x = -44.0f;
    desc.y = -44.0f;
    sprite = func_1515548C((u8 *)&desc, 0, NULL, 0, sizeof(state), selector, 1);
    if (sprite != NULL) {
        memcpy(sprite + 0x70, &state, sizeof(state));
    }

    desc.flags &= 0xFFF9;
    desc.flags |= 2;
    desc.x = 44.0f;
    desc.y = -44.0f;
    sprite = func_1515548C((u8 *)&desc, 0, NULL, 0, sizeof(state), selector, 1);
    if (sprite != NULL) {
        memcpy(sprite + 0x70, &state, sizeof(state));
    }
}

/* Center the tinted marker and attach its initial state. */
void func_151CCD1C(struct108 *owner, u8 red, u8 green, u8 blue) {
    CornerSprite151CAD28 desc;
    u8 *sprite;
    CornerState151CAD28 state;

    state.owner = owner;
    state.initial = 0.0f;
    state.range = 130.0f;
    state.second = 0;
    state.first = 0;
    desc.lifetime = 300;
    desc.flags = (1U << (owner->unk23D + 11)) | 0x50;
    desc.value16 = 1;
    desc.alpha = 255;
    desc.style = 7;
    desc.red = red;
    desc.green = green;
    desc.blue = blue;
    desc.value1E = 180;
    desc.color[0] = 255;
    desc.color[1] = 255;
    desc.color[2] = 255;
    desc.color[3] = 255;
    desc.color[4] = 255;
    desc.zero24 = 0;
    desc.mask = 0x200004;
    desc.mode = 0x1F0601;
    desc.value30 = 8;
    desc.value34 = 68;
    desc.value38 = 128;
    desc.value3C = 32;
    desc.zero40 = 0;
    desc.value41 = 10;
    desc.x = 0.0f;
    desc.y = 0.0f;
    desc.slot = owner->unk23D;
    desc.resource = 180;
    desc.width = 65.0f;
    desc.height = 65.0f;

    sprite = func_1515548C((u8 *)&desc, 0, NULL, 0, sizeof(state), 255, 1);
    if (sprite != NULL) {
        memcpy(sprite + 0x70, &state, sizeof(state));
    }
}

void *func_151A4FD0(s32, u32, s32, s32, s32, s32, u8, u32);

/* Give the green view effect a copy of its owner pointer for the callback. */
void func_151CCE94(struct108 *owner) {
    u8 *record;
    struct108 *link;

    if (D_800BE616) {
        link = owner;
        record = func_151A4FD0(0, 0, 0, 255, 0, owner->unk23D, 1, sizeof(link));
        if (record != NULL) {
            memcpy(record + 0x20, &link, sizeof(link));
        }
    }
}

extern s32 D_80082FA0;
extern f32 D_800AAD8C[], D_800AADB4[];
typedef struct { u8 id[4]; } RowResources151CCF08;
extern RowResources151CCF08 D_8008FC28;
typedef struct {
    u8 *owner;
    f32 initial, range;
    u8 flags, mode, reserved[10];
    f32 offset, phase, scale;
    u8 pad[48];
    s8 kind;
    u8 tail[3];
} RowState151CCF08;
typedef struct {
    f32 x, y, width, height;
    u8 resource, pad11;
    u16 lifetime, flags, value16, alpha;
    u8 style, colors[9];
    u32 zero24, mask, mode, value30, value34, value38, value3C;
    u8 zero40, value41, pad42[2], slot, pad45[3];
    f32 scaleX, scaleY, offsetX, offsetY;
} RowSprite151CCF08;

void func_151CCF08(u8 *owner, u8 slot, s8 kind, u8 channel) {
    RowSprite151CCF08 sprite;
    u8 *result;
    RowState151CCF08 state;
    u8 row;
    u8 column;

    /* The two display modes use different vertical offsets and scales. */
    state.phase = 0;
    state.offset = D_800AAD8C[D_80082FA0 == 1];
    state.scale = D_800AADB4[D_80082FA0 == 1];
    state.owner = owner;
    state.initial = 0;
    state.range = 130;
    state.flags = (s32)(kind == -1 ? 0 : 4);
    state.kind = kind;
    sprite.lifetime = 300;
    sprite.flags = (slot ? 0x40 : 0) | 0x10 | 0x20;
    sprite.value16 = 1;
    sprite.alpha = 255;
    sprite.style = 7;
    sprite.colors[0] = 255;
    sprite.colors[1] = 255;
    sprite.colors[2] = 255;
    sprite.colors[3] = 255;
    sprite.colors[4] = 255;
    sprite.colors[5] = 255;
    sprite.colors[6] = 255;
    sprite.colors[7] = 255;
    sprite.colors[8] = 255;
    sprite.zero24 = 0;
    sprite.mask = 0x200004;
    sprite.mode = 0x1F0601;
    sprite.value30 = 8;
    sprite.value34 = 19;
    sprite.value38 = 128;
    sprite.value3C = 32;
    sprite.zero40 = 0;
    sprite.value41 = 0;
    sprite.offsetX = 0;
    sprite.offsetY = 0;
    sprite.scaleX = 1;
    sprite.scaleY = 1;
    sprite.width = 35.75f;
    sprite.height = 16;
    sprite.slot = owner[0x23D];
    /* Share the four resource IDs. Only the second row adds flag 4. */
    for (row = 0; row < 2; row++) {
        RowResources151CCF08 resources;
        resources = D_8008FC28;
        sprite.y = row ? 92.0f : -90.0f;
        sprite.flags |= row ? 4 : 0;
        if (row) state.mode = 5;
        else state.mode = 4;
        for (column = 0; column < 4; column++) {
            sprite.x = (u32)column * 71.5f + 35.75f - 143.0f;
            sprite.resource = resources.id[column];
            result = func_1515548C((u8 *)&sprite, 11, NULL, 0, sizeof(state), channel, 1);
            if (result != NULL) memcpy(result + 0x70, &state, sizeof(state));
        }
    }
}

void func_151CD224(u8 *arg0) {
    f32 sampled = func_151CC1D4(arg0);
    Func151CD224Record *record = (Func151CD224Record *)(arg0 + 0x70);
    f32 adjustment;
    s32 mode;

    adjustment = (1.0f - (sampled - record->offset) * record->scale) * 75.0f;
    mode = record->mode;
    if (mode == 5) {
        *(f32 *)(arg0 + 0x14) = 92.0f + adjustment;
    } else if (mode == 4) {
        *(f32 *)(arg0 + 0x14) = -92.0f - adjustment;
    }
}
