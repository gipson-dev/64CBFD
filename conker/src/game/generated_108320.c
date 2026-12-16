#include <ultra64.h>

/* Effect creation, motion and vertex updates for asm/108320.s. */

typedef struct { f32 x, y, z; } EffectPoint150DAE70;
typedef struct { f32 xyz[3]; } EffectPosition150DAE70;
typedef struct {
    u8 kind, reserved01;
    u16 mode;
    s16 duration;
    u8 reserved06[2];
    s32 value;
    u32 flags;
    u8 red, green, blue, alpha;
    u8 reserved14[8];
    EffectPosition150DAE70 position;
    EffectPoint150DAE70 direction, scale;
    u32 allocationFlags;
    u8 first, second, reserved46[0x12];
} EffectRequest150DAE70;
typedef struct {
    u8 retained00[0x110];
    EffectPoint150DAE70 velocity;
    f32 scale, scaleRate, stretchY, stretchZ, rateY, rateZ, damping;
    u8 fadeStep;
} EffectResult150DAE70;
extern f32 D_80088910[][3], D_8008891C[][3];
extern s32 D_80088928[];
extern f32 D_8008892C[], D_80088934[], D_80088938[], D_80088944[], D_80088948[], D_8008893C[];
extern s16 D_80088930[];
extern u8 D_80088940[];
extern f32 D_800A0BE0;
f32 fabsf(f32);
#pragma intrinsic (fabsf)
f32 sqrtf(f32);
void func_15143134(f32 *, f32 *, u8 *);
void *func_1513D524(void *, u8, u8, u8, u8, u8, s32, u8, s32);

/* Transform the endpoints and orient the effect along their horizontal separation. */
void func_150DAE70(u8 *actor, s32 index, u8 channel, s32 context) {
    u8 *matrix;
    EffectPosition150DAE70 start, end;
    EffectPoint150DAE70 velocity;
    EffectRequest150DAE70 request;
    EffectResult150DAE70 *effect;
    f32 length, inverse;

    if (actor && *(u8 **)(actor + 0x1D4)) {
        matrix = *(u8 **)(actor + 0x1D4) + D_80088928[index] * 64;
        func_15143134(D_80088910[index], start.xyz, matrix);
        func_15143134(D_8008891C[index], end.xyz, matrix);
        velocity.x = (end.xyz[0] - start.xyz[0]) * D_8008892C[index];
        velocity.y = (end.xyz[1] - start.xyz[1]) * D_8008892C[index];
        velocity.z = (end.xyz[2] - start.xyz[2]) * D_8008892C[index];
        length = velocity.x * velocity.x + velocity.z * velocity.z;
        if (fabsf(length) < D_800A0BE0) return;
        inverse = 1.0f / sqrtf(length);
        /* The descriptor leaves its reserved bytes untouched. */
        request.kind = 0x17;
        request.flags = 0x243A;
        request.value = 0;
        request.allocationFlags = 0x401;
        request.duration = D_80088930[index];
        request.first = 255;
        request.second = 255;
        request.red = request.green = request.blue = 200;
        request.alpha = 200;
        request.mode = 0x401;
        request.position = start;
        /* The effect stores the normalized Z component before X. */
        request.direction.x = velocity.z * inverse;
        request.direction.y = 0.0f;
        request.direction.z = velocity.x * inverse;
        request.scale.x = request.scale.y = request.scale.z = 1.0f;
        effect = func_1513D524(&request, 9, 0, 0, 7, 0, 44, channel, context);
        if (effect) {
            effect->velocity = velocity;
            effect->scale = D_80088934[index];
            effect->scaleRate = D_80088938[index];
            effect->rateY = D_80088944[index];
            effect->rateZ = D_80088948[index];
            effect->stretchY = 1.0f;
            effect->stretchZ = 1.0f;
            effect->damping = D_8008893C[index];
            effect->fadeStep = D_80088940[index];
        }
    }
}

typedef struct {
    f32 velocityX, velocityY, velocityZ;
    f32 scale, scaleRate;
    f32 stretchY, stretchZ;
    f32 stretchVelocityY, stretchVelocityZ;
    f32 damping;
    u8 fadeStep;
    u8 retained29[3];
} BouncingEffectMotion150DB114;
typedef struct {
    u8 retained00[0x2C];
    f32 sizeY, sizeZ;
    f32 x, y, z;
    u8 retained40[0x1C];
    u8 alpha;
    u8 retained5D[0xB3];
    BouncingEffectMotion150DB114 motion;
} BouncingEffectOwner150DB114;
extern f32 D_800BE9A4;

/* Integrate damped motion, bounce the two stretch factors, and fade alpha. */
s32 func_150DB114(BouncingEffectOwner150DB114 *owner) {
    f32 upper = 1.2f;
    BouncingEffectMotion150DB114 *motion = &owner->motion;
    f32 damping = motion->damping;
    f32 lower;
    s16 alpha = owner->alpha;

    motion->velocityX *= damping;
    motion->velocityY *= damping;
    motion->velocityZ *= damping;
    owner->x += motion->velocityX * D_800BE9A4;
    owner->y += motion->velocityY * D_800BE9A4;
    owner->z += motion->velocityZ * D_800BE9A4;
    motion->stretchY += motion->stretchVelocityY * D_800BE9A4;
    if (upper < motion->stretchY) {
        motion->stretchY = upper;
        motion->stretchVelocityY = -motion->stretchVelocityY;
        lower = 0.8f;
    } else {
        lower = 0.8f;
        if (motion->stretchY < lower) {
            motion->stretchY = lower;
            motion->stretchVelocityY = -motion->stretchVelocityY;
        }
    }
    motion->stretchZ += motion->stretchVelocityZ * D_800BE9A4;
    if (upper < motion->stretchZ) {
        motion->stretchZ = upper;
        motion->stretchVelocityZ = -motion->stretchVelocityZ;
    } else if (motion->stretchZ < lower) {
        motion->stretchZ = lower;
        motion->stretchVelocityZ = -motion->stretchVelocityZ;
    }
    motion->scale += motion->scaleRate * D_800BE9A4;
    owner->sizeY = motion->scale * motion->stretchY;
    owner->sizeZ = motion->scale * motion->stretchZ;
    alpha -= motion->fadeStep;
    if (alpha < 0) {
        owner->alpha = 0;
        return 0;
    }
    owner->alpha = alpha;
    return 1;
}


typedef struct {
    u8 retained00[0x2C];
    f32 halfWidth, halfHeight;
    f32 x, y, z;
    f32 axisX, retained44, axisZ;
    u8 retained4C[0x74];
    Vtx vertexTemplate[4];
    u8 *buffers[4];
} AxisQuadOwner150DB2D8;
void func_151D5D60(void *, s16, s32, Vtx **, u8 *);
void *memcpy(void *, const void *, u32);

/* Fill the current quad's four positions, retaining template UV and colour. */
Vtx *func_150DB2D8(AxisQuadOwner150DB2D8 *owner, s16 view) {
    Vtx *cursor, *first;
    f32 horizontal, depth;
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
    horizontal = owner->halfWidth * owner->axisX;
    depth = -owner->halfWidth * owner->axisZ;
    cursor[0].v.ob[0] = (s32)(owner->x + horizontal);
    cursor[0].v.ob[1] = (s32)(owner->y + owner->halfHeight);
    cursor[0].v.ob[2] = (s32)(owner->z + depth);
    cursor[0].v.flag = 0;
    cursor[1].v.ob[0] = (s32)(owner->x + horizontal);
    cursor[1].v.ob[1] = (s32)(owner->y - owner->halfHeight);
    cursor[1].v.ob[2] = (s32)(owner->z + depth);
    cursor[1].v.flag = 0;
    cursor[2].v.ob[0] = (s32)(owner->x - horizontal);
    cursor[2].v.ob[1] = (s32)(owner->y - owner->halfHeight);
    cursor[2].v.ob[2] = (s32)(owner->z - depth);
    cursor[2].v.flag = 0;
    cursor[3].v.ob[0] = (s32)(owner->x - horizontal);
    cursor[3].v.ob[1] = (s32)(owner->y + owner->halfHeight);
    cursor[3].v.ob[2] = (s32)(owner->z - depth);
    cursor[3].v.flag = 0;
    return first;
}


typedef struct EffectRequest150DB518 {
    u8 kind, reserved01;
    u16 mode;
    s16 duration;
    u8 reserved06[2];
    s32 value;
    u32 flags;
    u8 red, green, blue, alpha;
    u8 reserved14[0x2C];
    u32 allocationFlags;
    u8 first, second, reserved46[0x12];
} EffectRequest150DB518;
typedef struct EffectSources150DB518 {
    u8 reserved[0x110];
    void *first, *second, *third, *fifth, *fourth;
} EffectSources150DB518;

/* Create a parameter-driven effect and retain its five live source pointers. */
void func_150DB518(void *first, void *second, void *third, void *fourth,
                   void *fifth, s16 duration, u8 channel, s32 context) {
    EffectRequest150DB518 request;
    EffectSources150DB518 *effect;

    if (first && second && third && fourth && fifth && duration) {
        /* Reserved descriptor bytes retain their original stack contents. */
        request.kind = 0x17;
        request.flags = 0x243A;
        request.allocationFlags = 0x401;
        request.first = 255;
        request.value = 0;
        request.duration = duration;
        request.second = 255;
        request.red = request.green = request.blue = 200;
        request.alpha = 200;
        request.mode = 0x401;
        effect = func_1513D524(&request, 0, 10, 0, 8, 0, 20, channel, context);
        if (effect) {
            effect->first = first;
            effect->second = second;
            effect->third = third;
            effect->fifth = fifth;
            effect->fourth = fourth;
        }
    }
}

/* Clamp the sampled actor parameter to its unsigned byte range. */
s32 func_150DB630(u8 *actor) {
    f32 value;

    /* Preserve the retail reload of the parameter pointer on the lower path. */
    if (**(f32 * volatile *)(actor + 0x120) > 255.0f) {
        actor[0x5C] = 255;
    } else {
        value = **(f32 **)(actor + 0x120);
        if (value < 0.0f) {
            actor[0x5C] = 0;
        } else {
            actor[0x5C] = (u32)value;
        }
    }
    return 1;
}

typedef struct {
    f32 *position, *angle, *halfWidth, *halfHeight, *alpha;
} PointerQuadInputs150DB714;
typedef struct {
    u8 retained00[0xC0];
    Vtx vertexTemplate[4];
    u8 *buffers[4];
    PointerQuadInputs150DB714 inputs;
} PointerQuadOwner150DB714;
extern f32 D_800A0BF0;
f32 func_151423D8(u8);

/* Build a quad from live position, angle and extent sources. */
Vtx *func_150DB714(PointerQuadOwner150DB714 *owner, s16 view) {
    Vtx *cursor, *first;
    f32 axisSecond;
    s32 phase;
    f32 axisFirst;
    f32 depth, horizontal;
    PointerQuadInputs150DB714 *inputs;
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
    phase = (s32)(*owner->inputs.angle * D_800A0BF0);
    axisFirst = func_151423D8((u8)phase);
    axisSecond = func_151423D8((u8)((u32)phase - 64));
    inputs = &owner->inputs;
    horizontal = *inputs->halfWidth * axisFirst;
    depth = -*inputs->halfWidth * axisSecond;
    cursor[0].v.ob[0] = (s32)(inputs->position[0] + horizontal);
    cursor[0].v.ob[1] = (s32)(inputs->position[1] + *inputs->halfHeight);
    cursor[0].v.ob[2] = (s32)(inputs->position[2] + depth);
    cursor[0].v.flag = 0;
    cursor[1].v.ob[0] = (s32)(inputs->position[0] + horizontal);
    cursor[1].v.ob[1] = (s32)(inputs->position[1] - *inputs->halfHeight);
    cursor[1].v.ob[2] = (s32)(inputs->position[2] + depth);
    cursor[1].v.flag = 0;
    cursor[2].v.ob[0] = (s32)(inputs->position[0] - horizontal);
    cursor[2].v.ob[1] = (s32)(inputs->position[1] - *inputs->halfHeight);
    cursor[2].v.ob[2] = (s32)(inputs->position[2] - depth);
    cursor[2].v.flag = 0;
    cursor[3].v.ob[0] = (s32)(inputs->position[0] - horizontal);
    cursor[3].v.ob[1] = (s32)(inputs->position[1] + *inputs->halfHeight);
    cursor[3].v.ob[2] = (s32)(inputs->position[2] - depth);
    cursor[3].v.flag = 0;
    return first;
}
