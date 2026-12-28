#include <ultra64.h>

/* Actor bone commands and matrix updates from asm/61490.s. */

s32 func_1502DB20(s32 type);

extern u8 D_800BE616;
void func_15036310(s32, s32, s32, s32);
void func_15034EB4(u8 *, s32, s32);
void func_150F1A00(u8 *);
void func_150DFDA4(u8 *);

extern u8 D_800CC2D4[];
void func_1503B9BC(s32 index);

extern u8 D_800CC2D0[];
u8 *func_150341BC(u8 *, s32);
u8 *func_150D8590(u16 *, s32);
u8 *func_150344A0(u8 *, s32);
u8 *func_150B58F0(u8 *, s32);
u8 *func_150F1B48(u8 *, s32);
u8 *func_15034420(u8 *, s32);
u8 *func_150BE438(u8 *, s32);
u8 *func_15034340(u8 *, s32);
u8 *func_150343B0(u8 *, s32);
s32 func_1503DA3C(s32, u32);
s32 func_15034860(u8 *, u8 *, s32, s32);
extern u8 D_800C3E78[];
extern u8 D_800BEAC0;
extern s32 D_800D121C;

void func_15033FE0(u8 *output, s32 slot) {
    u8 *actor = D_800CC2D0 + (u32)slot * 0x32C;
    s32 first;
    u8 *cursor = output;
    s32 type;
    s32 second;

    if (*(u32 *)(actor + 0x1D4) == 0) {
        *(s16 *)output = 0x1000;
        return;
    }
    if (*(s32 *)actor == 1) {
        cursor = func_150341BC(output, slot);
    } else {
        type = actor[4];
        switch (type) {
            case 0x2B:
                cursor = func_150D8590((u16 *)output, slot);
                break;
            case 0x28:
            case 0x77:
                cursor = func_150344A0(output, slot);
                break;
            case 0x4B:
                cursor = func_150B58F0(output, slot);
                break;
            case 0x7B:
                cursor = func_150F1B48(output, slot);
                break;
            case 0x8A:
                cursor = func_15034420(output, slot);
                break;
            case 0x21:
                cursor = func_150BE438(output, slot);
                break;
            case 0x98:
                cursor = func_15034340(output, slot);
                break;
            case 0x5A:
            case 0x74:
            case 0x7A:
            case 0x8D:
                cursor = func_150343B0(output, slot);
                break;
        }
    }
    first = func_1503DA3C(actor[4], 0);
    second = func_1503DA3C(actor[4], 1);
    cursor = (u8 *)func_15034860(cursor, actor, first, second);
    *(s16 *)cursor = 0x1000;
}

u8 *func_150341BC(u8 *cursor, s32 slot) {
    u8 *actor = D_800CC2D0 + ((u32)slot * 203U << 2);
    u8 *attached = *(u8 **)(actor + 0x31C);
    s16 amount;
    s32 extra;

    if (attached != NULL && (*(u16 *)(actor + 0x2F8) & 0x80) == 0) {
        amount = (s32)(*(f32 *)(actor + 0x54) * (65536.0f / 360.0f));
        if (*(u16 *)(actor + 0x84) != 0x42 && *(u16 *)(actor + 0x84) != 0x14 && *(u16 *)(actor + 0x84) != 0x76) {
            if (attached[0x78] == 10) {
                extra = 0;
            } else {
                extra = 4;
            }
            *(s16 *)cursor = 6 + extra;
            *(s16 *)(cursor + 2) = amount;
            cursor += 4;
        } else {
            *(s16 *)cursor = 10;
            *(s16 *)(cursor + 2) = amount;
            cursor += 4;
            *(s16 *)cursor = 4;
            *(s16 *)(cursor + 2) = -amount;
            cursor += 4;
        }
    }
    if (*(s8 *)(actor + 0x1D1) != 0) {
        *(s16 *)cursor = 6;
        cursor += 4;
        *(s16 *)(cursor - 2) = *(s8 *)(actor + 0x1D1) * 200;
    }
    if (*(u8 **)(D_800CC2D0 + D_800C3E78[0] * 0x32C + 0x31C) != NULL &&
        *(s16 *)(*(u8 **)(D_800CC2D0 + D_800C3E78[0] * 0x32C + 0x31C) + 0x12) != 0) {
        *(s16 *)cursor = 8;
        cursor += 4;
        *(s16 *)(cursor - 2) = -*(s16 *)(*(u8 **)(D_800CC2D0 + D_800C3E78[0] * 0x32C + 0x31C) + 0x12);
    }
    return cursor;
}

u8 *func_15034340(u8 *arg0, s32 arg1) {
    s8 *record = (s8 *)&D_800CC2D0[arg1 * 0x32C];

    if (record[0x1D1] != 0) {
        *(s16 *)arg0 = 6;
        arg0 += 4;
        *(s16 *)(arg0 - 2) = record[0x1D1] * 200;
    }

    return arg0;
}

/* This selector has its own entry even though it emits the same command as func_15034340. */
u8 *func_150343B0(u8 *cursor, s32 slot) {
    s8 *actor = (s8 *)&D_800CC2D0[slot * 0x32C];

    if (actor[0x1D1] != 0) {
        *(s16 *)cursor = 6;
        cursor += 4;
        *(s16 *)(cursor - 2) = actor[0x1D1] * 200;
    }
    return cursor;
}

extern u8 D_800CC5B4[];

/* Split the mounted gun rotation between bones 0 and 24 after narrowing. */
u8 *func_15034420(u8 *cursor, s32 slot) {
    s16 angle = (s32)(*(s32 *)&D_800CC5B4[slot * 0x32C] * (65536.0f / 3600.0f));
    s16 first;

    first = angle >> 4;
    angle -= first;
    *(s16 *)cursor = 0;
    *(s16 *)(cursor + 2) = first;
    *(s16 *)(cursor + 4) = 24;
    *(s16 *)(cursor + 6) = angle;
    return cursor + 8;
}

/* Apply the two signed components in reverse order, negating the second command. */
u8 *func_150344A0(u8 *cursor, s32 slot) {
    f32 scale = 65536.0f / 18000.0f;
    s32 component;

    *(s16 *)cursor = 18;
    component = *(s16 *)(D_800CC2D0 + slot * 0x32C + 0x2E6);
    *(s16 *)(cursor + 2) = (s32)(component * scale);
    *(s16 *)(cursor + 4) = 14;
    component = -*(s16 *)(D_800CC2D0 + slot * 0x32C + 0x2E4);
    *(s16 *)(cursor + 6) = (s32)(component * scale);
    return cursor + 8;
}

void func_1503453C(s32 index) {
    switch (D_800CC2D4[(u32)index * 0x32C]) {
        case 0:
        case 1:
        case 2:
        case 3:
        case 4:
        case 0x80:
        case 0xB0:
            func_1503B9BC(index);
            break;
    }
}

void func_150345E4(s32 index) {

    if (*(u32 *)((D_800CC2D0 + (u32)index * 0x32C) + 0x1D4) == 0) {
        return;
    }
    if (*(s32 *)(D_800CC2D0 + (u32)index * 0x32C) == 1 || (D_800CC2D0 + (u32)index * 0x32C)[5] == 7) {
        func_1503453C(index);
    }
    if (*(s32 *)(D_800CC2D0 + (u32)index * 0x32C) == 0x22) {
        func_1503453C(index);
    }
    switch ((s32)(D_800CC2D0 + (u32)index * 0x32C)[4]) {
        case 4:
            if (D_800BE616 == 0) {
                func_15036310(0, index, 9, 0);
                func_15036310(0, index, 4, 0);
            }
            break;
        case 0x70:
            func_15034EB4((D_800CC2D0 + (u32)index * 0x32C), 10, 11);
            break;
        case 0x7B:
            func_150F1A00((D_800CC2D0 + (u32)index * 0x32C));
            break;
        case 0x60:
            func_150DFDA4((D_800CC2D0 + (u32)index * 0x32C));
            break;
    }
}

void func_15034728(u8 *actor) {
    s32 last;
    s32 bone;
    s32 row;
    s32 offset;
    u32 buffer;

    if (*(u32 *)(actor + 0x1D4) == 0 || *(u32 *)(actor + 0x9C) == 0) {
        return;
    }
    last = (s32)((u32)func_1502DB20(actor[4]) - 1);
    buffer = *(u32 *)(actor + 0x1D4);
    bone = 31;
    if (last < 31) {
        bone = last;
    }
    /* Clear only the 3x3 basis. Recheck the live mask for each bone. */
    for (; bone >= 0; bone--) {
        if (*(u32 *)(actor + 0x9C) & (1U << bone)) {
            u32 matrix;
            row = 0;
            matrix = buffer + bone * 64;
            for (; row < 3; row++) {
                u32 vector = row << 4;
                vector = matrix + vector;
                for (offset = 0; offset < 12; offset += 4) {
                    *(f32 *)(vector + offset) = 0.0f;
                }
            }
        }
    }
}

void func_150347E8(void) {
    u8 *record = D_800CC2D0;

    if (D_800BEAC0 == 0) {
        u8 *end = (u8 *)&D_800D121C;

        do {
            if ((*(s32 *)record != 0) && (*(s32 *)(record + 0x9C) != 0)) {
                func_15034728(record);
            }
            record += 0x32C;
        } while (record != end);
    }
}
