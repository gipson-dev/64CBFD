#include <ultra64.h>

/* Recovered routines and remaining placeholders for asm/DE5A0.s. */

#include "structs.h"
extern struct127 D_800CC2D0[];
extern f32 D_800D1550[];
/* D_800CC2E8 starts at player zero's Y coordinate, with a 0x32C actor stride. */
typedef struct { f32 y; u8 pad[808]; } PlayerY150B1484;
extern PlayerY150B1484 D_800CC2E8[];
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
                D_800CC2E8[0].y = D_800CC2D0[0].y_position -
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
    f32 height;
    f32 correction;

    oldAngle = (s16)actor->unk76;
    actor->unk80 = 10;
    /* IDO folds these jumps at the height lookup and facing update. */
    goto lookupHeight;
lookupHeight:
    height = (f32)((s16 *)D_800D2104[actor->unk13F])[1];
    func_15058EA4(actor, height, 1.0f, height, D_8009F8BC, 12.0f, -16.0f);
    func_15056B08((s32)actor);
    /* Wrap the scaled turn to a signed halfword before converting to float. */
    oldAngle = (oldAngle - actor->unk76) * 6;
    correction = oldAngle * (1.0f / 256.0f) - actor->unkC4;
    if (correction > 6.0f) correction = 6.0f;
    else if (correction < -6.0f) correction = -6.0f;
    actor->unk148 += (correction - actor->unk148) * D_8009F8C0;
    actor->unkC4 += actor->unk148;
    goto updateFacing;
updateFacing:
    actor->unk40 = (s16)(actor->unk7A + 0x4000) * 0.0054931640625f;
    func_15059140(actor);
    if (!func_150535F4(actor)) func_1502178C(actor, 0, -1);
}


typedef struct { u8 pad[8]; s16 y; u8 tail[38]; } Height150B1484;
extern Height150B1484 *D_800D20FC;
void func_150585F0(struct127 *, f32);
void func_15052760(struct127 *, s16);

/* Track the selected height unless stunned. Mode 14 uses the flight
 * duration to reach the selected player's height plus a signed offset. */
void func_150B1484(struct127 *actor) {
    s16 oldAngle;
    f32 height, duration, rate, limit;
    s32 offset;
    oldAngle = (s16)actor->unk76;
    actor->unk80 = 10;
    if (!actor->stunned) {
        height = D_800D20FC[actor->unk13F].y + 210.0f;
        if (!(actor->unk22C & 8)) {
            if (actor->unk223 != 3) actor->unkB8 = actor->y_velocity * -0.5f;
            else actor->unkB8 = 0.0f;
        }
        if (actor->unk223 == 14) {
            /* IDO folds this boundary before computing the travel time. */
            goto computeTravelTime;
computeTravelTime:
            duration = func_1505A6F8(&D_800CC2D0[actor->unk222], actor) / actor->xz_velocity;
            goto computeVerticalVelocity;
computeVerticalVelocity:
            actor->y_velocity = (D_800CC2E8[actor->unk222].y + (s16)actor->unk224 - actor->y_position) / duration;
            actor->gravity = 0.0f;
        } else {
            if (actor->unk223 == 1) height = D_800CC2E8[0].y + 210.0f;
            offset = (s16)actor->unk224;
            if (offset) {
                if (offset == 10000) {
                    height = ((s16 *)D_800D2104[actor->unk13F])[actor->unk21E * 4 + 5];
                } else if (actor->id == 0x50 || actor->id == 5 || actor->id == 0xAD || actor->id == 0xAE || actor->id == 0xAF) {
                    height = offset * 8;
                } else {
                    height = offset * 8 + actor->unk180;
                }
            }
            if (!(actor->unk100 & 0x40)) {
                if (actor->id == 0x44) {
                    height = ((s16 *)D_800D2104[actor->unk13F])[actor->unk21E * 4 + 5];
                    rate = 3.0f;
                    limit = 12.0f;
                } else {
                    rate = 5.0f;
                    limit = 35.0f;
                }
                func_15058EA4(actor, height, rate, height, -rate, limit, -limit);
            }
        }
        func_15056B08((s32)actor);
    } else func_150585F0(actor, 0.05f);
    actor->unk40 = (s16)(actor->unk7A + 0x4000) * 0.0054931640625f;
    func_15059140(actor);
    if (actor->id == 5 || actor->id == 0xAD || actor->id == 0xAE || actor->id == 0xAF || actor->id == 0x44)
        func_15052760(actor, oldAngle);
    if (!func_150535F4(actor)) func_1502178C(actor, 0, -1);
}

extern f32 D_8009F8C4, D_8009F8C8;
extern u8 D_800C3E78, D_800BE9A0;
struct127 *func_1505EEB0(s32, s32 *);
f32 func_150AD78C(f32);
void func_1505A770(struct127 *);

/* Position the linked actor, advance its phase and face the current player. */
void func_150B17DC(struct127 *actor) {
    s32 index;
    struct127 *linked;
    f32 x, z, y;
    f32 phase;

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
        phase = (u32)actor->unk7E;
        phase *= D_8009F8C8;
        linked->unkB8 = func_150AD78C(phase) * 6.0f;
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

extern f32 D_8009F8CC, D_800CC2E4, D_800CC2EC;
extern u32 D_800CC250, D_8008CAE0;
extern u8 D_800B86A4[][0x32C];
void func_150562FC(struct127 *);
void func_150597FC(struct127 *);
s32 func_150ADA20(void);
f32 func_150489B0(u8);
f32 func_15048A40(u8);
void func_1510F800(s32);
s32 func_1510F8D8(s32, s32, s32, u8 **);
u8 *func_15167D84(void *, s32, s32, s8, u8, s32);

typedef struct {
    /* Only fields written by the retail emitter are initialized. */
    u32 image;
    s32 height;
    u8 pad08[4];
    s16 phase, frame;
    s16 x, y, z;
    s16 dx, dz, dy;
    u8 pad1C[3];
    u8 mode;
    s16 drift, gravity, size, growth, lifetime;
    u8 flags, angle, red, green, blue, alpha;
    u8 pad30[4];
    s16 timer;
    u8 pad36[2];
} ActorParticle150B19E0;

/* Update the actor and occasionally emit a particle around its position. */
void func_150B19E0(struct127 *actor) {
    f32 target;
    f32 radius;
    f32 speed;
    f32 x, z;
    ActorParticle150B19E0 packet;
    s32 radiusStep;
    u8 angle;
    u16 intensity;

    target = 0.0f;
    actor->unkB0 = 25;
    actor->unkF8 &= ~4;
    actor->unk13C = 0;
    actor->unkF8 |= 0x80;
    if (actor->xz_velocity > 1.0f) {
        actor->unkF8 |= 4;
    }
    actor->stunned = 10;
    actor->unk239 = 3;
    actor->unkFC = 0xA7;
    actor->unk80 = 1;
    if (actor->unk25C & 0x40) {
        actor->unk25C &= ~0x40;
        actor->old_x_position = D_800CC2E4;
        actor->old_z_position = D_800CC2EC;
    }
    if (actor->unk13D) {
        func_150562FC(actor);
        if ((!D_800B86A4[actor->unk13D][0] || (D_800CC250 & 4)) && actor->unk21C >= 9) {
            target = -20.0f;
        }
    }
    actor->unkB8 += (target - actor->unkB8) * D_8009F8CC;
    actor->unk40 = (f32)(s16)(actor->unk7A + 0x4000) * 0.0054931640625f;
    func_15059140(actor);
    func_150597FC(actor);
    func_1505E650(actor, 0, 1.0f, 0.0f, 0.0f, 0.0f, 0);
    func_1502178C(actor, 0, -1);
    if (actor->unk13D && ((u32)func_150ADA20() & 0xFF) < 40) {
        radiusStep = (u32)func_150ADA20() % 40;
        radius = actor->xz_scale * (u32)radiusStep;
        angle = func_150ADA20();
        x = func_150489B0(angle);
        z = func_15048A40(angle);
        packet.image = D_8008CAE0;
        packet.phase = 0;
        packet.frame = 0;
        packet.x = actor->x_position + x * radius;
        packet.y = actor->y_position;
        packet.z = actor->z_position + z * radius;
        func_1510F800(0);
        packet.height = func_1510F8D8(packet.x, packet.y, packet.z, NULL);
        speed = D_800CC2D0[0].xz_velocity * 64.0f;
        angle = D_800CC2D0[0].unk76 >> 8;
        packet.dx = func_150489B0(angle) * speed;
        packet.dz = func_15048A40(angle) * -speed;
        packet.dy = -30;
        packet.mode = 7;
        packet.drift = 0;
        packet.gravity = -80;
        intensity = (u8)func_150ADA20();
        packet.angle = intensity;
        packet.size = (intensity << 12) / 5100 + 204;
        packet.growth = (intensity << 12) / 12750 + 81;
        packet.lifetime = 400;
        packet.flags = 0;
        packet.red = 255;
        packet.green = 255;
        packet.blue = 0;
        packet.alpha = 255;
        packet.timer = 0;
        func_15167D84(&packet, 0, 0, -1, 255, 0);
    }
}
