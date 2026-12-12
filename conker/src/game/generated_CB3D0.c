#include <ultra64.h>
#include "structs.h"

/* Recovered functions and remaining placeholders for asm/CB3D0.s. */

extern s32 D_800D3840;
extern f32 D_800D2FC0[];
extern f32 D_800D2FD8[];
extern u8 D_800D2FEC[];

void func_1509DF20(s32 arg0, s32 *arg1) {
    if ((arg1[1] == 1) && (D_800D3840 == 3)) {
        D_800D2FC0[arg1[2]] = arg1[3] * 0.0000152587890625f;
        D_800D2FD8[arg1[2]] = arg1[3] * 0.0000152587890625f;
        D_800D2FEC[arg1[2]] = 1;
    }
}

void func_1509DFB4(s32 arg0, s32 arg1) {
}

s32 func_1509DFC4() {
    return 0;
}

f32 func_150CF040(s32,s32);
s32 func_1508CA88(void);
s32 func_1508C9CC(void);
s32 func_1508C5B8(s32,s32);
s32 func_15089F9C(s32);
s32 func_1508E6D0(s32);
s32 func_150881CC(s32);
s32 func_15088218(s32);
s32 func_15088270(s32);
s32 func_150882B0(s32);
u32 func_150882E4(u32,u32);
s32 func_150887F8(void);
s32 func_1508B194(s32);
struct127 *func_15083E90(s32);
extern s8 D_800E0BD0;
extern u16 D_8008FDBC;
extern s8 D_800E0BE0[];

/* Evaluate one script query; command words retain the retail unsigned wraps. */
s32 func_1509E3DC(s32 unused, s32 command, s32 *args) {
    u32 dx, dz;
    s32 x, z;
    struct127 *actor;
    (void)unused;
    switch (command) {
    case 0: return (s32)func_150CF040(args[2], args[3]);
    case 1:
        dx = (u32)args[2] - (u32)args[4];
        dz = (u32)args[3] - (u32)args[5];
        return (s32)sqrtf((f32)(s32)(dx * dx + dz * dz));
    case 2: return func_1508CA88();
    case 3: return func_1508C9CC();
    case 4: return func_1508C5B8(args[2], args[3]);
    case 5: return D_800E0BD0;
    case 6: return func_15089F9C(args[2]);
    case 7: return func_1508E6D0(args[2]);
    case 8: return 0;
    case 9: return func_150881CC(args[2]);
    case 10: return func_15088218(args[2]);
    case 11: return func_15088270(args[2]);
    case 12: return func_150882B0(args[2]);
    case 13: return (s32)func_150882E4((u32)args[2], (u32)args[3]);
    case 14: return func_150887F8();
    case 15: return D_8008FDBC & 0x40;
    case 16: return D_800E0BE0[args[2]];
    case 17: return func_1508B194(args[2]);
    case 20:
    case 21: return (s32)(D_800D2FD8[args[2]] * 65536.0f);
    case 18:
        actor = func_15083E90((u8)args[2]);
        if (actor != NULL) {
            x = (s32)actor->x_position;
            z = (s32)actor->z_position;
            return (s32)(((u32)x << 16) | ((u32)z & 0xFFFF));
        }
        return 0;
    case 19:
        actor = func_15083E90((u8)args[2]);
        if (actor != NULL) {
            return (s16)(s32)actor->y_position;
        }
        return 0;
    }
    return 0;
}
