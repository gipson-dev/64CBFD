#include <ultra64.h>

#include "functions.h"
#include "variables.h"

/* Generated placeholder declarations. */
s32 func_1508F0D4();
s32 func_1508F9F4();
s32 func_1508FD38();
s32 func_150900F0();
s32 func_15090630();
s32 func_1509093C();
s32 func_150911F4();
s32 func_15091534();
s32 func_150916B4();
s32 func_150918EC();
s32 func_15093B58();
/* End generated placeholder declarations. */

void func_1508F060(void) {
    s32 index;
    u8 (*rows)[16];

    D_800D246D = 0;
    index = 2;
    D_800D247D = 0;
    rows = &D_800D2460[index];
    rows[1][13] = 0;
    rows[2][13] = 0;
    rows[3][13] = 0;
    rows[0][13] = 0;
    D_800D24C0 = 0;
}

void func_1508F0A4(void) {
    func_1508F0D4();
    func_1508F9F4();
    func_1509093C();
}

/* Non-matching C placeholders for asm/nonmatchings/game_BC510/func_1508F0D4.s. */
s32 func_1508F0D4() {
    return 0;
}

void func_1508F7BC(void) {
    f32 sp48[4][4];
    f32 sp44;
    struct256 *temp_v0;

    D_800D2456 -= 1;
    D_800D2890.unk0 = (u32) (func_150ADA20() % 5U);
    D_800D2890.unk8 = sqrtf(25.0f - (D_800D2890.unk0 * D_800D2890.unk0));
    temp_v0 = allocate_memory(sizeof(*temp_v0), 1, 1, 0);
    temp_v0->unk80 = D_800D245C;
    D_800D245C = temp_v0;
    guMtxL2F(&sp48, (D_800D2456 << 7) + ((D_800BE9C0 ^ 1) << 6) + &D_800D2590);
    func_1503E5F8(&sp48, &temp_v0->unk84, &temp_v0->unk88, &temp_v0->unk8C, &temp_v0->unk9C, &temp_v0->unkA0, &temp_v0->unkA4, &sp44, &sp44, &sp44);

    temp_v0->unk90 = (u32)((func_150ADA20() & 0xF) + 10);
    temp_v0->unk94 = (u32)((func_150ADA20() & 0x1F) + 20);
    temp_v0->unk98 = 0.0f;
    temp_v0->unkA8 = (u32)(func_150ADA20() & 0xF);
    temp_v0->unkAC = (u32)(func_150ADA20() & 0xF);
    temp_v0->unkB0 = (u32)(func_150ADA20() & 0xF);
    temp_v0->unkB4 = 120;
}

void func_1508F9C4(void) {
    D_800D2410[D_800D2456++] = 0.0f;
}

/* Non-matching C placeholders for asm/nonmatchings/game_BC510/func_1508F9F4.s. */
s32 func_1508F9F4() {
    return 0;
}
/* Non-matching C placeholders for asm/nonmatchings/game_BC510/func_1508FD38.s. */
s32 func_1508FD38() {
    return 0;
}
/* Non-matching C placeholders for asm/nonmatchings/game_BC510/func_150900F0.s. */
s32 func_150900F0() {
    return 0;
}
/* Non-matching C placeholders for asm/nonmatchings/game_BC510/func_15090630.s. */
s32 func_15090630() {
    return 0;
}
/* Non-matching C placeholders for asm/nonmatchings/game_BC510/func_1509093C.s. */
s32 func_1509093C() {
    return 0;
}

/* Non-matching C placeholders for asm/nonmatchings/game_BC510/func_150911F4.s. */
s32 func_150911F4() {
    return 0;
}

/* Original ROM HUD texture and palette setup. */
#pragma GLOBAL_ASM("asm/nonmatchings/game_BC510/func_15091534.s")
// NON-MATCHING: needs some love
// Gfx* func_15091534(Gfx* arg0, struct257 *arg1, u8 *arg2) {
//     u32 temp_v0;
//
//     *arg2 = 0;
//     // get address for texture?
//     temp_v0 = func_1510D0EC(&arg1->unkD16, 0, 3, 0);;
//     // tmp = arg0;
//     if (temp_v0 != 0x80000000) {
//       // FD50000012345678
//       gDPSetTextureImage(arg0++, G_IM_FMT_CI, G_IM_SIZ_16b, 1, temp_v0);
//       // F550000007098260
//       gDPSetTile(arg0++, G_IM_FMT_CI, G_IM_SIZ_16b, 0, 0x0000, G_TX_LOADTILE, 0, G_TX_NOMIRROR | G_TX_CLAMP, 6, G_TX_NOLOD, G_TX_NOMIRROR | G_TX_CLAMP, 6, G_TX_NOLOD);
//       // E600000000000000
//       gDPLoadSync(arg0++);
//       // F3000000073FF000
//       gDPLoadBlock(arg0++, G_TX_LOADTILE, 0, 0, 1023, 0);
//       // E700000000000000
//       gDPPipeSync(arg0++);
//       // F540080000098260
//       gDPSetTile(arg0++, G_IM_FMT_CI, G_IM_SIZ_4b, 4, 0x0000, G_TX_RENDERTILE, 0, G_TX_NOMIRROR | G_TX_CLAMP, 6, G_TX_NOLOD, G_TX_NOMIRROR | G_TX_CLAMP, 6, G_TX_NOLOD);
//       // F2000000000FC0FC
//       // FIXME: what are these macros
//       // gDPSetTileSize(arg0++, G_TX_RENDERTILE, 0, 0, qu102(63), qu102(63));
//       gDPSetTileSize(arg0++, G_TX_RENDERTILE, 0, 0, 63, 63);
//       // FD10000012345678
//       gDPSetTextureImage(arg0++, G_IM_FMT_RGBA, G_IM_SIZ_16b, 1, temp_v0 + 2048);
//       // E600000000000000
//       gDPLoadSync(arg0++);
//       // F00000000603C000
//       gDPLoadTLUTCmd(arg0++, 6, 15);
//       // EF00AC3F00504244
//       gDPSetOtherMode(arg0++, G_AD_DISABLE | G_CD_MAGICSQ | G_CK_NONE | G_TC_FILT | G_TF_BILERP | G_TT_RGBA16 | G_TL_TILE | G_TD_CLAMP | G_TP_NONE | G_CYC_1CYCLE | G_PM_NPRIMITIVE | 0x0000000F, G_AC_NONE | G_ZS_PRIM | G_RM_XLU_SURF | G_RM_XLU_SURF2);
//
//       *arg2 = (u8)1;
//     }
//     return arg0;
// }

/* Non-matching C placeholders for asm/nonmatchings/game_BC510/func_150916B4.s. */
#pragma GLOBAL_ASM("asm/nonmatchings/game_BC510/func_150916B4.s")
/* Non-matching C placeholders for asm/nonmatchings/game_BC510/func_150918EC.s. */
s32 func_150918EC() {
    return 0;
}

void func_15093818(s32 arg0) {
    if ((arg0 != 0) && (D_800D2458 == 0)) {
        D_800D2458 = 1;
        func_15093878();
        return;
    }
    if ((arg0 == 0) && (D_800D2458 != 0)) {
        D_800D2458 = 0;
    }
}

void func_15093878(void) {
    D_800D2448 = func_1518C900(0xBA);
    D_800D244C = allocate_memory(0x80, 1, 1, 0);
}

extern s32 D_800D2450;
extern u8 D_11AD[];
u32 func_1510D0EC(s32, s32 *, s32, s32);
void func_150A7D00(volatile s16 *, f32, f32, f32);

/* Bind the four timer digits, from seconds units through minutes tens. */
Gfx *func_150938BC(Gfx *cursor) {
    s16 x, y, z;
    s32 value;
    s32 segment;
    u32 address;

    segment = 4;
    value = D_800D2450 / 30 % 60;
    for (; segment != 0; segment--) {
        address = func_1510D0EC((s32)D_11AD + value % 10, 0, 3, 0);
        if (address == 0x80000000) {
            return cursor;
        }
        gSPSegment(cursor++, segment, address);
        if (segment == 3) {
            /* Read minutes again after loading both seconds digits. */
            value = D_800D2450 / 30 / 60;
        } else {
            value /= 10;
        }
    }
    x = 120;
    y = 129;
    z = -303;
    func_150A7D00((volatile s16 *)(D_800D244C + (D_800BE9C0 << 6)), x, y, z);
    gSPMatrix(cursor++, D_800D244C + (D_800BE9C0 << 6), G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
    gSPDisplayList(cursor++, D_800D2448);
    return cursor;
}

/* Non-matching C placeholders for asm/nonmatchings/game_BC510/func_15093B58.s. */
s32 func_15093B58() {
    return 0;
}
