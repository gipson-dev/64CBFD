#include <ultra64.h>

/* Recovered routines and remaining placeholders for asm/DE5A0.s. */

#include "structs.h"
extern struct127 D_800CC2D0[];
extern f32 D_800D1550[];
/* The retail store alias is player zero's Y coordinate. */
extern f32 D_800CC2E8;
extern f32 D_8009F8A0, D_8009F8A4, D_8009F8A8;
extern f32 D_8009F8AC, D_8009F8B0, D_8009F8B4, D_8009F8B8;
f32 func_1505A6F8(struct127 *, struct127 *);
u16 func_1505A630(f32, f32, s32);
void func_1505A184(u16, f32, f32, f32 *, f32 *, f32 *);
void func_1505E650(struct127 *, u16, f32, f32, f32, f32, s32);

/* Save the emitter position and draw a nearby swimming player inward. */
void func_150B10F0(struct127 *actor) {
    /* Preserve float representations in the SDK's integer snapshot fields. */
    union { f32 value; u32 bits; } savedX, savedZ;
    f32 distance, height, remaining;
    f32 velocityX, velocityZ, velocityY;
    u16 angle;

    savedX.value = actor->x_position;
    savedZ.value = actor->z_position;
    actor->pad174 = savedX.bits;
    actor->pad178 = savedZ.bits;
    actor->immune = 100;
    actor->unk40 = (f32)(s16)(actor->unk7A + 0x4000) * 0.0054931640625f;
    if (func_1505A6F8(&D_800CC2D0[0], actor) < D_8009F8A0) {
        distance = func_1505A6F8(actor, &D_800CC2D0[0]);
        height = actor->y_position - D_800CC2D0[0].y_position;
        if (height < 0.0f) height = 1000.0f;
        else height = D_8009F8A4 - height * D_8009F8A8;
        if (distance < height && D_800CC2D0[0].in_water == 1) {
            savedX.bits = actor->pad174;
            savedZ.bits = actor->pad178;
            angle = func_1505A630(savedX.value - D_800CC2D0[0].x_position,
                                 D_800CC2D0[0].z_position - savedZ.value, 0);
            remaining = D_8009F8AC - distance;
            if (remaining > D_8009F8B0) {
                D_800CC2E8 = D_800CC2D0[0].y_position -
                    ((remaining - 820.0f) * D_8009F8B4) * D_800D1550[0];
            }
            func_1505A184((u16)(angle - 0x3000),
                         remaining * D_8009F8B8 + 5.0f, 0.0f,
                         &velocityX, &velocityZ, &velocityY);
            D_800CC2D0[0].unk164 = velocityX;
            D_800CC2D0[0].unk168 = velocityZ;
        }
    }
    func_1505E650(actor, 0, 1.0f, 0.0f, 0.0f, 0.0f, 0);
}

#include "structs.h"
extern s32 *D_800D2104;
extern f32 D_8009F8BC, D_8009F8C0;
void func_15058EA4(struct127 *, f32, f32, f32, f32, f32, f32);
s32 func_15056B08(s32);
void func_15059140(struct127 *);
s32 func_150535F4(struct127 *);
void func_1502178C(void *, s32, s32);

/* Apply vertical limits, then smooth the wrapped movement-angle correction. */
void func_150B12FC(struct127 *actor) {
    s16 oldAngle;
    s16 angleChange;
    f32 height;
    f32 correction;
    f32 previous;

    oldAngle = (s16)actor->unk76;
    actor->unk80 = 10;
    height = (f32)((s16 *)D_800D2104[actor->unk13F])[1];
    func_15058EA4(actor, height, 1.0f, height, D_8009F8BC, 12.0f, -16.0f);
    func_15056B08((s32)actor);
    angleChange = (oldAngle - actor->unk76) * 6;
    previous = actor->unkC4;
    correction = angleChange * (1.0f / 256.0f) - previous;
    if (correction > 6.0f) correction = 6.0f;
    else if (correction < -6.0f) correction = -6.0f;
    actor->unk148 += (correction - actor->unk148) * D_8009F8C0;
    actor->unkC4 += actor->unk148;
    actor->unk40 = (s16)(actor->unk7A + 0x4000) * 0.0054931640625f;
    func_15059140(actor);
    if (!func_150535F4(actor)) func_1502178C(actor, 0, -1);
}


s32 func_150B1484() {
    return 0;
}

extern f32 D_8009F8C4, D_8009F8C8;
extern u8 D_800C3E78, D_800BE9A0;
struct127 *func_1505EEB0(s32, s32 *);
f32 func_150AD78C(f32);
void func_1505A770(struct127 *);

/* Position the linked actor, advance its phase and face the current player. */
void func_150B17DC(struct127 *actor) {
    struct127 *linked;
    s32 index;
    f32 x, z, y;

    linked = func_1505EEB0(10, &index);
    func_15056B08((s32)actor);
    if (actor->unk1E5 == 2) {
        actor->x_position = linked->x_position;
        actor->z_position = linked->z_position;
        actor->y_position = linked->y_position + ((f32)(actor->unk21C / 5) + 160.0f);
        actor->y_velocity = 0.0f;
        actor->gravity = D_8009F8C4;
        actor->unk7E = 0;
    } else {
        linked->unkB8 = func_150AD78C((f32)(u32)actor->unk7E * D_8009F8C8) * 6.0f;
        func_1505A770(actor);
        linked->y_position = actor->y_position - 170.0f;
        linked->unk13C = D_800C3E78 + 100;
        func_1505A184(linked->unk7A, linked->unkB8 * -7.0f, 0.0f, &x, &z, &y);
        linked->x_position = actor->x_position + x;
        linked->z_position = actor->z_position + z;
        linked->unk7A += D_800BE9A0 << 8;
        actor->unk7E += D_800BE9A0;
        linked->in_water = 0;
        linked->xz_velocity = 0.0f;
        linked->unk16C = 0.0f;
        linked->unk170 = 0.0f;
    }
    actor->unk7A = func_1505A630(D_800CC2D0[0].x_position - actor->x_position,
                         actor->z_position - D_800CC2D0[0].z_position, 0);
    actor->unk40 = (f32)(s16)(actor->unk7A + 0x4000) * 0.0054931640625f;
}

s32 func_150B19E0() {
    return 0;
}
