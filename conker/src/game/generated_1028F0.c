#include <ultra64.h>
#include "structs.h"

void *memcpy(void *, const void *, u32);

typedef struct {
    s32 kind;
    s32 variant;
    u8 reserved08[0xC];
    f32 value14;
    f32 value18;
    f32 value1C;
    f32 value20;
    f32 value24;
    f32 value28;
    s32 selector2C;
    s32 selector30;
    f32 value34;
    f32 value38;
    f32 value3C;
    f32 value40;
    s16 value44;
    s16 value46;
    s16 value48;
    s16 value4A;
    s16 value4C;
    s16 value4E;
    s8 mode;
} EffectPreset150D64E8;

extern f32 D_800A0AB8;
extern f32 D_800A0ABC;
extern f32 D_800A0AC0;
extern f32 D_800A0AC4;
extern f32 D_800A0AC8;
extern s32 D_80082FA0;
extern s8 D_8008FD8C;

typedef struct { u8 *owner; u8 identity; u8 opaque5[3]; } EmbeddedOwnerLink;
typedef struct { u8 *before; u8 *after; u8 before_identity; u8 after_identity; u8 opaqueA[2]; } OwnerLinkEvent;

void func_1516972C(struct102 *);

/* Non-matching placeholders for the text-only asm slice asm/1028F0.s. */

void *func_15149130(s16 arg0, s8 arg1, s8 arg2, s8 arg3, u8 arg4,
                    u8 arg5, s32 arg6, u8 arg7, s32 arg8);

typedef struct {
    u8 *owner;
    u8 owner_id;
    u8 pad5[3];
    f32 value;
} OwnerPayload;

void func_150D5440(u8 *arg0, u8 arg1, s32 arg2) {
    OwnerPayload payload;
    u8 *object;

    payload.owner = arg0;
    payload.owner_id = arg0[0x3B];
    payload.value = 0.0f;

    object = func_15149130(0x12C, -1, 0x38, -1, 0, 0x28,
                           sizeof(payload), arg1, arg2);
    if (object != NULL) {
        memcpy(object + 0x28, &payload, sizeof(payload));
    }
}

typedef struct {
    u32 flags, field04;
    s16 mode, lifetime;
    s32 field0C, field10;
    u8 color[9], style;
    s16 field1E, field20, field22;
    f32 scale, width, height;
    f32 position[3], velocity[3], acceleration[3];
    f32 field54;
    u32 renderFlags, field5C;
    s8 callbacks[6];
    u8 field66;
    u8 reserved67[9];
} TrailParticle;
extern f32 D_800BE9A4, D_800A5480[];
f32 func_150ADA68(void);
s32 func_150ADA20(void);
s32 func_1515C0F8(void *, f32 **);
void func_1514373C(f32, f32, f32 *, f32 *);
void *func_15130280(void *, u8, void *, s32, u8, s32);

/* Emit on either side of the owner when the low five bits select 14. */
void func_150D54C8(u8 *record) {
    OwnerPayload *state;
    u8 *owner;
    TrailParticle p;
    f32 forward[2], sx, sz;
    f32 *motion;
    s32 flag;
    f32 along, draw, lateral;

    state = (OwnerPayload *)(record + 0x28);
    owner = state->owner;
    if (*(s32 *)owner == 0 || state->owner_id != owner[0x3B]) {
        *(s16 *)(record + 0xE) = -1;
        return;
    }
    if (*(f32 *)(owner + 0x28) < 8.0f && (*(u32 *)(owner + 0x184) & 31) == 14) {
        state->value += (3.000000238f + func_150ADA68() / 1.0f) * D_800BE9A4;
        if (state->value > 1.00f) {
            if (!func_1515C0F8(owner, &motion)) motion = D_800A5480;
            func_1514373C(*(f32 *)(owner + 0x40) * 0.01745329238f, 1.0f, &forward[0], &forward[1]);

            sx = forward[1];
            sz = -forward[0];
            p.scale = 1.0f;
            p.velocity[0] = 0.0f;
            p.velocity[1] = 0.0f;
            p.velocity[2] = 0.0f;
            p.style = 40;
            p.mode = 0x2203;
            p.flags = 0x200005;
            p.color[0] = 255;
            p.color[1] = 255;
            p.color[2] = 255;
            p.color[3] = 255;
            p.color[4] = 255;
            p.color[5] = 255;
            p.color[6] = 255;
            p.field04 = 0;
            p.field0C = 0;
            p.field10 = 0;
            p.color[8] = 255;
            p.field1E = 5;
            p.field20 = 51;
            p.field22 = 1;
            p.renderFlags = 0x84C207;
            p.callbacks[0] = 6;
            p.callbacks[1] = 8;
            p.callbacks[2] = -1;
            p.callbacks[3] = -1;
            p.callbacks[4] = -1;
            p.callbacks[5] = 0;
            p.field5C = 0;
            p.field66 = 255;

            do {
                flag = func_150ADA20();
                flag = (u8)flag & 1;
                along = func_150ADA68();
                draw = func_150ADA68();
                lateral = flag ? 35.0f : -35.0f;
                p.position[0] = forward[0] * 180.0f * along + (*(f32 *)(owner + 0x14) + sx * lateral - forward[0] * 180.0f * 0.5f);
                p.position[1] = *(f32 *)(owner + 0x180);
                p.position[2] = forward[1] * 180.0f * along + (*(f32 *)(owner + 0x1C) + sz * lateral - forward[1] * 180.0f * 0.5f);
                /* Reuse the longitudinal sample slot for the outward speed. */
                along = draw * 2.907000065f + 6.000000477f;
                p.acceleration[0] = (flag ? along : -along) * sx - motion[0] * 0.5640000105f;
                p.acceleration[1] = 3.156000137f * along;
                p.acceleration[2] = (flag ? along : -along) * sz - motion[2] * 0.564f;
                p.lifetime = func_150ADA20() % 10U + 31;
                p.color[7] = func_150ADA20() % 76U + 180;
                p.width = p.height = func_150ADA68() * 364.0f + 111.0f;
                p.field54 = func_150ADA68() * 0.1570000052f + -2.111000061f;
                p.renderFlags &= ~0xC0;
                flag = (func_150ADA20() & 1) ? 0x80 : 0;
                p.renderFlags |= ((func_150ADA20() & 1) ? 0x40 : 0) | flag;
                func_15130280(&p, 1, NULL, 0, record[12], record[1]);
                /* IDO folds this jump and keeps the payload in s1 and owner in s2. */
                goto consumeEmission;
consumeEmission:
                state->value -= 1.0f;
            } while (state->value > 1.0f);
        }
    }
}

/* Release matching owner links for 0/3/0x2F, or retarget them for 0x2D. */
void func_150D596C(struct260 *owner, s32 eventAddress, u8 command) {
    EmbeddedOwnerLink *link = (EmbeddedOwnerLink *)((u8 *)owner + 0x28);
    OwnerLinkEvent *event = (OwnerLinkEvent *)eventAddress;

    if (command == 0 || command == 0x2F || command == 3) {
        u8 *first = event->before;
        /* Retail compares byte +4: the second pointer overlaps this identity. */
        if (first == link->owner || link->identity == ((u8 *)event)[4]) {
            func_1516972C((struct102 *)owner);
        }
    } else if (command == 0x2D) {
        u8 *first;

        if (link->owner == (first = event->before)) {
            link->owner = event->after;
            /* Read the identity after the pointer store; packet/link may overlap. */
            link->identity = event->after_identity;
        } else if (link->owner == event->after) {
            link->owner = first;
            link->identity = event->before_identity;
        }
    }
}

void func_150D5A2C(u8 *arg0) {
    func_1514933C(arg0);
}

void func_150D5A4C(u8 *arg0) {
    func_15149368(arg0);
}

typedef struct {
    f32 phase, rate, width, height;
    vertex rotation, scale, position, velocity, spin;
    f32 gravity;
    u32 flags;
    s16 life, type;
    u8 mode, pad59[3];
    s32 user;
    u8 alpha, active, params[7], unused, layer, pad6B;
    struct127 *owner;
    u8 identity, pad71;
    s16 start, end;
    u16 pad76;
    s32 state, pad7C;
} Fragment150D5A6C;

typedef struct { s32 ids[3]; } FragmentTypes150D5A6C;
extern FragmentTypes150D5A6C D_800A0A30;
extern f32 D_800A0A64, D_800A0A68, D_800A0A6C, D_800A0A70, D_800A0A74;
extern f32 D_800A0A78, D_800A0A7C, D_800A0A80, D_800A0A84, D_800A0A88;
extern f32 D_800A0A8C, D_800A0A90, D_800A0A94, D_800A0A98, D_800A0A9C;
extern f32 D_800A0AA0, D_800A0AA4, D_800A0AA8, D_800A0AAC;
extern s32 *D_80089A20[], D_800A3F14[];
s32 func_15134070(u8 *);
void func_10010630(u16, struct127 *, s32, s16, u16);
void func_151C05A4(u8 *, u8, s32);
void func_151C05F0(u8 *, u8, s32);
void func_15145A50(struct127 *);
s32 func_15145128(vertex *, vertex *, f32 *, f32 *);
s32 func_150AC9C0(f32, f32, f32, f32, f32, f32, s32, void *,
                  f32 *, f32 *, f32 *, f32 *, s32 *, s32 *, f32);
s32 func_15144E80(s16 *, vertex *, vertex *, vertex *);
f32 func_15144A74(f32 *, f32 *);
s32 func_15146078(vertex *, vertex *, vertex *);
void func_15143874(s16, f32, f32 *, f32 *);
void *func_15132A4C(void *, s32, s32, s32, u8, s32);
void func_150D66A4(u8, u8, s32);
void func_150D65F0(void *, f32 *, u8, s32);
void func_151C0360(s16 *, struct17 *, u8, s32);
void func_150D6434(f32 *, u8, s32);
void func_150D6388(f32 *, u8, s32);

/* Scatter three common fragments followed by the actor-specific pieces. */
void func_150D5A6C(struct127 *actor, u8 selector, s32 context) {
    vertex center, motion, point;
    u8 hit = 0;
    s16 triangle[9];
    f32 distance, inverse;
    s32 surface, kind;
    f32 fraction;
    vertex normal, first, second;
    Fragment150D5A6C fragment;
    f32 len1, inv1, len2, inv2, len3, inv3;
    FragmentTypes150D5A6C types;
    f32 speed;
    f32 y, x;
    s32 moving, fallback;
    f32 v, u;
    s32 i, angle;

    center.x = actor->x_position;
    center.y = actor->y_position + 50.0f;
    center.z = actor->z_position;
    motion.x = actor->x_position - actor->old_x_position;
    motion.y = actor->y_position - actor->old_y_position;
    motion.z = actor->z_position - actor->old_z_position;
    kind = func_15134070((u8 *)actor);
    if (kind == 99) return;

    if ((actor->unk184 & 31) == 14) {
        func_10010630(0x434, actor, 32000, 700, 2000);
    } else {
        func_10010630(0x4C8, actor, -32000, 700, 2000);
    }
    func_10010630((func_150ADA20() & 1) + 0x2B6, actor, 32000, 1000, 3000);
    func_10010630((func_150ADA20() & 3) + 0x2B1, actor, 32000, 700, 2000);
    func_151C05A4((u8 *)&center, selector, context);
    func_151C05F0((u8 *)&center, selector, context);
    func_15145A50(actor);
    if (!actor->unk1D4 || (actor->unk74 & 15) == 15) return;

    if (func_15145128(&motion, &motion, &distance, &inverse)) {
        moving = 1;
    } else {
        moving = 0;
    }
    if (moving == 1) {
        if (func_150AC9C0(actor->old_x_position, actor->old_y_position, actor->old_z_position,
                          motion.x, motion.y, motion.z, 0, triangle, &point.x, &point.y, &point.z,
                          &fraction, NULL, &surface, 0.0f) && fraction < D_800A0A64) hit = 1;
    }

    /* Orient the normal against the incoming motion. */
    if (hit) {
        fallback = 0;
        if (func_15144E80(triangle, &first, &second, &normal)) {
            func_15145128(&first, &first, &len1, &inv1);
            func_15145128(&second, &second, &len2, &inv2);
            func_15145128(&normal, &normal, &len3, &inv3);
            if (func_15144A74(&normal.x, &motion.x) > 0.0f) {
                normal.x = -normal.x;
                normal.y = -normal.y;
                normal.z = -normal.z;
            }
        } else fallback = 1;
    } else fallback = 1;
    /* A stationary actor with no usable triangle scatters upward. */
    if (fallback) {
        if (moving) {
            normal.x = -motion.x;
            normal.y = -motion.y;
            normal.z = -motion.z;
            func_15146078(&normal, &first, &second);
        } else {
            normal.x = 0.0f;
            normal.y = 1.0f;
            normal.z = 0.0f;
            first.x = 1.0f;
            first.y = 0.0f;
            first.z = 0.0f;
            second.x = 0.0f;
            second.y = 0.0f;
            second.z = 1.0f;
        }
    }
    normal.x *= 1000.0f;
    normal.y *= 1000.0f;
    normal.z *= 1000.0f;
    fragment.phase = fragment.rate = 1.0f;
    fragment.width = actor->xz_scale;
    fragment.height = actor->y_scale;
    fragment.scale.x = fragment.scale.y = fragment.scale.z = 1.0f;
    fragment.position = center;
    fragment.flags = 0x21E8;
    fragment.mode = 0;
    fragment.user = 0;
    fragment.alpha = 255;
    fragment.active = 8;
    fragment.params[0] = 0;
    fragment.params[1] = 0;
    fragment.params[2] = 0;
    fragment.params[3] = 0;
    fragment.params[4] = 0;
    fragment.params[5] = 0;
    fragment.params[6] = 2;
    fragment.layer = 1;
    fragment.owner = actor;
    fragment.identity = actor->unique_id;
    fragment.state = 0;
    fragment.spin.y = 0.0f;
    types = D_800A0A30;
    fragment.start = 12;
    fragment.end = 21;
    for (i = 0; i != 3; i++) {
        speed = func_150ADA68() * D_800A0A68 + D_800A0A6C;
        angle = func_150ADA20();
        func_15143874(angle & 255, func_150ADA68() * D_800A0A70, &x, &y);
        fragment.velocity.x = (first.x * x + second.x * y + normal.x) * speed;
        fragment.velocity.y = (first.y * x + second.y * y + normal.y) * speed;
        fragment.velocity.z = (first.z * x + second.z * y + normal.z) * speed;
        fragment.rotation.x = func_150ADA68() * 360.0f;
        fragment.rotation.y = func_150ADA68() * 360.0f;
        fragment.rotation.z = func_150ADA68() * 360.0f;
        fragment.spin.x = func_150ADA68() * D_800A0A74 + D_800A0A78;
        fragment.spin.z = func_150ADA68() * D_800A0A7C + D_800A0A80;
        fragment.gravity = func_150ADA68() * D_800A0A84 + D_800A0A88;
        fragment.life = (u32)func_150ADA20() % 21 + 30;
        fragment.type = types.ids[i];
        func_15132A4C(&fragment, 0, 0, 0, selector, context);
    }
    fragment.start = 12;
    fragment.end = 21;
    for (i = 2; i < D_800A3F14[kind]; i++) {
        speed = func_150ADA68() * D_800A0A8C + D_800A0A90;
        angle = func_150ADA20();
        func_15143874(angle & 255, func_150ADA68() * D_800A0A94, &u, &v);
        fragment.velocity.x = (first.x * u + second.x * v + normal.x) * speed;
        fragment.velocity.y = (first.y * u + second.y * v + normal.y) * speed;
        fragment.velocity.z = (first.z * u + second.z * v + normal.z) * speed;
        fragment.rotation.x = func_150ADA68() * 360.0f;
        fragment.rotation.y = func_150ADA68() * 360.0f;
        fragment.rotation.z = func_150ADA68() * 360.0f;
        fragment.spin.x = func_150ADA68() * D_800A0A98 + D_800A0A9C;
        fragment.spin.z = func_150ADA68() * D_800A0AA0 + D_800A0AA4;
        fragment.gravity = func_150ADA68() * D_800A0AA8 + D_800A0AAC;
        fragment.life = (u32)func_150ADA20() % 41 + 40;
        fragment.type = D_80089A20[kind][i];
        func_15132A4C(&fragment, 0, 0, 0, selector, context);
    }

    if (actor->camera && D_80082FA0 <= 0)
        func_150D66A4(((u8 *)actor->camera)[0x23D], selector, context);
    if (hit && actor->camera) {
        if ((surface & 31) == 14) func_150D65F0(triangle, &point.x, selector, context);
        else func_151C0360(triangle, (struct17 *)&point, selector, context);
    }
    func_150D6434(&center.x, selector, context);
    func_150D6388(&center.x, selector, context);
}

f32 func_150ADA68(void);
s32 func_150ADA20(void);
void *func_151541B8(f32 *, f32, f32, f32, f32, u8, s32);
void *func_15154884(f32 *, f32, f32, f32, u8, s32);
extern f32 D_800A0AB0, D_800A0AB4;

/* Submit a randomized point effect with a bounded lifetime. */
void func_150D6388(f32 *position, u8 selector, s32 context) {
    u32 value;
    f32 first;
    first = func_150ADA68();
    value = (u32)func_150ADA20();
    func_151541B8(position, first * 4.0f + 15.0f, 1.3745700120925903f, (value % 56U) + 200U, 0.0f, selector, context);
}

/* Submit a randomized point effect with a scaled spread. */
void func_150D6434(f32 *position, u8 selector, s32 context) {
    f32 third;
    f32 second;
    f32 first;
    first = func_150ADA68();
    second = func_150ADA68();
    third = func_150ADA68();
    func_15154884(position, first * 3.0f + 8.0f, second * D_800A0AB0 + D_800A0AB4, third * 50.0f + 100.0f, selector, context);
}

/* Initialize the fixed effect descriptor and its auxiliary scalar. */
void func_150D64E8(EffectPreset150D64E8 *preset, f32 *auxiliary) {
    preset->kind = 6;
    preset->variant = 3;
    *auxiliary = D_800A0AB8;
    preset->value14 = D_800A0ABC;
    preset->value18 = D_800A0AC0;
    preset->value1C = 150.0f;
    preset->value20 = 105.0f;
    preset->value24 = 396.0f;
    preset->value28 = 612.0f;
    preset->selector2C = 4;
    preset->selector30 = 3;
    preset->value34 = 25.0f;
    preset->value38 = D_800A0AC4;
    preset->value3C = -2.0f;
    preset->value40 = D_800A0AC8;
    preset->value44 = 20;
    preset->value46 = 30;
    preset->value48 = 100;
    preset->value4A = 100;
    preset->value4C = 12;
    preset->value4E = 20;
    if ((D_80082FA0 >= 2) || (D_8008FD8C >= 8)) {
        preset->mode = -1;
    } else {
        preset->mode = 0;
    }
}

void *func_151A5D58(f32, u8, void *, f32 *, s16, u8, u8, u8, s32);

/* Randomize the effect scale and its two integer parameters. */
void func_150D65F0(void *effect, f32 *position, u8 selector, s32 context) {
    u32 pad; /* Preserve the retail random draw spill offsets. */
    u32 first;
    f32 draw;

    draw = func_150ADA68();
    first = (u32)func_150ADA20();
    func_151A5D58(draw * 100.0f + 150.0f, first % 71 + 130, effect, position,
                  (u32)func_150ADA20() % 31 + 50, 0, 1, selector, context);
}

void func_15182670(u8, u8, u8, u8, s16, u8, u8, s32);

/* Submit a white flash with randomized intensity and duration. */
void func_150D66A4(u8 player, u8 selector, s32 context) {
    u32 pad; /* Preserve the retail random draw spill offsets. */
    u32 first;

    first = (u32)func_150ADA20();
    func_15182670(255, 255, 255, first % 56 + 200,
                  (u32)func_150ADA20() % 6 + 25, player, selector, context);
}

typedef struct {
    u8 *target;
    u8 identity;
    u8 pad05[3];
    f32 factor;
} Link150D6CC4;
typedef struct {
    u8 *target;
    u8 identity;
    u8 pad05[3];
    f32 elapsed;
    f32 limit;
    f32 scale;
    f32 alpha;
    f32 decay;
} Motion150D6F0C;
extern f32 D_800A0ACC, D_800A0AD0, D_800A0AD4;
void func_150D6C98(f32 *, f32 *);
void func_15143794(s16, s16, f32, vertex *);

/* Spawn a burst of linked trails followed by one expanding, fading particle. */
void func_150D6730(u8 *target, u8 slot, s32 context) {
    s32 count;
    TrailParticle p;
    Link150D6CC4 link;
    u8 *particle;
    TrailParticle glow;
    Motion150D6F0C motion;

    count = (u32)func_150ADA20() % 11 + 15;
    link.target = target;
    link.identity = target[0x3B];
    link.factor = D_800A0ACC;
    p.style = 0x6C;
    p.mode = 0x5103;
    p.flags = 0x200005;
    p.field04 = p.field0C = p.field10 = 0;
    p.color[4] = 20;
    p.color[5] = 20;
    p.color[6] = 20;
    p.color[3] = 255;
    p.color[0] = 75;
    p.color[1] = 75;
    p.color[2] = 75;
    p.color[8] = 255;
    func_150D6C98((f32 *)target, p.position);
    p.velocity[1] = p.velocity[0] = p.velocity[2] = 0.0f;
    p.field1E = 15;
    p.field20 = 17;
    p.scale = D_800A0AD0;
    p.renderFlags = 0x84DE01;
    p.callbacks[0] = 8;
    p.callbacks[1] = 6;
    p.callbacks[2] = 30;
    p.callbacks[3] = -1;
    p.callbacks[4] = -1;
    p.callbacks[5] = 8;
    p.field5C = 0;
    p.field66 = 255;
    do {
        p.color[7] = (u32)func_150ADA20() % 156 + 100;
        p.field22 = p.lifetime = (u32)func_150ADA20() % 14 + 8;
        p.width = p.height = func_150ADA68() * 207.0f + 238.0f;
#ifdef __sgi
        func_15143794((u32)func_150ADA20() & 255, (u32)func_150ADA20() % 36 - 25, func_150ADA68() * 30.0f + 25.0f,
                      (vertex *)p.acceleration);
#else
        /* Keep the retail draw order independent of argument evaluation order. */
        {
            u32 yaw = func_150ADA20();
            u32 pitch = func_150ADA20();
            f32 speed = func_150ADA68() * 30.0f + 25.0f;
            func_15143794(yaw & 255, (s32)(pitch % 36) - 25, speed, (vertex *)p.acceleration);
        }
#endif
        p.field54 = func_150ADA68() * 0.0f;
        p.renderFlags &= ~0xC0;
#ifdef __sgi
        p.renderFlags |= ((func_150ADA20() & 1) ? 0x40 : 0) | ((func_150ADA20() & 1) ? 0x80 : 0);
#else
        if (func_150ADA20() & 1) p.renderFlags |= 0x80;
        if (func_150ADA20() & 1) p.renderFlags |= 0x40;
#endif
        particle = func_15130280(&p, 1, NULL, sizeof(link), slot, context);
        if (particle != NULL) {
            memcpy(particle + 0xA8, &link, sizeof(link));
        }
    } while (--count > 0);

    motion.target = target;
    motion.identity = target[0x3B];
    motion.elapsed = 0.0f;
    motion.scale = D_800A0AD4;
    motion.limit = func_150ADA68() * 3.0f + 9.0f;
    motion.alpha = func_150ADA68() * 80.0f + 100.0f;
    motion.decay = motion.alpha / (motion.limit * motion.limit);
    glow.color[7] = (u32)motion.alpha;
    glow.style = 0x79;
    glow.mode = 0x4403;
    glow.flags = 0x200005;
    glow.field04 = 0;
    glow.field0C = 0;
    glow.field10 = 0;
    glow.color[4] = 255;
    glow.color[5] = 255;
    glow.color[6] = 223;
    glow.color[3] = 255;
    glow.color[0] = 255;
    glow.color[1] = 255;
    glow.color[2] = 255;
    glow.color[8] = 255;
    func_150D6C98((f32 *)target, glow.position);
    *(vertex *)glow.velocity = *(vertex *)D_800A5480;
    glow.field1E = 1;
    glow.field20 = 255;
    glow.field22 = 1;
    glow.scale = 1.0f;
#ifdef __sgi
    glow.renderFlags = ((func_150ADA20() & 1) ? 0x40 : 0) | (0x4C000 | ((func_150ADA20() & 1) ? 0x80 : 0));
#else
    glow.renderFlags = 0x4C000;
    if (func_150ADA20() & 1) glow.renderFlags |= 0x40;
    if (func_150ADA20() & 1) glow.renderFlags |= 0x80;
#endif
    glow.callbacks[0] = 6;
    glow.callbacks[1] = 6;
    glow.callbacks[2] = 31;
    glow.callbacks[3] = -1;
    glow.callbacks[4] = -1;
    glow.callbacks[5] = 9;
    glow.field5C = 0;
    glow.field66 = 255;
    *(vertex *)glow.acceleration = *(vertex *)D_800A5480;
    glow.lifetime = 300;
    glow.height = 0.0f;
    glow.width = 0.0f;
    glow.field54 = 0.0f;
    particle = func_15130280(&glow, 1, NULL, sizeof(motion), slot, context);
    if (particle != NULL) {
        memcpy(particle + 0xA8, &motion, sizeof(motion));
    }
}

void func_150D6C98(f32 *arg0, f32 *arg1) {
    arg1[0] = arg0[5];
    arg1[1] = arg0[6] + 60.0f;
    arg1[2] = arg0[7];
}

extern f32 D_800BE9A4, D_800BE9A8;
void func_15131958(f32 *, f32);
typedef struct {
    f32 x, y, z;
} Vec150D6CC4;

/* Advance linked owner position using the pre- and post-update velocities. */
s32 func_150D6CC4(u8 *owner, void *context) {
    Link150D6CC4 *link = (Link150D6CC4 *)(owner + 0xA8);
    u8 *target = link->target;

    if (*(s32 *)target == 0 || link->identity != target[0x3B]) {
        return 0;
    }
    func_150D6C98((f32 *)target, (f32 *)(owner + 0x40));
    {
        Vec150D6CC4 previous;
        f32 dx;
        f32 dy;
        f32 dz;
        previous = *(Vec150D6CC4 *)(owner + 0x58);
        *(f32 *)(owner + 0x5C) += *(f32 *)(owner + 0x64) * D_800BE9A4;
        func_15131958((f32 *)(owner + 0x58), link->factor);
        dx = (*(f32 *)(owner + 0x58) - previous.x) * D_800BE9A8;
        dy = (*(f32 *)(owner + 0x5C) - previous.y) * D_800BE9A8;
        dz = (*(f32 *)(owner + 0x60) - previous.z) * D_800BE9A8;
        *(f32 *)(owner + 0x4C) += (previous.x * D_800BE9A4) + (dx * D_800BE9A4 * D_800BE9A4 * 0.5f);
        *(f32 *)(owner + 0x50) += (previous.y * D_800BE9A4) + (dy * D_800BE9A4 * D_800BE9A4 * 0.5f);
        *(f32 *)(owner + 0x54) += (previous.z * D_800BE9A4) + (dz * D_800BE9A4 * D_800BE9A4 * 0.5f);
        return 1;
    }
}

/* Retarget an embedded owner reference or release a matching reference. */
void func_150D6E60(u8 *owner, s32 eventAddress, u8 command) {
    EmbeddedOwnerLink *link = (EmbeddedOwnerLink *)(owner + 0xA8);
    OwnerLinkEvent *event = (OwnerLinkEvent *)eventAddress;

    if (command == 0x2D) {
        u8 *before;

        if (link->owner == (before = event->before)) {
            link->owner = event->after;
            link->identity = event->after_identity;
        } else if (link->owner == event->after) {
            link->owner = before;
            link->identity = event->before_identity;
        }
    } else if (command == 0) {
        u8 *first = event->before;
        if (first == link->owner || link->identity == ((u8 *)event)[4]) {
            func_1516972C((struct102 *)owner);
        }
    }
}

extern f32 D_800BE9A4;
f32 sqrtf(f32);

/* Update the linked owner's position, scale, alpha and elapsed time. */
s32 func_150D6F0C(u8 *owner, void *context) {
    Motion150D6F0C *link = (Motion150D6F0C *)(owner + 0xA8);
    u8 *target = link->target;
    f32 size;

    if (*(s32 *)target == 0 || link->identity != target[0x3B]) {
        return 0;
    }
    func_150D6C98((f32 *)target, (f32 *)(owner + 0x40));
    size = sqrtf(link->elapsed) * link->scale;
    *(f32 *)(owner + 0x3C) = size;
    *(f32 *)(owner + 0x38) = size;
    owner[0x2B] = (u32)(link->alpha - (link->decay * link->elapsed * link->elapsed));
    link->elapsed += D_800BE9A4;
    if (link->limit < link->elapsed) {
        return 0;
    }
    return 1;
}

/* Retarget the embedded owner reference, or release the owner for a matching event. */
void func_150D7068(u8 *owner, s32 eventAddress, u8 command) {
    EmbeddedOwnerLink *link = (EmbeddedOwnerLink *)(owner + 0xA8);
    u8 *event = (u8 *)eventAddress;
    s32 code = command;

    if (command == 0x2D) {
        const OwnerLinkEvent *swap = (const OwnerLinkEvent *)event;
        u8 *first;

        if (link->owner == (first = swap->before)) {
            link->owner = swap->after;
            link->identity = swap->after_identity;
        } else if (link->owner == swap->after) {
            link->owner = first;
            link->identity = swap->before_identity;
        }
    } else if (code == 0) {
        u8 *source = *(u8 **)event;
        if (source == link->owner || link->identity == event[4]) {
            func_1516972C((struct102 *)owner);
        }
    }
}
