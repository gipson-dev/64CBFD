#include <ultra64.h>

#include "structs.h"
extern f32 D_800A21A0[][3], D_800A21F4[][3], D_800A233C;
extern u8 D_800A2248[];


extern void func_1513CAA0();

typedef struct {
    u8 pad0[0x24];
    struct102 *resource24;
    struct102 *resource28;
    struct102 *resource2C;
    struct102 *resource30;
    struct102 *resource34;
} ActorOwnedResources101148;

extern void func_1513CA6C();

typedef struct {
    u8 pad0[0x110];
    ActorOwnedResources101148 resources;
    u8 pad148[0x58];
    u16 handle1A0;
} ActorResourceOwner101090;

/* Non-matching placeholders for the text-only asm slice asm/12DAB0.s. */

#ifdef CBFD_COLORED_PRIMARY
s32 func_15100600() { return 0; }
#else
s32 func_15100600(struct127 *a, f32 *b, f32 *c, u8 d, s16 e, u8 f, u8 g, u8 h, f32 i, f32 j, f32 k, f32 l, u8 m, u8 n, s32 o) {
    return 0;
}
#endif

/* Stop the unsigned handle, retire each owned object, then retire the actor. */
void func_15101090(ActorResourceOwner101090 *volatile actor) {
    extern void func_100111C8(u16 handle);
    extern void func_1516972C(struct102 *resource);
    u16 handle;
    ActorOwnedResources101148 *resources;

    handle = actor->handle1A0;
    if (handle != 0) {
        func_100111C8(handle);
    }
    resources = &actor->resources;
    if (resources->resource28 != NULL) {
        func_1516972C(resources->resource28);
    }
    if (resources->resource2C != NULL) {
        func_1516972C(resources->resource2C);
    }
    if (resources->resource24 != NULL) {
        func_1516972C(resources->resource24);
    }
    if (resources->resource30 != NULL) {
        func_1516972C(resources->resource30);
    }
    if (resources->resource34 != NULL) {
        func_1516972C(resources->resource34);
    }
    func_1513CA6C((struct210 *)actor);
}

/* Release owned objects in retail order, then destroy their actor. */
void func_15101148(struct210 *volatile actor) {
    extern void func_1516979C(struct102 *resource);
    struct102 *resource;
    ActorOwnedResources101148 *resources;

    resource = *(struct102 **)((u8 *)actor + 0x138);
    if (resource != NULL) {
        func_1516979C(resource);
    }
    resources = (ActorOwnedResources101148 *)((u8 *)actor + 0x110);
    if (resources->resource2C != NULL) {
        func_1516979C(resources->resource2C);
    }
    if (resources->resource24 != NULL) {
        func_1516979C(resources->resource24);
    }
    if (resources->resource30 != NULL) {
        func_1516979C(resources->resource30);
    }
    if (resources->resource34 != NULL) {
        func_1516979C(resources->resource34);
    }
    func_1513CAA0(actor);
}

s32 func_151011E8(u8 *arg0) {
    u8 *temp_v0 = *(u8 **)(arg0 + 0x124) + 0x110;

    *(s32 *)(temp_v0 + 0x28) = 0;
    func_1513CA6C(arg0);
}

s32 func_15101210(u8 *arg0) {
    u8 *temp_v0 = *(u8 **)(arg0 + 0x124) + 0x110;

    *(s32 *)(temp_v0 + 0x28) = 0;
    func_1513CAA0(arg0);
}

s32 func_15101238(u8 *arg0) {
    u8 *temp_v0 = *(u8 **)(arg0 + 0x18) + 0x110;

    *(s32 *)(temp_v0 + 0x2C) = 0;
    func_151617C4(arg0);
}

s32 func_15101260(u8 *arg0) {
    u8 *temp_v0 = *(u8 **)(arg0 + 0x18) + 0x110;

    *(s32 *)(temp_v0 + 0x2C) = 0;
    func_151617E4(arg0);
}

s32 func_15101288(u8 *arg0) {
    u8 *temp_v0 = *(u8 **)(arg0 + 0xD0) + 0x110;

    *(s32 *)(temp_v0 + 0x24) = 0;
    func_1513173C(arg0);
}

s32 func_151012B0(u8 *arg0) {
    u8 *temp_v0 = *(u8 **)(arg0 + 0xD0) + 0x110;

    *(s32 *)(temp_v0 + 0x24) = 0;
    func_1513175C(arg0);
}

s32 func_151012D8(u8 *arg0) {
    u8 *temp_v0 = *(u8 **)(arg0 + 0x170) + 0x110;

    *(s32 *)(temp_v0 + 0x30) = 0;
    func_151411A4(arg0);
}

s32 func_15101300(u8 *arg0) {
    u8 *temp_v0 = *(u8 **)(arg0 + 0x170) + 0x110;

    *(s32 *)(temp_v0 + 0x30) = 0;
    func_151411C4(arg0);
}

s32 func_15101328(u8 *arg0) {
    u8 *temp_v0 = *(u8 **)(arg0 + 0xA8) + 0x110;

    *(s32 *)(temp_v0 + 0x34) = 0;
    func_1513173C(arg0);
}

s32 func_15101350(u8 *arg0) {
    u8 *temp_v0 = *(u8 **)(arg0 + 0xA8) + 0x110;

    *(s32 *)(temp_v0 + 0x34) = 0;
    func_1513175C(arg0);
}

typedef struct {
    f32 x, y, z;
} BeamVec15101378;
typedef struct {
    s16 v[9];
} BeamSurface15101378;
typedef struct {
    u8 pad[180];
    f32 distance;
    BeamVec15101378 target;
    u8 pad196[36];
    BeamVec15101378 direction;
    BeamSurface15101378 plane;
    u8 pad262[3], mode;
} BeamAim15101378;
typedef struct {
    s32 active;
    u8 pad[55], tag, pad60[56], mask, pad117[351];
    u8 *bones;
    u8 pad472[324];
    BeamAim15101378 *aim;
} BeamParent15101378;
typedef struct {
    u8 pad[9], hidden, pad10[4];
    s16 x, y, z;
} BeamMarker15101378;
typedef struct {
    u8 on, pad;
    BeamSurface15101378 plane;
} BeamHit15101378;
typedef struct {
    u8 pad[4], on;
} BeamTip15101378;
typedef struct {
    u8 pad[20];
    BeamMarker15101378 *marker;
    u8 pad24[28];
    BeamVec15101378 pos, end;
    u8 pad76[12];
    u32 flags;
    u8 pad92[76];
    f32 width, height;
    u8 pad176[36], visible, pad213[59], on, pad273;
    BeamSurface15101378 plane;
    u8 pad292[80], enabled;
} BeamChild15101378;
typedef struct {
    BeamParent15101378 *actor;
    u8 tag, pad5[3];
    BeamVec15101378 a, b;
    u8 bone, pad33[2], flags;
    BeamChild15101378 *beam, *hit, *marker, *line, *tip;
    f32 scale, pad60[2], distance;
} BeamState15101378;
typedef struct {
    u8 pad[52];
    BeamVec15101378 pos, end;
    u8 pad76[196];
    BeamState15101378 state;
} BeamRay15101378;
extern u8 D_800C35EA;
void func_15143134(f32 *, f32 *, u8 *);
f32 func_15143E64(f32 *);
s32 func_150AC9C0(f32, f32, f32, f32, f32, f32, f32 *, BeamSurface15101378 *, f32 *, f32 *, f32 *, f32 *,
                  s32 *, s32, f32);
/* Track a bone ray and update its impact, tip, marker and two beam resources. */
s32 func_15101378(BeamRay15101378 *r) {
    volatile s8 alive = 1;
    BeamState15101378 *s = &r->state;
    BeamParent15101378 *p = s->actor;
    s8 result;
    BeamSurface15101378 plane;
    BeamVec15101378 delta;
    u8 contact;
    u8 *matrix;
    BeamVec15101378 dir;
    f32 fraction;
    u8 mode;
    BeamChild15101378 *obj;
    BeamHit15101378 *h;
    BeamTip15101378 *t; /* Preserve the retail frame and collision output offsets. */
    u8 reserved[56];
    if (!p->active || p->tag != s->tag) {
        alive = 0;
    } else {
        contact = 1;
        if (p->bones && (D_800C35EA != 1 || (p->mask & 15) != 15)) {
            matrix = p->bones + s->bone * 64;
            func_15143134(&s->a.x, &r->pos.x, matrix);
            if (s->flags & 2) {
                mode = p->aim->mode;
                if (mode) {
                    r->end = p->aim->target;
                    s->distance = p->aim->distance;
                    plane = p->aim->plane;
                    delta.x = r->end.x - r->pos.x;
                    delta.y = r->end.y - r->pos.y;
                    delta.z = r->end.z - r->pos.z;
                } else {
                    contact = 0;
                    mode = 2;
                    s->distance = 2000.0f;
                    delta.x = p->aim->direction.x * 2000.0f;
                    delta.y = p->aim->direction.y * 2000.0f;
                    delta.z = p->aim->direction.z * 2000.0f;
                    r->end.x = r->pos.x + delta.x;
                    r->end.y = r->pos.y + delta.y;
                    r->end.z = r->pos.z + delta.z;
                }
            } else {
                func_15143134(&s->b.x, &dir.x, matrix);
                dir.x = dir.x - r->pos.x;
                dir.y = dir.y - r->pos.y;
                dir.z = dir.z - r->pos.z;
                {
                    if (func_150AC9C0(r->pos.x, r->pos.y, r->pos.z, dir.x, dir.y, dir.z, &fraction,
                                      &plane, &r->end.x, &r->end.y, &r->end.z, NULL, NULL, 0, 0)) {
                        delta.x = r->end.x - r->pos.x;
                        delta.y = r->end.y - r->pos.y;
                        delta.z = r->end.z - r->pos.z;
                        result = 1;
                        s->distance = func_15143E64(&delta.x);
                    } else {
                        result = 0;
                    }
                    mode = result;
                }
            }
        } else {
            mode = 0;
        }
        if (mode) {
            s->flags |= 1;
            if (s->hit) {
                /* Offset long contact rays twenty units back from the impact. */
                obj = s->hit;
                h = (BeamHit15101378 *)((u8 *)obj + 272);
                if (mode == 1 && contact) {
                    if (s->distance > 40.0f) {
                        f32 inv = 1.0f / s->distance;
                        obj->pos.x = r->end.x - delta.x * inv * 20.0f;
                        obj->pos.y = r->end.y - delta.y * inv * 20.0f;
                        obj->pos.z = r->end.z - delta.z * inv * 20.0f;
                    } else {
                        obj->pos = r->end;
                    }
                    h->plane = plane;
                    h->on |= 1;
                } else {
                    h->on &= ~1;
                }
            }
            if (s->tip) {
                obj = s->tip;
                t = (BeamTip15101378 *)((u8 *)obj + 168);
                if ((mode == 2 || mode == 3) && contact) {
                    obj->end = r->end;
                    t->on |= 1;
                } else {
                    t->on &= ~1;
                }
            }
            if (s->marker) {
                obj = s->marker;
                obj->marker->x = r->end.x;
                obj->marker->y = r->end.y;
                obj->marker->z = r->end.z;
                if (contact) {
                    obj->marker->hidden = 0;
                } else {
                    obj->marker->hidden = 1;
                }
            }
            if (s->beam) {
                obj = s->beam;
                obj->end = r->pos;
                obj->pos.y = obj->width * s->scale;
                obj->pos.z = obj->height * s->scale;
                obj->visible |= 1;
            }
            if (s->line) {
                obj = s->line;
                obj->pos = r->pos;
                obj->end = r->end;
                obj->flags &= ~4;
                obj->enabled |= 1;
            }
            return alive;
        } else {
            s->flags &= ~1;
            if (s->hit) {
                s->hit->on &= ~1;
            }
            if (s->marker) {
                s->marker->marker->hidden = 1;
            }
            if (s->beam) {
                s->beam->visible &= ~1;
            }
            if (s->line) {
                s->line->enabled &= ~1;
            }
            if (s->tip) {
                *((u8 *)s->tip + 172) &= ~1;
            }
        }
    }
    return alive;
}


extern f32 D_800A2288;
typedef struct {
    u8 *source;
    u8 pad04[30], view, flags;
    u8 pad24[20];
    f32 halfWidth;
    u8 pad3C[8];
    f32 length, frequency, amplitude, phase, unused, offset;
} RibbonState151019C4;
typedef struct {
    u8 pad00[52];
    struct17 start, end;
    u8 pad4C[116];
    Vtx vertexTemplate[4];
    u8 *buffers[4];
    RibbonState151019C4 state;
} RibbonOwner151019C4;
void func_151D5D60(void *, s16, s32, Vtx **, u8 *);
void *memcpy(void *, const void *, u32);
f32 *func_15144B34(s32);
void func_15145548(struct17 *, struct17 *, struct17 *, struct17 *, f32 *);
f32 sqrtf(f32);
f32 sinf(f32);

/* Limit the ribbon length and orient its width toward the selected camera. */
Vtx *func_151019C4(RibbonOwner151019C4 *owner, s16 view) {
    RibbonState151019C4 *state = &owner->state;
    Vtx *cursor, *first;
    struct17 *eye;
    struct17 delta, closest, eyeDelta, side;
    f32 squared, scale;
    f32 limit;
    struct17 start, tip;
    f32 length;
    u8 fresh;
    s32 u0, u1, span, wrapped;
    f32 rate;
    if (view == owner->state.view && (!owner->state.source || (*(u8 **)(owner->state.source + 796))[407]))
        return NULL;
    if (!(state->flags & 1))
        goto empty;
    func_151D5D60(owner->buffers, view, 0x40, &cursor, &fresh);
    first = cursor;
    if (cursor != NULL) {
        if (fresh) {
            memcpy(owner->buffers[view], owner->vertexTemplate, 0x40);
            memcpy(owner->buffers[view] + 0x40, owner->vertexTemplate, 0x40);
        }
    } else {
        return NULL;
    }

    eye = (struct17 *)func_15144B34(view);
    limit = D_800A2288;
    start = owner->start;

    if (limit < state->length) {
        f32 ratio = limit / state->length;
        delta.unk0 = (owner->end.unk0 - start.unk0) * ratio;
        delta.unk4 = (owner->end.unk4 - start.unk4) * ratio;
        delta.unk8 = (owner->end.unk8 - start.unk8) * ratio;
        tip.unk0 = start.unk0 + delta.unk0;
        tip.unk4 = start.unk4 + delta.unk4;
        tip.unk8 = start.unk8 + delta.unk8;
        length = D_800A2288;
    } else {
        tip = owner->end;
        delta.unk0 = tip.unk0 - start.unk0;
        delta.unk4 = tip.unk4 - start.unk4;
        delta.unk8 = tip.unk8 - start.unk8;
        length = state->length;
    }
    func_15145548(&start, &delta, eye, &closest, NULL);
    eyeDelta.unk0 = closest.unk0 - eye->unk0;
    eyeDelta.unk4 = closest.unk4 - eye->unk4;
    eyeDelta.unk8 = closest.unk8 - eye->unk8;
    side.unk0 = delta.unk4 * eyeDelta.unk8 - eyeDelta.unk4 * delta.unk8;
    side.unk4 = delta.unk8 * eyeDelta.unk0 - eyeDelta.unk8 * delta.unk0;
    side.unk8 = delta.unk0 * eyeDelta.unk4 - eyeDelta.unk0 * delta.unk4;
    squared = side.unk0 * side.unk0 + side.unk4 * side.unk4 + side.unk8 * side.unk8;
    if (squared == 0.0f) {
        side.unk8 = side.unk4 = side.unk0 = 0.0f;
    } else {
        scale = state->halfWidth / sqrtf(squared);
        side.unk0 *= scale;
        side.unk4 *= scale;
        side.unk8 *= scale;
    }

    rate = sinf(state->phase);
    rate = state->frequency + state->amplitude * rate;
    u0 = state->offset;
    u1 = state->offset + length * rate;
    span = u1 - u0;
    /* Keep the texture span intact when rebasing into signed vertex coordinates. */
    if (u1 > 32767 || u0 < -32768) {
        wrapped = u0;
        while (wrapped > 8192)
            wrapped -= 8192;
        while (wrapped < 0)
            wrapped += 8192;
        u0 = wrapped - 32768;
        u1 = wrapped + span - 32768;
    }
    cursor->v.ob[0] = tip.unk0 + side.unk0;
    cursor->v.ob[1] = tip.unk4 + side.unk4;
    cursor->v.ob[2] = tip.unk8 + side.unk8;
    cursor->v.tc[1] = 0;
    cursor->v.tc[0] = u1;
    cursor->v.flag = 0;
    cursor++;
    cursor->v.ob[0] = tip.unk0 - side.unk0;
    cursor->v.ob[1] = tip.unk4 - side.unk4;
    cursor->v.ob[2] = tip.unk8 - side.unk8;
    cursor->v.tc[1] = 1984;
    cursor->v.tc[0] = u1;
    cursor->v.flag = 0;
    cursor++;
    cursor->v.ob[0] = start.unk0 - side.unk0;
    cursor->v.ob[1] = start.unk4 - side.unk4;
    cursor->v.ob[2] = start.unk8 - side.unk8;
    cursor->v.tc[1] = 1984;
    cursor->v.tc[0] = u0;
    cursor->v.flag = 0;
    cursor++;
    cursor->v.ob[0] = start.unk0 + side.unk0;
    cursor->v.ob[1] = start.unk4 + side.unk4;
    cursor->v.ob[2] = start.unk8 + side.unk8;
    cursor->v.tc[1] = 0;
    cursor->v.tc[0] = u0;
    cursor->v.flag = 0;
    return first;
empty:
    return NULL;
}

typedef struct {
    u8 pad00[0x2C];
    f32 halfWidth, halfHeight;
    f32 x, y, z;
    u8 pad40[0x80];
    Vtx vertexTemplate[4];
    u8 *buffers[4];
    u8 flags, pad111;
    s16 triangle[9];
} SurfaceQuad15101F50;

s32 func_15144E80(s16 *, f32 *, f32 *, f32 *);
s32 func_15145128(struct17 *, struct17 *, f32 *, f32 *);

/* Build a quad in the surface plane, keeping the template colors and UVs. */
Vtx *func_15101F50(SurfaceQuad15101F50 *owner, s16 view) {
    s32 pad;
    Vtx *cursor, *first;
    struct17 width, height;
    u8 fresh;

    func_151D5D60(owner->buffers, view, 0x40, &cursor, &fresh);
    first = cursor;
    if (cursor != NULL) {
        if (fresh) {
            memcpy(owner->buffers[view], owner->vertexTemplate, 0x40);
            memcpy(owner->buffers[view] + 0x40, owner->vertexTemplate, 0x40);
        }
    } else {
        return NULL;
    }
    if (!(owner->flags & 1)) {
        return NULL;
    }
    if (!func_15144E80(owner->triangle, (f32 *)&width, (f32 *)&height, NULL)) {
        return NULL;
    }
    func_15145128(&width, &width, NULL, NULL);
    func_15145128(&height, &height, NULL, NULL);
    width.unk0 *= owner->halfWidth;
    width.unk4 *= owner->halfWidth;
    width.unk8 *= owner->halfWidth;
    height.unk0 *= owner->halfHeight;
    height.unk4 *= owner->halfHeight;
    height.unk8 *= owner->halfHeight;

    cursor[0].v.ob[0] = owner->x - width.unk0 + height.unk0;
    cursor[0].v.ob[1] = owner->y - width.unk4 + height.unk4;
    cursor[0].v.ob[2] = owner->z - width.unk8 + height.unk8;
    cursor[0].v.flag = 0;

    cursor[1].v.ob[0] = owner->x + width.unk0 + height.unk0;
    cursor[1].v.ob[1] = owner->y + width.unk4 + height.unk4;
    cursor[1].v.ob[2] = owner->z + width.unk8 + height.unk8;
    cursor[1].v.flag = 0;

    cursor[2].v.ob[0] = owner->x + width.unk0 - height.unk0;
    cursor[2].v.ob[1] = owner->y + width.unk4 - height.unk4;
    cursor[2].v.ob[2] = owner->z + width.unk8 - height.unk8;
    cursor[2].v.flag = 0;

    cursor[3].v.ob[0] = owner->x - width.unk0 - height.unk0;
    cursor[3].v.ob[1] = owner->y - width.unk4 - height.unk4;
    cursor[3].v.ob[2] = owner->z - width.unk8 - height.unk8;
    cursor[3].v.flag = 0;
    return first;
}

typedef struct {
    ActorOwnedResources101148 resources;
    f32 scale, targetScale, scaleStep;
    u8 pad44[12];
    f32 phase, phaseStep;
    f32 angle, rate, targetRate, rateLimit, rateTimer, ratePeriod, rateStep;
    f32 level, targetLevel, baseLevel, levelRange, levelTimer, levelPeriod, levelStep;
} DriftState151022AC;

typedef struct {
    u8 pad[0x5C];
    u8 level;
    u8 pad5D[0xB3];
    DriftState151022AC state;
} DriftOwner151022AC;
extern f32 D_800A228C;
extern f32 D_800BE9A4, D_800A2290, D_800A2294;
s32 func_150ADA20(void);
f32 func_150ADA68(void);
f32 func_15144B68(f32);

/* Advance the wrapped phase and angle, then ease the rate and level
 * toward independently timed random targets. Only attached resources
 * consume their extra random samples. */
s32 func_151022AC(DriftOwner151022AC *owner) {
    DriftState151022AC *s = &owner->state;
    u8 *resource;
    u8 *res2C;
    u8 *res34;
    f32 factor;
    f32 limit;
    f32 phase;

    s->phase += s->phaseStep * D_800BE9A4;
    phase = func_15144B68(s->phase);
    limit = D_800A228C;
    s->phase = phase;
    s->angle += s->rate * D_800BE9A4;
    while (s->angle > limit) s->angle -= 65536.0f;
    while (s->angle < -32768.0f) s->angle += 65536.0f;
    s->rateTimer -= D_800BE9A4;
    if (s->rateTimer < 0.0f) {
        s->rateTimer = func_150ADA68() * s->ratePeriod;
        s->targetRate = func_150ADA68() * (s->rateLimit + s->rateLimit) - s->rateLimit;
    }
    s->rate += (s->targetRate - s->rate) * s->rateStep;
    s->scale += (s->targetScale - s->scale) * s->scaleStep;
    if (s->resources.resource28 != NULL) {
        resource = (u8 *)s->resources.resource28;
        factor = (func_150ADA68() * D_800A2290 + D_800A2294) * s->scale;
        *(f32 *)(resource + 0x2C) = *(f32 *)(resource + 0x30) = factor;
    }
    s->levelTimer -= D_800BE9A4;
    if (s->levelTimer < 0.0f) {
        s->levelTimer = func_150ADA68() * s->levelPeriod;
        s->targetLevel = func_150ADA68() * s->levelRange + s->baseLevel;
    }
    s->level += (s->targetLevel - s->level) * s->levelStep;
    owner->level = (u32)s->level;
    if (s->resources.resource28 != NULL) {
        ((u8 *)s->resources.resource28)[0x5C] = owner->level;
    }
    if (s->resources.resource24 != NULL) {
        ((u8 *)s->resources.resource24)[0x2B] = owner->level;
    }
    if (s->resources.resource2C != NULL) {
        res2C = (u8 *)s->resources.resource2C;
        (*(u8 **)(res2C + 0x14))[0x2F] = (func_150ADA20() & 3) + 2;
    }

    if (s->resources.resource34 != NULL) {
        res34 = (u8 *)s->resources.resource34;
        factor = func_150ADA68() * 10.0f + 120.0f;
        *(f32 *)(res34 + 0x38) = *(f32 *)(res34 + 0x3C) = factor;
    }
    return 1;
}

typedef struct {
    f32 valueX;
    f32 valueY;
    f32 baseX;
    f32 baseY;
    f32 amplitudeX;
    f32 amplitudeY;
    f32 phaseX;
    f32 phaseY;
    f32 rateX;
    f32 rateY;
} PairedSineState;
typedef struct {
    u8 pad[0xA8];
    PairedSineState state;
} PairedSineOwner;
extern f32 D_800BE9A4;
f32 func_15144B68(f32);

/* Update both sine outputs, advance their phases, then normalize each phase. */
s32 func_151025F4(PairedSineOwner *volatile owner, void *context) {
    /* Preserve the retail frame and first-sine stack slot. */
    struct { f32 y; f32 x; f32 reserved[2]; } sines;
    PairedSineState *state;

    sines.x = sinf(owner->state.phaseX);
    state = (PairedSineState *)owner;
    sines.y = ((PairedSineOwner *)state)->state.phaseY;
    state = (PairedSineState *)((u8 *)state + 0xA8);
    sines.y = sinf(sines.y);
    state->valueX = state->baseX + state->amplitudeX * sines.x;
    state->valueY = state->baseY + state->amplitudeY * sines.y;
    state->phaseX += state->rateX * D_800BE9A4;
    state->phaseY += state->rateY * D_800BE9A4;
    state->phaseX = func_15144B68(state->phaseX);
    state->phaseY = func_15144B68(state->phaseY);
    return 1;
}

#ifdef CBFD_COLORED_PRIMARY
s32 func_151026BC() { return 0; }
#else
/* Select the actor color pair and forward the effect setup. */
s32 func_151026BC(actor, arg1, arg2, arg3, arg4, arg5)
u8 *actor;
s16 arg1;
u8 arg2;
u8 arg3;
u8 arg4;
s32 arg5;
{
    s32 first, second; struct127 *owner = (struct127 *)actor;
    if (actor == NULL) return 0;
    switch (owner->id) {
        case 0x58: case 0x5B: case 0x80:
            first = 50; second = 255; break;
        case 0x5A: case 0x5F: case 0x74: case 0x75: case 0x7A:
            first = 255; second = 0; break;
        default:
            if (owner->unk31C->unk78 == 0x3B) { first = 255; second = 0; }
            else { first = 50; second = 255; }
            break;
    }
    return func_15100600(owner, D_800A21A0[arg2], D_800A21F4[arg2],
        D_800A2248[arg2], arg1, first, second, 0, 20.0f, 20.0f,
        4.0f, D_800A233C, arg3, arg4, arg5);
}
#endif

s32 func_151027E8(u8 *arg0) {
    struct { u8 *ptr; u8 value; } temp;

    temp.ptr = arg0;
    temp.value = *(u8 *)(arg0 + 0x3B);
    func_151403A8(&temp, 0x1A);
}

s32 func_1510281C(u8 *arg0, s16 arg1) {
    u8 *base = *(u8 **)(arg0 + 0xD0);
    u8 *nested;

    base += 0x110;
    if (arg1 == *(u8 *)(base + 0x22)) {
        nested = *(u8 **)base;
        if ((nested == NULL) || (*(u8 *)(*(u8 **)(nested + 0x31C) + 0x197) != 0)) {
            return 0;
        }
    }

    if (!(*(u8 *)(arg0 + 0xD4) & 1)) {
        return 0;
    }
    return 1;
}

s32 func_15102884(u8 *arg0, u8 arg1) {
    if (!(*(arg0 + 0xAC) & 1)) {
        return 0;
    }
    return 1;
}

s32 func_151028AC(u8 *arg0, s16 arg1) {
    u8 *base = *(u8 **)(arg0 + 0x170);
    u8 *nested;

    base += 0x110;
    if (arg1 == *(u8 *)(base + 0x22)) {
        nested = *(u8 **)base;
        if ((nested == NULL) || (*(u8 *)(*(u8 **)(nested + 0x31C) + 0x197) != 0)) {
            return 0;
        }
    }

    if (!(*(u8 *)(arg0 + 0x174) & 1)) {
        return 0;
    }
    return 1;
}
