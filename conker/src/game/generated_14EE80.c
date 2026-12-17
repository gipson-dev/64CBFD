#include <ultra64.h>
#include "structs.h"
void func_15049688(f32 *, f32, f32 *, f32, f32, f32);
extern f32 D_800A3430;

extern s8 D_8008FD8C;
extern struct127 D_800CC2D0[26];

/* Frame the active objects from the positive X side. */
void func_151219D0(struct108 *camera) {
    s32 i;
    f32 minX, maxX, minZ, maxZ, height, distance, dx, dz, centerZ;

    minZ = 10000.0f;
    maxZ = -10000.0f;
    minX = 10000.0f;
    maxX = -10000.0f;
    height = 0.0f;
    for (i = 0; i < D_8008FD8C; i++) {
        if (D_800CC2D0[i].x_position < minX) minX = D_800CC2D0[i].x_position;
        if (D_800CC2D0[i].x_position > maxX) maxX = D_800CC2D0[i].x_position;
        height += D_800CC2D0[i].y_position;
        if (D_800CC2D0[i].z_position < minZ) minZ = D_800CC2D0[i].z_position;
        if (D_800CC2D0[i].z_position > maxZ) maxZ = D_800CC2D0[i].z_position;
    }

    height /= D_8008FD8C;
    centerZ = (minZ + maxZ) * 0.5f;
    camera->unk2BC = maxX;
    camera->unk2C0 = height + 150.0f;
    camera->unk2C4 = centerZ;

    /* Fit the largest lateral offset, with room above the group. */
    distance = 0.0f;
    for (i = 0; i < D_8008FD8C; i++) {
        dx = (D_800CC2D0[i].x_position - maxX) * 0.5f;
        if (dx < 0.0f) dx = 0.0f;
        dz = D_800CC2D0[i].z_position - centerZ;
        if (dz < 0.0f) dz = -dz;
        if (dz < dx) dz = dx;
        if (distance < dz) distance = dz;
    }

    if (distance < 300.0f) distance = 300;
    distance += 100.0f;
    camera->unk2F8 = camera->unk2BC + (distance + distance);
    camera->unk2FC = camera->unk2C0 + distance * 0.5f;
    camera->unk300 = camera->unk2C4;
}

void func_15121C00(u8 *arg0, f32 arg1, f32 arg2, f32 arg3, f32 arg4) {
    func_15049688((f32 *) (arg0 + 0x37C), arg1, (f32 *) (arg0 + 0x8C0), arg3, arg4,
                  *(f32 *) (arg0 + 0x7B4));
    *(f32 *) (arg0 + 0x39C) = *(f32 *) (arg0 + 0x37C) * D_800A3430;
}

void func_15121C64(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
}
