#include <ultra64.h>

#include "structs.h"

extern s32 D_800BEA08;
extern f32 D_80089560[], D_80089570[], D_80089580[];
f32 sinf(f32);
f32 cosf(f32);
f32 sqrtf(f32);
void func_1510E7A4(s32, s32, s32, s32, s32, s32, f32, f32, f32, f32, u16, s32, f32, f32);

typedef struct { f32 x, y, z; } FreeCameraPoint;
#define CAMERA_FIELD(type, offset) (*(type *)((u8 *)camera + (offset)))
#define CAMERA_ROLL CAMERA_FIELD(f32, 0x5EC)

#define CAMERA_STICK(n) (((s8 *)camera->unk36C)[n])
#define CAMERA_AXIS(n) ((CAMERA_STICK(n) < -4 || CAMERA_STICK(n) > 4) ? CAMERA_STICK(n) : 0.0f)

/* Free camera input. The freeze bit suppresses movement, but the surface query still runs. */
void func_15129C30(struct108 *camera) {
    f32 x, y, z;
    f32 forward;
    f32 strafe = 0.0f;
    s32 index = camera->unk23D;
    u16 buttons = *camera->unk36C;
    f32 stickX, stickY;
    s32 surface;
    f32 amount, length;

    if (camera->unk36A & D_JPAD) {
        if (CAMERA_FIELD(u32, 0x5F0) & 0x80000000) {
            CAMERA_FIELD(u32, 0x5F0) &= 0x7FFFFFFF;
        } else {
            CAMERA_FIELD(u32, 0x5F0) |= 0x80000000;
        }
    }

    if (!(CAMERA_FIELD(u32, 0x5F0) & 0x80000000)) {
        stickX = CAMERA_AXIS(2);
        stickY = CAMERA_AXIS(3);

        amount = stickX / 80.0f;
        if (amount > 0.0f) camera->unk37C -= amount * amount * D_800BEA08;
        else camera->unk37C += amount * amount * D_800BEA08;
        camera->unk39C = camera->unk37C * 0.017453292f;

        amount = stickY / 80.0f * 7.0f;
        if (amount > 0.0f) forward = amount * amount * D_800BEA08;
        else forward = -amount * amount * D_800BEA08;

        /* C-down and C-up share a vertical rate for each camera slot. */
        if (buttons & D_CBUTTONS) {
            D_80089560[index] += 0.2f;
            camera->unk2FC -= D_80089560[index] * D_800BEA08;
        } else if (buttons & U_CBUTTONS) {
            D_80089560[index] += 0.2f;
            camera->unk2FC += D_80089560[index] * D_800BEA08;
        } else {
            D_80089560[index] = 0.0f;
        }

        if (buttons & A_BUTTON) {
            D_80089580[index] += 0.0125f;
            camera->unk388 -= D_80089580[index] * D_800BEA08;
        } else if (buttons & B_BUTTON) {
            D_80089580[index] += 0.0125f;
            camera->unk388 += D_80089580[index] * D_800BEA08;
        } else {
            D_80089580[index] = 0.0f;
        }
        camera->unk388 = camera->unk388 < -89.5f ? -89.5f :
                         camera->unk388 > 89.5f ? 89.5f : camera->unk388;
        camera->unk398 = camera->unk388 * 0.017453292f;

        /* With Z held, lateral input rolls the view instead of strafing. */
        if (buttons & Z_TRIG) {
            if ((buttons & L_CBUTTONS) && (buttons & Z_TRIG)) {
                D_80089570[index] += 0.2f;
                CAMERA_ROLL -= D_80089570[index] * 0.1f;
            } else if ((buttons & R_CBUTTONS) && (buttons & Z_TRIG)) {
                D_80089570[index] += 0.2f;
                CAMERA_ROLL += D_80089570[index] * 0.1f;
            } else {
                D_80089570[index] = 0.0f;
            }
        } else if (buttons & L_CBUTTONS) {
            D_80089570[index] += 0.4f;
            strafe -= D_80089570[index];
        } else if (buttons & R_CBUTTONS) {
            D_80089570[index] += 0.4f;
            strafe += D_80089570[index];
        } else {
            D_80089570[index] = 0.0f;
        }
        /* Apply this frame first, then cap the three per-camera rates. */
        D_80089570[index] = D_80089570[index] > 100.0f ? 100.0f : D_80089570[index];
        D_80089580[index] = D_80089580[index] > 8.0f ? 8.0f : D_80089580[index];
        D_80089560[index] = D_80089560[index] > 40.0f ? 40.0f : D_80089560[index];
        CAMERA_ROLL = CAMERA_ROLL < -45.0f ? -45.0f : CAMERA_ROLL > 45.0f ? 45.0f : CAMERA_ROLL;

        x = -sinf(camera->unk39C);
        z = -cosf(camera->unk39C);
        camera->unk2F8 += x * forward;
        camera->unk300 += z * forward;
        camera->unk2F8 += -z * strafe;
        camera->unk300 += x * strafe;
        CAMERA_FIELD(f32, 0x344) = 0.0f;
        /* Project a target 600 units away, preserving both copies in the camera. */
        x *= 600.0f;
        z *= 600.0f;
        length = sqrtf(x * x + z * z);
        y = sinf(camera->unk398) * length;
        x = cosf(camera->unk398) * x;
        z = cosf(camera->unk398) * z;
        camera->unk2A4 = camera->unk2F8 + x;
        camera->unk2A8 = camera->unk2FC + y;
        CAMERA_FIELD(f32, 0x2AC) = camera->unk300 + z;
        camera->unk390 = 0.0f;
        camera->unk2BC = camera->unk2F8 + x;
        camera->unk2C0 = camera->unk2FC + y;
        camera->unk2C4 = camera->unk300 + z;
        CAMERA_FIELD(FreeCameraPoint, 0x2A4) = CAMERA_FIELD(FreeCameraPoint, 0x2BC);
    } else {
        /* Only the frozen path refreshes the saved yaw. */
        CAMERA_FIELD(f32, 0x394) = camera->unk37C;
    }

    camera->unk380 = camera->unk37C;
    camera->unk3A0 = camera->unk39C = camera->unk37C * 0.017453292f;
    /* Refresh the surface cache even while motion is frozen. */
    func_1510E7A4((s32)camera + 0x644, (s32)camera + 0x648, (s32)&surface,
                  (s32)camera + 0x360, (s32)camera + 0x640, 0, camera->unk2F8,
                  camera->unk2FC, camera->unk300, camera->unk2FC, 0, 0, -10000.0f, camera->unk2FC);
}
#undef CAMERA_AXIS
#undef CAMERA_STICK
#undef CAMERA_ROLL
#undef CAMERA_FIELD

void func_1512A360(u8 *arg0) {
    func_151E6C1C(*(arg0 + 0x23D));
}
