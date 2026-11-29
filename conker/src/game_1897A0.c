#include <ultra64.h>

#include "functions.h"
#include "variables.h"

/* Forward declarations for this owner. */
typedef struct RingMotionOwner RingMotionOwner;
s32 func_1515C388(u8 *);
s32 func_1515C534(u8 *);
s32 func_1515C6F4();
s32 func_1515D130();
/* End owner forward declarations. */

u8 *func_15147A80(void *, s32, s32, s32, s32, s32, s32, s32, void *, u8, s32);

typedef struct {
    s32 x;
    s32 y;
    s32 z;
} Func1515CF9CPosition;

typedef struct {
    void *source;
    f32 value;
    u8 selector;
    u8 reserved[3];
} SelectorCallbackPayload;

void *func_1515C2F0(u8 *arg0, u8 *arg1, void *arg2, s32 arg3, u8 arg4, s32 arg5) {
    u8 *temp_v0;

    *(s32 *)(arg0 + 0x10) = 0xA;
    temp_v0 = func_15147A80(arg0, (u32)arg1 + 0x40, 0x10, 8, 8, 8, 0, 0, (void *)arg3, arg4, arg5);
    if (temp_v0 == NULL) {
        return NULL;
    }
    memcpy(*(void **)(temp_v0 + 0x98), arg2, 0x3C);
    return temp_v0;
}

/* Ring-point motion and callback payload recovered from the original layout. */
typedef struct { f32 x, y, z; } RingMotionXYZ;
typedef struct { RingMotionXYZ position; f32 velocityY; } RingMotionPoint;
typedef struct {
    f32 decayValue;
    f32 velocityX, initialVelocityY, velocityZ, accelerationY;
    u8 flags;
    u8 reserved15[5];
    u8 lifetimeLimit;
    u8 reserved1B[0x11];
    s16 limitBefore, lifetimeScale, decayBefore;
    u8 decayStopped, reserved33;
    f32 decayFactor;
    s8 callback, decayCallback;
    u8 reserved3A[2];
} RingMotionParameters;
struct RingMotionOwner {
    u8 reserved0[0x1C];
    s16 lifetime;
    u8 reserved1E[7];
    u8 capacity;
    u8 reserved26[6];
    s8 count, tail, head;
    u8 reserved2F[0x25];
    RingMotionXYZ currentPosition;
    u8 reserved60[0x34];
    RingMotionPoint *points;
    RingMotionParameters *parameters;
};
extern s32 (*D_8008B080[])(u8 *, s8 *);
extern s32 (*D_8008B084[])(u8 *, s8 *);

#define RING_MOTION_OWNER(actor) ((RingMotionOwner *)(actor))

/* Advance each live ring point, then run its optional callback and publish
 * the current tail position. Keep signed cursors and fresh post-callback reads.
 */
s32 func_1515C388(u8 *actor) {
    RingMotionParameters *parameters;
    RingMotionPoint *point;
    RingMotionPoint *points;
    RingMotionXYZ previousPosition;
    s32 index;
    u8 rejected;

    parameters = RING_MOTION_OWNER(actor)->parameters;
    rejected = 0;
    points = RING_MOTION_OWNER(actor)->points;
    if (RING_MOTION_OWNER(actor)->count != 0) {
        /* Retain the original pre-integration tail-position snapshot. */
        previousPosition = points[RING_MOTION_OWNER(actor)->tail].position;
        index = RING_MOTION_OWNER(actor)->tail;
        while (index != RING_MOTION_OWNER(actor)->head) {
            point = &points[index];
            point->position.x += parameters->velocityX * D_800BE9A4;
            point->position.y += point->velocityY * D_800BE9A4 +
                parameters->accelerationY * D_800BE9A4 * D_800BE9A4 * 0.5f;
            point->position.z += parameters->velocityZ * D_800BE9A4;
            point->velocityY += parameters->accelerationY * D_800BE9A4;
            if (++index == RING_MOTION_OWNER(actor)->capacity) {
                index = 0;
            }
        }
    }
    if (parameters->callback != -1) {
        rejected = D_8008B080[parameters->callback](actor, (s8 *)parameters) == 0;
    }
    if (RING_MOTION_OWNER(actor)->count > 0) {
        RING_MOTION_OWNER(actor)->currentPosition = points[RING_MOTION_OWNER(actor)->tail].position;
    } else {
        RING_MOTION_OWNER(actor)->currentPosition.x = 0.0f;
        RING_MOTION_OWNER(actor)->currentPosition.y = 0.0f;
        RING_MOTION_OWNER(actor)->currentPosition.z = 0.0f;
    }
    if (rejected) {
        return 0;
    }
    return 1;
}
#undef RING_MOTION_OWNER

#define RING_DECAY_OWNER(actor) ((RingMotionOwner *)(actor))

/* Run the payload callback, then apply lifetime limiting and stepwise decay. */
s32 func_1515C534(u8 *actor) {
    RingMotionParameters *parameters;
    s32 limit;
    u32 steps;
    u8 rejected;

    parameters = RING_DECAY_OWNER(actor)->parameters;
    rejected = 0;
    if (parameters->decayCallback != -1) {
        rejected = D_8008B084[parameters->decayCallback](actor, (s8 *)parameters) == 0;
    }
    if (!rejected) {
        if (parameters->flags & 4) {
            if (RING_DECAY_OWNER(actor)->lifetime < parameters->limitBefore) {
                limit = RING_DECAY_OWNER(actor)->lifetime * parameters->lifetimeScale;
                if (limit < parameters->lifetimeLimit) {
                    parameters->lifetimeLimit = limit;
                }
            }
        }
        if ((parameters->flags & 8) &&
            RING_DECAY_OWNER(actor)->lifetime < parameters->decayBefore &&
            parameters->decayStopped == 0) {
            for (steps = D_800BE9E4; steps != 0; --steps) {
                parameters->decayValue *= parameters->decayFactor;
            }
        }
    }
    if (rejected) {
        return 0;
    }
    return 1;
}
#undef RING_DECAY_OWNER
/* Non-matching C placeholders for asm/nonmatchings/game_1897A0/func_1515C6F4.s. */
s32 func_1515C6F4() {
    return 0;
}
s32 func_1515CF9C(u8 *arg0, s8 *arg1) {
    u8 *base;

    if ((s8)arg0[0x2C] < (arg0[0x25] - 1)) {
        base = *(u8 **)(arg0 + 0x94);
        arg0[0x2C] = (s8)arg0[0x2C] + 1;
        *(Func1515CF9CPosition *)(base + ((s8)arg0[0x2E] * 0x10)) =
            *(Func1515CF9CPosition *)(arg0 + 0x10);
        *(f32 *)(base + ((s8)arg0[0x2E] * 0x10) + 0xC) = *(f32 *)(arg1 + 8);
        arg0[0x2E] = (s8)arg0[0x2E] + 1;
        if (arg0[0x25] == (s8)arg0[0x2E]) {
            arg0[0x2E] = 0;
        }
    } else {
        arg1[0x39] = -1;
    }
    return 1;
}

/* Ring callback: the shared payload pointer is intentionally unused. */
s32 func_1515D030(u8 *arg0, s8 *unusedPayload) {
    s8 count = arg0[0x2C];
    s32 result = 1;

    if (count >= 3) {
        arg0[0x2C] = count - 1;
        arg0[0x2E] = (s8)arg0[0x2E] - 1;
        if ((s8)arg0[0x2E] < 0) {
            arg0[0x2E] = arg0[0x25] - 1;
        }
    } else {
        result = 0;
    }
    return result;
}

/* Create a selector-0/1 callback record with its source and zero parameter. */
void *func_1515D088(void *source) {
    u8 *created;
    SelectorCallbackPayload data;
    s32 selector;

    data.selector = *(s32 *)((u8 *)source + 0x18);
    selector = (u8)data.selector;
    if (selector < 0 || selector >= 2) {
        return NULL;
    }
    data.source = source;
    data.value = 0.0f;
    created = (u8 *)func_151491F4(0x12C, -1, 0x11, 0, 0xD, 0xC, 0xFF, 1);
    if (created != NULL) {
        memcpy(created + 0x28, &data, sizeof(data));
    }
    return created;
}

// fat struct
/* Non-matching C placeholders for asm/nonmatchings/game_1897A0/func_1515D130.s. */
s32 func_1515D130() {
    return 0;
}
