#include <ultra64.h>
#include "structs.h"

extern s32 D_80088800;
extern f32 D_800A04E0, D_800A04E4;
s32 func_1509BE40(s32 count, ...);
void func_1509BFB0(s32 count, s32, s32, ...);
s32 func_15123934(struct108 *, s32, s32, s32, s32);
s32 func_151239CC(struct108 *, s32);
void func_15124B18(struct108 *);
void func_151254F4(struct108 *, s32);

extern u8 D_800CC335;
void func_15123070(struct108 *);
u8 *func_15083E90(u8);

/* Handle the two script gates and the camera's slot 3 transition. */
void func_150C7E00(struct108 *camera) {
    s32 active;
    s32 target;
    s32 alternate;
    f32 distance, fraction;
    u8 *source;

    active = func_1509BE40(0, func_1509BE40(0, 0x2010, 0xB7) | 0x2000, 0xBC);
    target = func_1509BE40(0, 0x2000, 0xBB);
    alternate = func_1509BE40(0, func_1509BE40(0, 0x2010, 0xB7) | 0x2000, 0xBB);
    if (!func_1509BE40(0, 0x5071, 0x1A)) {
        if (target != -1 && !active) {
            if (func_15123934(camera, camera->unk2C, 0, camera->unk134, 3)) {
                camera->unk84 |= 0x1000000;
                func_151254F4(camera, D_800CC335 - 1);
                camera->unk674 = 0.0f;
            }
        } else if (target != -1 && active) {
            func_151239CC(camera, 2);
            if (func_15123934(camera, 8, 0, camera->unk134, 3)) {
                func_151254F4(camera, D_800CC335 - 1);
                camera->unk84 &= ~4;
                camera->unk674 = 0.0f;
                func_15123070(camera);
            }
            camera->unk5F0 |= 0x200;
            camera->unk34C = camera->unk348 = 500.0f;
            camera->unk374 = 800.0f;
        } else {
            if (func_151239CC(camera, 3)) {
                func_151254F4(camera, 0);
                camera->unk84 &= ~0x1000000;
                ((u8 *)camera->unk3D4)[0x198] = 0;
                camera->unk73C = 0;
                if (!camera->unk6C8) camera->unk674 = 0.0f;
            }
            camera->unk5F0 &= ~0x200;
        }
        return;
    }

    /* The second gate blends camera settings over distances 300 to 1200. */
    if (!func_1509BE40(0, 0x5072, 0x1A)) {
        if (*camera->unk36C & 4) camera->unk190 = 20.0f;
        if (!func_1509BE40(0, 0x2000, 0x93)) {
            camera->unk190 = 0.0f;
            return;
        }
        func_1509BFB0(1, 0x9000, 0x17, func_1509BE40(1, func_1509BE40(0, 0x2011, 0xB7) | 0x2000, 0x9C, 0x2000));
        distance = (func_1509BE40(1, func_1509BE40(0, 0x2011, 0xB7) | 0x2000, 0x9A, 0x2000) - 300.0f) / 900.0f;
        fraction = distance < 0.0f ? 0.0f : (distance > 1.0f ? 1.0f : distance);
        if (!active) {
            camera->unk348 = camera->unk34C = 200.0f;
            camera->unk190 = 100.0f;
        } else {
            camera->unk190 = 103.0f * fraction + D_800A04E0;
            camera->unk374 = 224.0f * fraction + D_800A04E4;
            camera->unk348 = camera->unk34C = 231.0f * fraction;
        }
        func_1509BFB0(2, 0x9000, 6, 1, 0x20000);
        func_1509BFB0(2, 0x9000, 6, 0, 4);
        if (alternate != -1) camera->unk670 = 0.0f;
        D_80088800 = 0;

        /* Copy the source position only while the destination is enabled. */
        if ((camera->unk5F0 & 4) && (source = func_15083E90(16)) && ((u8 *)camera->unk3D0)[0x65]) {
            *(f32 *)((u8 *)camera->unk3D0 + 0x14) = *(f32 *)(source + 0x14);
            *(f32 *)((u8 *)camera->unk3D0 + 0x18) = *(f32 *)(source + 0x18);
            *(f32 *)((u8 *)camera->unk3D0 + 0x1C) = *(f32 *)(source + 0x1C);
        }
        if (func_151239CC(camera, 3)) {
            camera->unk5F0 &= ~0x200;
            func_151254F4(camera, 0);
            camera->unk84 &= ~0x1000000;
            ((u8 *)camera->unk3D4)[0x198] = 0;
            camera->unk73C = 0;
            if (!camera->unk6C8) {
                f32 reset = 0.0f;
                camera->unk674 = reset;
            }
        }
    } else if (func_151239CC(camera, 3) || !D_80088800) {
        camera->unk84 |= 4;
        D_80088800 = 1;
        func_151254F4(camera, 0);
        ((u8 *)camera->unk3D4)[0x198] = 0;
        camera->unk73C = 0;
        camera->unk1B4 = 3;
        func_15124B18(camera);
        camera->unk190 = 0.0f;
        if (!camera->unk6C8) camera->unk674 = 0.0f;
    }
    if (*camera->unk36C & 4) camera->unk190 = 0.0f;
}
