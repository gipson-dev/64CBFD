#include <ultra64.h>
#include "structs.h"

/* Non-matching placeholders for the text-only asm slice asm/12FDD0.s. */

#pragma GLOBAL_ASM("asm/nonmatchings/generated_12FDD0/func_15102920.s")

#pragma GLOBAL_ASM("asm/nonmatchings/generated_12FDD0/func_15102B38.s")

void func_15102D50(u8 *arg0, s32 arg1, u8 arg2) {
    func_15169850(arg1, arg2, (s32) (arg0 + 0x110), (s32) (arg0 + 0x114), (s32) arg0);
}

typedef struct { u8 pad00[0x34]; struct17 input[2]; u8 pad4C[0xC4]; struct127 *actor; u8 identity; u8 pad115[3]; s32 matrixOffset; s16 descriptorId; u8 pad11E[2]; s32 descriptorIndex; u8 flags; u8 pad125[3]; struct17 output[2]; } LinkOwner15102D90;
struct126 *func_1503195C(struct127 *, s32, s32);
s32 func_1514654C(struct127 *, u8 *, s32, struct17 **, struct17 **, s32);
void func_15145EA4(struct17 **, struct17 **, u8 *, s32);
/* Validate the linked actor and transform two input vectors into the owner. */
s32 func_15102D90(LinkOwner15102D90 *owner) {
    struct127 *actor = owner->actor;
    struct17 *input[2], *output[2];
    struct126 *descriptor;
    owner->flags &= ~1;
    if (owner->identity != actor->unique_id || actor->interaction_state == 0) return 0;
    if (actor->unk1D4 == 0 || (actor->unk74 & 0xF) == 0xF) return 1;
    input[0] = &owner->input[0]; input[1] = &owner->input[1];
    output[0] = &owner->output[0]; output[1] = &owner->output[1];
    if (owner->descriptorId != -1) {
        descriptor = func_1503195C(actor, owner->descriptorId, 0);
        if (descriptor == 0) return 0;
        if (!func_1514654C(actor, (u8 *)descriptor, owner->descriptorIndex, input, output, 2)) return 0;
    } else {
        func_15145EA4(input, output, (u8 *)actor->unk1D4 + owner->matrixOffset, 2);
    }
    owner->flags |= 1;
    return 1;
}

typedef struct {
    u8 pad00[0x14];
    u8 flags;
    u8 pad15[3];
    struct17 start, end;
} RibbonState15102EB8;

typedef struct {
    u8 pad00[0x2C];
    f32 halfWidth, fraction;
    u8 pad34[0x8C];
    Vtx vertexTemplate[4];
    u8 *buffers[4];
    RibbonState15102EB8 state;
} RibbonOwner15102EB8;

void func_151D5D60(void *, s16, s32, Vtx **, u8 *);
void *memcpy(void *, const void *, u32);
f32 *func_15144B34(s32);
void func_15145548(struct17 *, struct17 *, struct17 *, struct17 *, f32 *);
f32 sqrtf(f32);

/* Face the visible fraction of the segment toward the selected camera. */
Vtx *func_15102EB8(RibbonOwner15102EB8 *owner, s16 view) {
    f32 scale;
    struct17 tip, delta;
    RibbonState15102EB8 *state;
    struct17 closest, eyeDelta, side;
    Vtx *cursor, *first;
    f32 t, squared;
    u8 fresh;
    struct17 *eye = (struct17 *)func_15144B34(view);

    state = &owner->state;
    if (!(state->flags & 1)) return NULL;
    func_151D5D60(owner->buffers, view, 0x40, &cursor, &fresh);
    first = cursor;
    if (cursor != NULL) {
        if (fresh) {
            memcpy(owner->buffers[view], owner->vertexTemplate, 0x40);
            memcpy(owner->buffers[view] + 0x40, owner->vertexTemplate, 0x40);
        }
    } else {
        return NULL;
    }

    tip.unk0 = state->start.unk0 + (state->end.unk0 - state->start.unk0) * owner->fraction;
    tip.unk4 = state->start.unk4 + (state->end.unk4 - state->start.unk4) * owner->fraction;
    tip.unk8 = state->start.unk8 + (state->end.unk8 - state->start.unk8) * owner->fraction;
    delta.unk0 = tip.unk0 - state->start.unk0;
    delta.unk4 = tip.unk4 - state->start.unk4;
    delta.unk8 = tip.unk8 - state->start.unk8;
    func_15145548(&state->start, &delta, eye, &closest, &t);
    eyeDelta.unk0 = closest.unk0 - eye->unk0;
    eyeDelta.unk4 = closest.unk4 - eye->unk4;
    eyeDelta.unk8 = closest.unk8 - eye->unk8;
    side.unk0 = delta.unk4 * eyeDelta.unk8 - eyeDelta.unk4 * delta.unk8;
    side.unk4 = delta.unk8 * eyeDelta.unk0 - eyeDelta.unk8 * delta.unk0;
    side.unk8 = delta.unk0 * eyeDelta.unk4 - eyeDelta.unk0 * delta.unk4;
    squared = side.unk0 * side.unk0 + side.unk4 * side.unk4 + side.unk8 * side.unk8;
    if (squared == 0.0f) {
        side.unk8 = side.unk4 = side.unk0 = 0.0f;
    } else {
        scale = owner->halfWidth / sqrtf(squared);
        side.unk0 *= scale;
        side.unk4 *= scale;
        side.unk8 *= scale;
    }
    cursor->v.ob[0] = state->start.unk0 + side.unk0;
    cursor->v.ob[1] = state->start.unk4 + side.unk4;
    cursor->v.ob[2] = state->start.unk8 + side.unk8;
    cursor->v.flag = 0;
    cursor++;
    cursor->v.ob[0] = tip.unk0 + side.unk0;
    cursor->v.ob[1] = tip.unk4 + side.unk4;
    cursor->v.ob[2] = tip.unk8 + side.unk8;
    cursor->v.flag = 0;
    cursor++;
    cursor->v.ob[0] = tip.unk0 - side.unk0;
    cursor->v.ob[1] = tip.unk4 - side.unk4;
    cursor->v.ob[2] = tip.unk8 - side.unk8;
    cursor->v.flag = 0;
    cursor++;
    cursor->v.ob[0] = state->start.unk0 - side.unk0;
    cursor->v.ob[1] = state->start.unk4 - side.unk4;
    cursor->v.ob[2] = state->start.unk8 - side.unk8;
    cursor->v.flag = 0;
    return first;
}

#pragma GLOBAL_ASM("asm/nonmatchings/generated_12FDD0/func_15103254.s")
