#include <ultra64.h>

#include "structs.h"

s32 func_150859AC(s16, s16);
s32 func_151239CC(struct108 *, s32);
s32 func_15123934(struct108 *, s32, s32, s32, s32);
void func_15123070(struct108 *);
s32 func_1509BE40(s32, ...);

/* Raptor camera callback, slot 25 of D_80089670. */
void func_15107FE0(struct108 *camera) {
    if (func_150859AC(camera->unk3D0->unk127, 1) == 9) {
        func_151239CC(camera, 2);
        if (func_15123934(camera, 8, 0, camera->unk134, 3)) {
            camera->unk73C = 0;
            camera->unk84 |= 0x1300000;
            camera->unk84 &= ~4;
            func_15123070(camera);
        }
        camera->unk348 = 150.0f;
        camera->unk34C = 150.0f;
        camera->unk374 = 340.0f;
        camera->unk5F0 |= 0x800;
        camera->unk190 = -6.0f;
    } else {
        camera->unk5F0 &= ~0x800;
    }
    if (func_1509BE40(1, 0x401A, 6, 0x9000) || func_1509BE40(1, 0x401B, 6, 0x9000)) {
        camera->unk84 |= 0x10000;
    } else {
        camera->unk84 &= ~0x10000;
    }
}
