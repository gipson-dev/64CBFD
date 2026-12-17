#include <ultra64.h>
#include "structs.h"
void func_1516972C(struct102 *);

typedef struct { u8 *owner; u8 identity; u8 opaque5[3]; } EmbeddedOwnerLink;
typedef struct { u8 *before; u8 *after; u8 before_identity; u8 after_identity; u8 opaqueA[2]; } OwnerLinkEvent;

/* Partially recovered text-only slice asm/1BFDD0.s. */

void *func_151491F4(s16 arg0, s8 arg1, s8 arg2, u8 arg3, u8 arg4, s32 arg5, u8 arg6, s32 arg7);

typedef struct {
    void *owner;
    u8 selector;
    u8 pad5[3];
    f32 value;
} Generated1BFDD0Payload;

void func_15192920(u8 * volatile arg0) {
    u8 *record;
    Generated1BFDD0Payload payload;

    if (arg0 != NULL) {
        payload.owner = arg0;
        payload.selector = ((u8 *)payload.owner)[0x3B];
        payload.value = 0.0f;
        record = func_151491F4(0x23, -1, 0x14, 1, 0x10, 0xC, 0xFF, 1);
        if (record != NULL) {
            memcpy(record + 0x28, &payload, sizeof(payload));
        }
    }
}

typedef struct {
    u32 flags, field04;
    s16 mode, lifetime;
    s32 field0C, field10;
    u8 color[9], style;
    s16 field1E, field20, field22;
    f32 scale, width, height;
    f32 position[3], velocity[3], acceleration[3], field54;
    u32 renderFlags, field5C;
    s8 callbacks[4];
    u8 reserved64[12];
} SideParticle1BFDD0;
extern f32 D_800BE9A4;
f32 func_150ADA68(void);
s32 func_150ADA20(void);
s32 func_1515C0F8(void *, f32 **);
void func_15143874(s16, f32, f32 *, f32 *);
void *func_15130374(void *, u8, s32, u8, s32);

/* Choose a side for each particle and inherit the owner's motion. */
void func_151929A4(u8 *record) {
    Generated1BFDD0Payload *state;
    SideParticle1BFDD0 p;
    u8 *created;
    f32 payload;
    f32 *motion;
    s32 side;
    f32 draw;

    state = (Generated1BFDD0Payload *)(record + 0x28);
    draw = func_150ADA68();
    state->value += (312.0f + draw * 599.0f) * 0.001f * D_800BE9A4;
    if (state->value > 1.0f && func_1515C0F8(state->owner, &motion)) {
        p.style = 41;
        p.mode = 0xE03;
        p.flags = 0x200005;
        p.field04 = 0;
        p.field0C = 0;
        p.field10 = 0;
        p.color[4] = 176;
        p.color[5] = 160;
        p.color[6] = 42;
        p.color[0] = 64;
        p.color[1] = 11;
        p.color[2] = 106;
        p.color[3] = 255;
        p.color[8] = 255;
        p.callbacks[0] = 3;
        p.callbacks[1] = 3;
        p.renderFlags = 0xE05;
        p.callbacks[2] = 10;
        p.callbacks[3] = -1;
        p.field1E = 20;
        p.field20 = 12;
        p.field22 = 35;
        p.field54 = 0.0f;
        p.scale = 1.04f;
        payload = 0.9500000477f;
        do {
            side = func_150ADA20();
            side = (u8)(side & 1);
            p.lifetime = func_150ADA20() % 31U + 20;
            p.color[7] = func_150ADA20() % 156U + 100;
            p.width = p.height = func_150ADA68() * 150.0f + 100.0f;
            func_15143874(*(u16 *)((u8 *)state->owner + 0x7A) >> 8,
                          side ? 20.0f : -20.0f, &p.position[0], &p.position[2]);
            p.position[0] += *(f32 *)((u8 *)state->owner + 0x14);
            p.position[2] += *(f32 *)((u8 *)state->owner + 0x1C);
            p.position[1] = *(f32 *)((u8 *)state->owner + 0x180) + 20.0f;
            p.renderFlags &= ~0xC0;
            if (func_150ADA20() & 1) p.renderFlags |= 0x40;
            if (func_150ADA20() & 1) p.renderFlags |= 0x80;
            p.acceleration[0] = motion[0] * -1.516f;
            p.acceleration[1] = motion[1] * -1.516f;
            p.acceleration[2] = motion[2] * -1.516f;
            created = func_15130374(&p, 1, 4, record[12], record[1]);
            if (created != NULL) memcpy(created + 0xA8, &payload, sizeof(payload));
            state->value -= 1.0f;
        } while (state->value > 1.0f);
    }
}

/* Allocate an owner/selector payload record with the requested lifetime. */
void *func_15192D48(u8 * volatile owner, s16 volatile lifetime,
                   u8 volatile selector, s32 volatile parameter) {
    u8 *record;
    Generated1BFDD0Payload payload;

    if (owner == NULL) {
        return NULL;
    }
    payload.owner = owner;
    payload.selector = ((u8 *)payload.owner)[0x3B];
    payload.value = 0.0f;
    record = func_151491F4(lifetime, -1, 0x18, 1, 0x16, 0xC, selector, parameter);
    if (record != NULL) {
        memcpy(record + 0x28, &payload, sizeof(payload));
    }
    return record;
}

void func_15143134(f32 *, f32 *, u8 *);
void func_15143794(s16, s16, f32, vertex *);

/* Mirror the local offset and heading about the owner's transverse axis. */
void func_15192DF0(u8 *record) {
    Generated1BFDD0Payload *state;
    SideParticle1BFDD0 p;
    u8 *created;
    f32 payload;
    s16 heading, angle;
    f32 offset[3];
    s32 pitch;
    f32 draw;

    state = (Generated1BFDD0Payload *)(record + 0x28);
    draw = func_150ADA68();
    state->value += (792.0f + draw * 1202.0f) * 0.001f * D_800BE9A4;
    if (state->value > 1.0f) {
        if (*(u8 **)((u8 *)state->owner + 0x1D4) == NULL) {
            while (state->value > 1.0f) {}
            return;
        }
        heading = (*(u16 *)((u8 *)state->owner + 0x7A) >> 8) + 64;
        p.style = 41;
        p.mode = 0xE03;
        p.flags = 0x200005;
        p.field04 = 0;
        p.field0C = 0;
        p.field10 = 0;
        p.color[4] = 176;
        p.color[5] = 160;
        p.color[6] = 42;
        p.color[0] = 64;
        p.color[1] = 11;
        p.color[2] = 106;
        p.color[3] = 255;
        p.color[8] = 255;
        p.callbacks[0] = 3;
        p.callbacks[1] = 3;
        p.renderFlags = 0xE05;
        p.callbacks[2] = 10;
        p.callbacks[3] = -1;
        p.field1E = 25;
        p.field20 = 10;
        p.field22 = 35;
        p.field54 = 0.0f;
        p.scale = 1.02f;
        payload = 0.9708999991f;
        do {
            angle = func_150ADA20() % 51U - 130;
            offset[0] = func_150ADA68() * 20.0f + 30.0f;
            offset[1] = func_150ADA68() * 60.0f + -20.0f;
            offset[2] = 0.0f;
            if (func_150ADA20() & 1) {
                offset[0] = -offset[0];
                angle += heading;
            } else {
                angle = heading - angle;
            }
            p.lifetime = func_150ADA20() % 11U + 30;
            p.color[7] = func_150ADA20() % 101U + 100;
            p.width = p.height = func_150ADA68() * 150.0f + 100.0f;
            func_15143134(offset, p.position, *(u8 **)((u8 *)state->owner + 0x1D4) + 0x40);
            pitch = func_150ADA20();
            draw = func_150ADA68();
            func_15143794(angle, pitch % 28U - 25, draw * 3998.0f * 0.001f, (vertex *)p.acceleration);
            p.renderFlags &= ~0xC0;
            if (func_150ADA20() & 1) p.renderFlags |= 0x40;
            if (func_150ADA20() & 1) p.renderFlags |= 0x80;
            created = func_15130374(&p, 1, 4, record[12], record[1]);
            if (created != NULL) memcpy(created + 0xA8, &payload, sizeof(payload));
            state->value -= 1.0f;
        } while (state->value > 1.0f);
    }
}

/* Retarget the payload owner link or release its matching actor. */
void func_15193234(struct260 *owner, s32 eventAddress, u8 command) {
    EmbeddedOwnerLink *link = (EmbeddedOwnerLink *)((u8 *)owner + 0x28);
    OwnerLinkEvent *event = (OwnerLinkEvent *)eventAddress;

    if (command == 0x2D) {
        u8 *current = link->owner;
        if (current == event->before) {
            link->owner = event->after;
            link->identity = event->after_identity;
        } else if (current == event->after) {
            link->owner = event->before;
            link->identity = event->before_identity;
        }
    } else if (command == 0) {
        u8 *first = event->before;
        if (first == link->owner || link->identity == ((u8 *)event)[4]) {
            func_1516972C((struct102 *)owner);
        }
    }
}

/* Retarget the payload owner link or release its matching actor. */
void func_151932E0(struct260 *owner, s32 eventAddress, u8 command) {
    EmbeddedOwnerLink *link = (EmbeddedOwnerLink *)((u8 *)owner + 0x28);
    OwnerLinkEvent *event = (OwnerLinkEvent *)eventAddress;

    if (command == 0x2D) {
        u8 *current = link->owner;
        if (current == event->before) {
            link->owner = event->after;
            link->identity = event->after_identity;
        } else if (current == event->after) {
            link->owner = event->before;
            link->identity = event->before_identity;
        }
    } else if (command == 0) {
        u8 *first = event->before;
        if (first == link->owner || link->identity == ((u8 *)event)[4]) {
            func_1516972C((struct102 *)owner);
        }
    }
}
