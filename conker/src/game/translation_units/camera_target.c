#include <ultra64.h>
#include "structs.h"

extern struct127 D_800CC2D0[26];
void func_15124AB4(struct108 *);
s32 func_151239CC(struct108 *, s32);

/* Convert both angles before resetting the camera and binding its target. */
void func_151254F4(struct108 *camera, s32 index) {
    f32 radiansPerDegree = 0.017453292f;

    camera->unk3A0 = radiansPerDegree * camera->unk380;
    camera->unk398 = radiansPerDegree * camera->unk388;
    func_15124AB4(camera);
    func_151239CC(camera, 1);
    camera->unk3D4->unk198 = 0;
    camera->unk73C = 0;
    camera->unk3D0 = &D_800CC2D0[index];
    camera->unk670 = 0.0f;
}
