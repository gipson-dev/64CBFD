#include <ultra64.h>
#include "structs.h"

extern s32 D_800BE9F0;
extern f32 D_800A08D0, D_800A08D4;
s32 func_15123934(struct108 *, s32, s32, s32, s32);
s32 func_151239CC(struct108 *, s32);
s32 func_1509BE40(s32 count, ...);

/* Camera callback 20. Scale the distance and view offsets with the
 * tracked actor's horizontal speed, even if the state request fails. */
void func_150D1530(struct108 *camera) {
    if (camera->unk2C == 0x40) return;
    if (camera->unk5F0 & 0x80) {
        {
            f32 speed;
            s32 active;
            speed = camera->unk3D0->xz_velocity;
            speed = speed < 0.0f ? 0.0f : (speed > 170.0f ? 170.0f : speed);
            speed *= D_800A08D0;
            if (func_15123934(camera, 8, 0, camera->unk134, 3)) {
                camera->unk84 |= 0x1300080;
                camera->unk84 &= ~6;
                camera->unk1B4 = 1;
                camera->unk1E0 = 2;
            }
            camera->unk374 = -194.0f * speed + 280.0f;
            camera->unk34C = camera->unk348 = 34.0f * speed + 75.0f;
            if (D_800BE9F0 == 50) {
                active = func_1509BE40(4, camera->unk23D | 0x2000, 0xAC, 0x4027, 0x4035, 0x4036, 0x4037);
            } else {
                active = func_1509BE40(5, camera->unk23D | 0x2000, 0xAC, 0x400A, 0x400B, 0x400C, 0x400D, 0x400E);
            }
            if (active) {
                camera->unk84 |= 0x10000000;
            } else {
                if (camera->unk3D0->unk81) {
                    camera->unk190 = -30.0f;
                } else {
                    camera->unk190 = 123.0f;
                }
                camera->unk84 &= ~0x10000000;
            }
            camera->unk1A4 = camera->unk1A8 = D_800A08D4 * speed + 10.0f;
            /* Retail reloads and writes both offsets unchanged on this path. */
            if (camera->unk23C) {
                camera->unk1A4 *= 1.0f;
                camera->unk1A8 *= 1.0f;
            }
        }
    } else if (func_151239CC(camera, 3)) {
        camera->unk190 = camera->unk1A4 = camera->unk1A8 = 0.0f;
    }

    if (D_800BE9F0 == 50) {
        if (func_1509BE40(1, 0x4039, 6, 0x9000)) {
            camera->unk84 |= 0x1000;
        } else {
            camera->unk84 &= ~0x1000;
        }
    }
}
