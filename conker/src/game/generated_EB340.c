#include <ultra64.h>
extern f32 D_800A0068;
extern s32 D_800BE9E4;
extern f32 D_800BE9A4;
extern u8 D_800CC2D0[];
extern void *func_15149130(s16 arg0, s8 arg1, s8 arg2, s8 arg3, u8 arg4,
                          u8 arg5, s32 arg6, u8 arg7, s32 arg8);

typedef struct {
    void *owner;
    s16 state;
} GeneratedEB340Owner;

/* Non-matching placeholders for the text-only asm slice asm/EB340.s. */

void func_150BDE90(void *arg0, u8 arg1, s32 arg2) {
    GeneratedEB340Owner owner;
    void *object;

    owner.owner = arg0;
    owner.state = 0;

    object = func_15149130(0x12C, -1, 0x4F, -1, 0, 0x3C, 8, arg1, arg2);
    if (object != NULL) {
        memcpy((u8 *)object + 0x28, &owner, sizeof(owner));
    }
}

f32 func_150ADA68(void);
s32 func_150ADA20(void);
void *func_1515548C(u8 *, s32, s32 *, s32, s32, u8, s32);
extern f32 D_800A0000;
extern f32 D_800A0004;

typedef struct {
    f32 x, y, extentX, extentY;
    u8 resource, retained11;
    u16 lifetime, flags14, value16, value18;
    u8 value1A, bytes1B[9];
    u32 value24, bits28, bits2C;
    s32 value30, value34, value38, value3C;
    u8 value40, value41, retained42[2], owner44, retained45[3];
    f32 scale48, scale4C, value50, value54;
} TimedEffectConfig88;

typedef struct {
    void *owner;
    u8 retained04[8];
    u8 value0C, value0D, retained0E[2];
    f32 rate;
    u8 retained14[68];
} TimedEffectPayload88;

/* Emit the configured effect when the owner's signed timer expires. */
void func_150BDF0C(u8 *record) {
    TimedEffectConfig88 config;
    TimedEffectPayload88 payload;
    GeneratedEB340Owner *context;
    void *created;

    *(u16 *)(record + 0x2C) = (u16)((u32)(s32)*(s16 *)(record + 0x2C) - (u32)D_800BE9E4);
    if (*(s16 *)(record + 0x2C) < 0) {
        config.x = func_150ADA68() * 270.0f + -135.0f;
        config.y = -120.0f;
        config.extentX = func_150ADA68() * 10.0f + 3.0f;
        config.extentY = func_150ADA68() * 17.0f + 9.0f;
        config.resource = 0xAB;
        config.lifetime = 1000;
        config.flags14 = 0x31;
        config.value16 = 1;
        config.value18 = 255;
        config.value1A = 7;
        config.bytes1B[0] = 255;
        config.bytes1B[1] = 255;
        config.bytes1B[2] = 255;
        config.bytes1B[3] = (u32)func_150ADA20() % 156 + 100;
        config.bytes1B[4] = 255;
        config.bytes1B[5] = 255;
        config.bytes1B[6] = 255;
        config.bytes1B[7] = 255;
        config.bytes1B[8] = 255;
        config.value24 = 0;
        config.bits28 = 0x200004;
        config.bits2C = 0x1F0601;
        config.value30 = 3;
        config.value34 = 34;
        config.value38 = 128;
        config.value3C = 32;
        config.value40 = 0;
        config.value41 = 7;
        context = (GeneratedEB340Owner *)(record + 0x28);
        config.owner44 = ((u8 *)context->owner)[0x23D];
        config.scale48 = 1.0f;
        config.scale4C = 1.0f;
        config.value50 = 0.0f;
        config.value54 = 0.0f;
        payload.owner = context->owner;
        payload.value0D = 0;
        payload.value0C = 0;
        payload.rate = func_150ADA68() * D_800A0000 + D_800A0004;
        created = func_1515548C((u8 *)&config, 10, NULL, 0, sizeof(payload), record[0xC], 0);
        if (created != NULL) {
            memcpy((u8 *)created + 0x70, &payload, sizeof(payload));
        }
        context->state = (s16)((u32)func_150ADA20() % 151 + 25);
    }
}

void func_150BE150(u8 *arg0, u8 **arg1, u8 arg2) {
    if (arg2 == 0x21) {
        if (*(u8 **) (arg0 + 0x28) == *arg1) {
            func_1516972C(arg0);
        }
    } else if (arg2 == 0) {
        u8 *payload = *arg1;

        if (*(u8 **) (arg0 + 0x28) == *(u8 **) (payload + 0x318)) {
            func_1516972C(arg0);
        }
    }
}

s32 func_150BE1C4(u8 *arg0) {
    *(f32 *) (arg0 + 0x14) = *(f32 *) (arg0 + 0x80) * D_800BE9A4 + *(f32 *) (arg0 + 0x14);
    if (120.0f < *(f32 *) (arg0 + 0x14)) {
        return 0;
    }
    return 1;
}

void func_1511650C(u8 *, s32, s32, f32);
void func_100111C8(u16);

/* Advance the actor's angle and complete its state after the full turn. */
void func_150BE210(u8 *actor) {
    if ((actor[0x73] & 3) != 3) {
        func_1511650C(actor, 1, 0x62C, 500.0f);
        if (actor[0x4F] & 4) {
            *(f32 *)(actor + 0x84) += *(f32 *)(actor + 0x64);
        } else if (*(f32 *)(actor + 0x84) > 270.0f) {
            *(f32 *)(actor + 0x84) = 270.0f;
        }
        if (*(f32 *)(actor + 0x84) > 360.0f) {
            actor[0x73] &= ~3;
            actor[0x73] |= 3;
            *(f32 *)(actor + 0x64) = 0.0f;
            func_100111C8(*(u16 *)(actor + 0x74));
            *(u16 *)(actor + 0x74) = 0;
        }
    }
}

/* Advance actor position interpolation and fixed-point progress. */
void func_150BE2E8(s16 *p) {
    f32 x0 = p[0x7c/2], y0 = p[0x7e/2], z0 = p[0x80/2];
    f32 x1 = p[0x82/2], y1 = p[0x84/2], z1 = p[0x86/2];
    f32 step = p[0x3c/2] * (1.0f / 16384.0f);
    f32 t = p[0x3e/2] * (1.0f / 16384.0f);
    step = step - step * D_800A0068;
    t = t + step * D_800BE9E4;
    p[0x10/2] = (s32)((x1-x0)*t+x0);
    p[0x12/2] = (s32)((y1-y0)*t+y0);
    p[0x14/2] = (s32)((z1-z0)*t+z0);
    if (1.0f < t) t = 1.0f;
    p[0x3c/2] = (s32)(step * 16384.0f);
    p[0x3e/2] = (s32)(t * 16384.0f);
}


u8 *func_150BE438(u8 *arg0, s32 arg1) {
    u8 *entry = D_800CC2D0 + arg1 * 0x32C;
    s16 *dst = (s16 *) arg0;

    dst[0] = 0x68;
    dst[1] = *(s32 *) (entry + 0x2E8);
    dst[2] = 0xE;
    dst[3] = *(s32 *) (entry + 0x2E4);
    return arg0 + 8;
}

s32 func_150BE494() {
    return 0;
}
