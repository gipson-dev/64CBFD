#include <ultra64.h>
extern s32 D_800BE9E4;
extern s32 D_800DC290[];

/* Non-matching placeholders for the text-only asm slice asm/159940.s. */

s32 func_1512C490() {
    return 0;
}

extern f32 D_800A36C0, D_800A36C4, D_800A36C8, D_800A36CC;
extern f32 D_800A36D0, D_800A36D4, D_800A36D8;
extern u8 D_800BE9C0;
extern Mtx *D_800DC2A0[];
void func_150495B0(f32 *, f32, f32 *, f32, f32, f32);
f32 func_150AD780(f32);
f32 func_150AD78C(f32);

/* Update the pulse phase and concatenate its two-axis scale matrix. */
void func_1512D070(u8 *actor) {
    Mtx fixed;
    f32 matrix[4][4];
    f32 scale;

    if ((*(u32 *)(actor + 0x2C)) & 0x80000) {
        scale = D_800A36C0;
    } else if (*(s16 *)(actor + 0x298) != 0) {
        scale = D_800A36C4;
    } else {
        scale = D_800A36C8;
    }
    if (((*(u32 *)(actor + 0x2C)) & 0x80000) || (*(u32 *)(actor + 0x5F0) & 1) ||
        ((*(u32 *)(actor + 0x2C)) != 0x40000 && (*(u32 *)(actor + 0x5F0) & 8))) {
        *(f32 *)(actor + 0x7B0) += D_800A36CC * (f32)D_800BE9E4;
        if (*(f32 *)(actor + 0x7B0) > D_800A36D0) {
            *(f32 *)(actor + 0x7B0) -= D_800A36D4;
        }
    } else {
        scale = 0.0f;
    }
    if (actor[0x23C] != 0 || (*(u32 *)(actor + 0x5F0) & 4)) {
        *(f32 *)(actor + 0x7DC) = scale;
    } else {
        func_150495B0((f32 *)(actor + 0x7DC), scale,
            (f32 *)(actor + 0x7D8), 0.2f, D_800A36D8, *(f32 *)(actor + 0x7B4));
    }
    guMtxIdentF(matrix);
    scale = func_150AD78C(*(f32 *)(actor + 0x7B0));
    matrix[0][0] = (*(f32 *)(actor + 0x7DC) + *(f32 *)(actor + 0x7DC)) +
        (scale * *(f32 *)(actor + 0x7DC) + scale * *(f32 *)(actor + 0x7DC)) + 1.0f;
    scale = func_150AD780(*(f32 *)(actor + 0x7B0));
    matrix[1][1] = (*(f32 *)(actor + 0x7DC) + scale * *(f32 *)(actor + 0x7DC)) + 1.0f;
    guMtxF2L(matrix, &fixed);
    guMtxCatL(actor[0x23D] + D_800DC2A0[D_800BE9C0], &fixed,
        actor[0x23D] + D_800DC2A0[D_800BE9C0]);
}




extern void *D_800DC280[];
void *func_1502B5C8(s32 *, u32, ...);

/* Load four entries and record their counts of 24-byte elements. */
void func_1512D238(void) {
    s32 size;
    s32 index;

    for (index = 0; index < 4; index++) {
        D_800DC280[index] = func_1502B5C8(&size, 2, 27, index);
        D_800DC290[index] = (u32)size / 24;
    }
}

void func_1512D2E4(u8 *arg0, s32 arg1) {
    *(s32 *)(arg0 + 0x850) = arg1;
    *(u8 *)(arg0 + 0x84D) = 1;
}

void func_1512D2F8(u8 *arg0) {
    switch (*(u8 *) (arg0 + 0x84D)) {
        case 1:
            *(u8 *) (arg0 + 0x84E) = 0;
            *(u8 *) (arg0 + 0x84D) = 2;
            return;
        case 2:
            *(u8 *) (arg0 + 0x84E) += D_800BE9E4;
            if (*(u8 *) (arg0 + 0x84E) >= D_800DC290[*(s32 *) (arg0 + 0x850)]) {
                *(u8 *) (arg0 + 0x84D) = 0;
            }
            return;
        default:
            return;
    }
}

void func_1512D368(s32 arg0) {
}
