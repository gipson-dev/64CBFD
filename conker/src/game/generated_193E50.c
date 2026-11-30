#include <ultra64.h>
extern u8 D_80089470[];
extern u8 D_8009054C[];
extern s32 D_800DD220;
extern s32 D_800DD224;
extern u8 *D_800DD228;
extern u8 D_800DD230[];

s32 func_15094F70(s32, u8 *, s32, u8 *, s32, s32, s32, s32, s32);

/* Recovered C and remaining placeholders for the text-only slice asm/193E50.s. */

void *func_15167A68(s32, s32, s32, s32, u8, u8);
s32 func_150ADA20(void);
void func_15043D90(Mtx *, f32, f32, f32, f32, f32, f32, f32, f32, f32);
void func_15043E68(Mtx *, f32, f32, f32, f32, f32, f32);
void func_1517E05C(s32, s32, s32);

/* Build three randomized transforms and publish their world origin. */
void func_151669A0(s32 x, s32 y, s32 z, f32 scale, u8 selector, s32 category) {
    u8 *created;
    s32 angle;
    s32 offset;
    Mtx *matrix;
    s32 randomStep;

    created = (u8 *)func_15167A68(13, category, 0xE0, 1, selector, 1);
    if (created != NULL) {
        created[0xD0] = 10;
        *(s16 *)(created + 0xD2) = x;
        *(s16 *)(created + 0xD4) = y;
        *(s16 *)(created + 0xD6) = z;
        *(f32 *)(created + 0xD8) = scale;
        angle = func_150ADA20() & 0x7F;
        offset = 0;
        matrix = (Mtx *)(created + 0x10);
        do {
            if (scale != 1.0f) {
                func_15043D90(matrix, 0.0f, (f32)angle, 0.0f,
                              scale, scale, scale, x, y, z);
            } else {
                func_15043E68(matrix, 0.0f, (f32)angle, 0.0f, x, y, z);
            }
            randomStep = func_150ADA20() & 0x3F;
            offset += 0x40;
            angle += randomStep;
            matrix++;
            angle += 90;
        } while (offset != 0xC0);
        func_1517E05C(x, y, z);
    }
}


s32 func_15166B50() {
    return 0;
}

s32 func_15166D68() {
    return 0;
}

void func_15166F6C(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    D_800DD228 = D_8009054C;
    func_15094F70(arg0, D_800DD228, D_800DD220, D_800DD230, 0, 0, 0, D_800DD224, 3);
}

/* Note 319: guarded expansion preserves retail's display-list cursor schedule. */
Gfx *func_15166FD8(Gfx *arg0, u8 arg1, u8 arg2) {
    Gfx *g = arg0++;

    g->words.w0 = 0xDA380003;
    g->words.w1 = (u32) D_80089470;
    return arg0;
}
