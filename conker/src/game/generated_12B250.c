#include <ultra64.h>
#include "structs.h"
void func_151D3E04(u8 *, f32 *, f32 *, u8, f32);
extern u8 D_80088B80;
extern vertex D_800A1F70;

/* Player effect handlers from asm/12B250.s. */

f32 func_150ADA68(void);
s32 func_150ADA20(void);
extern s32 D_800BE9F0;
extern const f32 D_800A1F94, D_800A1F98;
void func_15145740(struct127 *, vertex *, vertex *, vertex *, f32);
void func_150FDF38(struct127 *, u8, s32, vertex *, vertex *);
void *func_151C229C(void *, vertex *, void *, vertex *, u8, void *,
    f32, f32, f32, f32, f32, u8, s32, u8, u8, u8, u8, u8, u8,
    s8, s32, f32, u8, s8, s32, u8, s32);

/* Start the main effect at the second endpoint after emitting the burst. */
void *func_150FDDA0(struct127 *actor, u8 slot, s32 context) {
    s32 variant;
    vertex secondAxis, start, axis, end;
    u32 opacityRoll;
    void *result;
    f32 secondRoll, firstRoll;

    if (actor == NULL) {
        return NULL;
    }
    func_15145740(actor, &axis, &secondAxis, NULL, 0.0f);
    func_150FDF38(actor, slot, context, &start, &end);
    firstRoll = func_150ADA68();
    secondRoll = func_150ADA68();
    opacityRoll = func_150ADA20();
    variant = D_800BE9F0 == 0x2B ? 39 : 26;
    result = func_151C229C(&end, NULL, &end, &axis, 0, NULL,
                        300.0f, D_800A1F94, firstRoll * 10.0f + 25.0f,
                        secondRoll * 201.0f + D_800A1F98, 50.0f, opacityRoll % 56 + 200,
                        (s32)actor, 1, 1, 0, 255, 1, 1, 0, variant, 0.0f, 255, -1, 0, slot, context);
    return result;
}

extern vertex D_800A1F88;
void func_15145EA4(vertex **, vertex **, u8 *, s32);
s32 func_151D3E6C(struct127 *, vertex *, vertex *, s32);
void func_151D3F14(f32 *, u8, s32);
void func_150FE0B8(struct127 *, vertex *, u8, s32);
void func_150FE288(u8 *);

/* Use the two attachment points for the midpoint effect. Without a matrix
 * both endpoints share the position above the actor. */
void func_150FDF38(struct127 *actor, u8 slot, s32 context, vertex *startOut, vertex *endOut) {
    vertex start, end;
    vertex *inputs[2];
    vertex *outputs[2];

    if (actor != NULL) {
        if (actor->unk1D4) {
            inputs[0] = &D_800A1F70;
            inputs[1] = &D_800A1F88;
            outputs[0] = &start;
            outputs[1] = &end;
            func_15145EA4(inputs, outputs, (u8 *)actor->unk1D4 + D_80088B80 * 64, 2);
        } else {
            start.x = actor->x_position;
            start.y = actor->y_position + 56.0f;
            start.z = actor->z_position;
            end = start;
        }
        func_151D3E6C(actor, &start, &end, D_800BE9F0 == 0x2B ? 40 : 30);
        func_151D3F14(&start.x, slot, context);
        func_150FE0B8(actor, &start, slot, context);
        func_150FE288((u8 *)actor);
        if (startOut) {
            *startOut = start;
        }
        if (endOut) {
            *endOut = end;
        }
    }
}

extern vertex D_800A1F7C;
extern const f32 D_800A1F9C, D_800A1FA0, D_800A1FA4;
void *func_15102B38(u8 *, u8, void *, void *, f32 *, s32, s32, f32, vertex *, s32, s32, s32, u8, s32);

/* Exclude the attached camera's player when the control flag is set.
 * Draw the variant and opacity before the speed. */
void func_150FE0B8(struct127 *actor, vertex *start, u8 slot, s32 context) {
    f32 scale[2];
    u8 mask;
    f32 speedRoll;
    u32 opacityRoll;
    u32 variantRoll;

    if (actor->unk1D4 && (actor->unk74 & 15) != 15) {
        scale[1] = func_150ADA68() * 1.5f + 2.0f;
        scale[0] = func_150ADA68() * D_800A1F9C + D_800A1FA0;
        if (actor->unk31C && ((u8 *)actor->unk31C)[0x197] && actor->camera) {
            mask = ~(1U << ((u8 *)actor->camera)[0x23D]) & 0xFF;
        } else {
            mask = 255;
        }
        variantRoll = func_150ADA20();
        opacityRoll = func_150ADA20();
        speedRoll = func_150ADA68();
        func_15102B38((u8 *)actor, D_80088B80, &D_800A1F70, &D_800A1F7C, scale,
                      variantRoll % 5 + 6, opacityRoll % 101 + 155,
                      speedRoll * 199.0f + D_800A1FA4, start, mask, 0, -1, slot, context);
    }
}

void func_150FE248(s32 arg0, s32 arg1, s32 arg2) {
    func_151D3E04((u8 *)arg0, (f32 *)arg2, &D_800A1F70.x, D_80088B80, 0.0f);
}

u8 *func_151D8868(u8 *, s32, u8, s32);

/* Submit a timed request for the attached player. */
void func_150FE288(u8 *actor) {
    struct {
        u8 kind;
        u8 pad1;
        u16 duration;
        u8 strength;
        u8 playerMask;
        s8 index;
        u8 pad7;
    } request;

    if (*(u8 **)(actor + 0x318) != NULL) {
        request.kind = 1;
        request.duration = (u32)func_150ADA20() % 9 + 15;
        request.playerMask = 1U << (*(u8 **)(actor + 0x318))[0x23D];
        request.strength = (func_150ADA20() & 3) + 3;
        request.index = -1;
        func_151D8868((u8 *)&request, 0, 255, 1);
    }
}
