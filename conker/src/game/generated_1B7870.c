#include <ultra64.h>

typedef struct {
    u8 retained00[0x48];
    f32 xPosition;
    f32 yPosition;
    f32 zPosition;
    u8 retained54[0xAC];
    f32 xRotation;
    f32 yRotation;
    f32 zRotation;
    f32 uniformScale;
} UniformMatrixState1518A914;

void func_150A8050(f32 matrix[4][4], f32, f32, f32);

/* Effect creation, motion and display for asm/1B7870.s. */

typedef struct { f32 x, y, z; } EffectPoint1518A3C0;
typedef struct {
    u8 kind, enabled, field02, field03;
    s16 duration;
    u8 variant, reserved07;
    u32 field08, field0C, field10, field14, field18, field1C, field20;
    u8 field24, field25, reserved26[2];
    u8 colors[8];
    u32 field30;
    u8 field34, field35, reserved36[2];
    EffectPoint1518A3C0 position;
} EffectDescriptor1518A3C0;
typedef struct {
    EffectPoint1518A3C0 rotation;
    f32 scale;
    EffectPoint1518A3C0 velocity, acceleration;
    f32 value28, value2C;
} EffectDynamics1518A3C0;
typedef struct { s16 bytes; u8 reserved[2]; s32 kind; } EffectTag1518A3C0;
extern s32 D_8008D5B0[2], D_8008D5B8[2];
s32 func_150ADA20(void);
s32 func_151580B0(s32, s32, s32, int, s32, int, s32);
void *memcpy(void *, const void *, unsigned int);

/* Build the randomized effect descriptor, then attach its tag and dynamics. */
void *func_1518A3C0(EffectPoint1518A3C0 *position,
                   EffectPoint1518A3C0 *rotation, f32 scale,
                   EffectPoint1518A3C0 *velocity,
                   EffectPoint1518A3C0 *acceleration, f32 value28, f32 value2C,
                   u8 kind, s16 duration, u8 alternateVariant,
                   s32 extraBytes, u8 mode, s32 parameter) {
    u8 *record;
    EffectDescriptor1518A3C0 descriptor;
    EffectDynamics1518A3C0 dynamics;
    EffectTag1518A3C0 tag;

    dynamics.rotation = *rotation;
    dynamics.velocity = *velocity;
    dynamics.acceleration = *acceleration;
    dynamics.scale = scale;
    descriptor.field02 = 1;
    descriptor.field03 = 1;
    dynamics.value28 = value28;
    dynamics.value2C = value2C;
    descriptor.kind = kind;
    descriptor.duration = duration;
    if (alternateVariant != 0) {
        descriptor.variant = D_8008D5B8[(u32)func_150ADA20() & 1U];
    } else {
        descriptor.variant = D_8008D5B0[(u32)func_150ADA20() & 1U];
    }
    descriptor.colors[0] = 255;
    descriptor.field0C = 0x220205;
    descriptor.field10 = 0x40600;
    descriptor.field25 = 7;
    descriptor.field14 = 1;
    descriptor.field18 = 0x4A;
    descriptor.field1C = 0x80;
    descriptor.field20 = 0x20;
    descriptor.field08 = 0;
    descriptor.field24 = 0;
    descriptor.enabled = 1;
    descriptor.colors[1] = 255;
    descriptor.colors[2] = 255;
    descriptor.colors[3] = 255;
    descriptor.colors[4] = 255;
    descriptor.colors[5] = 255;
    descriptor.colors[6] = 255;
    descriptor.colors[7] = 255;
    descriptor.field30 = 0;
    descriptor.field34 = 0;
    descriptor.field35 = 2;
    descriptor.position = *position;
    tag.bytes = 12;
    tag.kind = 21;
    record = (u8 *)func_151580B0((s32)&descriptor, 3, 255, 1,
        (s32)((u32)extraBytes + 0x38U), mode, parameter);
    if (record == NULL) return NULL;
    memcpy(record + 0xF8, &tag, 8);
    memcpy(record + 0x100, &dynamics, 48);
    return record;
}

extern f32 D_800BE9A4, D_800BE9A8;
extern s32 D_800BE9E4;
s32 func_15158AFC(u8 *);

/* Apply vertical acceleration and per-tick drag, then integrate position and rotation. */
s32 func_1518A5F4(u8 *record) {
    EffectDynamics1518A3C0 *motion;
    EffectPoint1518A3C0 previous;

    motion = (EffectDynamics1518A3C0 *)(record + 0x100);
    func_15158AFC(record);

    {
        s32 ticks;

        previous = motion->velocity;
        motion->velocity.y += motion->value28 * D_800BE9A4;
        /* Drag compounds once per elapsed tick. */
        for (ticks = D_800BE9E4; ticks != 0; ticks--) {
            motion->velocity.x *= motion->value2C;
            motion->velocity.y *= motion->value2C;
            motion->velocity.z *= motion->value2C;
        }
    }

    {
        EffectPoint1518A3C0 change;

        /* Integrate position from the midpoint velocity. */
        change.x = (motion->velocity.x - previous.x) * D_800BE9A8;
        change.y = (motion->velocity.y - previous.y) * D_800BE9A8;
        change.z = (motion->velocity.z - previous.z) * D_800BE9A8;
        *(f32 *)(record + 0x48) += (previous.x + 0.5f * change.x * D_800BE9A4) * D_800BE9A4;
        *(f32 *)(record + 0x4C) += (previous.y + 0.5f * change.y * D_800BE9A4) * D_800BE9A4;
        *(f32 *)(record + 0x50) += (previous.z + 0.5f * change.z * D_800BE9A4) * D_800BE9A4;
    }

    motion->rotation.x += motion->acceleration.x * D_800BE9A4;
    motion->rotation.y += motion->acceleration.y * D_800BE9A4;
    motion->rotation.z += motion->acceleration.z * D_800BE9A4;
    return 1;
}

/* Build and submit the state's translated, uniformly scaled matrix. */
s32 func_1518A914(Mtx *output, UniformMatrixState1518A914 *state) {
    f32 *rotation;
    f32 matrix[4][4];

    rotation = &state->xRotation;
    func_150A8050(matrix, rotation[0], rotation[1], rotation[2]);
    matrix[3][0] = state->xPosition;
    matrix[3][1] = state->yPosition;
    matrix[3][2] = state->zPosition;
    matrix[0][0] *= rotation[3];
    matrix[0][1] *= rotation[3];
    matrix[0][2] *= rotation[3];
    matrix[1][0] *= rotation[3];
    matrix[1][1] *= rotation[3];
    matrix[1][2] *= rotation[3];
    matrix[2][0] *= rotation[3];
    matrix[2][1] *= rotation[3];
    matrix[2][2] *= rotation[3];
    guMtxF2L(matrix, output);
    return 1;
}
