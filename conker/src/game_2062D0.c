#include "game/angular_trail.h"
#include <ultra64.h>

#include "functions.h"
#include "variables.h"

typedef struct { f32 x, y, z; } TrailPosition151DA6F8;
typedef struct {
    TrailPosition151DA6F8 position;
    s16 duration, kind;
    s32 active;
    s8 mode;
    u8 selector, padding[2];
    s32 value;
} TrailRequest151DA6F8;
typedef struct {
    f32 time;
    TrailPosition151DA6F8 velocity;
    f32 scale, limit;
    u8 flags, kind, alpha, mode;
    s16 first, second;
} TrailDescriptor151DA6F8;
typedef struct {
    f32 first, second;
    u8 selector, padding[3];
} TrailPayload151DA6F8;
typedef struct {
    s32 zero, command, mode, kind, width, alpha, count;
    u8 flags, payloadBytes, padding[2];
} TrailRender151DA6F8;
extern u8 D_800AB404[], D_800AB330[], D_800AB3F4[];
extern f32 D_800AB498;
u8 *func_15147DA0(void *, void *, s32, s32, s32, s32, s32, s32, s32,
    s32, s32, void *, s32, u8, s32);

/* Shared effect declarations. */
void *func_151D9014(void *, f32 *, u8, f32, s16, u8, f32, u8,
    f32, f32, u8, s32, u8, u8, u8, s32);
struct PulseOwner151D9450;
s32 func_151D9450(struct PulseOwner151D9450 *, void *);
struct BounceOwner;
s32 func_151D9534(struct BounceOwner *, struct17 *);
void func_151D9EB0(u8 *owner);
struct SurfaceEffect;
s32 func_151DA368(struct SurfaceEffect *);
u8 *func_151DA6F8(void *, void *, f32, s16, u8, f32, s32, u8,
    f32, f32, volatile u8, u8, s32, s16, s16, s32, u8, s32);
void func_151DAB58(u8, f32, u8, void *, u8, u8, s32);
Vtx *func_151DAE28(u8 *, s16);
void *func_151DB5D0(u8, const struct17 *, const struct17 *, f32, f32, f32, f32, s16, u8, s16, s16, u8, u8, s32);
void func_151DBAA8(struct17 *, s32, u8, u8, s32);

u8 func_151D8E20(void) {
    if ((D_800BE9F0 == 0) && (func_150A29C8(0, 0x1C) == 0)) {
        return 10;
    }
    return D_800E0A10;
}

u8 func_151D8E6C(void) {
    u8 tmp[3] = D_800AB340;
    return tmp[(func_150ADA20() % 3U)];
}

u8 func_151D8EB0(void) {
    return 117;
}

u8 func_151D8EBC(void) {
    return 29;
}

u8 func_151D8EC8(void) {
    s32 tmp;

    if (func_150ADA20() & 1) {
        tmp = 17;
    } else {
        tmp = 147;
    }
    return tmp;
}

u8 func_151D8EFC(void) {
    s32 tmp;

    if (func_150ADA20() & 1) {
        tmp = 90;
    } else {
        tmp = 91;
    }
    return tmp;
}

u8 func_151D8F30(void) {
    u8 tmp[5] = D_800AB344;
    return tmp[func_150ADA20() % 5U];
}

u8 func_151D8F7C(void) {
    s32 tmp;

    if ((func_150ADA20() & 1) != 0) {
        tmp = 102;
    } else {
        tmp = 103;
    }
    return tmp;
}

u8 func_151D8FB0(void) {
    return 149;
}

u8 func_151D8FBC(void) {
    return 159;
}

u8 func_151D8FC8(void) {
    return 179;
}

u8 func_151D8FD4(void) {
    return 117;
}

u8 func_151D8FE0(void) {
    u8 tmp[4] = D_800AB34C;
    return tmp[func_150ADA20() & 3];
}

typedef struct {
    u32 flags, field04;
    s16 mode, lifetime;
    s32 field0C, field10;
    u8 color[9], style;
    s16 field1E, field20, field22;
    f32 scale, width, height;
    TrailPosition151DA6F8 position, velocity, acceleration;
    f32 field54;
    u32 renderFlags, field5C;
    s8 callbacks[6];
    u8 opacity;
    s16 limit;
    f32 range;
} SprayParticle;

typedef struct {
    f32 size;
    u8 first, second, width, height;
    f32 horizontal, vertical, scaleX, scaleY;
    u8 selector, flags;
} SprayPayload;

extern u8 (*D_8008FCD0[])(void);
extern f32 D_800AB43C, D_800AB440, D_800AB444, D_800AB448;
void *func_15130280(void *, u8, void *, s32, u8, s32);

/* Build the spray request and attach its randomized payload after allocation. */
void *func_151D9014(void *point, f32 *velocity, u8 selector, f32 angle, s16 lifetime, u8 alpha,
                    f32 size, u8 variant, f32 scaleX, f32 scaleY, u8 wide, s32 surface,
                    u8 enabled, u8 alternate, u8 channel, s32 context) {
    u8 *created;
    SprayParticle p;
    SprayPayload extra;

    p.style = D_8008FCD0[selector]();
    p.mode = ((wide ? 0x44 : 0x22) << 8) + 3;
    p.flags = 0x200005;
    p.field04 = 0;
    p.field0C = 0;
    p.field10 = 0;
    p.color[0] = 0;
    p.color[1] = 0;
    p.color[2] = 0;
    p.color[3] = 255;
    p.color[4] = 0;
    p.color[5] = 0;
    p.color[6] = 0;
    p.color[7] = alpha;
    p.color[8] = 255;
#if defined(__sgi) && !defined(__GNUC__)
    p.position = *(TrailPosition151DA6F8 *)point;
    p.velocity = *(TrailPosition151DA6F8 *)&D_800A5480;
    p.acceleration = *(TrailPosition151DA6F8 *)velocity;
#else
    memcpy(&p.position, point, sizeof(p.position));
    p.velocity.x = p.velocity.y = p.velocity.z = 0.0f;
    memcpy(&p.acceleration, velocity, sizeof(p.acceleration));
#endif
    p.field22 = 1;
    p.field54 = angle;
    p.scale = 1.0f;
    /* IDO draws the 0x80 bit before the 0x40 bit. Sequence them explicitly on hosts. */
#if defined(__sgi) && !defined(__GNUC__)
    p.renderFlags = (wide ? 0x10000 : 0) | (0x8000 | (0x4000 | (0x200 |
                    (((func_150ADA20() & 1) ? 0x80 : 0) |
                    (((func_150ADA20() & 1) ? 0x40 : 0) | (2 | (4 | ((lifetime == -99 ? 0 : 1) |
                    (D_800AB330[selector] ? 0x800000 : 0)))))))));
#else
    {
        u32 first = (func_150ADA20() & 1) ? 0x80 : 0;
        u32 second = (func_150ADA20() & 1) ? 0x40 : 0;
        p.renderFlags = (wide ? 0x10000 : 0) | 0xC206 | first | second |
                        (lifetime == -99 ? 0 : 1) | (D_800AB330[selector] ? 0x800000 : 0);
    }
#endif
    if (lifetime == -99) {
        p.lifetime = 300;
        p.field1E = 1;
        p.field20 = 255;
    } else {
        p.lifetime = lifetime + 18;
        p.field1E = 18;
        p.field20 = 14;
    }
    p.callbacks[0] = 6;
    p.callbacks[1] = 8;
    p.callbacks[4] = -1;
    if (variant) {
        p.callbacks[2] = 33;
    } else {
        p.callbacks[2] = 34;
    }
    p.callbacks[3] = -1;
    p.callbacks[5] = 0;
    p.field5C = 0;
    p.opacity = 255;
    p.limit = 0;
    p.range = D_800AB43C;
    extra.first = func_150ADA20() & 0xFF;
    extra.second = func_150ADA20() & 0xFF;
    if (p.style == 64 || p.style == 103) {
        extra.size = p.width = p.height = size * D_800AB440;
    } else {
        extra.size = p.width = p.height = size;
    }
    extra.width = func_150ADA20() % 6U + 5;
    extra.height = func_150ADA20() % 6U + 5;
    extra.horizontal = (func_150ADA68() * 0.25f + D_800AB444) * extra.size;
    extra.vertical = (func_150ADA68() * 0.25f + D_800AB448) * extra.size;
    extra.scaleX = scaleX;
    extra.scaleY = scaleY;
    extra.selector = selector;
    extra.flags = (enabled ? 0 : 1) | (alternate ? 2 : 0);
    created = func_15130280(&p, 1, (void *)surface, sizeof(extra), channel, context);
    if (created) {
        memcpy(created + 0xA8, &extra, sizeof(extra));
    }
    return created;
}

s32 func_151D93F4(void *arg0, void *arg1) {
    s32 res;

    if (func_151D9450(arg0, arg1) != 0) {
        if (func_151D9534(arg0, arg1) != 0) {
            res = 1;
        } else {
            res = 0;
        }
    } else {
        res = 0;
    }
    return res;
}
typedef struct {
    f32 base;
    u8 phaseX, phaseY;
    s8 rateX, rateY;
    f32 amplitudeX, amplitudeY;
} PulseState151D9450;

typedef struct PulseOwner151D9450 {
    u8 pad00[0x38];
    f32 scaleX, scaleY;
    u8 pad40[0x68];
    PulseState151D9450 pulse;
    u8 padB8[9], flags;
} PulseOwner151D9450;

/* Advance the two scale phases independently unless the effect is frozen. */
s32 func_151D9450(PulseOwner151D9450 *owner, void *unused) {
    PulseState151D9450 *state = &owner->pulse;

    if (owner->flags & 1) {
        return 1;
    }
    state->phaseX += state->rateX * (u32)D_800BE9E4;
    state->phaseY += state->rateY * (u32)D_800BE9E4;
    owner->scaleX = func_151423D8((u8)(state->phaseX - 64)) * state->amplitudeX + state->base;
    owner->scaleY = func_151423D8((u8)(state->phaseY - 64)) * state->amplitudeY + state->base;
    return 1;
}

typedef struct {
    u8 pad00[0x10];
    f32 scale, multiplier;
    u8 selector, flags;
} BounceVariant;

typedef struct HeightResult71820 {
    f32 height;
    s16 vertices[9];
    s16 pad16;
    u32 metadata;
    u8 flags, state;
    u16 pad1E;
    s32 value;
} HeightResult71820;

typedef struct BounceOwner {
    u8 pad00, context, pad02[10], channel, pad0D[0x1E], alpha, pad2C[12];
    f32 width, height;
    struct17 position;
    u8 pad4C[12];
    struct17 velocity;
    f32 acceleration;
    u32 flags;
    u8 pad6C[0x14];
    HeightResult71820 ground;
    u8 padA4[4];
    BounceVariant variant;
} BounceOwner;

extern f32 D_800AB44C, D_800AB450, D_800AB454, D_800AB458, D_800AB45C, D_800AB460;
s32 func_1514672C(struct17 *);
s32 func_15046C80(f32 *, u16, f32, HeightResult71820 *);
void func_151D9FC0(u8, f32, u8, s32, f32 *, u8, s32);

/* Keep moving after a bounce, or replace the particle with a contact effect. */
s32 func_151D9534(BounceOwner *owner, struct17 *previous) {
    u8 keep = 1;
    struct17 point;
    f32 drag, size;
    BounceVariant *variant;

    if (owner->position.unk4 < previous->unk4) {
        point.unk0 = owner->position.unk0;
        point.unk4 = previous->unk4;
        point.unk8 = owner->position.unk8;
        if (!func_1514672C(&point)) {
            return 0;
        }
        if (func_15046C80(&point.unk0, 0, owner->position.unk4, &owner->ground)) {
            point.unk4 = owner->ground.height + 2.0f;
            if (owner->variant.flags & 2) {
                drag = D_800AB44C;
                owner->position.unk4 = owner->height * D_800AB450 + point.unk4;
                owner->velocity.unk0 *= drag;
                owner->velocity.unk4 *= D_800AB454;
                owner->velocity.unk8 *= drag;
                if (fabsf(owner->velocity.unk4) < D_800AB458) {
                    owner->velocity.unk0 = 0.0f;
                    owner->velocity.unk4 = 0.0f;
                    owner->velocity.unk8 = 0.0f;
                    owner->acceleration = 0.0f;
                    owner->flags &= ~6;
                }
            } else {
                keep = 0;
                size = (owner->width + owner->height) * 0.5f;
                variant = &owner->variant;
                if (owner->ground.state == 3) {
                    func_151D9FC0(variant->selector, variant->multiplier * size, owner->alpha,
                                  (s32)owner->ground.vertices, &point.unk0, owner->channel, owner->context);
                } else if (func_150ADA20() & 1) {
                    func_151D9B8C(variant->selector, size * D_800AB45C * variant->scale, owner->alpha,
                                  (s32)owner->ground.vertices, &point, 100, 0, 1, 0, owner->channel, owner->context);
                } else {
                    func_151DAB58(variant->selector, size * D_800AB460 * variant->scale, owner->alpha,
                                  &point, 1, owner->channel, owner->context);
                }
            }
        }
    }
    return keep;
}
u8 func_151D97A8(void) {
    s32 tmp[7] = D_800AB350;
    return tmp[func_150ADA20() % 7U];
}

u8 func_151D9820(void) {
    s32 tmp[3] = D_800AB36C;
    return tmp[func_150ADA20() % 3U];
}

u8 func_151D9878(void) {
    s32 tmp[3] = D_800AB378;
    return tmp[func_150ADA20() % 3U];
}

u8 func_151D98D0(void) {
    s32 tmp[2] = D_800AB384;
    return tmp[func_150ADA20() & 1];
}

u8 func_151D9918(void) {
    s32 tmp[2] = D_800AB38C;
    return tmp[func_150ADA20() & 1];
}

u8 func_151D9960(void) {
    s32 tmp[5] = D_800AB394;
    return tmp[func_150ADA20() % 5U];
}

u8 func_151D99C8(void) {
    s32 tmp[3] = D_800AB3A8;
    return tmp[func_150ADA20() % 3U];
}

u8 func_151D9A20(void) {
    s32 tmp[2] = D_800AB3B4;
    return tmp[func_150ADA20() & 1];
}

u8 func_151D9A68(void) {
    s32 tmp[3] = D_800AB3BC;
    return tmp[func_150ADA20() % 3U];
}

u8 func_151D9AC0(void) {
    s32 tmp[1] = D_800AB3C8;
    return tmp[0];
}

u8 func_151D9ADC(void) {
    s32 tmp[3] = D_800AB3CC;
    return tmp[func_150ADA20() % 3U];
}

u8 func_151D9B34(void) {
    s32 tmp[4] = D_800AB3D8;
    return tmp[func_150ADA20() & 3];
}

typedef struct {
    u32 flags;
    s16 lifetime;
    u8 style, kind;
    s32 field08, field0C;
    u8 alpha, opacity, color[4], first, last;
    s32 effect, source;
    u8 blend;
    s16 size, count;
} SplashDescriptor;

typedef struct {
    s16 timer;
    f32 scale;
    struct17 point;
    u8 alpha, variant, selector;
} SplashEmitter;

extern u8 (*D_8008FD04[])(void);
s32 func_15144E80(s16 *, struct17 *, struct17 *, struct17 *);
s32 func_15145128(struct17 *, struct17 *, f32 *, f32 *);
f32 func_15144A74(f32 *, f32 *);

/* Create a surface splash and optionally attach a repeating emitter on upward-facing triangles. */
void func_151D9B8C(u8 selector, f32 size, u8 alpha, s32 surface, struct17 *point, s16 lifetime,
                    u8 mode, u8 variant, u8 repeat, u8 channel, s32 context) {
    SplashDescriptor p;
    u8 *created;
    struct17 first, second, normal, down;
#if defined(__sgi) && !defined(__GNUC__)
    s32 frameSlot;
#endif
    SplashEmitter extra;

    p.size = 32;
    p.count = 7;
    p.style = D_8008FD04[selector]();
    p.flags = 0x8000 | (0x4000 | (0x2000 | (0x1000 | (0x400 | (0x200 | (0x100 |
              ((lifetime == -1 ? 0 : 1) | (D_800AB330[selector] ? 0x20000 : 0))))))));
    if (lifetime == -1) {
        p.lifetime = 300;
    } else {
        p.lifetime = lifetime;
    }
    p.field08 = 0;
    p.field0C = 0;
    p.alpha = alpha;
    p.opacity = 255;
    p.color[2] = 0;
    p.color[1] = 0;
    p.color[0] = 0;
    p.color[3] = 255;
    p.effect = (mode ? 2 : 3) + ((variant ? 0x3B : 0x22) << 16);
    p.kind = 0;
    p.first = 0;
    p.last = 7;
    p.blend = 255;
    p.source = 0;
    /* IDO draws the byte first, then the low and high bits. */
#if defined(__sgi) && !defined(__GNUC__)
    if (func_1513C650((s32)&p, 0, 0, surface, point->unk0, point->unk4, point->unk8, size, size,
                      func_150ADA20() & 255, (func_150ADA20() & 1) + ((func_150ADA20() & 1) << 1),
                      variant ? 3 : 0, variant ? 255 : 0, 0, channel, context) && repeat &&
        func_15144E80((s16 *)surface, &first, &second, &normal)) {
#else
    {
        u8 randomByte = func_150ADA20() & 255;
        u8 low = func_150ADA20() & 1;
        u8 high = func_150ADA20() & 1;
        if (!func_1513C650((s32)&p, 0, 0, surface, point->unk0, point->unk4, point->unk8, size, size,
                           randomByte, low + (high << 1), variant ? 3 : 0, variant ? 255 : 0, 0, channel, context) ||
            !repeat || !func_15144E80((s16 *)surface, &first, &second, &normal)) {
            return;
        }
#endif
#if defined(__sgi) && !defined(__GNUC__)
        down = *(struct17 *)&D_800AB3E8;
#else
        down.unk0 = down.unk8 = 0.0f;
        down.unk4 = -1.0f;
#endif
        func_15145128(&normal, &normal, NULL, NULL);
        if (func_15144A74(&normal.unk0, &down.unk0) < -0.5f) {
            enum { DEFAULT_LIFETIME = 300, EFFECT_KIND = 74 };

            extra.timer = 0;
            extra.scale = size * 4.5f;
            extra.point = *point;
            extra.alpha = alpha;
            extra.variant = variant;
            extra.selector = selector;
            created = (u8 *)func_15149130(lifetime == -1 ? DEFAULT_LIFETIME : lifetime, -1, EFFECT_KIND, -1,
                                          lifetime == -1 ? 0 : 1, 0, (struct37 *)sizeof(extra), channel, context);
            if (created) {
                memcpy(created + 0x28, &extra, sizeof(extra));
            }
        }
    }
}
void func_151D9EB0(u8 *owner) {
    u8 *record;
    u32 value;
    f32 random;

    record = owner + 0x28;
    *(s16 *)(owner + 0x28) -= (u32)D_800BE9E4;
    if (*(s16 *)(owner + 0x28) < 0) {
        random = func_150ADA68();
        value = func_150ADA20();
        func_151D9014(record + 8, &D_800A5480, record[0x16],
            random * D_800AB464 + D_800AB468, value % 41U + 35,
            record[0x14], *(f32 *)(record + 4), 0, 1.0f, 1.0f,
            record[0x15], 0, 1, 0, owner[0xC], owner[1]);
        *(s16 *)record = func_150ADA20() % 111U + 30;
    }
}
void func_151D9FC0(u8 arg0, f32 arg1, u8 arg2, s32 arg3, f32 *point, u8 arg5, s32 arg6) {
    func_151DBCBC(arg0, arg1 * 0.5f, arg2, arg3, point, arg5, arg6);
    if ((arg0 != 5) && (arg0 != 2)) {
        func_151DA08C(arg0, arg1 * D_800AB46C, 1.0099999904632568f, arg2, 100, arg3, point, arg5, arg6);
    }
}

typedef struct {
    u8 style, state;
    s16 mode, lifetime;
    s32 field08, field0C;
    u8 color[4];
    f32 width, height;
    struct17 position, velocity, scale;
    u32 flags;
    u8 alpha, opacity, first, second;
    s32 field48;
    u8 blend;
    s32 field50;
    s16 field54, field56;
} ImpactRequest;

typedef struct {
    u8 phaseX, phaseY;
    s8 rateX, rateY;
    f32 horizontal, vertical, elapsed, size, multiplier;
    u8 selector;
} SurfacePayload;

extern f32 D_800AB470, D_800AB474, D_800AB478, D_800AB47C;

/* Add a surface effect with independent animation rates and a lifetime-based fade. */
u8 *func_151DA08C(u8 selector, f32 size, f32 multiplier, u8 alpha, s16 lifetime,
                  s32 surface, void *point, s32 channel, s32 context) {
    u8 *created;
    ImpactRequest p;
    SurfacePayload extra;

    extra.phaseX = 0;
    extra.phaseY = 0;
    extra.size = size;
    extra.rateX = (u32)func_150ADA20() % 5 + 2;
    extra.rateY = (u32)func_150ADA20() % 5 + 2;
    extra.horizontal = (func_150ADA68() * D_800AB470 + D_800AB474) * extra.size;
    extra.vertical = (func_150ADA68() * D_800AB478 + D_800AB47C) * extra.size;
    extra.elapsed = 0.0f;
    extra.selector = selector;
    p.style = D_8008FD04[selector]();
    p.mode = 3;
    p.field08 = 0;
    p.field0C = 0;
    p.color[0] = 0;
    p.color[1] = 0;
    p.color[2] = 0;
    p.color[3] = 255;
    p.height = size;
    p.width = size;
#if defined(__sgi) && !defined(__GNUC__)
    p.position = *(struct17 *)point;
#else
    memcpy(&p.position, point, sizeof(p.position));
#endif
    p.flags = 0x0CDC0008;
    p.scale.unk0 = 1.0f;
    p.scale.unk4 = 1.0f;
    p.scale.unk8 = 1.0f;
    p.velocity.unk0 = 0.0f;
    p.velocity.unk4 = 0.0f;
    p.velocity.unk8 = 0.0f;
    /* Retail requires nonzero lifetime. -1 keeps the scale fixed. */
    if (lifetime == -1) {
        p.lifetime = 300;
        extra.multiplier = 1.0f;
        p.field54 = 1;
        p.field56 = 255;
    } else {
        p.lifetime = lifetime;
        p.flags |= 1;
        extra.multiplier = multiplier;
        p.field54 = lifetime > 255 ? 255 : lifetime;
        p.field56 = lifetime > 255 ? 1 : 255 / lifetime;
    }
    p.alpha = alpha;
    p.opacity = 255;
    p.state = 0;
    p.first = 4;
    p.second = 5;
    p.field48 = 0;
    p.blend = 255;
    p.field50 = 0;
    /* The two phase bits are drawn before the random byte. */
#if defined(__sgi) && !defined(__GNUC__)
    created = func_1513D668(&p, 0, 14, 19, 0, (func_150ADA20() & 1) + (func_150ADA20() & 1),
                            func_150ADA20() & 255, 500.0f, 500.0f, 0, (void *)surface, 0, sizeof(extra), 255, 0);
#else
    {
        s32 first = func_150ADA20();
        s32 second = func_150ADA20();
        s32 third = func_150ADA20();
        created = func_1513D668(&p, 0, 14, 19, 0, (first & 1) + (second & 1), third & 255,
                                500.0f, 500.0f, 0, (void *)surface, 0, sizeof(extra), 255, 0);
    }
#endif
    if (created) {
        memcpy(created + 0x128, &extra, sizeof(extra));
    }
    return created;
}

typedef struct SurfaceEffect {
    u8 pad00, context, pad02[10], channel, pad0D[0x1F];
    f32 width, height;
    struct17 position;
    u8 pad40[0xE8];
    SurfacePayload animation;
} SurfaceEffect;

extern f32 D_800AB480, D_800AB484;

/* Update both surface phases and emit one particle per accumulated unit above one. */
s32 func_151DA368(SurfaceEffect *effect) {
    SurfacePayload *state = &effect->animation;
    f32 offsetX;
    struct17 point, velocity;
    s16 angle, lifetime;
    f32 radius, cosine, size;

    state->phaseX += state->rateX * (u32)D_800BE9E4;
    state->phaseY += state->rateY * (u32)D_800BE9E4;
    effect->width = func_151423D8((u8)(state->phaseX - 64)) * state->horizontal + state->size;
    effect->height = func_151423D8((u8)(state->phaseY - 64)) * state->vertical + state->size;
    /* Keep the height store before the random draw and its empty delay slot. */
    goto advanceTime;
advanceTime:
    state->elapsed += (D_800AB480 + func_150ADA68() * D_800AB484) * D_800BE9A4;
    size = (effect->width + effect->height) * 0.5f;
    while (state->elapsed > 1.0f) {
        angle = func_150ADA20() & 255;
        radius = func_150ADA68() * (size * 500.0f);
        cosine = func_151423D8((u8)(angle - 64));
        offsetX = func_151423D8((u8)angle) * radius;
        /* These IDO boundaries finish the point before the three velocity stores. */
#if defined(__sgi) && !defined(__GNUC__)
setEmissionPoint:
#endif
        point.unk0 = effect->position.unk0 + offsetX;
        point.unk4 = effect->position.unk4 + -3.5f;
        point.unk8 = effect->position.unk8 + cosine * radius;
#if defined(__sgi) && !defined(__GNUC__)
clearVelocityX:
#endif
        velocity.unk0 = 0.0f;
#if defined(__sgi) && !defined(__GNUC__)
clearVelocityY:
#endif
        velocity.unk4 = 0.0f;
#if defined(__sgi) && !defined(__GNUC__)
clearVelocityZ:
#endif
        velocity.unk8 = 0.0f;
        lifetime = (u32)func_150ADA20() % 51 + 150;
        /* Draw the scale adjustment before the vertical change on every compiler. */
#if defined(__sgi) && !defined(__GNUC__)
        func_151DB5D0(state->selector, &point, &velocity, size * 471.0f,
                      (func_150ADA68() * 154.0f + 10106.0f) * 0.0001f, 1.0f,
                      (func_150ADA68() * 25.0f + -50.0f) * 0.001f,
                      lifetime, 155, lifetime, 255 / lifetime, 1, effect->channel, effect->context);
#else
        {
            f32 scaleDraw = func_150ADA68();
            f32 changeDraw = func_150ADA68();
            func_151DB5D0(state->selector, &point, &velocity, size * 471.0f,
                          (scaleDraw * 154.0f + 10106.0f) * 0.0001f, 1.0f,
                          (changeDraw * 25.0f + -50.0f) * 0.001f,
                          lifetime, 155, lifetime, 255 / lifetime, 1, effect->channel, effect->context);
        }
#endif
        state->elapsed -= 1.0f;
    }
    return 1;
}
typedef struct {
    u8 reserved[0x10];
    f32 scale, multiplier;
} TimedScale151DA6A8;

/* Apply one multiplication per elapsed tick to retain single-precision rounding. */
s32 func_151DA6A8(u8 *actor) {
    if (*(u32 *)(actor + 0x58) & 1) {
        TimedScale151DA6A8 *state = (TimedScale151DA6A8 *)(actor + 0x128);
        s32 ticks = D_800BE9E4;

        while (ticks--) {
            state->scale *= state->multiplier;
        }
    }
    return 1;
}

/* Configure the trail and copy its initial values only after allocation succeeds. */
u8 *func_151DA6F8(void *position, void *velocity, f32 scale, s16 duration,
    u8 mode, f32 time, s32 requestSelector, u8 opaque, f32 first, f32 second,
    volatile u8 fade, u8 selector, s32 extraBytes, s16 firstValue, s16 secondValue,
    s32 requestValue, u8 channel, s32 context) {
    u8 *created;
    TrailRequest151DA6F8 request;
    TrailDescriptor151DA6F8 descriptor;
    union {
        volatile TrailPayload151DA6F8 payload;
        u8 bytes[sizeof(TrailPayload151DA6F8)];
    } packet;
    s32 flags;
    s32 firstContribution, secondContribution;
    s32 firstFlag;
    TrailRender151DA6F8 render;
    s32 secondFlag, fadeFlag, fadeAlpha;

    request.selector = requestSelector;
    request.position = *(TrailPosition151DA6F8 *)position;
    request.duration = duration + 16;
    request.kind = 53;
    request.active = 1;
    request.mode = -1;
    request.value = requestValue;
    descriptor.time = time;
    descriptor.velocity = *(TrailPosition151DA6F8 *)velocity;
    descriptor.scale = scale;
    descriptor.limit = D_800AB498;
    firstContribution = D_800AB404[selector] ? 0x20 : 0;
    secondContribution = D_800AB330[selector] ? 0x80 : 0;
    /* Keep the table bits word-sized until the descriptor byte store. */
    flags = (secondContribution | 8) | firstContribution;
    flags |= 0x40;
    descriptor.flags = flags;
    descriptor.kind = D_800AB3F4[selector];
    descriptor.alpha = 255;
    descriptor.mode = mode;
    descriptor.first = firstValue;
    descriptor.second = secondValue;
    if (opaque) {
        descriptor.flags |= 3;
        firstFlag = 7;
        secondFlag = 4;
    } else {
        firstFlag = 0;
        secondFlag = 0;
    }
    /* Store the selector and both samples before reading the fade byte. */
    packet.payload.selector = selector;
    packet.payload.first = first;
    packet.payload.second = second;
    render.zero = 0;
    render.command = 0x220005;
    render.mode = 0x50600;
    render.kind = 3;
    render.width = 70;
    render.alpha = 128;
    render.count = 32;
    render.flags = 0;
    render.payloadBytes = 12;
    if (fade) {
        fadeFlag = 2;
        fadeAlpha = 255;
    } else {
        fadeFlag = 0;
        fadeAlpha = 0;
    }
    created = func_15147DA0(&request, &descriptor, 16, 1, 0, 0,
        firstFlag, secondFlag, 0, fadeFlag, fadeAlpha, &render,
        extraBytes, channel, context);
    /* IDO folds this jump and preserves the retail instruction order. */
    goto checkTrailAllocation;
checkTrailAllocation:
    if (created != NULL) {
        memcpy(*(u8 **)(created + 0x98) + 0x48, packet.bytes, sizeof(packet.bytes));
    }
    return created;
}
typedef struct {
    f32 x, y, z, velocityY, reserved;
} Sample2062D0;

typedef struct {
    f32 scale, multiplier;
    u8 mode;
} ImpactVariant151DA938;

typedef struct {
    f32 scale;
    u8 reserved04[0x17], alpha, reserved1C[4], state, reserved21[0x27];
    ImpactVariant151DA938 variant;
} Impact2062D0;

extern f32 D_800AB49C;

/* Select one of two impact effects two units above the contact plane. */
s32 func_151DA938(u8 *actor, f32 prevX, f32 prevY, f32 prevZ, f32 height, void *contact) {
    Impact2062D0 *impact = *(Impact2062D0 **)(actor + 0x98);
    Sample2062D0 *samples = *(Sample2062D0 **)(actor + 0x94);
    struct17 point;
    ImpactVariant151DA938 *variant;

    point.unk0 = samples[*(s8 *)(actor + 0x2D)].x;
    point.unk4 = height + 2.0f;
    point.unk8 = samples[*(s8 *)(actor + 0x2D)].z;
    variant = &impact->variant;
    if (func_150ADA20() & 1) {
        func_151D9B8C(variant->mode, impact->scale * 3.0f * variant->scale,
                      impact->alpha, (s32)contact, &point, 100, 0, 1, 0, actor[0xC], actor[1]);
    } else {
        func_151DAB58(variant->mode, impact->scale * D_800AB49C * variant->scale,
                      impact->alpha, &point, 1, actor[0xC], actor[1]);
    }
    impact->state = 4;
    return 1;
}

/* Use the active sample's horizontal position and the contact height. */
s32 func_151DAA88(u8 *actor, f32 prevX, f32 prevY, f32 prevZ, f32 height, void *contact) {
    Impact2062D0 *impact = *(Impact2062D0 **)(actor + 0x98);
    Sample2062D0 *samples = *(Sample2062D0 **)(actor + 0x94);
    f32 point[3];

    point[0] = samples[*(s8 *)(actor + 0x2D)].x;
    point[1] = height;
    point[2] = samples[*(s8 *)(actor + 0x2D)].z;
    func_151D9FC0(impact->variant.mode, impact->scale * 11.0f * impact->variant.multiplier,
                  impact->alpha, (s32)contact, point, actor[0xC], actor[1]);
    impact->state = 4;
    return 1;
}

typedef struct {
    u8 frame, count;
    f32 horizontal, vertical;
} ImpactPayload;

extern f32 D_800AB4A0, D_800AB4A4, D_800AB4A8, D_800AB4AC;

/* Create an impact effect and attach the randomized animation parameters. */
void func_151DAB58(u8 selector, f32 size, u8 alpha, void *point, u8 variant, u8 channel, s32 context) {
    u8 *created;
    ImpactRequest p;
    ImpactPayload extra;

    p.style = D_8008FCD0[selector]();
    p.mode = ((variant ? 0x3B : 0x22) << 8) + 3;
    p.lifetime = 100;
    p.color[2] = 0;
    p.color[1] = 0;
    p.color[0] = 0;
    p.color[3] = 255;
    p.alpha = alpha;
    p.opacity = 255;
#if defined(__sgi) && !defined(__GNUC__)
    p.position = *(struct17 *)point;
#else
    memcpy(&p.position, point, sizeof(p.position));
#endif
    p.flags = (D_800AB330[selector] ? 0x40000000 : 0) | 0x0CDC0009;
    p.velocity.unk0 = 0.0f;
    p.velocity.unk4 = 0.0f;
    p.velocity.unk8 = 0.0f;
    p.scale.unk0 = 1.0f;
    p.scale.unk4 = 1.0f;
    p.scale.unk8 = 1.0f;
    p.field08 = 0;
    p.field0C = 0;
    p.height = size;
    p.width = size;
    p.first = 0;
    p.second = 7;
    extra.frame = 0;
    extra.count = (u32)func_150ADA20() % 3 + 6;
    extra.horizontal = func_150ADA68() * D_800AB4A0 + D_800AB4A4;
    extra.vertical = func_150ADA68() * D_800AB4A8 + D_800AB4AC;
    p.state = 0;
    p.field48 = 0;
    p.blend = 255;
    p.field50 = 0;
    p.field54 = 32;
    p.field56 = 7;
    created = func_1513D2F0(&p, (s32)&D_800A4AA0, 0, 20, 0, 14,
                            ((func_150ADA20() & 1) ? 1 : 0) | 2,
                            variant ? 3 : 0, variant ? 255 : 0, sizeof(extra), channel, context);
    if (created) {
        memcpy(created + 0x110, &extra, sizeof(extra));
    }
}

typedef struct {
    u8 phase;
    s8 rate;
    u8 pad2[2];
    f32 firstScale;
    f32 secondScale;
} PhaseScaleState;

s32 func_151DADA0(u8 *record) {
    f32 scale;
    PhaseScaleState *state;

    state = (PhaseScaleState *)(record + 0x110);
    /* Advance modulo 256 before applying the quarter-turn offset. */
    state->phase += state->rate * (u32)D_800BE9E4;

    scale = func_151423D8((u8)(state->phase - 64));
    *(f32 *)(record + 0x4C) = (state->firstScale * scale) + 1.0f;
    *(f32 *)(record + 0x50) = D_800AB4B0 - (state->secondScale * scale);
    return 1;
}
extern f32 D_800DD1D8[], D_800DD1E8[];
void func_151D5D60(void *, s16, s32, Vtx **, u8 *);
/* Generate four view-facing vertices, initializing both buffers when fresh. */
Vtx *func_151DAE28(u8 *actor, s16 view) {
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
void func_151DB004(struct218 *arg0) {
    arg0->unk14 = (func_150ADA20() % 0x38U) + 80;
    arg0->unk15 = 0;
    arg0->unk16 = 0;
    arg0->unk18 = (func_150ADA20() % 0x2EU) + 180;
    arg0->unk19 = 0;
    arg0->unk1A = 0;
}

void func_151DB068(struct218 *arg0) {
    arg0->unk14 = arg0->unk15 = (func_150ADA20() % 0x38U) + 100;
    arg0->unk16 = 0;
    arg0->unk18 = arg0->unk19 = (func_150ADA20() % 0x2EU) + 180;
    arg0->unk1A = 0;
}

void func_151DB0CC(struct218 *arg0) {
    arg0->unk14 = (func_150ADA20() % 0x38U) + 80;
    arg0->unk15 = (func_150ADA20() % 0x38U) + 80;
    arg0->unk16 = 0;
    arg0->unk18 = (func_150ADA20() % 0x2EU) + 180;
    arg0->unk19 = (func_150ADA20() % 0x2EU) + 180;
    arg0->unk1A = 0;
}

void func_151DB15C(struct218 *arg0) {
    arg0->unk14 = (func_150ADA20() % 0x38U) + 80;
    arg0->unk15 = (func_150ADA20() % 0x38U) + 80;
    arg0->unk16 = 0;
    arg0->unk18 = (func_150ADA20() % 0x2EU) + 180;
    arg0->unk19 = (func_150ADA20() % 0x2EU) + 180;
    arg0->unk1A = 0;
}

void func_151DB1EC(struct218 *arg0) {
    arg0->unk14 = (func_150ADA20() % 0x38U) + 80;
    arg0->unk15 = (func_150ADA20() % 0x38U) + 80;
    arg0->unk16 = 0;
    arg0->unk18 = (func_150ADA20() % 0x2EU) + 180;
    arg0->unk19 = (func_150ADA20() % 0x2EU) + 180;
    arg0->unk1A = 0;
}

void func_151DB27C(struct218 *arg0) {
    arg0->unk14 = 0xFF;
    arg0->unk15 = 0xFF;
    arg0->unk16 = 0xFF;
    arg0->unk18 = 0xB4;
    arg0->unk19 = 0xC8;
    arg0->unk1A = 0xC8;
}

void func_151DB2A8(struct218 *arg0) {
    arg0->unk14 = 0;
    arg0->unk15 = 200;
    arg0->unk16 = 0;
    arg0->unk18 = 0;
    arg0->unk19 = 200;
    arg0->unk1A = 0;
}

void func_151DB2CC(struct218 *arg0) {
    arg0->unk14 = 0;
    arg0->unk15 = (func_150ADA20() % 0x38U) + 80;
    arg0->unk16 = 0;
    arg0->unk18 = 0;
    arg0->unk19 = (func_150ADA20() % 0x2EU) + 180;
    arg0->unk1A = 0;
}

void func_151DB330(struct218 *arg0) {
    arg0->unk14 = (func_150ADA20() % 0x15U) + 95;
    arg0->unk15 = (func_150ADA20() % 0x15U) + 95;
    arg0->unk16 = (func_150ADA20() % 0xBU) + 45;
    arg0->unk18 = (func_150ADA20() & 0xF) + 58;
    arg0->unk19 = (func_150ADA20() & 0xF) + 60;
    arg0->unk1A = (func_150ADA20() % 0xBU) + 25;
}

void func_151DB3D8(struct218 *arg0) {
    arg0->unk14 = 0;
    arg0->unk15 = arg0->unk16 = (func_150ADA20() % 0x38U) + 80;
    arg0->unk18 = 0;
    arg0->unk19 = arg0->unk1A = (func_150ADA20() % 0x2EU) + 180;
}

void func_151DB43C(struct218 *arg0) {
    arg0->unk14 = (func_150ADA20() % 0x38U) + 80;
    arg0->unk15 = 0;
    arg0->unk16 = (func_150ADA20() % 0x38U) + 80;
    arg0->unk18 = (func_150ADA20() % 0x2EU) + 180;
    arg0->unk19 = 0;
    arg0->unk1A = (func_150ADA20() % 0x2EU) + 180;
}

void func_151DB4CC(struct218 *arg0) {
    arg0->unk14 = (func_150ADA20() % 56U) + 200;
    arg0->unk15 = (func_150ADA20() % 56U) + 200;
    arg0->unk16 = (func_150ADA20() % 56U) + 200;
    arg0->unk18 = (func_150ADA20() % 56U) + 200;
    arg0->unk19 = (func_150ADA20() % 56U) + 200;
    arg0->unk1A = (func_150ADA20() % 56U) + 200;
}
typedef struct {
    u8 flags, retained01[3];
    f32 damping;
    u8 phaseX, phaseY, phaseZ, speedX, speedY, speedZ;
    u8 retained0E[2];
    struct17 amplitude;
} OscillationParams2062D0;

extern void (*D_8008FD38[])(struct218 *);
extern f32 D_800AB4B4, D_800AB4B8, D_800AB4BC;

/* Apply the selected colors and attach the three-axis oscillation state. */
void *func_151DB5D0(u8 selector, const struct17 *point, const struct17 *velocity, f32 size,
                    f32 scale, f32 damping, f32 change, s16 lifetime, u8 alpha,
                    s16 fadeTime, s16 fadeStep, u8 oscillate, u8 channel, s32 context) {
    SprayParticle p;
    u8 *created;
    OscillationParams2062D0 extra;

    u8 motionBit, flagBit, second;
    s32 first;

    motionBit = oscillate ? 1 : 0;
    flagBit = damping == 1.0f ? 0 : 2;
    extra.flags = flagBit | motionBit;
    extra.damping = damping;
    extra.phaseX = 0;
    extra.phaseY = 0;
    extra.phaseZ = 0;
    if (oscillate) {
        extra.speedX = (u32)func_150ADA20() % 7 - 3;
        extra.speedY = (u32)func_150ADA20() % 7 - 3;
        extra.speedZ = (u32)func_150ADA20() % 7 - 3;
        extra.amplitude.unk0 = (func_150ADA68() * D_800AB4B4 + D_800AB4B4) * size;
        extra.amplitude.unk4 = (func_150ADA68() * D_800AB4B8 + D_800AB4B8) * size;
        extra.amplitude.unk8 = (func_150ADA68() * D_800AB4BC + D_800AB4BC) * size;
    } else {
        extra.speedX = 0;
        extra.speedY = 0;
        extra.speedZ = 0;
#if defined(__sgi) && !defined(__GNUC__)
        extra.amplitude = *(struct17 *)&D_800A5480;
#else
        extra.amplitude.unk0 = extra.amplitude.unk4 = extra.amplitude.unk8 = 0.0f;
#endif
    }
#if defined(__sgi) && !defined(__GNUC__)
    D_8008FD38[selector]((struct218 *)&p);
#else
    {
        struct218 colors;
        D_8008FD38[selector](&colors);
        memcpy(p.color, &colors.unk14, 3);
        memcpy(p.color + 4, &colors.unk18, 3);
    }
#endif
    p.style = 108;
    p.mode = 0x5103;
    p.flags = 0x200005;
    p.field04 = 0x9F0600;
    if (lifetime == -1) {
        p.lifetime = 300;
    } else {
        p.lifetime = lifetime;
    }
    p.field0C = 0;
    p.field10 = 0;
    p.color[3] = 255;
    p.color[7] = alpha;
    p.color[8] = 255;
    p.height = size;
    p.width = size;
#if defined(__sgi) && !defined(__GNUC__)
    p.position = *(const TrailPosition151DA6F8 *)point;
    p.velocity = *(TrailPosition151DA6F8 *)&D_800A5480;
    p.acceleration = *(const TrailPosition151DA6F8 *)velocity;
#else
    memcpy(&p.position, point, sizeof(p.position));
    p.velocity.x = p.velocity.y = p.velocity.z = 0.0f;
    memcpy(&p.acceleration, velocity, sizeof(p.acceleration));
#endif
    p.field54 = change;
    p.field1E = fadeTime;
    p.field20 = fadeStep;
    if (lifetime == -1) {
        p.field22 = 1;
    } else {
        p.field22 = lifetime;
    }
    p.scale = scale;
    first = (func_150ADA20() & 1) ? 0x80 : 0;
    second = (func_150ADA20() & 1) ? 0x40 : 0;
    flagBit = lifetime == -1 ? 0 : 1;
    /* Preserve IDO's individual flag operations and draw order. */
    p.renderFlags = 0x800000 | (0x40000 | (0x8000 | (0x4000 | (0x800 | (0x400 | (0x200 |
                    (first |
                    (second | (2 | (4 | (flagBit |
                    (oscillate ? 0x1000 : 0))))))))))));
    p.callbacks[0] = 8;
    p.callbacks[1] = 6;
    p.callbacks[2] = 5;
    p.callbacks[3] = -1;
    p.callbacks[4] = -1;
    p.callbacks[5] = 0;
    p.field5C = 0;
    p.opacity = 255;
    p.limit = 1000;
    p.range = 1000.0f;
    created = func_15130280(&p, 1, NULL, sizeof(extra), channel, context);
    if (created) {
        memcpy(created + 0xA8, &extra, sizeof(extra));
    }
    return created;
}

typedef struct {
    u8 retained00[0x4C];
    f32 offsetX, offsetY, offsetZ;
    f32 transform[3];
    u8 retained64[0x44];
    OscillationParams2062D0 oscillation;
} OscillatingEffect2062D0;
void func_15131918(f32 *, f32);

/* Apply optional damping and advance the three oscillating offsets. */
s32 func_151DB97C(OscillatingEffect2062D0 *effect, s32 context) {
    OscillationParams2062D0 *params = &effect->oscillation;
    f32 z, y, x;
    if (params->flags & 2) func_15131918(effect->transform, params->damping);
    if (params->flags & 1) {
        params->phaseX += (u32)params->speedX * (u32)D_800BE9E4;
        params->phaseY += (u32)params->speedY * (u32)D_800BE9E4;
        params->phaseZ += (u32)params->speedZ * (u32)D_800BE9E4;
        x = func_151423D8((u8)(params->phaseX - 64));
        y = func_151423D8((u8)(params->phaseY - 64));
        z = func_151423D8((u8)(params->phaseZ - 64));
        effect->offsetX = params->amplitude.unk0 * x;
        effect->offsetY = params->amplitude.unk4 * y;
        effect->offsetZ = params->amplitude.unk8 * z;
    }
    return 1;
}

/* Localized trail preset shared by the sequence event paths. */
typedef struct {
    s16 firstAngleBase, firstAngleRange, secondAngleBase, secondAngleRange;
} AngularTrailInput151DBAA8;
typedef struct {
    struct17 position;
    f32 timeBase, timeRange, scaleBase, scaleRange, radiusBase, radiusRange;
    s16 countBase, countRange, requestSelectorBase, requestSelectorRange;
    s16 durationBase, durationRange, modeBase, modeRange;
    u8 selector, private35[3]; f32 opaqueChance; s16 firstValue, secondValue; s32 requestValue;
} LocalizedTrailInput151DBAA8;
typedef struct { AngularTrailInput151DBAA8 angular; LocalizedTrailInput151DBAA8 localized; } TrailPreset151DBAA8;
extern f32 D_800AB4C0, D_800AB4C4, D_800AB4C8, D_800AB4CC;

/* Emit a localized trail with the preset angle, timing, and radius ranges. */
void func_151DBAA8(struct17 *point, s32 count, u8 selector, u8 mode, s32 request) {
    TrailPreset151DBAA8 preset;
    preset.localized.position = *point;
    preset.localized.countBase = count;
    preset.localized.countRange = 0;
    preset.angular.firstAngleBase = 0;
    preset.angular.firstAngleRange = 255;
    preset.angular.secondAngleBase = -64;
    preset.angular.secondAngleRange = 46;
    preset.localized.timeBase = 5.5f;
    preset.localized.timeRange = D_800AB4C0;
    preset.localized.scaleBase = D_800AB4C4;
    preset.localized.scaleRange = D_800AB4C8;
    preset.localized.radiusBase = 10.0f;
    preset.localized.radiusRange = D_800AB4CC;
    preset.localized.requestSelectorBase = 3;
    preset.localized.requestSelectorRange = 2;
    preset.localized.durationBase = 30;
    preset.localized.durationRange = 30;
    preset.localized.modeBase = 155;
    preset.localized.modeRange = 100;
    preset.localized.opaqueChance = 0.5f;
    preset.localized.firstValue = 16;
    preset.localized.secondValue = 15;
    preset.localized.requestValue = 0;
    preset.localized.selector = selector;
    func_15153F18(&preset.angular, &preset.localized, 0, mode, request);
}
// typedef struct {
//     s16 unk0; // sp24
//     s16 unk2;
//     s16 unk4;
//     s16 unk6;
//     // s32 unk8[3]; // sp2C
//     s32 unk8;
//     s32 unkC;
//     s32 unk10;
//     f32 unk14;
//     f32 unk18;
//     f32 unk1C;
//     f32 unk20; // sp44
//     f32 unk24;
//     f32 unk28;
//     s16 unk2C; // sp50
//     s16 unk2E;
//     s16 unk30; // sp54
//     s16 unk32;
//     s16 unk34;
//     s16 unk36;
//     s16 unk38;
//     s16 unk3A;
//     s8  unk3C; // sp60
//     u8  pad3D[0x3];
//     f32 unk40; // sp64
//     s16 unk44;
//     s16 unk46;
//     s32 unk48;
// } struct218XXX;
//
// void func_15153F18(s32, s32, s32, u8, s32);
// void func_151DBAA8(struct00 *arg0, s32 arg1, u8 arg2, u8 arg3, s32 arg4) {
//
//     struct218XXX tmp;
//
//     // tmp.unk8[0] = arg0->unk0;
//     // tmp.unk8[1] = arg0->unk4;
//     // tmp.unk8[2] = arg0->unk8;
//
//     tmp.unk2C = arg1;
//     tmp.unk3C = arg2;
//
//     tmp.unk0 = 0;
//     tmp.unk2 = 0xFF;
//     tmp.unk4 = -0x40;
//     tmp.unk6 = 0x2E;
//     tmp.unk8 = arg0->unk0;
//     tmp.unkC = arg0->unk4;
//     tmp.unk10 = arg0->unk8;
//
//     tmp.unk30 = 3;
//     tmp.unk2E = 0;
//     tmp.unk32 = 2;
//     tmp.unk34 = 0x1E;
//     tmp.unk36 = 0x1E;
//     tmp.unk38 = 0x9B;
//     tmp.unk14 = 5.5f;
//
//     tmp.unk18 = D_800AB4C0;
//     tmp.unk1C = D_800AB4C4;
//     tmp.unk20 = D_800AB4C8;
//     tmp.unk24 = 10.0f;
//     tmp.unk28 = D_800AB4CC;
//
//     tmp.unk3A = 0x64;
//     tmp.unk44 = 0x10;
//     tmp.unk46 = 0xF;
//     tmp.unk48 = 0;
//     tmp.unk40 = 0.5f;
//
//     func_15153F18(&tmp, &tmp.unk8, 0, arg3, arg4);
// }

void func_151DBBD4(struct17 *arg0, s32 arg1, u8 *arg2, u8 arg3, s32 arg4) {
    struct17 tmp;
    struct217 tmp2;

    tmp.unk0 = arg0->unk0;
    tmp.unk4 = arg0->unk4 + 5.0f;
    tmp.unk8 = arg0->unk8;

    tmp2.unkF = *arg2;
    tmp2.unk0 = func_150ADA68();
    tmp2.unk4 = func_150ADA20();

    func_151D9B8C(tmp2.unkF, (tmp2.unk0 * 25.0f) + 10.0f, ((tmp2.unk4 % 0x38U) + 200), arg1 + 4, &tmp, (func_150ADA20() % 0x97U) + 150, 0, 1, 0, arg3, arg4);
}

extern u8 D_800AB414[][3];

/* A nonzero link selects the randomized, attached form of the same effect. */
void func_151DBCBC(u8 color, f32 scale, s16 intensity, s32 link, void *point, u8 channel, s32 context) {
    struct {
        u32 flags;
        s16 lifetime;
        u8 kind, mode;
        s32 user, phase;
        u8 intensity, alpha, rgba[4], field16, field17;
        u32 options;
        s32 extra;
        u8 opacity;
        s16 state, blend;
    } request;
    s32 third, second, first;

    request.kind = 0x38;
    request.user = 0;
    request.phase = 0x8000;
    request.flags = 0x67B02;
    request.lifetime = 300;
    request.intensity = intensity;
    request.alpha = 255;
    request.rgba[0] = D_800AB414[color][0];
    request.rgba[1] = D_800AB414[color][1];
    request.rgba[2] = D_800AB414[color][2];
    request.rgba[3] = 255;
    request.options = 0x440001;
    request.mode = 0;
    request.field16 = 0;
    request.field17 = 6;
    request.state = 1;
    request.blend = 255;
    request.opacity = 255;
    request.extra = 0;
    if (link) {
        first = func_150ADA20();
        second = func_150ADA20();
        third = func_150ADA20();
        func_1513C73C((s32)&request, 0, 0, link,
                      ((TrailPosition151DA6F8 *)point)->x, ((TrailPosition151DA6F8 *)point)->y,
                      ((TrailPosition151DA6F8 *)point)->z,
                      scale, scale, first & 255, ((third & 1) << 1) + (second & 1), 0, channel, context);
    } else {
        func_1513C5B0((s32)&request, 0, 0, 0,
                      ((TrailPosition151DA6F8 *)point)->x, ((TrailPosition151DA6F8 *)point)->y,
                      ((TrailPosition151DA6F8 *)point)->z,
                      scale, scale, 0, 0, 0, channel, context);
    }
}

/* Build a tinted effect at the supplied point and bind it to the source. */
void func_151DBE80(u8 color, f32 size, f32 scale, s16 lifetime, TrailPosition151DA6F8 *point,
                   void *source, u8 intensity, u8 alternate, u8 channel, s32 context) {
    struct {
        u8 kind, mode;
        s16 type, lifetime;
        s32 user, phase;
        u8 rgba[4];
        f32 width, height;
        TrailPosition151DA6F8 position, velocity, scale;
        u32 flags;
        u8 shade[4];
        s32 extra;
        u8 alpha;
        s32 offset;
        s16 state, blend;
    } request;

    request.kind = 0x38;
    /* Retail adds the packed prefix before narrowing to the low halfword. */
    request.type = 0x440000 + (alternate ? 2 : 1);
    request.lifetime = lifetime;
    request.user = 0;
    request.phase = 0x4000;
    request.rgba[0] = D_800AB414[color][0];
    request.rgba[1] = D_800AB414[color][1];
    request.rgba[2] = D_800AB414[color][2];
    request.rgba[3] = 255;
    request.height = request.width = 1.0f;
    request.position = *point;
    request.scale.x = scale;
    request.scale.y = request.scale.z = 1.0f;
    request.velocity.x = request.velocity.y = request.velocity.z = 0.0f;
    request.flags = 0x466C0001;
    request.shade[0] = intensity;
    request.shade[1] = 255;
    request.mode = 0;
    request.shade[2] = 0;
    request.shade[3] = 6;
    request.extra = 0;
    request.alpha = 255;
    request.offset = 0;
    request.state = 1;
    request.blend = 255;
    /* IDO consumes the two variant bits before the random byte. */
#if defined(__sgi) && !defined(__GNUC__)
    func_1513D668(&request, 0, 11, 17, 0, (func_150ADA20() & 1) + (func_150ADA20() & 1),
                  func_150ADA20() & 255, size, size, 0, source, 0, 0, channel, context);
#else
    {
        s32 first = func_150ADA20();
        s32 second = func_150ADA20();
        s32 third = func_150ADA20();
        func_1513D668(&request, 0, 11, 17, 0, (first & 1) + (second & 1),
                      third & 255, size, size, 0, source, 0, 0, channel, context);
    }
#endif
}

extern u8 D_800AB320[];

/* Emit a stationary particle with two independently randomized render bits. */
void func_151DC034(TrailPosition151DA6F8 *point, f32 size, u8 alpha, s16 lifetime,
                   u8 selector, u8 channel, s32 context) {
    SprayParticle p;
    s32 base, second, first;

    p.style = D_800AB320[selector];
    p.mode = 0x4403;
    p.flags = 0x200005;
    p.field04 = 0x9F0600;
    p.lifetime = lifetime;
    p.field0C = 0;
    p.field10 = 0;
    p.color[0] = 255;
    p.color[1] = 255;
    p.color[2] = 255;
    p.color[3] = 255;
    p.color[4] = 255;
    p.color[5] = 255;
    p.color[6] = 255;
    p.color[7] = alpha;
    p.color[8] = 255;
    p.width = p.height = size;
    p.position = *point;
    p.velocity = *(TrailPosition151DA6F8 *)&D_800A5480;
    p.acceleration = *(TrailPosition151DA6F8 *)&D_800A5480;
    p.field54 = 0.0f;
    p.field1E = 4;
    p.field20 = 63;
    p.field22 = 1;
    p.scale = 1.0f;
    first = (func_150ADA20() & 1) ? 0x80 : 0;
    second = (func_150ADA20() & 1) ? 0x40 : 0;
    base = D_800AB330[selector] ? 0x800000 : 0;
    /* Keep the selector bit independent of the four fixed render flags. */
    p.renderFlags = base | 1 | second | first | 0x200 | 0x4000 | 0x8000 | 0x10000;
    p.callbacks[0] = 6;
    p.callbacks[1] = 8;
    p.callbacks[2] = -1;
    p.callbacks[3] = -1;
    p.callbacks[4] = -1;
    p.callbacks[5] = 0;
    p.field5C = 0;
    p.opacity = 255;
    p.limit = 1000;
    p.range = 1000.0f;
    func_15130280(&p, 1, NULL, 0, channel, context);
}

/* Both presets pair a localized trail with an angular burst at the same point. */
typedef struct {
    AngularTrailInput151DBAA8 angular;
    struct17 position;
    s16 countBase, countRange;
    f32 radiusBase, radiusRange;
    s16 durationBase, durationRange;
    f32 valueBase1C, valueRange20;
    u8 alphaBase, alphaRange, private26[2];
    f32 valueBase28, valueRange2C;
    u8 reserved30, selector, private32[2];
    f32 chance34;
    u8 mode38, private39[3];
    f32 chance3C;
} BurstPreset2062D0;

extern f32 D_800AB4D0, D_800AB4D4, D_800AB4D8, D_800AB4DC, D_800AB4E0;
extern f32 D_800AB4E4, D_800AB4E8, D_800AB4EC, D_800AB4F0, D_800AB4F4;
void func_15150178(void *, void *, s32, u8, s32);

void func_151DC260(struct17 *point, void *context, u8 selector, u8 channel, s32 request) {
    TrailPreset151DBAA8 trail;

    trail.localized.position = *point;
    trail.localized.countBase = 10;
    trail.localized.countRange = 10;
    trail.localized.timeBase = 3.0f;
    trail.localized.timeRange = 4.0f;
    trail.localized.scaleBase = D_800AB4D0;
    trail.localized.scaleRange = D_800AB4D4;
    trail.localized.radiusBase = 12.0f;
    trail.localized.radiusRange = 11.0f;
    trail.angular.firstAngleBase = 0;
    trail.angular.firstAngleRange = 255;
    trail.angular.secondAngleBase = -64;
    trail.angular.secondAngleRange = 40;
    trail.localized.requestSelectorBase = 3;
    trail.localized.requestSelectorRange = 1;
    trail.localized.durationBase = 60;
    trail.localized.durationRange = 40;
    trail.localized.modeBase = 100;
    trail.localized.modeRange = 100;
    trail.localized.opaqueChance = 1.0f;
    trail.localized.firstValue = 16;
    trail.localized.secondValue = 15;
    trail.localized.selector = selector;
    trail.localized.requestValue = 0;
    func_15153F18(&trail.angular, &trail.localized, (s32)context, channel, request);

    {
        BurstPreset2062D0 burst;

        burst.position = *point;
        burst.countBase = 12;
        burst.countRange = 6;
        burst.radiusBase = 6.0f;
        burst.radiusRange = 8.0f;
        burst.angular.firstAngleBase = 0;
        burst.angular.firstAngleRange = 255;
        burst.angular.secondAngleBase = -64;
        burst.angular.secondAngleRange = 36;
        burst.durationBase = 35;
        burst.durationRange = 15;
        burst.valueBase1C = D_800AB4D8;
        burst.valueRange20 = D_800AB4DC;
        burst.alphaBase = 155;
        burst.alphaRange = 100;
        burst.valueBase28 = 123.0f;
        burst.valueRange2C = 134.0f;
        burst.reserved30 = 1;
        burst.selector = selector;
        burst.chance34 = D_800AB4E0;
        burst.mode38 = 1;
        burst.chance3C = 0.0f;
        func_15150178(&burst.angular, &burst.position, (s32)context, channel, request);
    }
}

void func_151DC484(struct17 *point, void *context, u8 selector, u8 channel, s32 request) {
    TrailPreset151DBAA8 trail;

    trail.localized.position = *point;
    trail.localized.countBase = 8;
    trail.localized.countRange = 6;
    trail.localized.timeBase = 3.0f;
    trail.localized.timeRange = 2.0f;
    trail.localized.scaleBase = D_800AB4E4;
    trail.localized.scaleRange = D_800AB4E8;
    trail.localized.radiusBase = 8.0f;
    trail.localized.radiusRange = 5.0f;
    trail.angular.firstAngleBase = 0;
    trail.angular.firstAngleRange = 255;
    trail.angular.secondAngleBase = -64;
    trail.angular.secondAngleRange = 40;
    trail.localized.requestSelectorBase = 3;
    trail.localized.requestSelectorRange = 0;
    trail.localized.durationBase = 60;
    trail.localized.durationRange = 40;
    trail.localized.modeBase = 100;
    trail.localized.modeRange = 100;
    trail.localized.opaqueChance = 1.0f;
    trail.localized.firstValue = 16;
    trail.localized.secondValue = 15;
    trail.localized.selector = selector;
    trail.localized.requestValue = 0;
    func_15153F18(&trail.angular, &trail.localized, (s32)context, channel, request);

    {
        BurstPreset2062D0 burst;

        burst.position = *point;
        burst.countBase = 12;
        burst.countRange = 6;
        burst.radiusBase = 7.0f;
        burst.radiusRange = 3.0f;
        burst.angular.firstAngleBase = 0;
        burst.angular.firstAngleRange = 255;
        burst.angular.secondAngleBase = -64;
        burst.angular.secondAngleRange = 26;
        burst.durationBase = 35;
        burst.durationRange = 15;
        burst.valueBase1C = D_800AB4EC;
        burst.valueRange20 = D_800AB4F0;
        burst.alphaBase = 155;
        burst.alphaRange = 100;
        burst.valueBase28 = 59.0f;
        burst.valueRange2C = 59.0f;
        burst.reserved30 = 1;
        burst.selector = selector;
        burst.chance34 = D_800AB4F4;
        burst.mode38 = 1;
        burst.chance3C = 0.0f;
        func_15150178(&burst.angular, &burst.position, (s32)context, channel, request);
    }
}
