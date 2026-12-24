#include <ultra64.h>
#include "structs.h"

extern u8 D_800BE616, D_800BEA0C;
extern f32 D_800A3440, D_800A3444, D_800A344C, D_800A3450, D_800A3454;
void func_150495B0(f32 *, f32, f32 *, f32, f32, f32);
void func_15049688(f32 *, f32, f32 *, f32, f32, f32);
void func_15048758(f32 *);
void func_1512A390(void *);
void func_15123A54(void *);
void func_1512E140(void *);

#define NO_HEADING_OVERRIDE 999.0f
#define CAMERA_FLOAT(offset) (*(f32 *)((u8 *)camera + (offset)))
#define VIEW_FIELD(type, offset) (*(type *)((u8 *)camera->unk3D4 + (offset)))

/* Update the mode-8 heading in degrees and cache its radian equivalent. */
void func_15121C80(struct108 *camera, f32 offset) {
    f32 angle;
    f32 rate, limit;
    s32 locked;

    locked = (camera->unk5F0 & 0x10) && (*camera->unk36C & 0x10);
    if (!locked && (D_800BE616 || camera->unk23E == 9 || camera->unk23E == 59) &&
        VIEW_FIELD(u8, 0x1B3)) {
        if (D_800BE616) {
            CAMERA_FLOAT(0x97C) = 5.0f;
            CAMERA_FLOAT(0x980) = 8.0f;
            func_150495B0(&CAMERA_FLOAT(0x96C), CAMERA_FLOAT(0x97C), &CAMERA_FLOAT(0x98C),
                          1.0f, 2.0f, camera->unk7B4);
            func_150495B0(&CAMERA_FLOAT(0x970), CAMERA_FLOAT(0x980), &CAMERA_FLOAT(0x990),
                          1.0f, 2.0f, camera->unk7B4);
            func_15049688(&camera->unk37C, camera->unk3D0->unk40 - 180.0f, &CAMERA_FLOAT(0x7C8),
                          CAMERA_FLOAT(0x96C), CAMERA_FLOAT(0x970), camera->unk7B4);
        } else {
            func_15049688(&camera->unk37C, camera->unk3D0->unk40 - 180.0f, &CAMERA_FLOAT(0x7C8),
                          5.0f, 8.0f, camera->unk7B4);
        }
        camera->unk39C = camera->unk37C * D_800A3440;
    } else if (!camera->unk698) {
        angle = camera->unk3D0->unk40 + (u32)camera->unk3D0->unk7C * (360.0f / 65536.0f)
              - 180.0f - offset;
        if (locked && camera->unk23E != 28) {
            angle -= (*(s32 *)((u8 *)camera->unk3D0 + 0x2E4) >> 16) * D_800A3444;
        }
        if (camera->unk23E == 9 || camera->unk23E == 56 || camera->unk23E == 57 ||
            camera->unk23E == 55 || camera->unk23E == 59 || camera->unk23E == 18) {
            angle -= VIEW_FIELD(s16, 0x12) * (360.0f / 65536.0f);
        }
        func_15048758(&angle);
        if (camera->unk23C) {
            if (VIEW_FIELD(f32, 0x18C) != NO_HEADING_OVERRIDE) {
                camera->unk37C = VIEW_FIELD(f32, 0x18C);
                /* Snap both camera position histories to the one-shot override. */
                *(struct17 *)&camera->unk304 = *(struct17 *)&camera->unk2F8 = VIEW_FIELD(struct17, 0x160);
                VIEW_FIELD(f32, 0x18C) = NO_HEADING_OVERRIDE;
            } else {
                camera->unk37C = angle;
            }
            CAMERA_FLOAT(0x7C8) = 0.0f;
        } else {
            if (locked || *((u8 *)camera + 0x600)) {
                rate = 4.0f;
                limit = 6.0f;
            } else if ((camera->unk23E == 9 && D_800BE616) || camera->unk23E == 56 ||
                       camera->unk23E == 57 || camera->unk23E == 55 ||
                       camera->unk23E == 59 || camera->unk23E == 18) {
                rate = 2.0f;
                limit = 6.0f;
            } else if (camera->unk84 & 0x200000) {
                rate = 1.0f;
                limit = D_800A344C;
            } else {
                rate = 0.75f;
                limit = D_800A3450;
            }
            if (!D_800BEA0C) {
                func_15049688(&camera->unk37C, angle, &CAMERA_FLOAT(0x7C8), rate, limit, camera->unk7B4);
            }
        }
        camera->unk39C = camera->unk37C * D_800A3454;
    }
    func_1512A390(camera);
    func_15123A54(camera);
    func_1512E140(camera);
}

#undef NO_HEADING_OVERRIDE
#undef CAMERA_FLOAT
#undef VIEW_FIELD
