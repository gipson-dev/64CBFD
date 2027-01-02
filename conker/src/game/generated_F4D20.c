#include <ultra64.h>
#include "structs.h"
extern struct108 *D_800DBFF0;
extern s32 D_800887F4;
extern f32 D_800A04D0, D_800A04D4;
void func_1000D96C(s32, s32, s32);
void func_1000DE1C(s32, s32);
s32 func_150ADA20(void);
f32 func_150489B0(u8);
f32 func_15048A40(u8);
void func_15179FE0(u8, s16, s16, s16, s8, u16, u16, u8, u8, u8, s32);

extern u8 *D_800D2E4C;
extern u8 *D_800DBEF4;
void func_151150BC(u8 *);
void func_15116110(u8 *);
void func_1511650C(s32 arg0, s32 arg1, s32 arg2, f32 arg3);
u8 *func_15083E90(s32);

/* Non-matching placeholders for the text-only asm slice asm/F4D20.s. */

void func_150C7870(s32 arg0) {
    if ((D_800D2E4C[0xA] & 8) == 0) {
        if ((D_800DBEF4[0x73] & 4) == 0) {
            func_1511650C(arg0, 1, 0x353, 1000.0f);
        } else {
            func_1511650C(arg0, 1, 0x43, 400.0f);
        }
    }
}

void func_150C78E0(u8 *actor) {
    u8 *state;

    if (!(actor[0x73] & 4)) {
        state = D_800DBEF4;
        /* Negate the upper half modulo 2^16, including 0x8000. */
        *(u32 *)(actor + 0x3C) =
            -(*(u32 *)((state += 0x1E0) + 0x3C) & 0xFFFF0000U) & 0xFFFF0000U;
        func_151150BC(actor);
    }
}

/* Use the fourth scene record's signed high half as the angular rate. */
void func_150C7930(u8 *record) {
    u8 *source = D_800DBEF4 + 0x1E0;

    *(u32 *)(record + 0x3C) = *(u32 *)(source + 0x3C) & 0xFFFF0000;
    func_151150BC(record);
}

void func_150C7968(u8 *actor) {
    func_15116110(actor);
    if (!(actor[0x73] & 4)) {
        u8 *record = *(u8 **)(actor + 0x7C);
        u8 *state = D_800DBEF4;
        /* Read the signed field in the second 0x1E0-byte block. */
        s16 value = *(s16 *)((state += 0x1E0) + 0x3C);

        if (record != NULL) {
            record[0x13] = value >> 4;
        }
    }
}

/* Update the region transition and occasionally spawn a moving piece. */
void func_150C79BC(s32 view) {
    s32 x;
    s32 y;

    x = (s32)((u32)(s32)D_800DBFF0[view].unk2F8 + 2418);
    y = D_800DBFF0[view].unk2FC;
    {
        s32 z = (s32)((u32)(s32)D_800DBFF0[view].unk300 - 1775);
        if ((s32)((u32)y - 2500) >= -199 &&
            (s32)((u32)x * (u32)x + (u32)z * (u32)z) < 1440000) {
            if (D_800887F4 == 0) {
                func_1000D96C(95, 15, 6);
                func_1000DE1C(16, 4);
                D_800887F4 = 1;
                y = D_800DBFF0[view].unk2FC;
            }
        } else if (D_800887F4 != 0) {
            func_1000D96C(15, 95, 4);
            func_1000D96C(16, 0, 3);
            D_800887F4 = 0;
            y = D_800DBFF0[view].unk2FC;
        }
        if ((s32)((u32)y - 1583) < 0 &&
            (s32)((u32)x * (u32)x + (u32)z * (u32)z) < 810000 &&
            ((u32)func_150ADA20() & 0xFFFF) < 8192U) {
            s32 radius;
            f32 distance;
            u8 angle;

            radius = (u32)func_150ADA20() % 900;
            angle = func_150ADA20();
            distance = radius;
            x = func_150489B0(angle) * distance + D_800A04D0;
            z = func_15048A40(angle) * distance + D_800A04D4;
            func_15179FE0((u8)(s32)((f32)((u32)(func_150ADA20() & 0xFFFF) * 2) *
                                  (1.0f / 65536.0f)),
                          x, 1583, z, 7, 1200, 37, 10, 30, 3, 8);
        }
    }
}

u8 *func_151149AC(u8);

/* Patch the sentinel record with the wrapped object-relative angle. */
void func_150C7C90(u8 *actor) {
    s32 index;
    u8 *record;
    s32 angle;

    if (*(s32 *)(actor + 0x7C) == 0) {
        record = *(u8 **)(actor + 0x1C);
        index = 0;
        while (*(s8 *)(record + (index << 3)) != -14) {
            index++;
        }
        *(s32 *)(actor + 0x7C) = index;
    }
    index = *(s32 *)(actor + 0x7C);
    record = *(u8 **)(actor + 0x1C) + index * 8;
    angle = -669 - *(s16 *)(func_151149AC(*(u32 *)(actor + 0x3C) & 0xFF) + 0x12);
    if (*(u32 *)(actor + 0x3C) & 0x8000) {
        angle = 836 - angle;
    }
    while (angle < 0) {
        angle += 1024;
    }
    while (angle >= 1024) {
        angle -= 1024;
    }
    *(u32 *)record &= ~0xFFF;
    *(u32 *)record |= angle;
}

void func_150C7D7C(u8 *destination) {
    u8 *source = func_15083E90(0xC);

    *(s16 *)(destination + 0x10) = *(f32 *)(source + 0x14) - 30.0f;
    *(s16 *)(destination + 0x12) = *(f32 *)(source + 0x18) + 50.0f;
    *(s16 *)(destination + 0x14) = *(f32 *)(source + 0x1C) + 30.0f;
}
