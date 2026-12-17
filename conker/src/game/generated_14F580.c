#include <ultra64.h>
#include "structs.h"
void func_15048F90(struct17 *, struct17 *, struct17 *);
f32 func_15048FC8(struct17 *);
void func_15122980(struct108 *);
extern f32 D_800A3460;

/* Refresh the camera heading when descriptor mask 0x4 is clear. */
void func_151220D0(struct108 *camera) {
    struct17 direction;

    if (!(camera->unk36C[0] & 4)) {
        func_15048F90((struct17 *)&camera->unk2F8,
            (struct17 *)&camera->unk2BC, &direction);
        direction.unk0 += *(f32 *)&camera->unk2C8 - camera->unk2BC;
        direction.unk8 += *(f32 *)&camera->unk2D0 - camera->unk2C4;
        camera->unk37C = func_15048FC8(&direction);
        camera->unk39C = camera->unk37C * D_800A3460;
    }
    func_15122980(camera);
}

void func_15125330(struct108 *);
void func_1512A390(void *);
void func_15123A54(void *);
void func_1512E140(void *);
void func_15049688(f32 *, f32, f32 *, f32, f32, f32);
f32 func_15048C30(f32);
f32 sqrtf(f32);
extern f32 D_800A3470, D_800A3474, D_800A3478, D_800A347C;

#define HEADING_TARGET(p) (*(struct17 **)((u8 *)(p) + 0x614))
#define HEADING_FIELD(offset) (*(f32 *)((u8 *)camera + (offset)))

/* Turn toward the target in the horizontal plane and update the camera. */
void func_15122170(struct108 *camera) {
    f32 dz, dx, range, angle;

    if (*camera->unk36C & 4) {
        func_15122980(camera);
        return;
    }
    HEADING_FIELD(0x5DC) -= HEADING_FIELD(0x5DC) * D_800A3470;
    HEADING_FIELD(0x6C4) = 0.0f;
    func_15125330(camera);
    if (!HEADING_TARGET(camera)) {
        func_15122980(camera);
        return;
    }
    dx = HEADING_TARGET(camera)->unk0 - camera->unk2BC;
    dz = HEADING_TARGET(camera)->unk8 - camera->unk2C4;
    range = sqrtf(dx * dx + dz * dz);
    if (range == 0.0f) {
        func_15122980(camera);
        return;
    }
    angle = func_15048C30(-dx / range);
    if (dz > 0.0f) angle = 270.0f - angle * D_800A3474;
    else angle = angle * D_800A3478 + 90.0f;
    angle += -90.0f + HEADING_FIELD(0x5DC);
    while (angle < 0.0f) angle += 360.0f;
    while (angle > 360.0f) angle -= 360.0f;

    if (!camera->unk698) {
        if (camera->unk23C) {
            HEADING_FIELD(0x630) = 0.0f;
            camera->unk37C = angle;
        } else if (camera->unk84 & 0x40000000) {
            func_15049688(&camera->unk37C, angle, &HEADING_FIELD(0x630), 3.0f, 6.0f, camera->unk7B4);
        } else if (camera->unk84 & 0x04000000) {
            func_15049688(&camera->unk37C, angle, &HEADING_FIELD(0x630), 3.0f, 6.0f, camera->unk7B4);
        } else {
            func_15049688(&camera->unk37C, angle, &HEADING_FIELD(0x630), 1.5f, 2.0f, camera->unk7B4);
        }
        camera->unk39C = camera->unk37C * D_800A347C;
    }
    func_1512A390(camera);
    func_15123A54(camera);
    func_1512E140(camera);
    if (camera->unk84 & 0x40000000) {
        func_15123A54(camera);
        camera->unk190 = 30.0f;
        func_1512E140(camera);
    }
}
#undef HEADING_FIELD
#undef HEADING_TARGET
