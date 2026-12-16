#include <ultra64.h>

#include "functions.h"

/* This file initializes the first two words of the height table directly. */
extern s32 D_800D3300[];
extern u32 D_8003809C;
extern u16 D_80091D20[];
extern s32 D_800B0E00[];
extern u32 **D_800B0E30;
extern u8 *D_800B0E34;
extern s32 D_800B0E58[7762];
extern u16 D_800B87A0[];
extern u8 D_800BC448[];
extern s32 D_800BE9F0;
extern s32 D_800D2C2C;
extern u8 D_800D2C68;
extern s32 D_800D3668;
extern s32 D_800D366C;
extern s32 D_800D9F58;
extern s32 D_800D9F5C;
extern u8 D_800D9F60;
extern s16 D_800DBE2A;
extern s16 D_800DBE2C;
extern s32 D_800DBE38;
extern s32 D_800DBE3C;
extern s32 D_800DBE5C;
extern u8 D_800DBE62;
extern s32 D_800DBEF0;
extern struct131 *D_800DBEF4;

/* Generated placeholder declarations. */
void func_15003120(s32 index, u32 offset, u32 *records);
s32 func_150031EC();
void func_15003570(void);
void func_15003668(s32);
/* End generated placeholder declarations. */

void *allocate_memory(s32, s32, s32, s32);
extern u8 D_1A37E0;

/* Install a record list and relocate its two address fields in place. */
void func_15003120(s32 index, u32 offset, u32 *records) {
    s32 count;

    D_800B0E30[index] = records;
    D_800B0E34[index] = 0;
    if (records != 0) {
        D_800B0E30[index] = (u32 *)((u32)D_800B0E30[index] + offset);
        for (count = 0; D_800B0E30[index][count * 3] != 0; count++) {
            D_800B0E30[index][count * 3] += offset;
            D_800B0E30[index][count * 3 + 1] += offset;
        }
        D_800B0E34[index] = count;
    }
}

/* Non-matching C placeholders for asm/nonmatchings/game_305D0/func_150031EC.s. */
s32 func_150031EC() {
    return 0;
}

s32 func_150034B4(void) {
      s32 i;

      for (i = 0; i < 7762; i++) {
          D_800B0E58[i] = -1;
          D_800BC448[i] = 0;
      }

      D_800D9F58 = 0xFFFF; // -1 s16?
      D_800D9F5C = -1;

      if ((D_800BE9F0 != 1) && (D_800BE9F0 != 50)) {
          D_800D9F60 = 0;
      } else {
          D_800D9F60 = 1;
      }
}

/* Read each aligned resource header and publish its truncated extent. */
void func_15003570(void) {
    u8 *buffer;
    u8 *header;
    u16 *length;
    u16 *extent;
    u16 *end;
    u32 source;
    u32 skip;
    u32 value;
    u32 amount;

    buffer = allocate_memory(16, 1, 2, 0);
    source = (u32)&D_1A37E0;
    length = D_80091D20;
    extent = D_800B87A0;
    end = D_800B87A0 + 7762;
    do {
        if (source & 1) {
            source--;
            skip = 1;
        } else {
            skip = 0;
        }
        func_10004514(source, buffer, 16, 1);
        header = buffer + skip;
        value = ((u32)header[0] << 24) + ((u32)header[1] << 16) + ((u32)header[2] << 8) + header[3];
        amount = *length + skip;
        *extent++ = value;
        length++;
        source += amount;
    } while (extent != end);
    func_10004074(buffer);
}


void func_15001460(s32);
void func_15002754(void);
s32 func_15002878(void);
void func_1510F800(s32);

/* Collect record resources, then record each object's start and consumed count. */
void func_15003668(s32 unused) {
    s32 i;
    u32 start;
    u32 size;

    D_800DBE62 = 0;
    func_15001970();
    D_800D2C68 = 0;
    func_150026C4(0);
    func_15002724(D_800B0E00[0]);
    func_15002754();
    func_15001460(D_800B0E00[0]);
    func_150026E8(0);
    func_150026C4(1);
    func_15002724(D_800B0E00[3]);
    func_15002754();
    func_15001460(D_800B0E00[3]);
    func_150026E8(1);

    func_150026C4(2);
    for (i = 0; i < D_800DBEF0; i++) {
        if (((u8)D_800DBEF4[i].unk4F & 0x60) != 0x20) {
            func_15002724(D_800DBEF4[i].unk1C);
        }
    }
    func_15002754();
    D_800D2C68 = 1;
    D_800D2C2C = 0;
    for (i = 0; i < D_800DBEF0; i++) {
        if (((u8)D_800DBEF4[i].unk4F & 0x60) != 0x20) {
            start = D_800DBE38;
            D_800DBEF4[i].unk58 = start;
            func_15001460(D_800DBEF4[i].unk1C);
            D_800DBEF4[i].unk56 = (u32)D_800DBE38 - start;
        } else {
            D_800DBEF4[i].unk58 = 0;
            D_800DBEF4[i].unk56 = 0;
        }
    }
    func_150026E8(2);
    D_800D2C68 = 0;
    D_800D3300[0] = 0;
    D_800D3300[1] = (u32)D_800DBE3C << 8;
    func_1510F800(0);
    size = ((u32)func_15002878() + 7) & ~7;
    D_800D3668 = D_8003809C;
    D_800D366C = D_800D3668 + size;
    func_1510F800(2);
}

void func_150038A0(void) {
    func_15001A08();
    func_15001BC8(0, &D_800DBE2A, &D_800DBE2C);
    func_15001BC8(1, 0, 0);
    func_15001CEC(2);
    func_1510F800(0);
    func_150025FC();
    D_800DBE62 = (u8)1;
}

s32 func_1500390C(s32 arg0) {
    s32 i;

    for (i = 0; i < 7762; i++) {
        if (arg0 == D_800B0E58[i]) {
            return i;
        }
    }
    return -1;
}

void func_150039B0(s32 arg0) {
}

void func_150039BC(s32 arg0) {
    D_800DBE5C = arg0;
    if (D_800DBE5C) {
        D_800DBE5C += 8;
    }
}
