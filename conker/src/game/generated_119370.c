#include <ultra64.h>
#include "structs.h"

void func_151C3B0C(void *arg0, f32 arg1, f32 arg2, f32 arg3, f32 arg4,
                   u8 arg5, u8 arg6, u8 arg7);

/* Joint effects and record filtering for asm/119370.s. */

typedef struct {
    void *data;
    u8 type;
} Generated119370Record;

void func_15145EA4(struct17 **, struct17 **, u8 *, s32);
void *func_15102B38(struct127 *, u8, struct17 *, struct17 *, f32 *, s16, u8,
                   f32, struct17 *, u8, s32, s16, u8, s32);
void *func_151C229C(void *, vertex *, void *, vertex *, u8, void *,
    f32, f32, f32, f32, f32, u8, s32, u8, u8, u8, u8, u8, u8,
    s8, s32, f32, u8, s8, s32, u8, s32);
s32 func_150ADA20(void);
f32 func_150ADA68(void);
void func_15143874(s16, f32, f32 *, f32 *);
struct225 *func_151602C0(Header *, Header2 *, s32, s32, s32, s32, u8, u8, s32, u8, s32);
s32 func_150AC9C0(f32, f32, f32, f32, f32, f32, s32, void *,
                  f32 *, f32 *, f32 *, f32 *, s32 *, s32, f32);
extern struct17 D_800A1500, D_800A150C, D_800A1518[], D_800A1530[];
extern u8 D_800A1548[];
extern f32 D_800A154C, D_800A1550, D_800A1554, D_800A1558, D_800A155C, D_800A1560, D_800A1564;

/* Aim from the selected joint toward a jittered hit or along the original ray.
 * The two secondary effects are submitted even if the first allocation failed. */
void *func_150EBEC0(struct127 *owner, u8 side, u8 channel, s32 context) {
    void *result;
    struct17 origin, ray, point;
    struct17 *direction;
    struct17 adjusted;
    struct17 *inputs[2], *outputs[2];
    struct17 *input, *output;
    struct17 hit;
    f32 dz, dx;
    Header header;
    Header2 position;
    f32 parameters[2];
    u8 *joint;
    /* The draws are sequenced explicitly and reuse two temporary slots. */
    union { f32 spread; u32 angle; } variation;
    union { f32 speed; u32 size; } magnitude;

    if (owner == NULL) return NULL;
    if (side >= 2) return NULL;
    if (owner->unk1D4 == NULL) return NULL;
    inputs[0] = &D_800A1500;
    inputs[1] = &D_800A150C;
    outputs[0] = &origin;
    outputs[1] = &ray;
    func_15145EA4(inputs, outputs, (u8 *)owner->unk1D4 + 128, 2);
    ray.unk0 -= origin.unk0;
    ray.unk4 -= origin.unk4;
    ray.unk8 -= origin.unk8;
    output = &point;
#if defined(__sgi) && !defined(__GNUC__)
    /* Let IDO finish setting up the point output before the joint lookup. */
selectAttachmentJoint:
#endif
    joint = &D_800A1548[side];
    input = &D_800A1518[side];
    func_15145EA4(&input, &output, (u8 *)owner->unk1D4 + *joint * 64, 1);
    if (func_150AC9C0(origin.unk0, origin.unk4, origin.unk8, ray.unk0, ray.unk4, ray.unk8,
                      0, NULL, &hit.unk0, &hit.unk4, &hit.unk8, NULL, NULL, 0, 0.0f)) {
        variation.angle = func_150ADA20();
        func_15143874((variation.angle & 255), func_150ADA68() * 80.0f, &dx, &dz);
        hit.unk0 += dx;
        hit.unk8 += dz;
        adjusted.unk0 = hit.unk0 - point.unk0;
        adjusted.unk4 = hit.unk4 - point.unk4;
        adjusted.unk8 = hit.unk8 - point.unk8;
#if defined(__sgi) && !defined(__GNUC__)
        /* Keep the three adjusted components together before selecting the ray. */
selectAdjustedRay:
#endif
        direction = &adjusted;
    } else direction = &ray;
    magnitude.speed = func_150ADA68();
    variation.spread = func_150ADA68();
    func_150ADA20(); /* Retail advances the generator without using this draw. */
    result = func_151C229C(&point, (vertex *)direction, NULL, NULL, 0, NULL, 130.0f,
        D_800A154C, magnitude.speed * 18.0f + 29.0f, variation.spread * 400.0f + 262.0f, 100.0f, 255,
        (s32)owner, 1, 1, 0, 0, 0, 1, 3, 26, 0.0f, 255, -1, 0, channel, context);
#if defined(__sgi) && !defined(__GNUC__)
    /* Start the second effect packet after the first submission. */
prepareEffectHeader:
#endif
    header.unk0 = 3;
    header.unk1 = -1;
    header.unk2 = (u32)func_150ADA20() % 3 + 3;
    header.unk4 = 0;
    position.unk0 = point.unk0;
    position.unk4 = point.unk4;
    position.unk8 = point.unk8;
    func_151602C0(&header, &position, (u32)func_150ADA20() % 13 + 90, 255, 255, 255, 255, 0, 0, channel, context);
    parameters[1] = (func_150ADA68() * D_800A1550 + D_800A1554) * D_800A1558;
    parameters[0] = (func_150ADA68() * D_800A155C + 968.0f) * D_800A1560;
    magnitude.size = func_150ADA20();
    variation.angle = func_150ADA20();
    /* Reload the side from its argument slot for both attachment tables. */
    func_15102B38(owner, *joint, &D_800A1518[*(u8 *)&side], &D_800A1530[*(u8 *)&side], parameters,
                  magnitude.size % 6 + 6, variation.angle % 52 + 193, func_150ADA68() * D_800A1564 + 4000.0f,
                  &point, 255, 0, -1, channel, context);
    return result;
}

// Matches retail directly when the type byte is promoted to a signed word.
s32 func_150EC3D4(Generated119370Record *arg0, Generated119370Record *arg1) {
    s32 type;

    if (arg0 == arg1) {
        return 0;
    }
    if (arg0->data == NULL) {
        return 0;
    }
    type = arg0->type;
    if (type == 0xFF) {
        return 0;
    }
    if (type == 0 || type == 1 || type == 2 || type == 3 || type == 4 ||
        type == 0x28 || type == 0x77) {
        return 1;
    }
    return 0;
}

void func_150EC45C(void *arg0) {
    func_151C3B0C(arg0, 1.0f, 1.0f, 1.0f, 0.0f, 0xFF, 0xFF, 0xFF);
}
