#include <ultra64.h>

#include "functions.h"
#include "variables.h"

/* Forward declarations for this owner. */
typedef struct RingMotionOwner RingMotionOwner;
s32 func_1515C388(u8 *);
s32 func_1515C534(u8 *);
s32 func_1515C6F4();
void func_1515D130(struct260 *);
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


typedef struct {
    s32 baseCount;
    s32 countRange;
    vertex position;
    f32 field14Base;
    f32 field18Range;
    f32 field1CBase;
    f32 field20Range;
    f32 radiusBase;
    f32 radiusRange;
    s16 firstBase;
    s16 firstRange;
    s16 secondBase;
    s16 secondRange;
    s32 headerByteBase;
    s32 headerByteRange;
    s16 headerShortBase;
    s16 headerShortRange;
    u16 field40;
    u8 fixed42;
    u8 fixed43;
    u8 fixed44;
    u8 byteBase45;
    u8 byteBase46;
    u8 byteBase47;
    u8 byteBase48;
    u8 byteRange49;
    u8 byteRange4A;
    u8 byteRange4B;
    u8 byteRange4C;
    u8 byteBase4D;
    u8 byteBase4E;
    u8 byteBase4F;
    u8 byteBase50;
    u8 byteRange51;
    u8 byteRange52;
    u8 byteRange53;
    u8 byteRange54;
    u8 byteBase55;
    u8 byteRange56;
    u8 fixed57;
    u8 fixed58;
    u8 padding59[3];
    s32 field5C;
    s32 field60;
    s16 field64;
    s16 field66;
    s16 field68;
    u8 field6A;
    u8 padding6B;
    f32 field6C;
    s8 field70;
    s8 field71;
    u8 privateTail72[2];
} CompositeEffectInput;
typedef struct {
    f32 rate, spread;
    s32 baseCount, countRange;
    f32 field14Base, field18Range, field1CBase, field20Range, radiusBase, radiusRange;
    s32 headerByteBase, headerByteRange;
    s16 headerShortBase, headerShortRange, field64, field66, field68;
    f32 field6C;
} EmissionProfile;
extern EmissionProfile D_800A64A0[];
void func_15143794(s16, s16, f32, vertex *);
void func_15152B38(CompositeEffectInput *, u8, s32);

/* Emit composite effects around the source until at most one unit remains.
 * The creator stores a selector, source pointer and accumulator at owner + 0x28. */
void func_1515D130(struct260 *owner) {
    EmissionProfile *profile;
    SelectorCallbackPayload *state;
    CompositeEffectInput packet;
    s32 azimuthSample;
    s32 elevationSample;

    state = (SelectorCallbackPayload *)((u8 *)owner + 0x28);
    profile = &D_800A64A0[state->selector];
    state->value += profile->rate + func_150ADA68() * profile->spread;
    /* Equality retains one full unit for the next tick. */
    if (state->value > 1.0f) {
        do {
            packet.baseCount = profile->baseCount;
            packet.countRange = profile->countRange;
            packet.field14Base = profile->field14Base;
            packet.field18Range = profile->field18Range;
            packet.field1CBase = profile->field1CBase;
            packet.field20Range = profile->field20Range;
            packet.radiusBase = profile->radiusBase;
            packet.radiusRange = profile->radiusRange;
            packet.firstBase = 0;
            packet.firstRange = 255;
            packet.secondBase = -63;
            packet.secondRange = 80;
            packet.headerByteBase = profile->headerByteBase;
            packet.headerByteRange = profile->headerByteRange;
            packet.headerShortBase = profile->headerShortBase;
            packet.headerShortRange = profile->headerShortRange;
            packet.field40 = 1;
            packet.fixed42 = 12;
            packet.fixed43 = 2;
            packet.fixed44 = 3;
            packet.byteBase45 = 180;
            packet.byteBase46 = 0;
            packet.byteBase47 = 0;
            packet.byteBase48 = 155;
            packet.byteRange49 = 50;
            packet.byteRange4A = 100;
            packet.byteRange4B = 0;
            packet.byteRange4C = 100;
            packet.byteBase4D = 255;
            packet.byteBase4E = 255;
            packet.byteBase4F = 255;
            packet.byteBase50 = 255;
            packet.byteRange51 = 0;
            packet.byteRange52 = 0;
            packet.byteRange53 = 0;
            packet.byteRange54 = 0;
            packet.byteBase55 = 255;
            packet.byteRange56 = 0;
            packet.fixed57 = 1;
            packet.fixed58 = 36;
            packet.field5C = 0x200005;
            packet.field60 = 0x60600;
            packet.field64 = profile->field64;
            packet.field66 = profile->field66;
            packet.field68 = profile->field68;
            packet.field6A = 0;
            packet.field6C = profile->field6C;
            packet.field70 = -1;
            packet.field71 = 0;
            azimuthSample = func_150ADA20();
            elevationSample = func_150ADA20();
            func_15143794(azimuthSample & 255, 64 - (elevationSample & 127),
                          ((s16 *)state->source)[3], &packet.position);
            packet.position.x += ((s16 *)state->source)[0];
            packet.position.y += ((s16 *)state->source)[1];
            packet.position.z += ((s16 *)state->source)[2];
            func_15152B38(&packet, owner->pad0[12], owner->pad0[1]);
            state->value -= 1.0f;
        } while (state->value > 1.0f);
    }
}
