#include <ultra64.h>
#include "structs.h"

typedef struct {
    s16 x, y, z, radius;
    u8 retained08[4];
    f32 rotationX, rotationY;
    u8 retained14[2];
    u8 flags;
    u8 effectKind;
    u8 retained18[3];
    u8 enabled;
    u8 retained1C[0x20];
} EffectEmitter15008BF0;

typedef struct {
    u8 retained00[8];
    f32 positionX, positionY, positionZ;
    f32 velocityX, velocityY, velocityZ;
    u8 retained20[0x30];
} MotionEffectDescriptor15189900;

typedef struct {
    s16 field00;
    u16 field02;
    s16 field04, field06;
    f32 positionX, positionY, positionZ;
    f32 velocityX, velocityY, velocityZ;
    f32 field20, field24, field28, field2C, field30, field34;
    u16 field38, field3A;
    f32 field3C, field40;
    u16 field44, field46;
    s32 field48, field4C;
} EmitterMotionFields15008BF0;

typedef struct {
    f32 offsetX, offsetZ;
    EmitterMotionFields15008BF0 descriptor;
} EmitterSubmission15008BF0;

extern f32 D_80095B40, D_80095B44, D_80095B48;
extern f32 D_80095B4C, D_80095B50, D_80095B54;
void func_15143874(s16, f32, f32 *, f32 *);
void func_15189900(MotionEffectDescriptor15189900 *, u8);

/* Set the emitter flag and submit its complete 0x50-byte motion descriptor.
 * Radius and rotation fields follow the offset helper and sibling callbacks.
 * Field widths and the separate signed-16-bit angle truncations follow retail;
 * the flag store precedes the offset provider, and enabled is read afterward.
 * The callback type matches the dispatcher. Its legacy record declaration is
 * read only through the selector byte there; this view describes this payload. */
s32 func_15008BF0(struct16 *record) {
    EmitterSubmission15008BF0 submission;
    f32 amount;
    f32 scale = D_80095B40;

    ((EffectEmitter15008BF0 *)record)->flags |= 4;
    amount = ((EffectEmitter15008BF0 *)record)->radius * D_80095B44 * D_80095B48;
    submission.descriptor.field2C = 0.0f;
    submission.descriptor.field28 = amount;
    submission.descriptor.field48 = 4;
    submission.descriptor.field4C = 2;
    submission.descriptor.field38 = 100;
    submission.descriptor.field3A = 100;
    submission.descriptor.field44 = 40;
    submission.descriptor.field46 = 20;
    submission.descriptor.field30 = 7.0f;
    submission.descriptor.field34 = 6.0f;
    submission.descriptor.field20 = D_80095B4C;
    submission.descriptor.field24 = 7.5f;
    submission.descriptor.field3C = D_80095B50;
    submission.descriptor.field40 = D_80095B54;
    submission.descriptor.field02 = 20;
    submission.descriptor.field00 = (s16)(s32)(((EffectEmitter15008BF0 *)record)->rotationY * scale);
    submission.descriptor.field06 = 8;
    submission.descriptor.field04 = (s16)(s32)(((EffectEmitter15008BF0 *)record)->rotationX * scale - 64.0f);
    func_15143874(submission.descriptor.field00 - 64, ((EffectEmitter15008BF0 *)record)->radius,
                 &submission.offsetX, &submission.offsetZ);
    submission.descriptor.positionX = ((EffectEmitter15008BF0 *)record)->x - submission.offsetX;
    submission.descriptor.positionY = ((EffectEmitter15008BF0 *)record)->y;
    submission.descriptor.velocityX = submission.offsetX + submission.offsetX;
    submission.descriptor.velocityY = 0.0f;
    submission.descriptor.positionZ = ((EffectEmitter15008BF0 *)record)->z - submission.offsetZ;
    submission.descriptor.velocityZ = submission.offsetZ + submission.offsetZ;
    func_15189900((MotionEffectDescriptor15189900 *)&submission.descriptor,
                 ((EffectEmitter15008BF0 *)record)->enabled);
    return 1;
}
