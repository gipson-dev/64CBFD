#include <ultra64.h>

#include "structs.h"

extern u8 D_80088BA0;
extern struct17 D_800A2000, D_800A200C, D_800A2018, D_800A2024;
extern const f32 D_800A2030, D_800A2034, D_800A2038;
f32 fabsf(f32);
#pragma intrinsic (fabsf)
void func_151D5148(u8 *);
void func_15145740(struct127 *, struct17 *, struct17 *, struct17 *, f32);
void func_15145EA4(struct17 **, struct17 **, u8 *, s32);
f32 func_150ADA68(void);
s32 func_150ADA20(void);
void *func_151C229C(void *, vertex *, void *, vertex *, u8, void *,
    f32, f32, f32, f32, f32, u8, s32, u8, u8, u8, u8, u8, u8,
    s8, s32, f32, u8, s8, s32, u8, s32);
void func_151D3F14(f32 *, u8, s32);
void func_151D4408(struct17 *, struct17 *, void *, u8 *, f32, u8, s32);
void func_150FEC28(u8 *, u8, struct17 *, struct17 *, struct17 *, u8, s32);

/* Transform the origin and two points defining the trail. Without a joint
 * matrix, offset the main effect along the reflected horizontal axis. */
void func_150FE860(struct127 *actor, u8 slot, s32 context) {
    struct17 origin, axis, second, third, point, direction;
    s32 padC0[2];
    u8 *matrix;
    struct17 *inputs[3], *outputs[3];
    f32 inverse, z, x;
    s32 pad90[2];
    f32 secondRoll, firstRoll;
    u32 opacityRoll;

    func_151D5148((u8 *)actor);
    func_15145740(actor, &axis, &second, &third, D_800A2030);
    if (actor->unk1D4) {
        matrix = (u8 *)actor->unk1D4 + D_80088BA0 * 64;
        inputs[0] = &D_800A2000;
        inputs[1] = &D_800A2018;
        inputs[2] = &D_800A2024;
        outputs[0] = &origin;
        outputs[1] = &point;
        outputs[2] = &direction;
        func_15145EA4(inputs, outputs, matrix, 3);
        direction.unk0 -= point.unk0;
        direction.unk4 -= point.unk4;
        direction.unk8 -= point.unk8;
    } else {
        matrix = NULL;
        if (fabsf(axis.unk0) > D_800A2034 || fabsf(axis.unk8) > D_800A2034) {
            inverse = 1.0f / sqrtf(axis.unk0 * axis.unk0 + axis.unk8 * axis.unk8);
            z = axis.unk8 * inverse;
            x = -axis.unk0 * inverse;
        } else {
            z = 1.0f;
            x = 0.0f;
        }
        origin.unk0 = actor->x_position + 34.0f * x;
        origin.unk4 = actor->y_position + 49.0f;
        origin.unk8 = actor->z_position + 34.0f * z;
    }
    firstRoll = func_150ADA68();
    secondRoll = func_150ADA68();
    opacityRoll = func_150ADA20();
    func_151C229C(&origin, (vertex *)&axis, NULL, NULL, 0, NULL,
                  300.0f, D_800A2038, firstRoll * 10.0f + 25.0f,
                  secondRoll * 200.0f + 400.0f, 50.0f, opacityRoll % 156 + 100,
                  (s32)actor, 1, 1, 0, 0, 1, 1, 0, 53, 0.0f, 255, -1, 0, slot, context);
    if (actor->unk1D4 && (actor->unk74 & 15) != 15) {
        func_151D3F14(&origin.unk0, slot, context);
        func_151D4408(&point, &direction, matrix, (u8 *)actor, 1.0f, slot, context);
        if (func_150ADA20() & 1) {
            func_150FEC28((u8 *)actor, D_80088BA0, &D_800A2000, &D_800A200C,
                          &origin, slot, context);
        }
    }
}


/* Transform the fixed local point through the selected joint matrix. */
void func_150FEBC8(struct127 *owner, s16 unused, struct17 *point) {
    u8 *matrix = (u8 *)owner->unk1D4 + D_80088BA0 * 64;
    struct17 *input;
    struct17 *output;

    input = &D_800A2000;
    output = point;
    func_15145EA4(&input, &output, matrix, 1);
}


extern f32 D_800A203C, D_800A2040, D_800A2044, D_800A2048, D_800A204C;
void *func_15102B38(u8 *, u8, struct17 *, struct17 *, f32 *, s16, u8, f32, struct17 *, u8, s32, s16, u8, s32);

/* Preserve both integer draws so subsequent effects use the same random sequence. */
void func_150FEC28(u8 *owner, u8 joint, struct17 *first, struct17 *second,
                   struct17 *point, u8 selector, s32 context) {
    f32 scale[2];
    s32 random[3];

    scale[1] = func_150ADA68() * D_800A203C + D_800A2040;
    scale[0] = func_150ADA68() * D_800A2044 + D_800A2048;
    random[0] = func_150ADA20();
    random[1] = func_150ADA20();
    func_15102B38(owner, joint, first, second, scale, (random[0] & 3) + 6, 255,
                  func_150ADA68() * 270.0f + D_800A204C, point, 255, 0, -1, selector, context);
}
