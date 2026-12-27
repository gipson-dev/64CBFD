#include <ultra64.h>
#include "structs.h"

/* Surface sprites and linked effects for asm/12FDD0.s. */

typedef struct {
    u32 flags;
    s16 lifetime;
    u8 kind, mode;
    u32 zero08, zero0C;
    u8 intensity, alpha, r, g, b, opacity, zero16, layer;
    u32 texture, reserved1C;
    u8 mask, reserved21;
    s16 size, field24;
} SurfaceSprite;

extern s32 D_800BE9F0;
extern f32 D_800A2340;
u32 func_1510F8CC(u32);
s32 func_150ADA20(void);
struct210 *func_1513C650(s32, u8, u8, s32, f32, f32, f32, f32, f32, u8, u8, s32, s32, s32, u8, s32);

/* Select the surface sprite and suppress excluded materials in levels 38 and 54. */
void *func_15102920(f32 scale, u8 intensity, void *surface, struct17 *point, s16 lifetime,
                    u8 enable, u8 alternate, u32 tag, u8 channel, s32 request) {
    u32 material;
    SurfaceSprite sprite;
    s32 mode, mask;
    void *result;
#if !defined(__sgi) || defined(__GNUC__)
    u32 rotation, low, high;
#endif

    sprite.size = 10;
    sprite.field24 = 25;
    material = func_1510F8CC(tag);
    sprite.kind = 92;
    switch (D_800BE9F0) {
    case 54:
        if (material == 9) {
            return NULL;
        }
        sprite.kind = 133;
        scale *= D_800A2340;
        break;
    case 38:
        if (material == 2) {
            return NULL;
        }
        break;
    }
    sprite.mode = 0;
    sprite.flags = (lifetime == -1 ? 0 : 1) | 0x8000 | 0x1000 | 0x400 | 0x200 | 0x100 | 0x20000;
    sprite.lifetime = lifetime == -1 ? 300 : lifetime;
    sprite.zero08 = 0;
    sprite.zero0C = 0;
    sprite.intensity = D_800BE9F0 == 54 ? intensity >> 1 : intensity;
    sprite.alpha = 255;
    sprite.r = sprite.g = sprite.b = 0;
    sprite.opacity = 255;
    sprite.texture = (alternate ? 2 : 1) + 0x3B0000;
    sprite.zero16 = 0;
    sprite.layer = 7;
    if (enable) {
        mode = 3;
        mask = 255;
    } else {
        mode = 0;
        mask = 0;
    }
    /* IDO evaluates these draws from left to right. Make that order
     * explicit on hosts with a different argument evaluation order. */
#if !defined(__sgi) || defined(__GNUC__)
    rotation = func_150ADA20();
    low = func_150ADA20();
    high = func_150ADA20();
#endif
    result = func_1513C650((s32)&sprite, 0, 0, (s32)surface, point->unk0, point->unk4, point->unk8,
                           scale, scale,
#if defined(__sgi) && !defined(__GNUC__)
                           func_150ADA20() & 255,
                           (func_150ADA20() & 1) + ((func_150ADA20() & 1) << 1),
#else
                           rotation & 255, (low & 1) + ((high & 1) << 1),
#endif
                           mode, mask, 0, channel, request);
    return result;
}

void *memcpy(void *, const void *, u32);

extern struct17 D_800A5480;
extern u8 D_800A4AA0[];
void *func_1513D2F0(void *, s32, u8, u8, u8, u8, u8, s32, s32, s32, u8, s32);
void func_15103254(s16, u8, f32, vertex *, u8, u8, s32);

typedef struct {
    struct127 *actor;
    u8 identity;
    s32 matrixOffset;
    s16 descriptorId;
    s32 descriptorIndex;
    u8 flags;
    struct17 output[2];
} ActorLink12FDD0;

typedef struct { f32 x, y; } Scale12FDD0;
typedef struct {
    u8 type, mode;
    s16 code, lifetime;
    u32 zero08, zero0C;
    u8 rgba[4];
    Scale12FDD0 scale;
    struct17 first, second, velocity;
    u32 flags;
    u8 alpha, value45, value46, value47;
    u32 reserved48;
    u8 value4C, reserved4D[11];
} LinkRequest12FDD0;

/* Attach the transform state when allocation succeeds. A valid actor also gets the point particle. */
void *func_15102B38(struct127 *actor, u8 joint, struct17 *first, struct17 *second,
                    f32 *scale, s16 duration, u8 alpha, f32 size, vertex *point,
                    u8 value, s32 extraBytes, s16 descriptorId, u8 channel, s32 context) {
    u8 *result;
    LinkRequest12FDD0 request;
    ActorLink12FDD0 link;

    if (actor == NULL) {
        return NULL;
    }
    link.flags = 0;
    link.output[0] = D_800A5480;
    link.output[1] = D_800A5480;
    link.descriptorId = descriptorId;
    link.descriptorIndex = joint;
    link.actor = actor;
    link.identity = actor->unique_id;
    link.matrixOffset = joint << 6;

    request.type = 0x5F;
    request.mode = 5;
    request.code = 0x2203;
    request.lifetime = duration;
    request.zero08 = 0;
    request.zero0C = 0;
    request.rgba[0] = 255;
    request.rgba[1] = 255;
    request.rgba[2] = 255;
    request.rgba[3] = 255;
    request.scale = *(Scale12FDD0 *)scale;
    request.first = *first;
    request.second = *second;
    request.velocity.unk0 = 0.0f;
    request.velocity.unk4 = 0.0f;
    request.velocity.unk8 = 0.0f;
    request.flags = 0x40CC0009;
    request.alpha = alpha;
    request.value45 = 255;
    request.value46 = 0;
    request.value47 = 7;
    request.value4C = value;
    result = func_1513D2F0(&request, (s32)D_800A4AA0, 41, 0, 0, 22,
                           ((func_150ADA20() & 1) ? 2 : 0) + 1, 0, 0,
                           extraBytes + sizeof(link), channel, context);
    if (result != NULL) {
        memcpy(result + 0x110, &link, sizeof(link));
    }
    func_15103254(duration, alpha, size, point, value, channel, context);
    return result;
}

void func_15102D50(u8 *arg0, s32 arg1, u8 arg2) {
    func_15169850(arg1, arg2, (s32) (arg0 + 0x110), (s32) (arg0 + 0x114), (s32) arg0);
}

typedef struct { u8 pad00[0x34]; struct17 input[2]; u8 pad4C[0xC4]; struct127 *actor; u8 identity; u8 pad115[3]; s32 matrixOffset; s16 descriptorId; u8 pad11E[2]; s32 descriptorIndex; u8 flags; u8 pad125[3]; struct17 output[2]; } LinkOwner15102D90;
struct126 *func_1503195C(struct127 *, s32, s32);
s32 func_1514654C(struct127 *, u8 *, s32, struct17 **, struct17 **, s32);
void func_15145EA4(struct17 **, struct17 **, u8 *, s32);
/* Validate the linked actor and transform two input vectors into the owner. */
s32 func_15102D90(LinkOwner15102D90 *owner) {
    struct127 *actor = owner->actor;
    struct17 *input[2], *output[2];
    struct126 *descriptor;
    owner->flags &= ~1;
    if (owner->identity != actor->unique_id || actor->interaction_state == 0) return 0;
    if (actor->unk1D4 == 0 || (actor->unk74 & 0xF) == 0xF) return 1;
    input[0] = &owner->input[0]; input[1] = &owner->input[1];
    output[0] = &owner->output[0]; output[1] = &owner->output[1];
    if (owner->descriptorId != -1) {
        descriptor = func_1503195C(actor, owner->descriptorId, 0);
        if (descriptor == 0) return 0;
        if (!func_1514654C(actor, (u8 *)descriptor, owner->descriptorIndex, input, output, 2)) return 0;
    } else {
        func_15145EA4(input, output, (u8 *)actor->unk1D4 + owner->matrixOffset, 2);
    }
    owner->flags |= 1;
    return 1;
}

typedef struct {
    u8 pad00[0x14];
    u8 flags;
    u8 pad15[3];
    struct17 start, end;
} RibbonState15102EB8;

typedef struct {
    u8 pad00[0x2C];
    f32 halfWidth, fraction;
    u8 pad34[0x8C];
    Vtx vertexTemplate[4];
    u8 *buffers[4];
    RibbonState15102EB8 state;
} RibbonOwner15102EB8;

void func_151D5D60(void *, s16, s32, Vtx **, u8 *);
f32 *func_15144B34(s32);
void func_15145548(struct17 *, struct17 *, struct17 *, struct17 *, f32 *);
f32 sqrtf(f32);

/* Face the visible fraction of the segment toward the selected camera. */
Vtx *func_15102EB8(RibbonOwner15102EB8 *owner, s16 view) {
    f32 scale;
    struct17 tip, delta;
    RibbonState15102EB8 *state;
    struct17 closest, eyeDelta, side;
    Vtx *cursor, *first;
    f32 t, squared;
    u8 fresh;
    struct17 *eye = (struct17 *)func_15144B34(view);

    state = &owner->state;
    if (!(state->flags & 1)) return NULL;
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

    tip.unk0 = state->start.unk0 + (state->end.unk0 - state->start.unk0) * owner->fraction;
    tip.unk4 = state->start.unk4 + (state->end.unk4 - state->start.unk4) * owner->fraction;
    tip.unk8 = state->start.unk8 + (state->end.unk8 - state->start.unk8) * owner->fraction;
    delta.unk0 = tip.unk0 - state->start.unk0;
    delta.unk4 = tip.unk4 - state->start.unk4;
    delta.unk8 = tip.unk8 - state->start.unk8;
    func_15145548(&state->start, &delta, eye, &closest, &t);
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
        scale = owner->halfWidth / sqrtf(squared);
        side.unk0 *= scale;
        side.unk4 *= scale;
        side.unk8 *= scale;
    }
    cursor->v.ob[0] = state->start.unk0 + side.unk0;
    cursor->v.ob[1] = state->start.unk4 + side.unk4;
    cursor->v.ob[2] = state->start.unk8 + side.unk8;
    cursor->v.flag = 0;
    cursor++;
    cursor->v.ob[0] = tip.unk0 + side.unk0;
    cursor->v.ob[1] = tip.unk4 + side.unk4;
    cursor->v.ob[2] = tip.unk8 + side.unk8;
    cursor->v.flag = 0;
    cursor++;
    cursor->v.ob[0] = tip.unk0 - side.unk0;
    cursor->v.ob[1] = tip.unk4 - side.unk4;
    cursor->v.ob[2] = tip.unk8 - side.unk8;
    cursor->v.flag = 0;
    cursor++;
    cursor->v.ob[0] = state->start.unk0 - side.unk0;
    cursor->v.ob[1] = state->start.unk4 - side.unk4;
    cursor->v.ob[2] = state->start.unk8 - side.unk8;
    cursor->v.flag = 0;
    return first;
}

extern s32 D_80088BD0[];
s32 func_150ADA20(void);
void *func_15130374(void *, u8, s32, u8, s32);

typedef struct {
    u32 flags00, flags04;
    s16 code08, lifetime;
    u32 zero0C, zero10;
    u8 rgba14[4], rgba18[4];
    u8 value1C, spriteIndex;
    s16 value1E, value20, value22;
    f32 scale, extentX, extentY;
    vertex position, velocity, acceleration;
    f32 parameter;
    u32 flags58, reserved5C;
    u8 value60, value61;
    s8 value62, value63, value64, value65;
    u8 value66, reserved67;
    s16 reserved68;
    u8 reserved6A[2];
    f32 reserved6C;
    u32 reserved70;
} ParticleDescriptor12FDD0;

/* Select a sprite and two independent flag bits for a stationary particle. */
void func_15103254(s16 duration, u8 alpha, f32 size, vertex *position,
                   u8 value66, u8 channel, s32 context) {
    ParticleDescriptor12FDD0 particle;
    s32 secondFlag, firstFlag;

    particle.spriteIndex = D_80088BD0[func_150ADA20() & 3];
    particle.code08 = 0x2203;
    particle.flags00 = 0x200005;
    particle.flags04 = 0x20000;
    particle.lifetime = duration + 1;
    particle.zero0C = 0;
    particle.zero10 = 0;
    particle.rgba14[0] = 255;
    particle.rgba14[1] = 255;
    particle.rgba14[2] = 255;
    particle.rgba14[3] = 255;
    particle.rgba18[0] = 255;
    particle.rgba18[1] = 255;
    particle.rgba18[2] = 255;
    particle.rgba18[3] = alpha;
    particle.value1C = 255;
    particle.extentX = particle.extentY = size;
    particle.position = *position;
    particle.velocity.x = 0.0f;
    particle.velocity.y = 0.0f;
    particle.velocity.z = 0.0f;
    particle.acceleration.x = 0.0f;
    particle.acceleration.y = 0.0f;
    particle.acceleration.z = 0.0f;
    particle.value1E = 3;
    particle.value20 = 85;
    particle.value22 = 1;
    particle.parameter = 0.0f;
    particle.scale = 1.0f;
    firstFlag = (func_150ADA20() & 1) ? 0x40 : 0;
    secondFlag = (func_150ADA20() & 1) ? 0x80 : 0;
    /* Separate the fixed render bits to retain the retail IDO schedule. */
    particle.flags58 = secondFlag | 1 | firstFlag | 0x200 | 0x4000 | 0x8000 | 0x40000 | 0x800000;
    particle.value60 = 6;
    particle.value61 = 8;
    particle.value62 = -1;
    particle.value63 = -1;
    particle.value64 = -1;
    particle.value65 = 0;
    particle.value66 = value66;
    func_15130374(&particle, 1, 0, channel, context);
}
