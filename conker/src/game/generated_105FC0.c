#include <ultra64.h>
#include "structs.h"
void func_15145740(s32, f32 *, f32 *, s32, f32);
extern f32 D_800A0B44;
extern f32 D_800A0B40;
extern u8 D_800BE616;

/* Non-matching placeholders for the text-only asm slice asm/105FC0.s. */

s32 func_15131828();
void func_100111C8(u16 arg0);
s32 func_15131958();

void func_150D8B10(f32 *arg0, f32 *arg1) {
    arg1[0] = arg0[5];
    arg1[1] = arg0[6] + 20.0f;
    arg1[2] = arg0[7];
}

void func_150D8B3C(s32 arg0, s32 arg1) {
    f32 spA[3];
    f32 spB[3];
    func_15145740(arg0, spA, spB, arg1, (D_800BE616 != 0) ? D_800A0B40 : D_800A0B44);
}

extern s32 D_800BE9F0;
extern f32 D_800A0B48;
void func_1000D96C(s32, s32, s32);
s32 func_151EF610(void);
u16 func_10010F88(s32, u16, s16, u8, s32, s16, s16, s16, s16, s16);
u8 *func_15147A80(void *, s32, s32, s32, s32, s32, s32, s32, void *, u8, s32);
void *memcpy(void *, const void *, u32);

typedef struct {
    struct17 position;
    s16 lifetime, flags;
    s32 mode;
    u8 type, entryCount;
    s32 value18;
} MotionRequest105FC0;

typedef struct {
    struct127 *owner;
    u8 identity;
    struct17 position, previous, velocity;
    f32 elapsed;
    u16 sound;
    f32 pendingSamples, value38, scale;
    struct17 offset;
    u8 flags;
    s8 ticks;
} MotionPayload105FC0;

/* Start the actor's motion effect with both samples at the same position. */
void func_150D8B88(struct127 *actor) {
    MotionRequest105FC0 request;
    u8 *created;
    MotionPayload105FC0 payload;
    struct17 origin;

    if (actor->unk31C == NULL) {
        return;
    }
    if (D_800BE9F0 == 10) {
        func_1000D96C(10, 55, 0);
    }
    func_150D8B10((f32 *)actor, &request.position.unk0);
    payload.ticks = 0;
    payload.flags = 1;
    payload.owner = actor;
    payload.identity = actor->unique_id;
    origin = request.position;
    payload.position = origin;
    payload.previous = origin;
    func_150D8B3C((s32)actor, (s32)&payload.velocity);
    payload.scale = D_800A0B48;
    /* The signed remainder also permits sound 437 for negative odd values. */
    payload.sound = func_10010F88(438 + func_151EF610() % 2, 0x7FFF, 0, 0, 0, 0, 0, 0, 500, 5000);
    payload.pendingSamples = 0.0f;
    payload.elapsed = 0.0f;
    payload.offset.unk0 = 0.0f;
    payload.offset.unk4 = 0.0f;
    payload.offset.unk8 = 0.0f;
    payload.value38 = -16384.0f;
    if (actor->unk31C != NULL && actor->unk31C->unk84 != 0) {
        payload.flags &= ~1;
    }
    request.entryCount = 50;
    request.lifetime = 300;
    request.flags = 54;
    request.mode = 2;
    request.type = 5;
    request.value18 = 0;
    created = func_15147A80(&request, sizeof(payload), 0x24, 14, 1, 17, 3, 255, NULL, 255, 1);
    if (created != NULL) {
        memcpy(*(void **)(created + 0x98), &payload, sizeof(payload));
    }
}

typedef struct {
    f32 x, y, z;
} MotionVector150D8D84;

extern f32 D_800A0B4C, D_800A0B50;

/* Integrate position from the velocity at the start of this step. */
void func_150D8D84(MotionVector150D8D84 *position, MotionVector150D8D84 *velocity, f32 dt) {
    MotionVector150D8D84 initial = *velocity;

    velocity->y += D_800A0B4C * dt;
    position->x += initial.x * dt;
    position->y += initial.y * dt + D_800A0B50 * dt * dt;
    position->z += initial.z * dt;
}

void func_150D8E1C(u8 *arg0) {
    *(u16 *) (arg0 + 0x1E) &= 0xFFFD;
    *(arg0 + 0x30) = 0;
    *(u16 *) (arg0 + 0x1E) |= 8;
    *(u16 *) (arg0 + 0x1E) |= 1;
    *(s16 *) (arg0 + 0x1C) = 0x28;
}

typedef struct {
    MotionVector150D8D84 position, velocity;
    f32 age;
    u8 alpha, reserved1D[3];
    f32 value20;
} MotionSample150D8E4C;

typedef struct {
    u8 *owner;
    u8 reserved04[0x49];
    s8 ticks;
} MotionTimer150D8E4C;

extern f32 D_800BE9A4;
extern s32 D_800BE9E4;

/* Integrate the active samples backwards through the ring, including the head. */
s32 func_150D8E4C(u8 *actor) {
    MotionTimer150D8E4C *timer = *(MotionTimer150D8E4C **)(actor + 0x98);
    MotionSample150D8E4C *samples = *(MotionSample150D8E4C **)(actor + 0x94);
    s32 index;
    u8 *owner;
    u8 *state;

    if (*(s8 *)(actor + 0x2C) < 2 && (*(u16 *)(actor + 0x1E) & 8)) {
        return 0;
    }
    index = *(s8 *)(actor + 0x2E);
    while (index != *(s8 *)(actor + 0x2D)) {
        if (--index < 0) {
            index = actor[0x25] - 1;
        }
        func_150D8D84(&samples[index].position, &samples[index].velocity, D_800BE9A4);
    }
    if (*(s8 *)(actor + 0x2C) > 0) {
        *(MotionVector150D8D84 *)(actor + 0x54) = samples[*(s8 *)(actor + 0x2D)].position;
    } else {
        *(f32 *)(actor + 0x54) = 0.0f;
        *(f32 *)(actor + 0x58) = 0.0f;
        *(f32 *)(actor + 0x5C) = 0.0f;
    }
    timer->ticks += D_800BE9E4;
    if (timer->ticks > 60) {
        owner = timer->owner;
        if (owner && (state = *(u8 **)(owner + 0x31C))) {
            (*(s16 *)(state + 0x1AA))++;
        }
        timer->ticks = 0;
    }
    return 1;
}

extern f32 D_800A0B54, D_800A0B58, D_800A0B5C, D_800A0B60, D_800A0B64;

/* Interpolate samples between the previous and current owner poses. */
s32 func_150D8FAC(u8 *actor) {
    MotionPayload105FC0 *payload;
    struct127 *owner;
    MotionSample150D8E4C *samples;
    struct17 position, velocity;
    f32 inverse, elapsed;
    u16 input;
    f32 step;
    struct17 delta, change, point, direction;
    struct17 advance;

    payload = *(MotionPayload105FC0 **)(actor + 0x98);
    samples = *(MotionSample150D8E4C **)(actor + 0x94);
    owner = payload->owner;
    if (owner->unk31C->unk78 != 3 || owner->health <= 0) {
        func_150D8E1C(actor);
    }
    if (!owner->interaction_state || owner->unique_id != payload->identity) {
        return 0;
    }
    func_150D8B10((f32 *)owner, &position.unk0);
    func_150D8B3C((s32)owner, (s32)&velocity);
    *(struct17 *)(actor + 0x10) = position;
    if (payload->flags & 1) {
        f32 limit;

        input = owner->unk31C->unk8A;
        if (input & 0x2000) {
            limit = D_800A0B54;
            payload->scale += D_800A0B58 * D_800BE9A4;
            if (payload->scale > limit) payload->scale = limit;
        } else {
            limit = D_800A0B5C;
            payload->scale -= D_800A0B60 * D_800BE9A4;
            if (payload->scale < limit) payload->scale = limit;
        }
    }
    payload->pendingSamples += D_800A0B64 * D_800BE9A4;
    if (payload->pendingSamples > 1.0f) {
        f32 pending = payload->pendingSamples;

        elapsed = payload->elapsed + D_800BE9A4;
        inverse = 1.0f / pending;
        point = payload->previous;
        direction = payload->velocity;
        delta.unk0 = position.unk0 - payload->previous.unk0;
        delta.unk4 = position.unk4 - payload->previous.unk4;
        delta.unk8 = position.unk8 - payload->previous.unk8;
        change.unk0 = velocity.unk0 - payload->velocity.unk0;
        change.unk4 = velocity.unk4 - payload->velocity.unk4;
        change.unk8 = velocity.unk8 - payload->velocity.unk8;
        step = elapsed * inverse;
        advance.unk0 = delta.unk0 * inverse;
        advance.unk4 = delta.unk4 * inverse;
        advance.unk8 = delta.unk8 * inverse;
        do {
            MotionSample150D8E4C *sample = &samples[*(s8 *)(actor + 0x2E)];
            *(struct17 *)&sample->position = point;
            sample->velocity.x = payload->scale * direction.unk0;
            sample->velocity.y = payload->scale * direction.unk4;
            sample->velocity.z = payload->scale * direction.unk8;
            sample->age = 0.0f;
            sample->alpha = 255;
            sample->value20 = 0.0f;
            func_150D8D84(&sample->position, &sample->velocity, elapsed);
            elapsed -= step;
            (*(s8 *)(actor + 0x2E))++;
            if (actor[0x25] == *(s8 *)(actor + 0x2E)) *(s8 *)(actor + 0x2E) = 0;
            (*(s8 *)(actor + 0x2C))++;
            /* Keep one slot empty by advancing the oldest sample on collision. */
            if (*(s8 *)(actor + 0x2D) == *(s8 *)(actor + 0x2E)) {
                (*(s8 *)(actor + 0x2D))++;
                if (actor[0x25] == *(s8 *)(actor + 0x2D)) *(s8 *)(actor + 0x2D) = 0;
                (*(s8 *)(actor + 0x2C))--;
            }
            point.unk0 += advance.unk0;
            point.unk4 += advance.unk4;
            point.unk8 += advance.unk8;
            direction.unk0 += change.unk0 * inverse;
            direction.unk4 += change.unk4 * inverse;
            direction.unk8 += change.unk8 * inverse;
            payload->pendingSamples -= 1.0f;
        } while (payload->pendingSamples > 1.0f);
        payload->previous = point;
        payload->velocity = direction;
        payload->elapsed = elapsed;
    }
    return 1;
}

#pragma GLOBAL_ASM("asm/nonmatchings/generated_105FC0/func_150D942C.s")

#pragma GLOBAL_ASM("asm/nonmatchings/generated_105FC0/func_150D9C7C.s")

void func_150DA484(arg0, arg1)
u8 *arg0;
s32 arg1;
{
    u8 *temp_v0 = *(u8 **) (arg0 + 0x98);

    arg1 = *(u16 *) (temp_v0 + 0x30);
    if (arg1 != 0) {
        func_100111C8(arg1);
    }
}

s32 func_150DA4B4(s32 arg0) {
    func_150DA484(arg0);
    func_151478F4(arg0);
}

s32 func_150DA4E0(s32 arg0) {
    func_150DA484(arg0);
    func_15147928(arg0);
}

void func_1516972C(struct102 *owner);

/* Slot 2 of D_8008A390. Match the current reference or swap its endpoints. */
void func_150DA50C(u8 *owner, s32 payload, u8 command) {
    u8 *state = *(u8 **)(owner + 0x98);
    u8 *event = (u8 *)payload;

    if (command == 0x44) {
        if (*(s32 *)state == *(s32 *)event || state[4] == event[4]) {
            *(f32 *)(state + 0x3C) = *(f32 *)(event + 8);
        }
        return;
    }
    if (command == 0) {
        s32 key = *(s32 *)event;
        if (key == *(s32 *)state || event[4] == state[4]) {
            func_1516972C((struct102 *)owner);
        }
        return;
    }
    if (command == 0x2D) {
        if (*(s32 *)event == *(s32 *)state) {
            *(s32 *)state = *(s32 *)(event + 4);
            state[4] = event[9];
        } else if (*(s32 *)(event + 4) == *(s32 *)state) {
            *(s32 *)state = *(s32 *)event;
            state[4] = event[8];
        }
    }
}

void func_150DA5EC(u8 *arg0, f32 arg1) {
    struct {
        u8 *target;
        u8 code;
        f32 value;
    } rec;

    rec.target = arg0;
    rec.code = *(arg0 + 0x3B);
    rec.value = arg1;
    func_15147D64(&rec, 0x44);
}

s32 func_150DA628(u8 *arg0, s32 arg1) {
    u8 *temp_a2 = arg0 + 0xA8;

    func_15131828(arg0, arg0 + 0xAC, temp_a2, arg0 + 0xAA);
    func_15131958(arg0 + 0x58, *(s32 *) (temp_a2 + 0xC));
    return 1;
}

#pragma GLOBAL_ASM("asm/nonmatchings/generated_105FC0/func_150DA67C.s")
