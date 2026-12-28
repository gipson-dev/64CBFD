#include <ultra64.h>

#include "variables.h"

extern f32 D_8009B688;
extern u8 D_800B85A4[];
extern s32 func_150229E4(struct127 *actor);
extern f32 func_1506AD30(struct127 *actor, f32 frame, u8 mode);
extern u8 D_800BEA0C;
extern u8 D_800C365E[];

typedef struct {
    void (*callback)(void);
    u16 flags;
    u8 pad6[2];
    f32 frame;
    f32 padC;
    f32 rate;
    f32 pad14;
    f32 end;
    f32 pad1C;
    f32 start;
    f32 pad24;
    s32 sequence;
    u8 pad2C[0xE];
    s16 decrement;
    s16 timer;
    u8 pad3E[2];
} AnimationTimelineA9260;

typedef struct {
    u8 pad0[4];
    s32 unk4;
    u8 pad8[0xF];
    u8 unk17;
    u8 pad18[0x36];
    u8 unk4E;
    u8 unk4F;
    u8 pad50[0x147];
    u8 unk197;
    u8 pad198[0xE];
    u16 unk1A6;
    u8 pad1A8[0xB];
    u8 unk1B3;
} DimensionStateA9260;

typedef struct {
    u8 pad0[0x73C];
    s16 unk73C;
    u8 pad73E[0x21E];
    f32 unk95C;
    f32 unk960;
} DimensionCameraA9260;

/* Advance the animation timeline and detect sequence changes made by callbacks. */
void func_1507BDB0(struct197 *input, f32 step, struct127 *actor, s32 mode) {
    f32 frame;
    u32 flags;
    u8 changed;
    f32 delta;
    s32 sequence;
    f32 result;
    AnimationTimelineA9260 *state = (AnimationTimelineA9260 *)input;

    if (state->sequence == 0) {
        return;
    }
    if (actor != NULL) {
        if (D_800C35EA == 0) {
            if (D_800BE9A4 < 2.0f) {
                step = D_800BE9A4 * step;
            } else {
                step += step;
            }
        } else {
            step = D_800BE9A4;
        }
    }
    if (D_800BEA0C != 0) {
        step = 0.0f;
    }
    delta = state->rate * step;
    if (state->end < delta) {
        frame = state->end + state->frame;
    } else {
        frame = delta;
        frame += state->frame;
    }
    flags = state->flags & 0x8000;
    if (actor != NULL) {
        flags |= actor->unkF4 & 0xE;
        actor->unk1FC &= ~4;
        D_800C3E78 = ((s32)actor - (s32)D_800CC2D0) / 0x32C;
        D_800D154C = actor;
    }
    changed = 0;
    if (actor != NULL) {
        if (((&D_800C35EA)[mode] != 1) || (D_800C365E[mode] != 0)) {
            result = func_1506AD30(D_800D154C, frame, 0);
            if (result != 0.0f) {
                frame = result;
            }
        }
    }
    if (0.0f <= state->rate) {
        if (((state->end - 1.0f) <= frame) &&
            (state->frame < (state->end - 1.0f)) && (state->callback != NULL)) {
            sequence = state->sequence;
            if ((actor != NULL) && (actor->unkF4 & 8)) {
                actor->unk10C = 0;
                *(s32 *)((u8 *)actor + 0x1C4) = 0;
                state->rate = 0.0f;
            }
            if (D_800C35EA == 0) {
                state->callback();
            }
            if (sequence != state->sequence) {
                frame = state->frame;
                changed = 1;
            }
        }
        if ((actor != NULL) && (actor->unk1FD != 0) &&
            ((state->end - 1.0f) <= frame)) {
            actor->unk76 += actor->unk1FD << 8;
            actor->unk7A = actor->unk76;
            actor->unk78 = actor->unk76;
            state->frame = state->start;
            if (actor->unkF4 & 4) {
                actor->unk21C = 0;
            }
        } else if ((flags == 0) && (state->end <= frame)) {
            state->frame = (frame - state->end) + state->start;
            changed = 1;
            if (actor != NULL) {
                actor->unk1FC |= 4;
            }
        } else if ((flags != 0) && ((state->end - 1.0f) <= frame)) {
            if (((actor != NULL) && (actor->unkF4 & 0xA)) || (state->flags & 0x8000)) {
                state->frame = state->end - 1.0f;
            } else if (state->frame < (state->end - 1.0f)) {
                state->frame = state->end - 1.0f;
                if ((actor != NULL) && (actor->unkF4 & 4)) {
                    actor->unk21C = 0;
                }
            } else {
                state->frame = state->start;
                if (actor != NULL) {
                    actor->unk138 = 0;
                    actor->unk1FC |= 2;
                }
            }
            if ((actor != NULL) && (actor->unkF4 & 8)) {
                actor->unk10C = 0;
                *(s32 *)((u8 *)actor + 0x1C4) = 0;
                state->rate = 0.0f;
            }
            if (state->frame < 0.0f) {
                state->frame = 0.0f;
            }
        } else {
            state->frame = frame;
        }
    } else {
        if (frame < state->start) {
            state->frame = (frame - state->start) + state->end;
        } else {
            state->frame = frame;
        }
    }
    if (state->timer > 0) {
        state->timer = (u32)(s32)state->timer - (u32)(s32)state->decrement * (u32)D_800BE9E4;
    }
    if (actor != NULL) {
        if (changed != 0) {
            func_1506AD30(D_800D154C, state->frame, 0);
        }
        /* The final event helper can replace the frame before publication. */
        actor->animationFrame = state->frame;
    }
}

void func_1507C22C(s32 mode) {
    struct127 *actor = D_800CC2D0;
    struct127 *end;

    /* The sentinel excludes the last slot in the 26-actor array. */
    do {
        end = (struct127 *)&D_800D121C;
        if ((actor->interaction_state != 0) && !(actor->unk25C & 0x200) &&
            ((mode == 0) || (actor->unk5 == 4))) {
            /* Retail tests the first byte, not the word-declared global's value. */
            if ((D_800C3638 == 0) || (*(u8 *)&D_800C3654 != 0) ||
                (func_150229E4(actor) != 0)) {
                if ((actor->unk2D0 != NULL) && (actor->unk2FA != 0)) {
                    func_1507BDB0(actor->unk2D0, actor->unk48, actor, mode);
                }
            }
        }
        actor++;
    } while (actor != end);
}

void func_1507C324(struct127 *destination, struct127 *source) {
    struct197 *destinationState = destination->unk2D0;
    struct197 *sourceState = source->unk2D0;
    volatile f32 *output;

    if ((destinationState != NULL) && (sourceState != NULL)) {
        output = &destinationState->unk8;
        *output = sourceState->unk8;
        if ((destinationState->unk18 - 1.0f) <= *output) {
            *output = destinationState->unk18 - 1.0f;
        }
    }
}

void func_1507C3E0(struct127 *arg0, u16 *arg1, u16 *arg2, u16 *arg3);

void func_1507C370(void) {
    struct127 *object;
    struct126 *state;
    s32 i;

    object = D_800CC2D0;
    for (i = 0; i < D_8008FD8C; i++, object++) {
        state = object->unk31C;
        if (state != NULL) {
            func_1507C3E0(object, &state->unk114, &state->unk116,
                          &state->unk118);
        }
    }
}

/* Compute height, base radius and expanded radius. Special interaction
 * states bypass scaling. Publish in order because destinations may alias. */
void func_1507C3E0(struct127 *arg0, u16 *arg1, u16 *arg2, u16 *arg3) {
    enum { CLEAR_SLOT = 11, BASE_RADIUS = 24, HEIGHT = 25 };
    /* Keep the scratch clear and both published floats in their retail stack slots. */
    volatile f32 dims[26];
    f32 height;
    DimensionStateA9260 *state;
    DimensionCameraA9260 *camera;

    f32 radius;
    s32 scaled = 1;
    u16 *volatile baseOutput = arg2;

    dims[CLEAR_SLOT] = 0.0f;
    if (arg0->interaction_state == 0) {
        radius = dims[BASE_RADIUS] = 60.0f;
        dims[HEIGHT] = 180.0f;
        goto publish;
    }
    if (arg0->interaction_state == 0x2D) {
        camera = (DimensionCameraA9260 *)arg0->camera;
        height = camera->unk960;
        radius = camera->unk95C;
        dims[HEIGHT] = height;
        dims[BASE_RADIUS] = radius;
        goto publish;
    }
    if (arg0->interaction_state == 4) {
        height = (f32)arg0->unkE6 * 6.0f;
        radius = (f32)arg0->unkE4 * 3.0f;
        dims[HEIGHT] = height;
        dims[BASE_RADIUS] = radius;
        goto publish;
    }
    if (arg0->interaction_state == 0x2C) {
        radius = dims[BASE_RADIUS] = 80.0f;
        dims[HEIGHT] = 160.0f;
        goto publish;
    }
    if (arg0->unk5 == 5) {
        height = (f32)arg0->unkE6 + (f32)arg0->unkE6;
        radius = (f32)arg0->unkE4;
        dims[BASE_RADIUS] = radius;
        dims[HEIGHT] = height;
        goto publish;
    }

    switch (arg0->id) {
    case 0x00:
    case 0x01:
    case 0x02:
    case 0x03:
    case 0x04:
    case 0x3B:
    case 0x75:
    case 0x80:
    case 0x82:
    case 0x88:
    case 0x90:
    case 0x96:
    case 0x98:
    case 0x9C:
    case 0x9D:
    case 0x9F:
    case 0xA0:
    case 0xB0:
    case 0xB1:
    case 0xB2:
    case 0xB4:
        state = (DimensionStateA9260 *)arg0->unk31C;
        if ((state != NULL) && (state->unk4 != 0)) {
            radius = dims[BASE_RADIUS] = 60.0f;
            height = 80.0f;
        } else if ((state != NULL) && (state->unk17 != 0)) {
            radius = dims[BASE_RADIUS] = 70.0f;
            height = 300.0f;
        } else if (arg0->in_water != 0) {
            /* IDO keeps the integer and float assignments in separate registers. */
            height = 180.0f;
            dims[BASE_RADIUS] = 90;
            radius = 90.0f;
        } else {
            radius = dims[BASE_RADIUS] = 60.0f;
            height = 180.0f;
            if (state != NULL) {
                camera = (DimensionCameraA9260 *)arg0->camera;
                if (((camera != NULL) && (camera->unk73C != 0)) ||
                    (state->unk197 != 0) || (state->unk1B3 != 0)) {
                    /* Both radii double from 60 without reloading the stack slot. */
                    dims[BASE_RADIUS] = radius + radius;
                    radius += 60.0f;
                }
                height += (f32)state->unk1A6;
            }
        }
        if ((state != NULL) && ((state->unk4E & 0xF) == 1) &&
            (state->unk4F == 0) && (arg0->xz_velocity < 40.0f)) {
            radius = dims[BASE_RADIUS] = 110.0f;
            height = 500.0f;
        }
        break;
    case 0x25: case 0x2E:
        height = 70.0f;
        dims[BASE_RADIUS] = 90;
        radius = 90.0f;
        break;
    case 0x36:
        height = D_8009B688;
        dims[BASE_RADIUS] = 90;
        radius = 90.0f;
        break;
    case 0x9A:
        radius = dims[BASE_RADIUS] = 45.0f;
        height = 60.0f;
        scaled = 0;
        break;
    case 0xAC:
        radius = dims[BASE_RADIUS] = 30.0f;
        height = 90.0f;
        scaled = 0;
        break;
    case 0x89: case 0xBA:
        radius = dims[BASE_RADIUS] = 30.0f;
        height = 60.0f;
        scaled = 0;
        break;
    case 0x53:
        if (D_800BE616 != 0) {
            radius = dims[BASE_RADIUS] = 150.0f;
            height = 300.0f;
        } else {
            height = 250.0f;
            dims[BASE_RADIUS] = 90;
            radius = 90.0f;
        }
        break;
    default:
        height = (f32)arg0->unkE6 + (f32)arg0->unkE6;
        radius = dims[BASE_RADIUS] = (f32)arg0->unkE4;
        scaled = 0;
    }

    if ((arg0->unk13C >= 101) &&
        (D_800B85A4[arg0->unk13C * 0x32C] == 0x13)) {
        radius += 120.0f * arg0->xz_scale;
        height += 100.0f * arg0->y_scale;
    }
    dims[HEIGHT] = height;
    if (scaled) {
        f32 xz = arg0->xz_scale;
        f32 y = arg0->y_scale;
        f32 base = dims[BASE_RADIUS];
        dims[HEIGHT] = height * y;
        dims[BASE_RADIUS] = base * xz;
        radius *= xz;
    }

publish:
    {
        u16 *volatile heightOutput = arg1;
        u16 **radiusOutput = &arg3;
        if (heightOutput != NULL) {
            *heightOutput = (u16)(s32)dims[HEIGHT];
        }
        if (baseOutput != NULL) {
            *baseOutput = (u16)(s32)dims[BASE_RADIUS];
        }
        if (*radiusOutput != NULL) {
            **radiusOutput = (u16)(s32)radius;
        }
    }
}
