#include <ultra64.h>
#include "structs.h"
extern f32 D_800A07A4;
extern u8 *D_80088870;

/* Recovered effect routines for asm/FA360.s. */

typedef vertex EffectPosition;
typedef struct { f32 first, second; } EffectPair;
typedef struct { f32 v[3]; } EffectDirection;
typedef struct {
    EffectPosition position;
    EffectDirection direction;
    f32 field18, scale;
    u8 colors[4];
    s32 lifetime;
    EffectPair size;
    f32 field30;
    u8 privateTail34[4];
} ColorEffectPacket;
typedef struct {
    u8 kind, reserved01;
    u16 mode;
    s16 duration;
    u8 reserved06[2];
    s32 value;
    u32 flags;
    u8 red, green, blue, alpha;
    EffectPair size;
    EffectPosition position, rotation, velocity;
    u32 allocationFlags;
    u8 first, second, variant, setup;
    u8 reserved48[0x10];
} ColorEffectRequest;
typedef struct {
    EffectDirection direction;
    f32 verticalAcceleration, damping;
    EffectPosition spin;
    u8 reserved20[4];
    EffectPosition rotation;
    f32 phase, phaseRate, angleRange, minimumYVelocity;
} ColorEffectMotion;
extern f32 D_800A0710, D_800A0714, D_800A0718, D_800A071C;
extern f32 D_800A0720, D_800A0724, D_800A0728, D_800A072C;
extern f32 D_800A0730, D_800A0734, D_800A0738, D_800A073C;
extern f32 D_800A0740, D_800A0744, D_800A0748;
f32 func_150ADA68(void);
void *func_1513D524(void *, u8, u8, u8, u8, u8, s32, u8, s32);
void *memcpy(void *, const void *, u32);

/* Seed the color effect and copy the motion block only if allocation succeeds. */
void *func_150CCEB0(ColorEffectPacket *packet, u8 channel, u8 context) {
    u8 *effect;
    ColorEffectRequest request;
    ColorEffectMotion motion;

    /* Preserve the untouched descriptor bytes and motion gap at +0x20. */
    request.kind = 0x57;
    request.mode = 0x2D03;
    request.duration = packet->lifetime;
    request.value = 0;
    request.flags = 0;
    request.red = packet->colors[0];
    request.green = packet->colors[1];
    request.blue = packet->colors[2];
    request.alpha = 255;
    request.size = packet->size;
    request.position = packet->position;
    request.rotation.x = func_150ADA68() * 360.0f;
    request.rotation.y = func_150ADA68() * 360.0f;
    request.rotation.z = func_150ADA68() * 360.0f;
    request.velocity.x = 0.0f;
    request.velocity.y = 0.0f;
    request.velocity.z = 0.0f;
    request.allocationFlags = 0xC03E1;
    request.first = packet->colors[3];
    request.second = 255;
    request.variant = 0;
    request.setup = 6;
    motion.direction = packet->direction;
    motion.minimumYVelocity = packet->field30;
    motion.damping = packet->field18;
    motion.verticalAcceleration = packet->scale;
    motion.spin.x = (func_150ADA68() * D_800A0710 + D_800A0714) * D_800A0718;
    motion.spin.y = (func_150ADA68() * D_800A071C + D_800A0720) * D_800A0724;
    motion.spin.z = (func_150ADA68() * D_800A0728 + D_800A072C) * D_800A0730;
    motion.rotation.x = 0.0f;
    motion.rotation.y = (func_150ADA68() * 206.0f + 58.0f) * D_800A0734;
    motion.rotation.z = func_150ADA68() * 360.0f;
    motion.phase = 0.0f;
    motion.phaseRate = func_150ADA68() * D_800A0738 * D_800A073C;
    motion.angleRange = (func_150ADA68() * D_800A0740 + D_800A0744) * D_800A0748;
    effect = func_1513D524(&request, 0x13, 0x1E, 0, 0x11, 0, sizeof(motion), channel, context);
    if (effect != NULL) {
        memcpy(effect + 0x110, &motion, sizeof(motion));
    }
    return effect;
}

typedef struct {
    u8 retained00[0x34];
    EffectPosition position, rotation, velocity;
    u8 retained58[0xB8];
    ColorEffectMotion motion;
} ColorEffectOwner150CD17C;
extern f32 D_800BE9A4, D_800A074C, D_800A0750;
extern s32 D_800BE9E4;
f32 sinf(f32);
void func_151436B4(f32, f32, f32, EffectPosition *);

/* Apply horizontal damping each frame and vertical damping only while rising. */
s32 func_150CD17C(u8 *record) {
    ColorEffectOwner150CD17C *effect = (ColorEffectOwner150CD17C *)record;
    ColorEffectMotion *motion = &effect->motion;
    s32 frames;
    f32 period;
    f32 wave;

    effect->position.x += motion->direction.v[0] * D_800BE9A4;
    effect->position.y += motion->direction.v[1] * D_800BE9A4 +
                          0.5f * motion->verticalAcceleration * D_800BE9A4 * D_800BE9A4;
    effect->position.z += motion->direction.v[2] * D_800BE9A4;
    motion->direction.v[1] += motion->verticalAcceleration * D_800BE9A4;
    for (frames = D_800BE9E4; frames != 0; frames--) {
        motion->direction.v[0] *= motion->damping;
        motion->direction.v[2] *= motion->damping;
    }
    if (motion->direction.v[1] > 0.0f) {
        for (frames = D_800BE9E4; frames != 0; frames--) {
            motion->direction.v[1] *= motion->damping;
        }
    }
    if (motion->direction.v[1] < motion->minimumYVelocity) {
        motion->direction.v[1] = motion->minimumYVelocity;
    }
    if (motion->direction.v[1] < 0.0f) {
        /* Once falling, vary the velocity angle and wrap the phase in both directions. */
        wave = sinf(motion->phase);
        func_151436B4(motion->rotation.z, motion->angleRange * wave + D_800A074C,
                      motion->rotation.x, &effect->velocity);
        period = D_800A0750;
        motion->rotation.x += motion->rotation.y * D_800BE9A4;
        motion->phase += motion->phaseRate * D_800BE9A4;
        while (motion->phase > period) {
            motion->phase -= period;
        }
        while (motion->phase < 0.0f) {
            motion->phase += period;
        }
    }
    effect->rotation.x += motion->spin.x;
    effect->rotation.y += motion->spin.y;
    effect->rotation.z += motion->spin.z;
    return 1;
}

typedef struct {
    u8 retained00[0x2C];
    f32 halfWidth, halfHeight;
    f32 x, y, z;
    f32 rotationX, rotationY, rotationZ;
    f32 velocityX, velocityY, velocityZ;
    u8 retained58[0x68];
    Vtx vertexTemplate[4];
    u8 *buffers[4];
    u8 retained110[4];
    f32 field114;
    u8 retained118[0x38];
} TransformedQuadOwner150CD59C;
void func_151D5D60(void *, s16, s32, Vtx **, u8 *);
void func_150A8050(f32 [4][4], f32, f32, f32);
void func_150A7960(f32 [4][4], f32, f32, f32, f32 *, f32 *, f32 *);

/* Build four transformed positions while retaining template UV and colour. */
Vtx *func_150CD59C(void *inputOwner, s16 view) {
    TransformedQuadOwner150CD59C *owner = (TransformedQuadOwner150CD59C *)inputOwner;
    Vtx *cursor, *first;
    f32 matrix[4][4];
    f32 corners[4][3];
    u8 i;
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
    {
        f32 zero;

        zero = 0.0f;
        corners[0][0] = owner->halfWidth;
        corners[0][1] = owner->halfHeight;
        corners[0][2] = zero;
        corners[1][0] = -owner->halfWidth;
        corners[1][1] = owner->halfHeight;
        corners[1][2] = zero;
        corners[2][0] = -owner->halfWidth;
        corners[2][1] = -owner->halfHeight;
        corners[2][2] = zero;
        corners[3][0] = owner->halfWidth;
        corners[3][1] = -owner->halfHeight;
        corners[3][2] = zero;
        func_150A8050(matrix, owner->rotationX, owner->rotationY, owner->rotationZ);
        matrix[3][0] = owner->x;
        matrix[3][1] = owner->y;
        matrix[3][2] = owner->z;
        if (owner->field114 < zero) {
            matrix[3][0] += owner->velocityX;
            matrix[3][1] += owner->velocityY;
            matrix[3][2] += owner->velocityZ;
        }
        for (i = 0; i < 4; i++) {
            /* Transform each corner in place before narrowing it to vertex coordinates. */
            f32 *const point = &corners[i][0];
            func_150A7960(matrix, point[0], point[1], zero,
                         &point[0], &point[1], &point[2]);
            cursor->v.ob[0] = (s32)point[0];
            cursor->v.ob[1] = (s32)point[1];
            cursor->v.ob[2] = (s32)point[2];
            cursor->v.flag = 0;
            cursor++;
        }
    }
    return first;
}

extern f32 D_800A0754, D_800A0758, D_800A075C;
typedef struct {
    s32 baseCount, countRange;
    EffectPosition position;
    s16 firstBase, firstRange, secondBase, secondRange;
    f32 radiusBase, radiusRange, field24;
    f32 scaleBase, scaleRange;
    s8 colorSelector;
    u8 padding31;
    s16 lifetimeBase, lifetimeRange;
    u8 padding36[2];
    f32 field38, field3C, field40, field44, field48;
} ColorEffectInput;
typedef struct { f32 angle[5]; } EffectAngles;
typedef struct { u8 pad[0x380]; f32 heading; u8 tail[0x61C]; } EffectView;
extern EffectView *D_800DBFF0;
extern s32 D_80082FA4;
extern EffectAngles D_80088874;
f32 fabsf(f32);
#pragma intrinsic (fabsf)
s32 func_150ADA20(void);
void func_1514373C(f32, f32, f32 *, f32 *);
void func_15152874(ColorEffectInput *, u8, s32);

/* Sample one of five angle ranges and submit effects near the view heading. */
void func_150CD7F8(u8 *record) {
    f32 *state;
    ColorEffectInput effect;
    EffectAngles angles;
    f32 offset;
    u8 index;
    f32 angle, heading, draw;

    state = (f32 *)(record + 0x28);
    state[0] += D_800A0754 * D_800BE9A4 * state[1];
    if (state[0] > 1.0f) {
        effect.secondBase = -23;
        effect.secondRange = 6;
        effect.colorSelector = 0;
        effect.field24 = D_800A0758;
        effect.field48 = D_800A075C;
        do {
            angles = D_80088874;
            index = func_150ADA20() % 5U;
            angle = angles.angle[index] + func_150ADA68() * 0.5999999642372131f;
            heading = D_800DBFF0[D_80082FA4].heading - 180.0f;
            while (heading > 360.0f) heading -= 360.0f;
            while (heading < 0.0f) heading += 360.0f;
            heading *= 0.01745329238474369f;
            offset = angle - heading;
            if (fabsf(offset) < 0.39269912242889404f) {
                draw = func_150ADA68();
                effect.position.y = 1613.58349609375f * draw + 2411.008544921875f + 500.0f;
                func_1514373C(angle, draw * 2026.6800000000003 + 8400.0, &effect.position.x, &effect.position.z);
                effect.baseCount = 15;
                effect.countRange = 20;
                effect.firstBase = (s32)((angle + 3.1415927410125732f - 0.1510000079870224f) * 40.7436637878418f);
                effect.firstRange = 12;
                effect.lifetimeBase = 550;
                effect.lifetimeRange = 0;
                effect.field38 = effect.field3C = 15.0f;
                effect.field40 = effect.field44 = 25.30000114440918f;
                effect.radiusBase = 78.5999984741211f;
                effect.radiusRange = 25.200000762939453f;
                effect.scaleBase = -1.1080000400543213f;
                effect.scaleRange = 0.20100000500679016f;
                func_15152874(&effect, record[12], record[1]);
            }
            state[0] -= 1.0f;
        } while (state[0] > 1.0f);
    }
}

void func_150CDB6C(s32 intensity) {
    u8 *state;

    /* Ignore out-of-range requests and leave the current intensity unchanged. */
    if (intensity >= 0 && intensity < 0x100 && D_80088870 != NULL) {
        state = D_80088870;
        state += 0x28;
        *(f32 *)(state + 4) = intensity * D_800A07A4;
    }
}
