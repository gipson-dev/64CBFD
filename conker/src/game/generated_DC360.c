#include <ultra64.h>
#include "structs.h"

/* Recovered C routines for the text-only slice asm/DC360.s. */
typedef struct {
    vertex position;
    s16 lifetime, field0E;
    s32 active;
    u8 reserved14, count, reserved16[6];
} ActorBurstRequest150AEEB0;

typedef struct {
    f32 field00;
    vertex velocity;
    f32 field10, field14;
    u8 field18, kind, alpha, field1B;
    u8 reserved1C[4];
} ActorBurstPayload150AEEB0;

typedef struct {
    s32 field00, field04, field08, field0C, field10, field14, field18;
    u8 field1C, field1D, reserved1E[2];
} ActorBurstRender150AEEB0;

s32 func_150ADA20(void);
f32 func_150ADA68(void);
f32 func_151423D8(u8);
u8 *func_15147DA0(void *, void *, s32, s32, s32, s32, s32, s32,
                    s32, s32, s32, void *, s32, u8, s32);

/* Try up to thirty effects around the actor; stop when the factory fails. */
void func_150AEEB0(u8 *actor, u8 flags) {
    ActorBurstRequest150AEEB0 request;
    ActorBurstPayload150AEEB0 payload;
    ActorBurstRender150AEEB0 render;
    f32 pitchSin, pitchCos, yawSin, yawCos, speed, horizontalSpeed;
    s16 yaw;
    u8 pitch;
    s32 remaining = 30;
    s32 keepGoing = 1;
    u8 *result;

    if (actor != NULL) {
        /* These packet defaults persist across factory calls. */
        render.field00 = 0;
        render.field04 = 1;
        render.field08 = 0x160600;
        render.field0C = 3;
        render.field10 = 16;
        render.field14 = 128;
        render.field18 = 32;
        render.field1C = 0;
        render.field1D = 9;
        request.active = 1;
        request.field0E = 1;
        payload.kind = 8;
        /* Snapshot the actor scale once; positions remain live in the loop. */
        payload.alpha = 255U - ((*(u32 *)(actor + 0x184) >> 5) << 6);
        payload.field18 = 40;
        payload.field1B = 255;
        do {
            yaw = func_150ADA20();
            /* The trigonometric helpers use a wrapped byte angle. */
            yaw &= 255;
            pitch = -40 - ((u32)func_150ADA20() % 21U);
            pitchSin = func_151423D8(pitch);
            pitchCos = func_151423D8((u8)(pitch - 64));
            yawSin = func_151423D8((u8)yaw);
            yawCos = func_151423D8((u8)(yaw - 64));
            speed = func_150ADA68() * 5.0f + 10.0f;
            request.position.x = *(f32 *)(actor + 0x14) + 100.0f * yawCos;
            request.position.y = func_150ADA68() * 15.0f + *(f32 *)(actor + 0x18);
            request.position.z = *(f32 *)(actor + 0x1C) + 100.0f * yawSin;
            request.count = (u32)func_150ADA20() % 7U + 3;
            request.lifetime = (u32)func_150ADA20() % 26U + 35;
            payload.field00 = func_150ADA68() * 6.0f + 2.0f;
            payload.field10 = func_150ADA68() + 1.0f;
            horizontalSpeed = speed * pitchSin;
            payload.velocity.x = horizontalSpeed * yawCos;
            payload.velocity.y = -speed * pitchCos;
            payload.velocity.z = horizontalSpeed * yawSin;
            result = func_15147DA0(&request, &payload, 0, 1, 3, 0, 0, 0,
                             0, 0, 0, &render, 0, flags, 0);
            remaining--;
            if (result == NULL) {
                keepGoing = 0;
            }
        } while (keepGoing && remaining != 0);
    }
}

s32 func_150AF1C0(u8 *arg0) {
    u8 *temp_v0 = *(u8 **) (arg0 + 0x98);
    s32 temp_v1 = *(s16 *) (arg0 + 0x1C) << 5;

    if (temp_v1 >= 0x100) {
        temp_v1 = 0xFF;
    }
    *(temp_v0 + 0x1B) = temp_v1;
    if ((temp_v1 & 0xFF) < 0) {
        return 0;
    }
    return 1;
}
