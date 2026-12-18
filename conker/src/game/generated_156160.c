#include <ultra64.h>

#include "structs.h"
#include "variables.h"

/* Camera state and movement for asm/156160.s. */

typedef struct {
    u16 unk0;
    s16 unk2;
    f32 unk4;
    f32 unk8;
    u8 padC[0x18];
} Generated156160Slot;

extern f32 D_800A3610;
extern Generated156160Slot D_800DC028[];

s32 func_15128CB0() {
    return 0;
}

void func_151298C0(struct108 *arg0, s32 arg1) {
    if (D_80089550 != 0) {
        D_800DC028[arg0->unk23D].unk2 = 0;
        D_800DC028[arg0->unk23D].unk4 = -1.0f;
        D_800DC028[arg0->unk23D].unk8 = D_800A3610;
    }
}

extern f32 D_800A3614, D_800A3618, D_800A361C;
void func_15048F90(struct17 *, struct17 *, struct17 *);
void func_1504917C(struct17 *, struct17 *);
void func_15049148(struct17 *, f32, struct17 *);
void func_150495B0(f32 *, f32, f32 *, f32, f32, f32);
void func_1512C150(struct108 *);
s32 func_150A3FC4(f32, f32, void *, s16 *, f32 *);
void func_1510E7A4(s32, s32, s32, s32, s32, s32, f32, f32, f32, f32, u16, s32, f32, f32);
void func_151236D0(struct108 *);
f32 sqrtf(f32);

#define FIELD(type, off) (*(type *)((u8 *)camera + (off)))
#define F(off) FIELD(f32, off)

/* Camera mode 0x40 follows the target outside a fixed radius. */
void func_15129934(struct108 *camera) {
    f32 dx, dy, dz;
    struct17 direction;
    f32 z, y, x;
    f32 surface;
    f32 distance;

    if (D_80089550 && !camera->unk73C) {
        F(0x27C) = F(0x288);
        F(0x280) = F(0x28C);
        F(0x284) = F(0x290);
        func_15048F90(&FIELD(struct17, 0x27C), &FIELD(struct17, 0x2BC), &direction);
        func_1504917C(&direction, &direction);
        /* Extend only by the portion of the separation beyond the radius. */
        dx = camera->unk2BC - F(0x27C);
        dy = camera->unk2C0 - F(0x280);
        dz = camera->unk2C4 - F(0x284);
        distance = sqrtf(dx * dx + dy * dy + dz * dz) - F(0x278);
        if (distance < 0) distance = 0;
        func_15049148(&direction, distance, &direction);
        x = F(0x27C) + direction.unk0;
        if (FIELD(s32, 0x704) & 15) y = F(0x280);
        else y = F(0x280) + direction.unk4 * D_800A3614;
        z = F(0x284) + direction.unk8;

        /* Each axis rechecks the reset flag after the preceding spring call. */
        if (camera->unk23C) {
            camera->unk2F8 = x;
            camera->unk304 = x;
            F(0x3C0) = 0.0f;
        } else {
            func_150495B0(&camera->unk2F8, x, &F(0x3C0), 1.0f, 3.0f, camera->unk7B4);
        }
        if (camera->unk23C) {
            camera->unk2FC = y;
            camera->unk308 = y;
            F(0x3C4) = 0.0f;
        } else {
            func_150495B0(&camera->unk2FC, y, &F(0x3C4), 1.0f, 2.0f, camera->unk7B4);
        }
        if (camera->unk23C) {
            camera->unk300 = z;
            camera->unk30C = z;
            F(0x3C8) = 0.0f;
        } else {
            func_150495B0(&camera->unk300, z, &F(0x3C8), 1.0f, 3.0f, camera->unk7B4);
        }
        func_1512C150(camera);
        /* Fall back to a surface query when the cached triangle cannot be used. */
        if (camera->unk23C || (camera->unk84 & 0x400000) ||
            !func_150A3FC4(camera->unk2F8, camera->unk300, FIELD(void *, 0x644),
                           &FIELD(s16, 0x648), &F(0x35C))) {
            func_1510E7A4(0, 0, (s32)&surface, (s32)&F(0x360), (s32)&F(0x640), 0,
                          camera->unk2F8, camera->unk2FC, camera->unk300, camera->unk2FC,
                          0, 0, D_800A3618, camera->unk2FC);
            if (F(0x364) != D_800A361C) F(0x360) = F(0x364);
            func_151236D0(camera);
        }
        F(0x96C) = F(0x97C) = F(0x964) = F(0x974) = 1.0f;
        F(0x970) = F(0x980) = F(0x968) = F(0x978) = 2.0f;
    }
}
#undef F
#undef FIELD
