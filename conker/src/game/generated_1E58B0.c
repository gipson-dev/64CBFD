#include <ultra64.h>
#include "structs.h"
#include <string.h>

extern Vtx *func_1513FA70(struct210 *actor, s16 view);

/* Linked effect requests and actor rendering. */

typedef struct { f32 x, y, z; } EffectPoint151B85AC;

typedef struct {
    u8 pad00, context, pad02[10], channel, pad0D[0x2B];
    EffectPoint151B85AC position;
    EffectPoint151B85AC rate;
} EffectSource151B85AC;

typedef struct {
    u8 pad00[0x34];
    EffectPoint151B85AC position;
    f32 offset[3], rate[3];
    u32 flags;
    u8 pad5C[0xB4];
    EffectSource151B85AC *source;
} LinkedEffect151B85AC;

typedef struct {
    u8 kind, mode;
    s16 type, lifetime;
    s32 user, phase;
    u8 color[4];
    f32 width, height;
    EffectPoint151B85AC position, offset, rate;
    u32 flags;
    u8 shade[4];
    s32 extra;
    u8 alpha;
    s32 displacement;
    s16 state, blend;
} LinkedRequest151B8400;

extern u8 D_800AA490[];
void *func_1513D2F0(void *, s32, u8, u8, u8, u8, u8, s32, s32, s32, u8, s32);

/* Start both positions at the source and keep its pointer for func_151B85AC. */
LinkedEffect151B85AC *func_151B8400(EffectSource151B85AC *source) {
    LinkedEffect151B85AC *effect;
    EffectSource151B85AC *payload;
    LinkedRequest151B8400 request;
    EffectPoint151B85AC position;

    payload = source;
    request.kind = 255;
    request.mode = 0;
    request.type = 0x5901;
    request.lifetime = 50;
    request.user = 0;
    request.phase = 0;
    request.color[0] = 255;
    request.color[1] = 230;
    request.color[2] = 182;
    request.color[3] = 255;
    request.width = 9.0f;
    request.height = 1.0f;
    position = source->position;
    request.offset = position;
    request.position = position;
    request.rate.x = source->rate.x * 0.25f;
    request.rate.y = source->rate.y * 0.25f;
    request.rate.z = source->rate.z * 0.25f;
    request.flags = 0x0CCC0000;
    request.shade[0] = 200;
    request.shade[1] = 255;
    request.shade[2] = 0;
    request.shade[3] = 6;
    request.extra = 0;
    request.alpha = 255;
    request.displacement = 0;
    request.state = 50;
    request.blend = 5;
    effect = func_1513D2F0(&request, (s32)D_800AA490, 27, 0, 0, 25, 0, 0, 0, 4,
                           source->channel, source->context);
    if (effect != NULL) {
        memcpy(&effect->source, &payload, sizeof(payload));
    }
    return effect;
}

extern f32 D_800BE9A4;

/* Follow the linked source and advance all three components independently. */
s32 func_151B85AC(u8 *record) {
    LinkedEffect151B85AC *effect = (LinkedEffect151B85AC *)record;

    if (effect->source != NULL) {
        effect->position = effect->source->position;
        effect->offset[0] += effect->rate[0] * D_800BE9A4;
        effect->offset[1] += effect->rate[1] * D_800BE9A4;
        effect->offset[2] += effect->rate[2] * D_800BE9A4;
    } else {
        effect->flags |= 1;
    }
    return 1;
}

/* Forward the alternate strip and preserve the first vertex for the caller. */
Vtx *func_151B863C(struct210 *actor, s16 view) {
    return func_1513FA70(actor, view);
}

extern f32 D_800AA4C8, D_800DCA24;
void *func_15134908(void *, s32, u8, s32);

/* Link the request to the three live coordinates. */
void func_151B8668(u8 *owner, u8 priority, s32 context) {
    u32 pad; /* Keep the request at sp + 0x18. */
    struct {
        f32 *x, *y, *z;
        f32 radius, scale;
        s16 lifetime;
        u8 field16, field17, field18;
    } request;

    request.x = (f32 *)(owner + 0x38);
    request.y = (f32 *)(owner + 0x3C);
    request.z = (f32 *)(owner + 0x40);
    request.radius = 10.0f;
    request.scale = D_800AA4C8 * D_800DCA24;
    request.lifetime = 300;
    request.field16 = 0;
    request.field17 = 3;
    request.field18 = 0;
    func_15134908(&request, 0, priority, context);
}

#pragma GLOBAL_ASM("asm/nonmatchings/generated_1E58B0/func_151B86F4.s")

#pragma GLOBAL_ASM("asm/nonmatchings/generated_1E58B0/func_151B8908.s")
