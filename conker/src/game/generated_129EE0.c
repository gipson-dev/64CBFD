#include <ultra64.h>
#include "game/effect_preset.h"
#include "structs.h"

/* Timed scene requests and particle effects. */

s32 func_15103828();
f32 func_15165BB0(u8 *, f32 *, f32, f32, f32);
extern s16 *D_800D9AA0[3];
extern f32 D_800A1F2C;

typedef struct {
    u8 flags;
    u8 unused1;
    s16 lifetime;
    u8 level;
    u8 players;
    s8 callback;
    u8 unused7;
} TimedViewRequest150FCA30;
/* This callback is passed as an opaque SDK32 code-address word. */
s32 func_1000EC24();
void func_150FCBC0(u8 index);
u16 func_1000FA64(u16, s16, s16, s16, s32, u16, s16, s32, void *, s32, s32, s32);
u8 *func_151D8868(u8 *, s32, u8, s32);
extern s32 D_80082FA0;

/* Initialize scene views, three sound emitters and the timed view request. */
void func_150FCA30(void) {
    u32 index;
    TimedViewRequest150FCA30 request;

    func_150FCBC0(0);
    func_150FCBC0(1);
    func_150FCBC0(2);
    func_1000FA64(0x2B8, -2038, 1560, -2631, 28000, 9000, 7000,
        (s32)(u32)func_1000EC24, (void *)45, 0, 0, 0);
    func_1000FA64(0x2B7, -319, -273, -3419, 28000, 9000, 7000,
        (s32)(u32)func_1000EC24, NULL, 0, 0, 0);
    func_1000FA64(0x2B6, 1519, 947, -2633, 28000, 9000, 7000,
        (s32)(u32)func_1000EC24, (void *)90, 0, 0, 0);
    index = 0;
    if ((s32)((u32)D_80082FA0 + 1U) > 0) {
        do {
            func_15164F0C(4, (u8)index, 0, 0xFF, 1);
            index++;
        } while ((s32)index <= D_80082FA0);
    }
    request.flags = 1;
    request.lifetime = 100;
    request.players = 15;
    request.level = 8;
    request.callback = -1;
    func_151D8868((u8 *)&request, 0, 0xFF, 0);
}


typedef struct {
    s16 angle, spread, pitch, pitchRange;
    s32 count, countRange;
    f32 x, y, z;
    f32 field1C, field20, field24, field28, field2C, field30;
    s32 field34, field38;
    f32 field3C, field40, field44, field48;
    s16 field4C, field4E, field50, field52, field54, field56;
    s8 flag;
    u8 reserved[7];
} Burst150FCBC0;
typedef struct { s16 start, range; } Arc150FCBC0;
extern Arc150FCBC0 D_800A1EE0[];
extern f32 D_800A1F14, D_800A1F18, D_800A1F1C, D_800A1F20, D_800A1F24, D_800A1F28;
s32 func_150ADA20(void);
f32 func_150ADA68(void);
void func_15143874(s16, f32, f32 *, f32 *);
void func_1514FCE8(Burst150FCBC0 *, u8, s32);
u8 *func_151541B8(f32 *, f32, f32, f32, f32, u8, s32);

/* Emit a midpoint flash, then place three or four bursts along the selected arc. */
void func_150FCBC0(u8 index) {
    s16 count;
    f32 position[3];
    Burst150FCBC0 burst;
    s16 *point;
    u8 angle;
    f32 sample;

    if (index >= 3) return;
    point = D_800D9AA0[index];
    if (!point) return;
    position[0] = point[0];
    position[1] = point[4] * 0.5f + point[1];
    position[2] = point[2];
    /* Draw the radius first, before the integer draw for intensity. */
    sample = func_150ADA68();
    func_151541B8(position, sample * 4.0f + 12.0f, 6.6943097f,
                  (u32)func_150ADA20() % 56 + 200, D_800A1F14, 255, 1);
    count = (func_150ADA20() & 1) + 3;
    if (count > 0) {
        burst.spread = 80;
        burst.pitch = -32;
        burst.pitchRange = 43;
        burst.count = 1;
        burst.countRange = 8;
        burst.field1C = 249.0f;
        burst.field20 = D_800A1F18;
        burst.field24 = 506.0f;
        burst.field28 = 100.0f;
        burst.field2C = D_800A1F1C;
        burst.field30 = D_800A1F20;
        burst.field34 = 3;
        burst.field38 = 2;
        burst.field3C = 90.0f;
        burst.field40 = D_800A1F24;
        burst.field44 = -2.0f;
        burst.field48 = D_800A1F28;
        burst.field4C = 12;
        burst.field4E = 50;
        burst.field50 = 100;
        burst.field52 = 100;
        burst.field54 = 12;
        burst.field56 = 12;
        burst.flag = -1;
        do {
            /* Conversion to u8 wraps the signed start angle. */
            angle = D_800A1EE0[index].start + (u32)func_150ADA20() % (D_800A1EE0[index].range + 1);
            burst.angle = angle - 40;
            func_15143874(angle, point[3], &burst.x, &burst.z);
            burst.x += point[0];
            burst.z += point[2];
            burst.y = point[1] + point[4] * func_150ADA68();
            func_1514FCE8(&burst, 255, 1);
            count--;
        } while (count > 0);
    }
}

f32 func_150FCF1C(u8 *arg0) {
    s16 *source = D_800D9AA0[0];
    f32 position[3];

    if (source == NULL) {
        return 1.0f;
    }
    position[0] = source[0];
    position[1] = source[1];
    position[2] = source[2];
    return func_15165BB0(arg0, position, 2007.0f, 9005.0f, D_800A1F2C);
}

void func_150FCFB0(s32 arg0) {
    func_15103828();
}

typedef struct {
    f32 height;
    s16 vertices[9];
    s16 pad16;
    u32 metadata;
    u8 flags, state;
    u16 pad1E;
    s32 value;
} SurfaceQuery;

typedef struct {
    u8 kind, mode;
    u16 type, life, pad06;
    s32 user, phase;
    u8 color[4];
    f32 width, height;
    vertex position, reference, scale;
    u32 flags;
    u8 opacity, alpha, zero46, mask;
    s32 zero48;
    u8 value4C, pad4D[3];
    s32 zero50;
    s16 enabled, intensity;
} SurfaceEffectRequest;

typedef struct {
    struct127 *actor;
    u8 identity;
    f32 radius, remaining, angle, left, right, first, second;
    void *objects[2];
    f32 emissionCredit;
    SurfaceQuery surface;
    u16 handles[2];
    u8 burstSent, grounded;
} SurfaceEffectPayload;

extern f32 D_800A1F30, D_800A1F34, D_800A1F38, D_800A1F3C;
extern vertex D_800A5480;
extern u8 D_800A1EEC[], D_800A4AA0[];
void func_1504715C(SurfaceQuery *, struct127 *);
s32 func_15046C80(f32 *, u16, f32, SurfaceQuery *);
s32 func_1505D024(struct127 *, s32, u16, s32);
void *func_1513D2F0(void *, void *, u8, u8, u8, u8, u8, s32, s32, s32, u8, s32);
void *func_1516284C(void *, s32 *, s32, s32, s32, s32, u8, u8, s32, u8, s32);
void *func_1513D594(void *, void *, u8, u8, u8, u8, s16, f32, f32, s32, void *, s32, s32, u8, s32, u8, s32);
void *memcpy(void *, const void *, u32);

/* Command 42 attaches the effect at the sampled ground height. A failed
 * query keeps the actor height and skips the surface-aligned child. */
void func_150FCFD4(struct127 *actor, u8 slot, s32 context) {
    SurfaceQuery query;
    vertex origin;
    u8 grounded;
    vertex probe;
    SurfaceEffectRequest request;
    SurfaceEffectPayload payload;
    SurfaceEffectPayload *stored;
    u8 *effect;
    struct { u8 kind, mode; u16 life; u8 size; } child;
    s32 point[3];

    if (actor->unk7 < 255) {
        return;
    }
    probe.x = origin.x = actor->x_position;
    probe.y = actor->y_position + 100.0f;
    probe.z = origin.z = actor->z_position;
    func_1504715C(&query, actor);
    if (func_15046C80(&probe.x, 0, -10000.0f, &query)) {
        grounded = 1;
        origin.y = query.height;
    } else {
        origin.y = actor->y_position;
        grounded = 0;
    }
    func_1505D024(actor, 0x39, actor->unk7A, -1);
    payload.actor = actor;
    payload.identity = actor->unique_id;
    payload.radius = 60.0f;
    payload.remaining = 50.0f;
    payload.angle = func_150ADA68() * D_800A1F30;
    payload.left = -2048.0f;
    payload.right = -2048.0f;
    payload.burstSent = 0;
    payload.first = func_150ADA68() * D_800A1F34;
    payload.second = func_150ADA68() * D_800A1F38;
    payload.objects[0] = NULL;
    payload.objects[1] = NULL;
    payload.emissionCredit = 0.0f;
    payload.surface = query;
    /* Retail only writes the first sound handle before the full payload copy. */
    payload.handles[0] = func_1000FA64(0x69E, origin.x, origin.y, origin.z,
                                      32000, 3000, 500, 0, NULL, 0, 0, 0);
    payload.grounded = (u32)(grounded ? 1 : 0);
    request.kind = 89;
    request.mode = 11;
    request.type = 0x5B1A;
    request.life = 300;
    request.user = 0;
    request.phase = 0;
    request.color[0] = 255;
    request.color[1] = 0;
    request.color[2] = 0;
    request.color[3] = 255;
    request.opacity = 255;
    request.width = 0.0f;
    request.height = D_800A1F3C;
    request.position = origin;
    request.reference = D_800A5480;
    request.scale.x = 1.0f;
    request.scale.y = 0.0f;
    request.scale.z = 1.0f;
    request.flags = 0x24EC0008;
    request.alpha = 255;
    request.zero46 = 0;
    request.mask = 6;
    request.zero48 = 0;
    request.value4C = 255;
    request.zero50 = 0;
    request.enabled = 1;
    request.intensity = 255;
    effect = func_1513D2F0(&request, D_800A1EEC, 0, 43, 0, 36, 0, 0, 0,
                           sizeof(payload), slot, context);
    if (effect) {
        stored = (SurfaceEffectPayload *)(effect + 0x110);
        memcpy(stored, &payload, sizeof(payload));
        child.kind = 2;
        child.mode = 2;
        child.life = 300;
        child.size = 6;
        point[0] = origin.x;
        point[1] = origin.y;
        point[2] = origin.z;
        stored->objects[0] = func_1516284C(&child, point, 255, 0, 0, 255, 0, 0, 23, slot, context);
#if defined(__sgi) && !defined(__GNUC__)
        /* Keep the ground test separate from the first child submission. */
checkGround:
#endif
        if (grounded) {
            SurfaceEffectRequest decal;

            decal.kind = 3;
            decal.mode = 0;
            decal.type = 0x3103;
            decal.life = 300;
            decal.user = 0;
            decal.phase = 0;
            decal.color[0] = 255;
            decal.color[1] = 0;
            decal.color[2] = 0;
            decal.color[3] = 255;
            decal.opacity = 255;
            decal.width = 1.0f;
            decal.height = 1.0f;
            decal.position.x = origin.x;
            decal.position.y = origin.y + 5.0f;
            decal.position.z = origin.z;
            decal.reference = D_800A5480;
            decal.scale.x = 1.0f;
            decal.scale.y = 1.0f;
            decal.scale.z = 1.0f;
            decal.flags = 0x04EC0008;
            decal.alpha = 255;
            decal.zero46 = 0;
            decal.mask = 6;
            decal.zero48 = 0;
            decal.value4C = 255;
            decal.zero50 = 0;
            decal.enabled = 1;
            decal.intensity = 255;
            stored->objects[1] = func_1513D594(&decal, D_800A4AA0, 0, 0, 0, 0, 0,
                                              50.0f, 50.0f, 0, query.vertices,
                                              0, 0, 0, 0, slot, context);
        }
    }
}

typedef struct SurfaceEffect {
    u8 kind, context, pad02[10], slot, pad0D[0x1F];
    f32 width, height;
    vertex position;
    u8 pad40[0x1C], opacity, pad5D[0xB3];
    SurfaceEffectPayload payload;
} SurfaceEffect;

extern f32 D_800BE9A4;
extern const f32 D_800A1F40, D_800A1F44, D_800A1F48, D_800A1F4C;
extern const f32 D_800A1F50, D_800A1F54, D_800A1F58, D_800A1F5C;
extern const f32 D_800A1F60, D_800A1F64, D_800A1F68;
void func_1502EA98(u8 *, u32, u32, u32, u32, s32, s32);
void func_15107B78(struct127 *, s16, s16, u8, s32);
u16 func_10010F88(s32, u16, s16, u8, s32, s16, s16, s16, s16, s16);
void func_151D5404(vertex *, f32, f32, f32, s32, s32, u8, s32);
void func_151D5334(vertex *, f32, f32, f32, s32, u8, s32);
void func_150E7FEC(f32, u8, s16 *, void *, s16, u8, u8, u8, u8, u8, u8, s32);
void func_150E83AC(vertex *, s16, u8, s32);
f32 func_15144B68(f32);
f32 func_150AD78C(f32);

/* Mode 43 follows the actor horizontally and emits a single burst when
 * the remaining time reaches ten. The decal keeps its sampled height. */
s32 func_150FD514(SurfaceEffect *effect) {
    SurfaceEffectPayload *payload = &effect->payload;
    struct127 *actor = payload->actor;
    f32 z, x;
    vertex point;

    if (actor) {
        if (!actor->interaction_state || actor->unique_id != payload->identity) {
            payload->actor = NULL;
            actor = NULL;
        }
#if !defined(__sgi) || defined(__GNUC__)
        /* Retail still loads through the cleared pointer on a stale link.
         * Keep the previous position on hosts where that read is invalid. */
        if (!actor) {
            x = effect->position.x;
            z = effect->position.z;
        } else
#endif
        {
            x = actor->x_position;
            z = actor->z_position;
        }
    } else {
        x = effect->position.x;
        z = effect->position.z;
    }
    if (actor) {
        func_1502EA98((u8 *)actor, 255, 0, 0, 255, 0, 4);
        payload->emissionCredit += (D_800A1F40 + func_150ADA68() * D_800A1F44) * D_800BE9A4;
        while (payload->emissionCredit > 1.0f) {
#if defined(__sgi) && !defined(__GNUC__)
            func_15107B78(actor, func_150ADA20() & 255, (u32)func_150ADA20() % 101 - 63,
                          effect->slot, effect->context);
#else
            u32 angle = func_150ADA20();
            func_15107B78(actor, angle & 255, (u32)func_150ADA20() % 101 - 63,
                          effect->slot, effect->context);
#endif
            payload->emissionCredit -= 1.0f;
        }
    }
    if (payload->remaining > 20.0f) {
        effect->width = (50.0f - payload->remaining) * D_800A1F48 * payload->radius;
    } else if (payload->remaining > 10.0f) {
        effect->width = payload->radius;
    } else {
        effect->width = payload->remaining * D_800A1F4C * payload->radius;
        if (!payload->burstSent) {
            if (actor) {
                func_1505D024(actor, 22, actor->unk7A, -1);
                func_10010F88(0x69D, 32000, 0, 0, 0, effect->position.x,
                              effect->position.y, effect->position.z, 500, 3000);
            }
            payload->burstSent = 1;
            func_151D5404(&effect->position, 506.0f, 1013.0f, 0.0009871668880805373f,
                          15, 20, effect->slot, effect->context);
            func_151D5334(&effect->position, 506.0f, 1013.0f, 0.0009871668880805373f,
                          5, effect->slot, effect->context);
            if (payload->grounded & 1) {
#if !defined(__sgi) || defined(__GNUC__)
                f32 sizeRoll;
                u32 opacityRoll;
#endif

                point.x = effect->position.x;
                point.y = payload->surface.height;
                point.z = effect->position.z;
#if defined(__sgi) && !defined(__GNUC__)
                func_150E7FEC(func_150ADA68() * 78.0f + 125.0f, (u32)func_150ADA20() % 76 + 180,
#else
                sizeRoll = func_150ADA68();
                opacityRoll = func_150ADA20();
                func_150E7FEC(sizeRoll * 78.0f + 125.0f, opacityRoll % 76 + 180,
#endif
                              payload->surface.vertices, &point, (u32)func_150ADA20() % 207 + 302,
                              0, 1, 0, 0, 0, effect->slot, 0);
                func_150E83AC(&point, (u32)func_150ADA20() % 80 + 243, effect->slot, effect->context);
            }
        }
    }
    effect->opacity = (u32)(sinf(payload->angle) * 57.0f + 198.0f);
    payload->angle += D_800A1F50 * D_800BE9A4;
    payload->angle = func_15144B68(payload->angle);
    payload->first += D_800A1F54 * D_800BE9A4;
    payload->second += D_800A1F58 * D_800BE9A4;
    payload->first = func_15144B68(payload->first);
    payload->second = func_15144B68(payload->second);
    payload->left = func_150AD78C(payload->first) * D_800A1F5C + D_800A1F60;
    payload->right = func_150AD78C(payload->second) * 1192.0f + D_800A1F64;
    if (payload->objects[1]) {
        ((SurfaceEffect *)payload->objects[1])->width =
            ((SurfaceEffect *)payload->objects[1])->height = effect->width * D_800A1F68;
        ((SurfaceEffect *)payload->objects[1])->opacity = effect->opacity;
        ((SurfaceEffect *)payload->objects[1])->position.x = x;
        ((SurfaceEffect *)payload->objects[1])->position.z = z;
    }
    effect->position.x = x;
    effect->position.z = z;
    payload->remaining -= D_800BE9A4;
    if (payload->remaining < 0.0f) {
        return 0;
    }
    return 1;
}

typedef struct {
    void *target;
    u8 index;
} EffectLink;
typedef struct {
    void *first, *second;
    u8 firstIndex, secondIndex;
} EffectLinkSwap;

/* Swap linked endpoints on 0x2D or detach a matching target on removal. */
void func_150FDB0C(void *actor, s32 eventAddress, u8 command) {
    EffectLinkSwap *event = (EffectLinkSwap *)eventAddress;
    EffectLink *link = (EffectLink *)((u8 *)actor + 0x110);

    if (command == 0x2D) {
        void *first;

        if ((first = event->first) == link->target) {
            link->target = event->second;
            link->index = event->secondIndex;
        } else if (link->target == event->second) {
            link->target = first;
            link->index = event->firstIndex;
        }
    } else if (command == 0) {
        EffectLink *removal = (EffectLink *)eventAddress;
        void *removed = removal->target;

        if (link->target == removed || removal->index == link->index) {
            link->target = NULL;
        }
    }
}

Vtx *func_1513EDE4(u8 *actor, s16 view);

/* Set the two texture column coordinates on the projected quad. */
Vtx *func_150FDBA0(u8 *actor, s16 view) {
    Vtx *vertices = func_1513EDE4(actor, view);

    if (vertices != NULL) {
        vertices[0].v.tc[0] = *(f32 *)(actor + 0x124);
        vertices[1].v.tc[0] = *(f32 *)(actor + 0x128);
        vertices[2].v.tc[0] = *(f32 *)(actor + 0x128);
        vertices[3].v.tc[0] = *(f32 *)(actor + 0x124);
    }
    return vertices;
}

void func_1516972C(struct102 *);
void func_100111C8(u16);
typedef struct {
    u8 reserved[0x24];
    struct102 *objects[2];
    u8 pad2C[0x28];
    u16 handles[2];
} LinkedEffects150FDC2C;

/* Release the linked objects and sound handles before the owner is removed. */
void func_150FDC2C(u8 *owner) {
    LinkedEffects150FDC2C *links = (LinkedEffects150FDC2C *)(owner + 0x110);

    if (links->objects[0] != NULL) {
        func_1516972C(links->objects[0]);
    }
    if (links->objects[1] != NULL) {
        func_1516972C(links->objects[1]);
    }
    if (links->handles[0] != 0) {
        func_100111C8(links->handles[0]);
    }
    if (links->handles[1] != 0) {
        func_100111C8(links->handles[1]);
    }
}

s32 func_150FDCAC(s32 arg0) {
    func_150FDC2C((u8 *)arg0);
    func_1513CA6C(arg0);
}

s32 func_150FDCD8(s32 arg0) {
    func_150FDC2C((u8 *)arg0);
    func_1513CAA0(arg0);
}
