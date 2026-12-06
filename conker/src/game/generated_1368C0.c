#include <ultra64.h>
#include "structs.h"
struct260 *func_15149130(s16, s8, s8, s8, u8, u8, struct37 *, u8, s32);
void *memcpy(void *, const void *, u32);
typedef struct {
    u8 *owner;
    f32 zero;
    f32 value;
    s8 first, second;
} OwnerValuePayload1368C0;


/* Non-matching placeholders for the text-only asm slice asm/1368C0.s. */

typedef struct {
    u8 *owner;
    u8 ownerId;
    f32 phase;
    f32 rate;
    s8 updateCallback;
    s8 emitCallback;
} OwnerEmissionState1368C0;
/* Create a value payload with the owner's captured identity and signed settings. */
void *func_15109410(u8 *owner, s16 lifetime, s8 first, s8 second, f32 value,
                   u32 extraBytes, u8 selector, s32 category) {
    u8 *created;
    OwnerEmissionState1368C0 payload;
    s16 duration;
    u8 flags;

    if (owner == NULL) {
        return NULL;
    }
    flags = 0;
    if (lifetime < 0) {
        duration = 300;
    } else {
        flags = 1;
        duration = lifetime;
    }
    payload.phase = 0.0f;
    payload.rate = value;
    payload.updateCallback = first;
    payload.emitCallback = second;
    payload.owner = owner;
    payload.ownerId = owner[0x3B];
    created = (u8 *)func_15149130(duration, -1, 0x1A, -1, flags, 0x1A,
                                 (struct37 *)(extraBytes + sizeof(payload)), selector, category);
    if (created != NULL) {
        memcpy(created + 0x28, &payload, sizeof(payload));
    }
    return created;
}


extern f32 D_800A24B0[][3];
extern f32 D_800A2504[];
extern f32 D_800A251C;
extern f32 D_800A2520[][3];
extern f32 D_800BE9A4;
extern void (*D_80088C60[])(u8 *);
extern void (*D_80088C64[])(u8 *, f32 *, f32 *, f32 *, f32 *, f32 *);
f32 func_150ADA68(void);
void func_15143134(f32 *, f32 *, u8 *);
s32 func_15145128(struct17 *, struct17 *, f32 *, f32 *);

/* Emit weighted samples along the owner's transformed segment chain. */
void func_151094FC(u8 *effect) {
    f32 remaining;
    u8 *owner;
    f32 position[3];
    f32 start[3];
    f32 end[3];
    f32 reference[3];
    union { struct17 vector; f32 xyz[3]; } direction;
    f32 local[3];
    OwnerEmissionState1368C0 *state;
    s32 segment;
    f32 sample;
    f32 (*point)[3];
    u8 *matrix;

    state = (OwnerEmissionState1368C0 *)(effect + 0x28);
    owner = state->owner;
    if (*(s32 *)owner == 0 || state->ownerId != owner[0x3B]) {
        *(s16 *)(effect + 0x0E) = -1;
        return;
    }
    state->phase += state->rate * D_800A251C * D_800BE9A4;
    if (state->emitCallback != -1 && *(u8 **)(owner + 0x1D4) != NULL) {
        while (state->phase > 1.0f) {
            remaining = func_150ADA68() * D_800A251C;
            segment = 0;
            while (D_800A2504[segment] < remaining) {
                remaining -= D_800A2504[segment];
                segment++;
            }
            sample = func_150ADA68();
            point = &D_800A24B0[segment];
            local[0] = point[0][0] + (point[1][0] - point[0][0]) * sample;
            local[1] = point[0][1] + (point[1][1] - point[0][1]) * sample;
            local[2] = point[0][2] + (point[1][2] - point[0][2]) * sample;
            matrix = *(u8 **)(owner + 0x1D4) + 0x240;
            func_15143134(local, position, matrix);
            func_15143134(point[0], start, matrix);
            func_15143134(point[1], end, matrix);
            func_15143134(D_800A2520[segment], reference, matrix);
            sample = func_150ADA68();
            direction.xyz[0] = (reference[0] - end[0]) * sample + end[0] - start[0];
            direction.xyz[1] = (reference[1] - end[1]) * sample + end[1] - start[1];
            direction.xyz[2] = (reference[2] - end[2]) * sample + end[2] - start[2];
            func_15145128(&direction.vector, &direction.vector, NULL, NULL);
            D_80088C64[state->emitCallback](effect, position, start, end, reference, direction.xyz);
            state->phase -= 1.0f;
        }
    } else {
        while (state->phase > 1.0f) {
            state->phase -= 1.0f;
        }
    }
    if (state->updateCallback != -1) {
        D_80088C60[state->updateCallback](effect);
    }
}


s32 func_15109848() {
    return 0;
}

s32 func_15109C20() {
    return 0;
}

/* Create an owner payload with the requested value and signed settings. */
void *func_15109ED4(u8 *owner, s16 lifetime, s8 first, s8 second, f32 value,
                   u32 extraBytes, u8 selector, s32 category) {
    u8 *created;
    OwnerValuePayload1368C0 payload;
    s16 duration;
    u8 flags;

    if (owner == NULL) {
        return NULL;
    }
    flags = 0;
    if (lifetime < 0) {
        duration = 300;
    } else {
        flags = 1;
        duration = lifetime;
    }
    payload.zero = 0.0f;
    payload.value = value;
    payload.first = first;
    payload.second = second;
    payload.owner = owner;
    created = (u8 *)func_15149130(duration, -1, 0x1B, -1, flags, 0x1B,
                                 (struct37 *)(extraBytes + sizeof(payload)), selector, category);
    if (created != NULL) {
        memcpy(created + 0x28, &payload, sizeof(payload));
    }
    return created;
}

s32 func_15109FB8() {
    return 0;
}

typedef struct {
    u8 *owner;
    u8 ownerId;
    f32 value0;
    f32 value1;
    f32 value2;
} OwnerFloatPayload;
extern f32 D_800A2684;
extern f32 D_800A2688;
void *memcpy(void *, const void *, u32);

/* Create an owner-linked payload with three initial float values. */
void *func_1510A344(u8 *owner, s16 lifetime, u8 priority, s32 arg3) {
    u8 *created;
    OwnerFloatPayload payload;

    if (owner == NULL) {
        return NULL;
    }
    payload.owner = owner;
    payload.ownerId = owner[0x3B];
    payload.value0 = 0.0f;
    payload.value1 = D_800A2684;
    payload.value2 = D_800A2688;
    created = (u8 *)func_15149130(lifetime, -1, 0x1C, -1, 1, 0x1C,
                           (struct37 *)sizeof(payload), priority, arg3);
    if (created != NULL) {
        memcpy(created + 0x28, &payload, sizeof(payload));
    }
    return created;
}

s32 func_1510A40C() {
    return 0;
}

// Matched with guarded commutative branch operand normalization.
void func_1510A870(u8 *arg0, u8 *arg1, u8 arg2) {
    u8 *temp_v0 = arg0 + 0x28;

    if (arg2 == 0x2D) {
        s32 temp_v1 = *(s32 *)arg1;
        s32 temp_a2 = *(s32 *)temp_v0;

        if (temp_v1 == temp_a2) {
            *(s32 *)temp_v0 = *(s32 *)(arg1 + 4);
            temp_v0[4] = arg1[9];
        } else {
            if (temp_a2 != *(s32 *)(arg1 + 4)) {
                return;
            }
            *(s32 *)temp_v0 = temp_v1;
            temp_v0[4] = arg1[8];
        }
    }
}

// Matched with guarded commutative branch operand normalization.
void func_1510A8CC(u8 *arg0, u8 *arg1, u8 arg2) {
    u8 *temp_v0 = arg0 + 0x28;

    if (arg2 == 0x2D) {
        s32 temp_v1 = *(s32 *)arg1;
        s32 temp_a2 = *(s32 *)temp_v0;

        if (temp_v1 == temp_a2) {
            *(s32 *)temp_v0 = *(s32 *)(arg1 + 4);
            temp_v0[4] = arg1[9];
        } else {
            if (temp_a2 != *(s32 *)(arg1 + 4)) {
                return;
            }
            *(s32 *)temp_v0 = temp_v1;
            temp_v0[4] = arg1[8];
        }
    }
}
