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

s32 func_150B0D20() {
    return 0;
}
