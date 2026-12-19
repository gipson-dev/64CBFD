#include <ultra64.h>

#include <functions.h>

/* Camera update still pending reconstruction. */

s32 func_1512E8E0() {
    return 0;
}

/* Apply the selected camera mode before changing its control flags.
 * Unassigned mode numbers leave the current settings intact. */
void func_1512FE00(struct108 *camera, s32 mode) {
    switch (mode) {
    case 1:
        func_15123934(camera, camera->unk2C, 0, 0, 7);
        break;
    case 2:
        func_15123934(camera, camera->unk2C, 0, camera->unk134, 7);
        camera->unk84 &= ~8;
        break;
    case 3:
        func_15123934(camera, camera->unk2C, 0, camera->unk134, 7);
        camera->unk84 |= 0x10000000;
        break;
    case 8:
        func_15123934(camera, camera->unk2C, 0, camera->unk134, 7);
        camera->unk84 |= 0x80;
        break;
    case 9:
        func_15123934(camera, camera->unk2C, 0, camera->unk134, 7);
        camera->unk84 &= ~8;
        camera->unk84 |= 0x80;
        break;
    case 11:
        func_15123934(camera, camera->unk2C, 0, camera->unk134, 7);
        camera->unk84 |= 0x4000;
        break;
    case 12:
        func_15123934(camera, camera->unk2C, 0, camera->unk134, 7);
        camera->unk84 |= 0x8000;
        break;
    case 13:
        func_15123934(camera, camera->unk2C, 0, camera->unk134, 7);
        camera->unk84 |= 0x20000;
        break;
    case 16:
        func_15123934(camera, 8, 0, camera->unk134, 7);
        break;
    case 14:
        func_15123934(camera, 2, 0, camera->unk134, 7);
        break;
    case 18:
        func_15123934(camera, camera->unk2C, 0, camera->unk134, 7);
        camera->unk84 |= 0x100000;
        break;
    case 19:
        func_15123934(camera, camera->unk2C, 0, camera->unk134, 7);
        camera->unk84 |= 0x400000;
        break;
    case 21:
        func_15123934(camera, camera->unk2C, 0, camera->unk134, 7);
        camera->unk190 = 0.0f;
        break;
    case 22:
        func_15123934(camera, camera->unk2C, 0, camera->unk134, 7);
        camera->unk84 |= 0x800;
        camera->unk190 = -30.0f;
        break;
    case 25:
        func_15123934(camera, camera->unk2C, 0, camera->unk134, 7);
        camera->unk84 |= 0x40;
        break;
    case 23:
        func_15123934(camera, camera->unk2C, 0, camera->unk134, 7);
        camera->unk84 |= 0x1000000;
        break;
    case 24:
        func_15123934(camera, camera->unk2C, 0, camera->unk134, 7);
        camera->unk84 |= 0x80000000;
        break;
    case 26:
        func_15123934(camera, camera->unk2C, 0, camera->unk134, 7);
        camera->unk84 |= 0x10;
        break;
    case 27:
        func_15123934(camera, camera->unk2C, 0, camera->unk134, 7);
        camera->unk84 |= 0x20;
        break;
    case 28:
        func_15123934(camera, camera->unk2C, 0, camera->unk134, 7);
        camera->unk84 |= 0x10;
        camera->unk84 &= ~8;
        break;
    case 29:
        func_15123934(camera, camera->unk2C, 0, camera->unk134, 7);
        camera->unk84 |= 0x1000010;
        camera->unk84 &= ~8;
        break;
    case 30:
        func_15128774(camera, camera->unk3D0);
        break;
    }
}
