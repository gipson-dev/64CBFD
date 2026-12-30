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

extern struct108 *D_800DBFF0;
extern s32 D_800D2450;
extern u16 D_8008FDBC;
extern char D_8009F300[];
void func_15181E18(s32);
void func_1504332C(u8, u8, u8, u8);
void func_15042D94(s32, s32, u8, s32, ...);
void func_15093818(s32);
s32 func_15089BC0(void);
s32 func_1508A1BC(void);
s32 func_1508A6FC(void);
s32 func_1508BF14(void);
s32 func_1508C194(s32);
s32 func_1508CAD8(s32, s32, s32, s32, s32, s32);
void func_1508DA1C(void);
void func_1508DC24(void);
s32 func_1508DAEC(s32, s32);
s32 func_1508B9BC(void);
s32 func_1508D850(s32);
s32 func_1508E89C(s32, s32);
s32 func_15086D48(s32);
s32 func_15086CBC(s32, f32 *, f32 *, f32 *);
void func_1508B20C(f32, f32, f32, f32);
void func_150870D0(s32, s32, s32);
void func_15087350(s32, s32, f32);
void func_15087DCC(s32, s32);
void func_15087FEC(s32, s32);
void func_15087FC4(s32, s32);
s32 func_150880F8(s32, s32);
void func_1508B1D4(s32);
void func_150495B0(f32 *, f32, f32 *, f32, f32, f32);
void func_15049688(f32 *, f32, f32 *, f32, f32, f32);
struct127 *func_15083E90(s32);
void func_15060F28(struct127 *, s32);

/* Script table D_800884D4, type 14. The last two commands use 16.16 fixed-point values. */
s32 func_1509DFC4(s32 unused, s32 command, s32 *args) {
    s32 slot;
    f32 x, y, z;
    struct127 *actor;
    struct108 *context;

    switch (command) {
    case 0:
        func_15181E18(0);
        break;
    case 1:
        func_1504332C(255, 255, 255, 255);
        func_15042D94(150, 86, 1, (s32)D_8009F300, (args[2] + 59) / 60);
        D_8008FDBC |= 0x80;
        break;
    case 2:
        D_800D2450 = args[2];
        break;
    case 3:
        func_15093818(args[2]);
        break;
    case 4: return func_15089BC0();
    case 5: return func_1508A1BC();
    case 6: return func_1508A6FC();
    case 7: return func_1508BF14();
    case 8: return func_1508C194(args[2]);
    case 9: return func_1508CAD8(args[2], args[3], args[4], args[5], 0, 0);
    case 10:
        func_1508DA1C();
#if defined(__sgi) && !defined(__GNUC__)
        /* No script status. Retail leaves the void helper's v0 untouched. */
        return;
#else
        return 0;
#endif
    case 11:
        func_1508DC24();
#if defined(__sgi) && !defined(__GNUC__)
        /* No script status. Retail leaves the void helper's v0 untouched. */
        return;
#else
        return 0;
#endif
    case 12: return func_1508DAEC(args[2], args[3]);
    case 13: return func_1508B9BC();
    case 14: return func_1508D850(args[2]);
    case 15: return func_1508E89C(args[2], args[3]);
    case 16:
        slot = func_15086D48(args[2]);
        if (slot != 255) {
            func_15086CBC(slot, &x, &y, &z);
            func_1508B20C(x, y, z, args[3]);
        }
        break;
    case 17:
        func_150870D0(args[2], args[3], args[4]);
        break;
    case 18:
        func_15087350(args[2], args[3], 0.1f);
        break;
    case 19:
        func_15087DCC(args[2], args[3]);
        break;
    case 20:
        func_15087FEC(args[2], args[3]);
        break;
    case 21:
        func_15087FC4(args[2], args[3]);
        break;
    case 22: return func_150880F8(args[2], args[3]);
    case 23:
        func_1508B1D4(args[2]);
        break;
    /* Case-local scales keep IDO conversion setup inside each command. */
    case 25: {
        const f32 scale = 1.0f / 65536.0f;
        context = D_800DBFF0;
        func_150495B0(&D_800D2FD8[args[2]], args[3] * scale,
                      &D_800D2FC0[args[2]], args[4] * scale,
                      args[5] * scale, context->unk7B4);
        return D_800D2FD8[args[2]] * 65536.0f;
    }
    case 26: {
        const f32 scale = 1.0f / 65536.0f;
        context = D_800DBFF0;
        func_15049688(&D_800D2FD8[args[2]], args[3] * scale,
                      &D_800D2FC0[args[2]], args[4] * scale,
                      args[5] * scale, context->unk7B4);
        return D_800D2FD8[args[2]] * 65536.0f;
    }
    case 24:
        actor = func_15083E90((u8)args[2]);
        if (actor) func_15060F28(actor, 0);
        break;
    }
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
extern s8 D_800E0BD0;
extern s8 D_800E0BE0[];

/* Evaluate one script query; command words retain the retail unsigned wraps. */
s32 func_1509E3DC(s32 unused, s32 command, s32 *args) {
    u32 xWord, zWord;
    struct127 *actor;
    (void)unused;
    switch (command) {
    case 0: return (s32)func_150CF040(args[2], args[3]);
    case 1:
        xWord = (u32)args[2] - (u32)args[4];
        zWord = (u32)args[3] - (u32)args[5];
        return (s32)sqrtf((f32)(s32)(xWord * xWord + zWord * zWord));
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
            /* Truncate signed coordinates before packing their low halves. */
            xWord = (s32)actor->x_position;
            zWord = (s32)actor->z_position;
            return (s32)((xWord << 16) | (zWord & 0xFFFF));
        }
        return 0;
    case 19:
        actor = func_15083E90((u8)args[2]);
        if (actor != NULL) {
            return (s16)(s32)actor->y_position;
        }
        return 0;
    /* Unrecognized commands use a separate zero return in the retail switch. */
    default: goto unsupported;
    }
unsupported:
    return 0;
}
