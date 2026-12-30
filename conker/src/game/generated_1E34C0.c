#include <ultra64.h>

extern f32 D_800AA458, D_800AA45C, D_800BE9A4;
f32 sinf(f32);
s32 func_15133894(u8 *);


/* Non-matching placeholders for the text-only asm slice asm/1E34C0.s. */


extern f32 D_800AA450;
void *func_15132A4C(void *, s32, s32, s32, u8, s32);
typedef struct { f32 x, y, z; } PhaseModelVector3;
typedef struct {
    f32 field00, field04, field08, field0C;
    PhaseModelVector3 rotation, scale, position, velocity, angularVelocity;
    f32 field4C;
    u32 flags;
    s16 duration;
    u16 resource;
    u8 field58, retained59[3];
    void *spatialLeaf;
    u8 field60, field61, field62, field63, field64, field65, field66, field67, field68;
    u8 retained69, field6A, retained6B;
    u32 field6C;
    u8 field70, retained71;
    s16 field72, field74;
    u8 retained76[6];
} PhaseModelDescriptor124;
typedef struct { f32 phase, baseScale; } PhaseModelPayload8;

/* Create the model and retain the phase/base scale used by its update. */
void *func_151B6010(const PhaseModelVector3 *position,
                    const PhaseModelVector3 *velocity, f32 baseScale,
                    const PhaseModelVector3 *rotation,
                    const PhaseModelVector3 *angularVelocity, f32 field4C,
                    s16 duration, u8 field60, u32 reservedArg8, f32 field04,
                    u8 shift, u8 flag1, u8 slot, s32 context) {
    void *created;
    PhaseModelDescriptor124 descriptor;
    PhaseModelPayload8 payload;
    s32 step;

    payload.baseScale = baseScale;
    payload.phase = 0.0f;
    descriptor.field00 = D_800AA450 * baseScale;
    descriptor.field04 = field04;
    descriptor.field0C = baseScale;
    descriptor.field08 = baseScale;
    descriptor.rotation = *rotation;
    descriptor.scale.x = 1.0f;
    descriptor.scale.y = 1.0f;
    descriptor.scale.z = 1.0f;
    descriptor.position = *position;
    descriptor.field4C = field4C;
    descriptor.flags = 0x3900;
    if (duration == -1) {
        descriptor.duration = 300;
        step = 256 >> shift;
    } else {
        step = 256 >> shift;
        descriptor.duration = duration + step;
        descriptor.flags = 0x3980;
    }
    if (velocity != NULL) {
        descriptor.velocity = *velocity;
        descriptor.flags |= 0x20;
    } else {
        descriptor.velocity.x = 0.0f;
        descriptor.velocity.y = 0.0f;
        descriptor.velocity.z = 0.0f;
    }
    if (angularVelocity != NULL) {
        descriptor.angularVelocity = *angularVelocity;
        descriptor.flags |= 0x40;
    } else {
        descriptor.angularVelocity.x = 0.0f;
        descriptor.angularVelocity.y = 0.0f;
        descriptor.angularVelocity.z = 0.0f;
    }
    if (flag1 != 0) {
        descriptor.flags |= 1;
    }
    descriptor.resource = 3;
    descriptor.field58 = 0;
    descriptor.spatialLeaf = NULL;
    descriptor.field60 = field60;
    descriptor.field61 = 6;
    descriptor.field62 = 0;
    descriptor.field63 = 6;
    descriptor.field64 = 0;
    descriptor.field65 = 0;
    descriptor.field66 = 0;
    descriptor.field67 = 0;
    descriptor.field68 = 2;
    descriptor.field6A = 0;
    descriptor.field6C = 0;
    descriptor.field70 = 0;
    descriptor.field72 = step;
    descriptor.field74 = 255 / step;
    created = func_15132A4C(&descriptor, 3, 255, sizeof(payload), slot, context);
    if (created != NULL) {
        memcpy((u8 *)created + 0x170, &payload, sizeof(payload));
    }
    return created;
}

/* Advance the owner's phase and apply its sine-modulated scale. */
s32 func_151B6254(u8 *owner) {
    f32 *state = (f32 *)(owner + 0x170);
    f32 period = 6.2831855f;
    f32 result;

    *(f32 *)(owner + 0x170) += D_800AA458 * D_800BE9A4;
    while (*state > period) {
        *state -= period;
    }
    result = sinf(*state);
    result = (result * (D_800AA45C * state[1])) + state[1];
    *(f32 *)(owner + 0x18) = *(f32 *)(owner + 0x1C) = result;
    /* Keep both scale stores before the call and its empty delay slot. */
    goto update;
update:
    return func_15133894(owner);
}
