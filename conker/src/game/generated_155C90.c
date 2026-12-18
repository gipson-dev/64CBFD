#include <ultra64.h>
#include "functions.h"

typedef struct {
    f32 tilt, shift, speedTilt, speedShift, bias;
} CameraPreset155C90;
extern CameraPreset155C90 D_800894F0[];
extern s32 D_800D2DB4;
void func_150495B0(f32 *, f32, f32 *, f32, f32, f32);

#define TILT_VELOCITY(c) ((f32 *)((u8 *)(c) + 0x65C))
#define SHIFT_VELOCITY(c) ((f32 *)((u8 *)(c) + 0x660))

/* Optional outputs bypass smoothing for the corresponding camera axis. */
void func_151287E0(struct108 *camera, f32 *outShift, f32 *outTilt) {
    CameraPreset155C90 *params;
    s32 preset = camera->unk134;
    f32 tilt, shift, speedTilt, speedShift, bias;
    f32 angle, value, speed;

    if (camera->unk2C & 0x40) {
        camera->unk134 = 0;
    }
    /* The neutral path deliberately leaves the forced preset in place. */
    if (D_800D2DB4 || (camera->unk73C != 0 && camera->unk73C != 3) ||
        camera->unk3D4->unk120) {
        func_150495B0(&camera->unk5E8, 0.0f, SHIFT_VELOCITY(camera), 6.0f, 9.0f, camera->unk7B4);
        func_150495B0(&camera->unk3A8, 0.0f, TILT_VELOCITY(camera), 1.5f, 2.5f, camera->unk7B4);
        return;
    }

    params = &D_800894F0[camera->unk134];
    tilt = D_800894F0[camera->unk134].tilt;
    shift = params->shift;
    speedTilt = params->speedTilt;
    speedShift = params->speedShift;
    bias = params->bias;
    speed = (camera->unk23C || tilt == speedTilt) ? 0.0f : camera->unk3D0->xz_velocity;

    if (speed > 30.0f) {
        speed = 30.0f;
    }
    angle = camera->unk390;
    if (camera->unk6C8 && (camera->unk6FC == 10 || camera->unk6FC == 14)) {
        angle = fabsf(camera->unk390);
    }
    while (angle > 180.0f) {
        angle = 360.0f - angle;
    }
    if (angle < 90.0f) {
        angle = -180.0f + angle;
    }
    angle -= 90.0f * (angle < 0.0f ? -1.0f : 1.0f);
    value = angle * (1.0f / 90.0f) * tilt -
            angle * speed * (1.0f / 2700.0f) * speedTilt + bias;
    if (camera->unk2C & 0x100) {
        value = 0.0f;
    }
    if (outTilt) {
        *outTilt = value;
    } else if (camera->unk23C) {
        camera->unk3A8 = value;
        *TILT_VELOCITY(camera) = 0.0f;
    } else {
        func_150495B0(&camera->unk3A8, value, TILT_VELOCITY(camera), 1.5f, 2.5f, camera->unk7B4);
    }

    /* Fold the second angle independently after the tilt update. */
    value = camera->unk390;
    while (value > 180.0f) {
        value -= 360.0f;
    }
    if (value > 90.0f) {
        value = 180.0f - value;
    } else if (value < -90.0f) {
        value = -180.0f - value;
    }
    /* Evaluate only on the selected output path. */
#define SHIFT_TARGET (-(value * (1.0f / 90.0f) * shift) - \
                      value * speed * (1.0f / 2700.0f) * speedShift)
    if (outShift) {
        *outShift = SHIFT_TARGET;
    } else if (camera->unk23C) {
        camera->unk5E8 = SHIFT_TARGET;
        *SHIFT_VELOCITY(camera) = 0.0f;
    } else if (camera->unk2C & 0x100) {
        func_150495B0(&camera->unk5E8, SHIFT_TARGET, SHIFT_VELOCITY(camera), 6.0f, 9.0f, camera->unk7B4);
    } else {
        func_150495B0(&camera->unk5E8, SHIFT_TARGET, SHIFT_VELOCITY(camera), 1.5f, 2.5f, camera->unk7B4);
    }
#undef SHIFT_TARGET
    camera->unk134 = preset;
}
