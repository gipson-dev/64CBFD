#include <ultra64.h>

/* Non-matching placeholders for the text-only asm slice asm/DDB60.s. */

void func_150B0C58(u8 *arg0, u8 arg1, s32 arg2);
void *func_15149130(s16 arg0, s8 arg1, s8 arg2, s8 arg3, u8 arg4,
                    u8 arg5, s32 arg6, u8 arg7, s32 arg8);

typedef struct {
    u8 *owner;
    u8 owner_id;
    u8 pad5[3];
    f32 value;
} OwnerPayload;

s32 func_150B06B0() {
    return 0;
}

f32 func_150ADA68(void);
extern f32 D_8009F870;

/* Sample an oriented edge position and its heading around an owner. */
void func_150B0A60(u8 *owner, u8 *context, f32 *forward, f32 *side,
                   f32 *position, s16 *heading) {
    f32 edge;
    f32 fraction;
    f32 offset;

    *heading = (s32)(*(f32 *)(owner + 0x40) * D_8009F870 - 128.0f);
    edge = func_150ADA68() * 248.0f;
    fraction = func_150ADA68() + -0.5f;
    if (edge < 122.0f) {
        offset = -31.5f;
        position[0] = forward[0] * offset + (side[0] * fraction) * 122.0f;
        position[1] = 0.0f;
        position[2] = forward[1] * offset + (side[1] * fraction) * 122.0f;
    } else {
        edge -= 122.0f;
        offset = 61.0f;
        if (edge < 63.0f) {
            offset = -offset;
            *heading += 64;
        } else {
            *heading -= 64;
        }
        position[0] = (forward[0] * 63.0f) * fraction + side[0] * offset;
        position[1] = 0.0f;
        position[2] = (forward[1] * 63.0f) * fraction + side[1] * offset;
    }
    position[0] += *(f32 *)(owner + 0x14);
    position[1] += *(f32 *)(context + 0x118);
    position[2] += *(f32 *)(owner + 0x1C);
}

void func_150B0C34(s32 arg0) {
    func_150B0C58((u8 *)arg0, 0xFF, 1);
}

void func_150B0C58(u8 *arg0, u8 arg1, s32 arg2) {
    OwnerPayload payload;
    u8 *object;

    payload.owner = arg0;
    payload.owner_id = arg0[0x3B];
    payload.value = 0.0f;

    object = func_15149130(0x12C, -1, 0x58, -1, 0, 0x43,
                           sizeof(payload), arg1, arg2);
    if (object != NULL) {
        memcpy(object + 0x28, &payload, sizeof(payload));
    }
}

void func_150B0CE0(u8 *arg0, s32 arg1, u8 arg2) {
    func_15169850(arg1, arg2, (s32) (arg0 + 0x28), (s32) (arg0 + 0x2C), (s32) arg0);
}

typedef struct { u8 bytes[0x32C]; } EdgePlayer;
extern EdgePlayer D_800CC2D0[];
extern f32 D_8009F860[], D_8009F868[], D_800BE9A4, D_800A5480[];
s32 func_150ADA20(void);
s32 func_1515C0F8(void *, f32 **);
void func_1514373C(f32, f32, f32 *, f32 *);
void func_15143794(s16, s16, f32, f32 *);
void *func_151D9014(void *, f32 *, u8, f32, s16, u8, f32, u8,
                  f32, f32, u8, s32, u8, u8, u8, s32);

/* Emit along the owner's oriented edges above the speed threshold. */
void func_150B0D20(u8 *record) {
    OwnerPayload *state;
    u8 *owner;
    s32 active;
    s16 index;
    f32 bound;
    f32 speed;
    f32 forward[2];
    f32 side[2];
    f32 *motion;
    f32 position[3];
    f32 velocity[3];
    s16 heading;
    s32 angleOrAlpha, life;
    f32 draw, size;
    u8 *context;

    state = (OwnerPayload *)(record + 0x28);
    owner = state->owner;
    if (*(s32 *)owner == 0 || state->owner_id != owner[0x3B]) {
        *(s16 *)(record + 0xE) = -1;
        return;
    }
    index = owner[0x124];
    context = D_800CC2D0[index].bytes;
    active = 0;
    if ((*(u8 **)(context + 0x31C))[0x4F] == 2) {
        bound = *(f32 *)(context + 0x44) * 1.35f;
        speed = *(f32 *)(owner + 0x3C);
        if (speed < bound) {
            speed = bound;
        }
        if (speed > 26.0f) active = 1;
    }
    if (active) {
        draw = func_150ADA68();
        state->value += (D_8009F860[active] + draw * D_8009F868[active]) * D_800BE9A4;
        /* Retail reloads the accumulator before the first emission. */
        if (((OwnerPayload *)(record + 0x28))->value > 1.0f) {
            if (!func_1515C0F8(owner, &motion)) motion = D_800A5480;
            func_1514373C(*(f32 *)(owner + 0x40) * 0.01745329238f, 1.0f, &forward[0], &forward[1]);
            side[0] = forward[1];
            side[1] = -forward[0];
            do {
                func_150B0A60(owner, context, forward, side, position, &heading);
                angleOrAlpha = func_150ADA20();
                draw = func_150ADA68();
                func_15143794(heading, angleOrAlpha % 26U - 41, draw * 3.77f + 4.06f, velocity);
                velocity[0] -= motion[0] * 0.9250000715f;
                velocity[2] -= motion[2] * 0.9250000715f;
                draw = func_150ADA68();
                life = func_150ADA20();
                angleOrAlpha = func_150ADA20();
                size = func_150ADA68();
                bound = func_150ADA68();
                func_151D9014(position, velocity, 5, draw * 0.178f + -0.4420000315f,
                              life % 21U + 20, angleOrAlpha % 101U + 155, size * 50.0f + 80.0f,
                              bound < 0.04400000349f, 1.4f, 1.4f, 1, 0, 1, 0, record[12], record[1]);
                state->value -= 1.0f;
            } while (state->value > 1.0f);
        }
    }
}
