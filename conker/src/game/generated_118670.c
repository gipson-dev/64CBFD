#include <ultra64.h>
#include "structs.h"

extern s32 D_80088A90;
extern f32 D_800A1480;

void func_1509BFB0(s32 count, s32 selector, s32 value, ...);
s32 func_15123934(struct108 *actor, s32 state, s32 a, s32 b, s32 slot);
s32 func_151239CC(struct108 *actor, s32 slot);
s32 func_1509BE40(s32 count, ...);
void func_151254F4(struct108 *actor, s32 index);

/* Save or restore state slot 3 and keep the script selectors synchronized. */
void func_150EB1C0(struct108 *actor) {
    s32 enabled;
    s32 active;

    enabled = func_1509BE40(0, func_1509BE40(0, 0x2006, 0xB7) | 0x2000, 0xBC);
    active = func_1509BE40(0, 0x2000, 0xBB);
    if (enabled && active) {
        func_1509BFB0(0, 0x405D, 1);
        func_1509BFB0(0, 0x405E, 1);
        func_1509BFB0(0, 0x405F, 1);
        func_1509BFB0(0, 0x4060, 1);
        func_1509BFB0(0, 0x4061, 1);
        if (actor->unk2C != 0x100 && !actor->unk6C8) {
            if (func_15123934(actor, 8, 0, 0, 3)) {
                actor->unk84 |= 0x1100004;
                actor->unk84 &= ~2;
                actor->unk674 = 0.0f;
                func_151254F4(actor, actor->unk3D0->unk65 - 1);
                actor->unk5F0 |= 0x10;
            }
            actor->unk374 = D_800A1480;
            actor->unk190 = 180.0f;
            actor->unk348 = 320.0f;
            actor->unk34C = 320.0f;
            actor->unk134 = 0;
            D_80088A90 = 1;
            func_1509BFB0(0, 0x405C, 0);
        }
    } else {
        if (func_151239CC(actor, 3)) {
            actor->unk190 = 0.0f;
            func_151254F4(actor, actor->unk23D);
            actor->unk5F0 &= ~0x10;
            actor->unk674 = 0.0f;
            D_80088A90 = 0;
        }
        func_1509BFB0(0, 0x405C, 1);
        func_1509BFB0(0, 0x405D, 0);
        func_1509BFB0(0, 0x405E, 0);
        func_1509BFB0(0, 0x405F, 0);
        func_1509BFB0(0, 0x4060, 0);
        func_1509BFB0(0, 0x4061, 0);
        if (func_1509BE40(1, 0x4040, 6, 0x9000)) {
            actor->unk84 |= 0x80;
        } else {
            actor->unk84 &= ~0x80;
        }
    }
}
