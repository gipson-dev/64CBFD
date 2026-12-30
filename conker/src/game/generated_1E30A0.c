#include <ultra64.h>
extern f32 D_800AA434, D_800AA438, D_800AA43C, D_800AA440, D_800BE9A4;
f32 sinf(f32);
s32 func_15133894(u8 *);
u16 func_10010F88(s32, u16, s16, u8, s32, s16, s16, s16, s16, s16);


void func_100111C8(u16 arg0);

/* Non-matching placeholders for the text-only asm slice asm/1E30A0.s. */

extern f32 D_800AA430;
extern s8 D_8008FDA8;
extern u32 D_1500310C[];
void func_15002FB4(s32);
void *func_15132A4C(void *, s32, s32, s32, u8, s32);
typedef struct { f32 x, y, z; } PulseModelVector3;
typedef struct {
    f32 field00, field04, field08, field0C;
    PulseModelVector3 rotation, scale, position, velocity, angularVelocity;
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
} PulseModelDescriptor124;
typedef struct { f32 phase, baseScale; } PulseModelPayload8;

/* Create the pulsing model, preserving the retail code-checksum check. */
void *func_151B5BF0(const PulseModelVector3 *position,
                    const PulseModelVector3 *velocity, f32 baseScale,
                    const PulseModelVector3 *rotation,
                    const PulseModelVector3 *angularVelocity, f32 field4C,
                    s16 duration, u8 field60, u32 reservedArg8, f32 field04,
                    u8 shift, u8 flag1, u8 slot, s32 context) {
    void *created;
    PulseModelDescriptor124 descriptor;
    PulseModelPayload8 payload;
    s32 step;
    u32 checksum = 0;
    u32 *cursor;
    u32 *begin;
    u32 *end;

    payload.baseScale = baseScale;
    payload.phase = 0.0f;
    descriptor.field00 = D_800AA430 * baseScale;
    descriptor.field04 = field04;
    descriptor.field0C = baseScale;
    descriptor.field08 = baseScale;
    descriptor.rotation = *rotation;
    descriptor.scale.x = 1.0f;
    descriptor.scale.y = 1.0f;
    descriptor.scale.z = 1.0f;
    descriptor.position = *position;
    descriptor.field4C = field4C;
    descriptor.flags = 0xB908;
    if (duration == -1) {
        descriptor.duration = 300;
        step = 256 >> shift;
    } else {
        descriptor.flags = 0xB988;
        step = 256 >> shift;
        descriptor.duration = duration + step;
    }
    if (velocity != NULL) {
        descriptor.velocity = *velocity;
        descriptor.flags |= 0x20;
    } else {
        descriptor.velocity.x = 0.0f;
        descriptor.velocity.y = 0.0f;
        descriptor.velocity.z = 0.0f;
    }
    /* The retail checksum scans [func_15002FB4, D_1500310C). */
    begin = (u32 *)func_15002FB4;
    end = D_1500310C;
    for (cursor = begin; cursor < end; cursor++) {
        checksum += *cursor;
        checksum <<= 1;
    }
    if (checksum != 0x80D2D760) {
        D_8008FDA8 = -1;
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
    descriptor.resource = 2;
    descriptor.field58 = 0;
    descriptor.spatialLeaf = NULL;
    descriptor.field60 = field60;
    descriptor.field61 = 5;
    descriptor.field62 = 0;
    descriptor.field63 = 6;
    descriptor.field64 = 0;
    descriptor.field65 = 0;
    descriptor.field66 = 2;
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

/* Advance the sound phase, apply its scale pulse and forward the update status. */
s32 func_151B5E94(u8 *owner) {
    f32 *state = (f32 *)(owner + 0x170);
    f32 result;
    f32 wave;

    *(f32 *)(owner + 0x170) += D_800AA434 * D_800BE9A4;
    if (*(f32 *)(owner + 0x170) > D_800AA438) {
        *(f32 *)(owner + 0x170) = 0.0f;
        func_10010F88(0x502, 24000, 0, 0, -1,
                      (s32)*(f32 *)(owner + 0x38),
                      (s32)*(f32 *)(owner + 0x3C),
                      (s32)*(f32 *)(owner + 0x40), 100, 500);
    }
    if (state[0] < D_800AA43C) {
        wave = sinf(state[0]);
        result = (wave * (D_800AA440 * state[1])) + state[1];
        *(f32 *)(owner + 0x18) = *(f32 *)(owner + 0x1C) = result;
        /* Keep both scale stores before the branch to the movement update. */
        goto scaleStored;
scaleStored:
        ;
    } else {
        result = state[1];
        *(f32 *)(owner + 0x18) = *(f32 *)(owner + 0x1C) = result;
    }
    return func_15133894(owner);
}

void func_151B5FCC(u8 *arg0) {
    s32 temp_v0 = *(s32 *) (arg0 + 0x88);

    if (temp_v0 != 0) {
        func_100111C8(temp_v0);
        *(s32 *) (arg0 + 0x88) = 0;
    }
}
