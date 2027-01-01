#include <ultra64.h>
#include "structs.h"

extern u8 *D_800D2E4C;
extern s32 D_800BE9F0, D_800BE9F8, D_800E9D00, D_800D3840;
extern s8 D_8008FD8C, D_80087270[], D_800BE3DF, D_8008FD90, D_800E0BB1;
extern u8 D_800BE3E0, D_800E0B94, D_800D2E40;
extern u16 D_800D18A0, D_8008FDBC, D_800BE930[], D_800BE918[][3];

struct249 *func_1509B704(s16);
s32 func_151E5F64(s32);
f32 func_150ADA68(void);
s32 func_1517EFAC(s32);

extern u8 D_80087410[], D_800D2E43, D_800D2E44, D_800D2E69, D_800D2E60[], D_800DDE38;
extern s32 D_800D2F58, D_800D2E48, D_80082FA0, D_800BE9F4;
extern u32 D_800D3000, D_800D3004, D_800D2120, D_800D2124;
extern struct127 D_800CC2D0[];
struct248 *func_1509B5AC(s32, s32);
void func_150AE280(void);
void func_1501C730(s32, s32, s32, s32, s32);
void func_15172E7C(struct127 *, s32, s32);
void func_151E53E8(s32);
void func_151E8214(void);
void func_151E4DC4(void);
void func_1517EE40(s32, s32, s32, s32, s8, s32);
void func_15042E3C(s32, ...);

/* Script actions. The clear paths intentionally retain only low bits
 * before applying the selected bit mask. */
s32 func_1509F850(s32 index, s32 command, s32 *args) {
    struct249 *clearRecord, *activateRecord, *resetRecord, *markRecord, *exitRecord;
    u32 stamp;
    s32 i;
    switch (command) {
        case 2:
            clearRecord = func_1509B704(index);
            D_800D2E4C[index >> 3] &= 7 & (1 << (index & 7));
            D_800D2F58 = 1;
            D_800D2E43 = 1;
            if (!clearRecord) return 0;
            clearRecord->unk0 |= 0x8000;
            return 1;
        case 1:
            if (D_80087410[1]) {
#if defined(__sgi) && !defined(__GNUC__)
consumeScriptFlag:
#endif
                D_80087410[1] = 0;
                return 0;
            }
            D_800D2E4C[index >> 3] |= 1 << (index & 7);
            D_800D2F58 = 1;
            D_800D2E43 = 1;
            /* fall through */
        case 3:
            activateRecord = func_1509B704(index);
            if (!activateRecord) return 0;
            activateRecord->unk0 |= 0x8000;
            if (index == D_800D2E48) {
                func_150AE280();
                return 0;
            }
            return 1;
        case 5:
            resetRecord = func_1509B704(index);
            if (!resetRecord) return 0;
            bzero((u8 *)resetRecord + ((u16 *)resetRecord)[5], ((u16 *)resetRecord)[3]);
            break;
        case 4:
            markRecord = func_1509B704(index);
            if (markRecord) {
                markRecord->unk0 |= 0x4000;
                return 1;
            }
            break;
        case 6:
            func_1509B5AC(index, 0);
            break;
        case 7:
            if (D_800D3840 == 4) func_1501C730(2, args[2], args[3], 0, 0);
            break;
        case 8:
            if (D_800D3840 == 4) func_15172E7C(D_800CC2D0, args[2] & 0xFFF, args[3] & 0xFFF);
            break;
        case 9:
            D_800D2E69 = 1;
            if (args[2]) D_800D2E60[args[3] >> 3] |= 1 << (args[3] & 7);
            else D_800D2E60[args[3] >> 3] &= 7 & (1 << (args[3] & 7));
            D_800D2E43 = 1;
            break;
        case 10:
            func_151E53E8(args[2]);
            break;
        case 11:
            exitRecord = func_1509B704(index);
            D_800D2E4C[index >> 3] |= 1 << (index & 7);
            D_800D2F58 = 1;
            D_800D2E43 = 1;
            if (!exitRecord) return 0;
            exitRecord->unk0 |= 0x8000;
            func_151E53E8(0);
            func_150AE280();
            break;
        case 12:
            if (args[2] < 0) {
                stamp = osGetCount();
                D_800D3000 = stamp;
                D_800D3004 = stamp;
            } else {
                osGetCount();
                D_800D3000 = osGetCount();
                return 0;
            }
            break;
        case 13:
            D_800DDE38 = 1;
            break;
        case 14:
            D_800E9D00 |= args[2];
            break;
        case 15:
            if (args[3] == 0) D_800D2120 &= ~(1U << args[2]);
            else D_800D2124 &= ~(1U << args[2]);
            break;
        case 16:
            if (args[3] == 0) D_800D2120 |= 1U << args[2];
            else D_800D2124 |= 1U << args[2];
            break;
        case 17:
            func_1517EE40(0, 0, 0, 0, 1, 0);
            break;
        case 18:
            for (i = 0; i <= D_80082FA0; i++) func_1517EE40(args[2], args[3], args[4], args[5], args[6], i);
            break;
        case 19:
            D_800BE3DF = args[2];
            D_800BE3E0 = args[3];
            D_800BE9F4 = D_800BE3DF;
            break;
        case 20:
            func_151E8214();
            break;
        case 21:
            func_151E4DC4();
            break;
        case 22:
            func_15042E3C((s32)"%d", args[2]);
            break;
        case 23:
            if (args[2]) D_800D2E44 = 1;
            else D_800D2E44 = 0;
            break;
    }
    return 0;
}

/* Evaluate script queries 26 through 45. Weighted selection keeps the
 * inclusive threshold and skips zero weights at the boundary. */
s32 func_1509FE0C(s32 index, s32 query, s32 *args) {
    s32 result = 0;
    s32 i, mask;
    s32 j;
    s32 total, threshold;
    struct249 *record;
    switch (query) {
        case 26:
            return D_800D2E4C[index >> 3] & (1 << (index & 7));
        case 27:
            return *(u16 *)func_1509B704(index)->pad2;
        case 28:
            return D_800BE9F0;
        case 29:
            mask = 0;
            for (i = 0; i < D_8008FD8C; i++) {
                if (D_80087270[i] != 10) mask |= 1 << i;
            }
            mask &= ~D_800D18A0;
            return mask;
        case 30:
            return func_151E5F64(args[2]);
        case 31:
            return D_800BE9F8;
        case 32:
            return D_800BE3DF;
        case 33:
            return D_800BE3E0;
        case 34:
            total = 0;
            for (j = 0; j < args[2]; j++) total += args[j + 3];
            threshold = func_150ADA68() * total;
            total = 0;
            for (j = 0; j < args[2]; j++) {
                total += args[j + 3];
                if (total >= threshold && args[j + 3] != 0) return j;
            }
            return args[2] - 1;
        case 35:
            return D_8008FD90;
        case 36:
            return D_800E0BB1;
        case 37:
            return D_8008FDBC & 0x10;
        case 38:
            return D_8008FD8C;
        case 39:
            return D_800BE930[args[2]];
        case 40:
            return D_800BE918[args[2]][0];
        case 41:
            return D_800E0B94 == 2;
        case 42:
            return args[2] & D_800E9D00;
        case 43:
            record = func_1509B704(index);
            if (record) return (record->unk0 & 0x2000) == 0;
            return 0;
        case 44:
            return func_1517EFAC(D_800D3840 == 3 ? args[2] : 0);
        case 45:
            return D_800D2E40;
    }
    return result;
}
