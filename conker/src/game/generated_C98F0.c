#include <ultra64.h>

#include "structs.h"

extern struct108 *D_800DBFF0;
struct127 *func_1505EEF4(s32);
void func_15022190(s16, s16, s16, f32);
void func_150221E8(s16, s16, s16, f32);

extern s32 D_800BE9F0, D_800D3840;
extern u8 D_800C35EA, D_800C35C2, D_800C35C3, D_800C3C99, D_800C3C9C;
void func_1501D348(s32, s32, s32, s32, s32);
void func_1509C8FC(s32, s32);

/* Script table D_800884D4, type 1. Only commands 1, 3 and 4 return status.
 * Coordinates use signed low halves and headings use signed 16.16 values. */
s32 func_1509C440(s32 sequence, s32 selector, s32 *record) {
    s32 scene;
    s32 saved;
    s32 alternate;
    s32 hook;
    s32 parameter;
    s32 key;
    s32 current;
    switch (selector) {
    case 1:
        if (!D_800C35EA) {
            scene = D_800BE9F0;
            if (D_800D3840 == 6) {
                func_15022190(record[2], record[3], record[4], record[5] * (1.0f / 65536.0f));
            } else if (D_800D3840 == 3) {
                key = record[2];
                if ((key & 0xF000) == 0x2000) func_1509C8FC(key, 0);
                else scene = key;
            }
            func_1501D348(scene, sequence, 0, 0, 0);
            return 1;
        }
        return 0;
    case 4:
        /* The scene override lasts only for the sequence request. */
        if (!D_800C35EA) {
            if (D_800D3840 == 6) {
                func_15022190(record[2], record[3], record[4], record[5] * (1.0f / 65536.0f));
            }
            saved = D_800BE9F0;
            D_800BE9F0 = 0x25;
            func_1501D348(D_800BE9F0, sequence, 0, 0, 0);
            D_800BE9F0 = saved;
            return 1;
        }
        return 0;
    case 3:
        if (!D_800C35EA) {
            hook = record[2];
            parameter = record[3];
            alternate = D_800BE9F0;
            if (D_800D3840 == 8) {
                func_15022190(record[4], record[5], record[6], record[7] * (1.0f / 65536.0f));
            } else if (D_800D3840 == 5) alternate = record[4];
            func_1501D348(alternate, sequence, 0, hook, parameter);
            return 1;
        }
        return 0;
    case 2:
        /* Queue a one-based sequence ID for the pending scene. */
        current = D_800BE9F0;
        D_800C35C2 = (u32)sequence + 1;
        D_800C35C3 = current;
        D_800C3C99 = 1;
        if (D_800D3840 == 6) {
            func_150221E8(record[2], record[3], record[4], record[5] * (1.0f / 65536.0f));
        } else if (D_800D3840 == 3) {
            key = record[2];
            if ((key & 0xF000) == 0x2000) func_1509C8FC(key, 1);
            else D_800C35C3 = key;
            /* Keep the tagged call and the scene override on separate exits. */
            goto sceneQueued;
sceneQueued:
            ;
        }
        break;
    case 5:
        D_800C35C2 = (u32)sequence + 1;
        D_800C35C3 = 0x25;
        if (D_800D3840 == 6) {
            func_150221E8(record[2], record[3], record[4], record[5] * (1.0f / 65536.0f));
        }
        break;
    case 6:
        D_800C3C9C = 1;
        break;
    }
}

extern u8 D_800C35C4,D_800C35EA,D_800C3C98,D_800C35E8,D_800C3672;
/* Query the selected global status, preserving full-width identity comparisons. */
s32 func_1509C7C8(s32 rawIdentity, s32 rawSelector, s32 *record) {
    u32 identity = (u32)rawIdentity, selector = (u32)rawSelector;
    /* Other selectors have no defined C return value, as in retail. */
    switch (selector) {
        case 1:
            if (D_800C35C4 != 0) return 0;
            if (D_800C35EA == 0) return 1;
            if (identity == D_800C3C98) return 0;
            return 1;
        case 2:
            if (D_800C35EA == 1 && identity == D_800C3C98) return 1;
            return 0;
        case 3:
            if (D_800C35EA == 1 && identity == D_800C35E8) return 1;
            return 0;
        case 4:
            return D_800C35EA != 1;
        case 5:
            return D_800C3672;
        case 6:
            if (D_800C35EA == 1 && identity == D_800C35E8) return 1;
            return 0;
    }
}


/* Forward an actor's position with the selected camera heading plus 180 degrees. */
void func_1509C8FC(s32 key, s32 alternate) {
    struct127 *actor = func_1505EEF4(key & 0xFFF);
    f32 heading;

    if (actor != NULL) {
        if (D_800DBFF0->unk2C & 0x100) {
            heading = *(f32 *)((u8 *)D_800DBFF0 + 0x760);
        } else {
            heading = D_800DBFF0->unk37C;
        }
        if (alternate) {
            func_150221E8((s16)(s32)actor->x_position, (s16)(s32)actor->y_position,
                          (s16)(s32)actor->z_position, heading + 180.0f);
        } else {
            func_15022190((s16)(s32)actor->x_position, (s16)(s32)actor->y_position,
                          (s16)(s32)actor->z_position, heading + 180.0f);
        }
    }
}
