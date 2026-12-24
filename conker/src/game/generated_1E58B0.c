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
void *func_151B8668(u8 *owner, u8 priority, s32 context) {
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
    return func_15134908(&request, 0, priority, context);
}

s32 func_150ADA20(void);
f32 func_150ADA68(void);
void func_15143794(s16, s16, f32, vertex *);
s32 func_151A26EC(vertex *, vertex *, vertex *, f32, f32, f32, s16, u8, s16, s16,
                  s16, s8, u8, u8, u8, u8, s32);
extern f32 D_800AA4CC, D_800AA4D0, D_800AA4D4, D_800AA4D8;
extern f32 D_800BE9A8;

/* Scatter method 3. Bias the radial direction against the emitter displacement. */
void func_151B86F4(f32 x, f32 y, f32 z, f32 dx, f32 dy, f32 dz, u8 *emitter) {
    vertex position;
    vertex direction;
    vertex zero;
    f32 scale;
    f32 secondNoise;
    u32 second;
    u32 first;
    f32 firstNoise;
    f32 step;

    position.x = x;
    position.y = y;
    position.z = z;
    first = (u32)func_150ADA20();
    second = (u32)func_150ADA20();
    scale = func_150ADA68();
    func_15143794((s16)(first & 255U), (s16)((s32)(second % 65U) - 32),
                  (scale * D_800AA4CC) * D_800AA4D0, &direction);
    firstNoise = func_150ADA68();
    step = D_800BE9A8;
    scale = (firstNoise * 157.0f + 604.0f) * D_800AA4D4;
    zero.x = 0.0f;
    zero.y = 0.0f;
    zero.z = 0.0f;
    direction.x += (-dx * step) * scale;
    direction.y += (-dy * step) * scale;
    direction.z += (-dz * step) * scale;
    firstNoise = func_150ADA68();
    secondNoise = func_150ADA68();
    first = (u32)func_150ADA20();
    second = (u32)func_150ADA20();
    func_151A26EC(&position, &zero, &direction, 1.0f,
                  (firstNoise * 157.0f + -151.0f) * D_800AA4D8,
                  secondNoise * 55.0f + 75.0f, first % 26U + 25U, second % 101U + 100U,
                  10, 25, 0, -1, 0, 0, 0, emitter[0xC], emitter[1]);
}

typedef struct { s32 style[4]; } StyleTable1E58B0;

typedef struct {
    u32 flags, field04;
    s16 mode, lifetime;
    s32 field0C, field10;
    u8 color[9], style;
    s16 field1E, field20, field22;
    f32 scale, width, height;
    EffectPoint151B85AC position, velocity, acceleration;
    f32 field54;
    u32 renderFlags, field5C;
    s8 callbacks[6];
    u8 opacity;
    s16 limit;
    f32 range;
} Particle1E58B0;

extern StyleTable1E58B0 D_800AA4B8;
extern EffectPoint151B85AC D_800A5480;
void *func_15130280(void *, u8, void *, s32, u8, s32);

/* Place a randomly sized particle at the source position. */
void *func_151B8908(EffectSource151B85AC *source) {
    void *created;
    Particle1E58B0 p;
    StyleTable1E58B0 styles = D_800AA4B8;
    u32 flag80, flag40;

    p.style = styles.style[func_150ADA20() & 3];
    p.mode = 0x1303;
    p.flags = 0x200005;
    p.field04 = 0;
    p.lifetime = 300;
    p.field0C = 0;
    p.field10 = 0;
    p.color[0] = 255;
    p.color[1] = 255;
    p.color[2] = 255;
    p.color[3] = 255;
    p.color[4] = 255;
    p.color[5] = 255;
    p.color[6] = 255;
    p.color[7] = 255;
    p.color[8] = 255;
    p.width = p.height = func_150ADA68() * 500.0f + 900.0f;
    p.position = source->position;
    p.velocity = D_800A5480;
    p.acceleration = D_800A5480;
    p.field1E = 1;
    p.field20 = 255;
    p.field22 = 1;
    p.field54 = 0.0f;
    p.scale = 1.0f;
    flag40 = (func_150ADA20() & 1) ? 0x40 : 0;
    flag80 = (func_150ADA20() & 1) ? 0x80 : 0;
    p.renderFlags = flag80 | flag40 | 0x4000 | 0x8000 | 0x40000 | 0x800000;
    p.callbacks[0] = 6;
    p.callbacks[1] = 5;
    p.callbacks[2] = -1;
    p.callbacks[3] = -1;
    p.callbacks[4] = -1;
    p.callbacks[5] = 0;
    p.field5C = 0;
    p.opacity = 255;
    created = func_15130280(&p, 1, NULL, 0, source->channel, source->context);
    return created;
}
