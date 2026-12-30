#include <ultra64.h>
#include "structs.h"

extern s32 D_80088710;
extern f32 D_8009FCF0, D_8009FCF4;
s32 func_1509BE40(s32 count, ...);
s32 func_1509BFB0(s32 count, ...);
s32 func_15123934(struct108 *, s32, s32, s32, s32);
s32 func_151239CC(struct108 *, s32);
void func_15124B18(struct108 *);

void func_151254F4(struct108 *, s32);

/* Select the active script target, then update the actor's slot 3 state. */
void func_150B67E0(struct108 *actor) {
    s32 i;
    s32 active;
    s32 target;

    if (!func_1509BE40(0, 0x503C, 0x1A)) {
        if (func_15123934(actor, actor->unk2C, 0, 0, 0)) {
            actor->unk84 |= 0x20000;
            actor->unk84 &= ~4;
            actor->unk1B4 = 3;
            func_15124B18(actor);
            actor->unk23C = 1;
        }
        actor->unk374 = D_8009FCF0;
        actor->unk348 = 450.0f;
        actor->unk34C = 450.0f;
    } else {
        func_1509BFB0(0, 0x4000, 0);
        if (actor->unk2C == 1 && func_151239CC(actor, 0)) {
            actor->unk1B4 = 2;
            func_15124B18(actor);
        }
        if (func_1509BE40(1, 0x4024, 6, 0x2000)) {
            D_80088710 = 0x9003;
        } else if (func_1509BE40(1, 0x4025, 6, 0x2000)) {
            D_80088710 = 0x9009;
        } else if (func_1509BE40(1, 0x4026, 6, 0x2000)) {
            D_80088710 = 0x900A;
        } else if (func_1509BE40(1, 0x4027, 6, 0x2000)) {
            D_80088710 = 0x900B;
        }
        if (D_80088710 != 999) {
            func_1509BFB0(5, 0x4000, 4, 2, 0, D_80088710 & 0xFFF, 0, 0);
        }
        /* Explicit loop test keeps IDO register allocation across the script probes. */
        for (i = 0; (i < 3) != 0; i++) {
            if (func_1509BE40(1, 0x400C + i, 6, 0x2000) || func_1509BE40(1, 0x4014, 6, 0x2000)) {
                func_1509BFB0(1, 0x2000, 0x3B, 2);
            }
        }
        if (func_1509BE40(1, 0x4000, 6, 0x2000)) {
            func_1509BFB0(2, 0x9000, 6, 1, 0x80000);
            func_1509BFB0(1, 0x9000, 0x10, 0x55);
        } else {
            func_1509BFB0(2, 0x9000, 6, 0, 0x80000);
            func_1509BFB0(1, 0x9000, 0x10, 0);
        }
    }

    active = func_1509BE40(0, func_1509BE40(0, 0x200A, 0xB7) | 0x2000, 0xBC);
    target = func_1509BE40(0, 0x2000, 0xBB);
    if (active && target != -1) {
        actor->unk5F0 |= 0x100;
    } else {
        actor->unk5F0 &= ~0x100;
    }
    if (active && target != -1) {
        if (func_15123934(actor, actor->unk2C, 0, 0, 3)) {
            actor->unk84 |= 0x100002;
            actor->unk674 = 0.0f;
            func_151254F4(actor, ((u8 *)actor->unk3D0)[0x65] - 1);
            actor->unk134 = 0;
        }
        actor->unk374 = D_8009FCF4;
        actor->unk34C = actor->unk348 = 450.0f;
        actor->unk190 = (*actor->unk36C & 4) ? 0.0f : 135.0f;
    } else if (func_151239CC(actor, 3)) {
        func_151254F4(actor, actor->unk23D);
        actor->unk674 = 0.0f;
        actor->unk190 = 0.0f;
    }
}
