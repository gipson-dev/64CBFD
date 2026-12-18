#include <ultra64.h>
#include "structs.h"

s32 func_1509F850() {
    return 0;
}

extern u8 *D_800D2E4C;
extern s32 D_800BE9F0, D_800BE9F8, D_800E9D00, D_800D3840;
extern s8 D_8008FD8C, D_80087270[], D_800BE3DF, D_8008FD90, D_800E0BB1;
extern u8 D_800BE3E0, D_800E0B94, D_800D2E40;
extern u16 D_800D18A0, D_8008FDBC, D_800BE930[], D_800BE918[][3];

struct249 *func_1509B704(s16);
s32 func_151E5F64(s32);
f32 func_150ADA68(void);
s32 func_1517EFAC(s32);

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
