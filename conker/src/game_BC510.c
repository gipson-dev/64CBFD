#include <ultra64.h>

#include "structs.h"

/* This slice calls the scale helper with floating-point arguments. */
void func_15043D90(Mtx *m, f32 arg1, f32 arg2, f32 arg3, f32 arg4, f32 arg5, f32 arg6, f32 arg7, f32 arg8, f32 arg9);
f32 func_15048A40(u8 arg0);
void func_1508F9C4(void);
void func_15093818(s32 arg0);
void func_15093878(void);
s32  func_150ADA20(void);
void func_150A7CB0(f32 m[4][4], f32, f32, f32);
void func_150A8050(f32 m[4][4], f32, f32, f32);
void func_15043EC8(f32 m[4][4], f32, f32, f32, f32, f32, f32);
void func_15043E68(Mtx *, f32, f32, f32, f32, f32, f32);
void func_150A7A48(f32[4][4], f32[4][4], f32[4][4]);
Gfx *func_1518C900(s32);

/* Use the same perspective matrix and normalization types as game_44A90.c. */
extern Mtx D_800D23D0;
extern u16 D_800D2454;
extern u8 D_800BE9C0, D_800BE616, D_800C35EA, D_8008CD00;
extern s32 D_800BE9F0;
extern s16 D_8009DCB4[6], D_8009DC90[][3], D_8008FDCC;
extern f32 D_800D2410[6], D_800D2428[3], D_800D2438[3], D_8009DD1C;
extern s32 D_800D2448, D_800D244C, D_800D24C0;
extern Gfx *D_800D2588;
extern u8 D_800D2456, D_800D2458, D_800D246D, D_800D247D, D_800CC49A;
extern Mtx D_800D2590[][2];
extern struct256 *D_800D245C;
extern u8 D_800D2460[6][16];
extern struct17 D_800D2890;

/* Generated placeholder declarations. */
void func_1508F0D4(void);
void func_1508F9F4(void);
s32 func_150900F0(Gfx *, s32);
Gfx *func_15090630(Gfx *);
s32 func_1509093C();
Gfx *func_150911F4(Gfx *);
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

extern s32 D_800BE9E4, D_800D2444;
extern u8 D_800D2457;
extern s16 D_8009DCBA;
extern f32 D_8009DD04, D_8009DD08, D_8009DD0C, D_8009DD10, D_8009DD14, D_8009DD18;
void func_1508F7BC(void);
void func_100043B4(s32 *, u32);
u16 func_10010F30(s32, u16, u8, s16, u8);

/* Animate the six HUD pieces and the fragments that fall away when one is lost. */
void func_1508F0D4(void) {
    s32 i, j;
    f32 damping, spring;
    s32 count;
    struct256 *node;
    struct256 **link;
    s32 life;
    f32 speed, rate;

    /* The allocator helper only tags the block. Its next link stays readable. */
    link = &D_800D245C;
    for (node = D_800D245C; node; node = node->unk80) {
        node->unk94 -= 5.0f;
        node->unk84 += node->unk90;
        node->unk88 += node->unk94;
        node->unk8C += node->unk98;
        node->unk9C += node->unkA8;
        node->unkA0 += node->unkAC;
        node->unkA4 += node->unkB0;
        life = node->unkB4;
        life -= D_800BE9E4;
        if (life <= 0) {
            *link = node->unk80;
            func_100043B4((s32 *)node, 3);
        } else {
            node->unkB4 = life;
            link = &node->unk80;
        }
    }

    /* Track the requested count even while the display is sliding in. */
    if (D_800D2457 > D_800CC49A) {
        D_800D2444 = 240;
        while (D_800CC49A != D_800D2457) {
            D_800D2457--;
            if (D_8009DCBA == D_800D2428[0]) func_1508F7BC();
        }
        func_10010F30(0x1A6, 0x7FFF, 0x40, 0, 0);
    } else if (D_800D2457 < D_800CC49A) {
        D_800D2444 = 240;
        while (D_800CC49A != D_800D2457) {
            D_800D2457++;
            if (D_8009DCBA == D_800D2428[0]) func_1508F9C4();
        }
    }

    if (D_800D2444) {
        if (D_8009DCBA == D_800D2428[0]) {
            D_800D2444 -= D_800BE9E4;
            if (D_800D2444 <= 0) D_800D2444 = 0;
            damping = D_8009DD04;
            spring = D_8009DD08;
            for (i = 0; i < 4; i += 2) {
                for (j = 0; j < D_800BE9E4; j++) {
                    ((f32 *)&D_800D2890)[i] += D_800D2438[i] * spring;
                    ((f32 *)&D_800D2890)[i] *= damping;
                    D_800D2438[i] += ((f32 *)&D_800D2890)[i] * D_800BE9E4;
                }
            }
        } else if (D_800D2456 > D_800D2457) {
            D_800D2428[0] += 50.0f * D_800BE9E4;
            if (D_8009DCBA <= D_800D2428[0]) {
                D_800D2428[0] = D_8009DCBA;
                count = D_800D2456 - D_800D2457;
                for (j = 0; j < count; j++) func_1508F7BC();
                func_10010F30(0x1A6, 0x7FFF, 0x40, 0, 0);
            }
        } else {
            D_800D2428[0] += 50.0f * D_800BE9E4;
            if (D_8009DCBA <= D_800D2428[0]) {
                D_800D2428[0] = D_8009DCBA;
                count = D_800D2457 - D_800D2456;
                for (j = 0; j < count; j++) func_1508F9C4();
            }
        }
    } else if (D_800D2428[0] != D_8009DCB4[0]) {
        spring = D_8009DD0C;
        speed = (D_8009DCBA - D_800D2428[0]) * D_8009DD10;
        if (speed < spring) speed = spring;
        D_800D2428[0] -= speed * D_800BE9E4;
        if (D_800D2428[0] < D_8009DCB4[0]) D_800D2428[0] = D_8009DCB4[0];
    }

    /* Piece zero and the other five have separate growth constants. */
    if (1.0f != D_800D2410[0]) {
        D_800D2410[0] += D_800BE9E4 * D_8009DD14;
        if (D_800D2410[0] > 1.0f) D_800D2410[0] = 1.0f;
    }
    rate = D_8009DD18;
    for (j = 1; j < 6; j++) {
        if (1.0f != D_800D2410[j]) {
            D_800D2410[j] += D_800BE9E4 * rate;
            if (D_800D2410[j] > 1.0f) D_800D2410[j] = 1.0f;
        }
    }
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
    guMtxL2F(&sp48, (D_800D2456 << 7) + ((D_800BE9C0 ^ 1) << 6) + (u8 *)D_800D2590);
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

extern Gfx *D_800BE9C8[];
extern s32 D_800BEBA4;
extern f32 D_8008FE1C;
Gfx *func_150938BC(Gfx *);
u32 *func_15094F40(u32 *);
u8 *func_15096934(u8 *);
void func_1518CA04(s32);

/* Return the original display-list cursor if the active buffer overflows. */
Gfx *func_1508FD38(Gfx *cursor) {
    Gfx *start;
    s32 i;
    s32 step;
    s16 coords[36];

    start = cursor;
    if (D_800BE9F0 == 0x1D) {
        return cursor;
    }
    gSPPerspNormalize(cursor++, D_800D2454);
    gSPMatrix(cursor++, &D_800D23D0, G_MTX_PROJECTION | G_MTX_LOAD | G_MTX_NOPUSH);
    if (D_800BE616 != 0) {
        cursor = (Gfx *)func_150918EC(cursor);
        if ((cursor - D_800BE9C8[D_800BE9C0] > D_800BEBA4) ? 1 : 0) {
            return start;
        }
        return cursor;
    }
    if (D_800D2458) {
        cursor = func_150938BC(cursor);
    }
    if (D_800C35EA == 1) {
        return cursor;
    }
    if (D_8008CD00) {
        /* Build the 33 horizontal boundaries and reciprocal texture step. */
        step = 1024;
        if (D_8008FE1C != 1.0f) {
            step = (s32)(step / D_8008FE1C);
            for (i = 0; i < 33; i++) {
                coords[i] = (s32)(i * D_8008FE1C);
            }
        } else {
            i = 0;
            do {
                coords[i] = i;
            } while (++i < 33);
        }
        cursor = (Gfx *)func_15093B58(cursor, step, coords, 0x2C30, 1);
    }
    if (D_800D2428[0] != D_8009DCB4[0]) {
        cursor = (Gfx *)func_150900F0(cursor, 0);
    } else if (D_800D2588) {
        func_1518CA04(0xB8);
        D_800D2588 = 0;
    }
    cursor = func_150911F4(cursor);
    cursor = (Gfx *)func_15094F40((u32 *)cursor);
    cursor = func_15090630(cursor);
    cursor = (Gfx *)func_15096934((u8 *)cursor);
    if ((cursor - D_800BE9C8[D_800BE9C0] > D_800BEBA4) ? 1 : 0) {
        return start;
    }
    return cursor;
}

#define MODEL_COMMAND(hi, lo)                                                                              \
    {                                                                                                      \
        Gfx *p = cursor++;                                                                                 \
        p->words.w0 = (hi);                                                                                \
        p->words.w1 = (lo);                                                                                \
    }
s32 func_150900F0(Gfx *cursor, s32 alternate) {
    s32 i, count;
    f32 x, y, z;
    f32 scale;
    f32 model[4][4], base[4][4];
    struct256 *node;
    Gfx *list;
    s32 op;
    if (!D_800D2588)
        D_800D2588 = func_1518C900(184);
    MODEL_COMMAND(0xd9f1fdfe, 0);
    MODEL_COMMAND(0xd7000002, 0xffffffff);
    MODEL_COMMAND(0xd9ffffff, 1024);
    gDPPipeSync(cursor++);
    gDPSetPrimColor(cursor++, 0, 0, 0, 0, 0, 255);
    if (!alternate) {
        MODEL_COMMAND(0xef08ac0f, 0x55204c);
        MODEL_COMMAND(0xfc127e24, 0xfffff9fc);
        gDPSetEnvColor(cursor++, 0, 0, 0, 0);
    } else {
        gSPPerspNormalize(cursor++, D_800D2454);
        gSPMatrix(cursor++, &D_800D23D0, G_MTX_PROJECTION | G_MTX_LOAD | G_MTX_NOPUSH);
        MODEL_COMMAND(0xef08ac0f, 0x5041cc);
        MODEL_COMMAND(0xfc12d225, 0xffa7ffff);
        gDPSetEnvColor(cursor++, 255, 255, 255, D_8008FDCC);
    }
    count = D_800D2456;
    list = D_800D2588;
    if (alternate) {
        x = D_8009DCB4[3] - 54.0f;
        y = D_8009DCB4[4] - 52.0f;
        z = D_8009DCB4[5] - D_8009DD1C;
        count = D_800CC49A;
        func_150A8050(base, 50.0f, -20.0f, -20.0f);
        scale = 1.0f;
        {
            Gfx *scan = list;
            do {
                op = (scan->words.w0 >> 24) & 255;
                switch (op) {
                case 0xfc:
                    scan->words.w0 = 0;
                    break;
                case 0xef:
                    scan->words.w1 = 0x5041c8;
                    break;
                }
                scan++;
            } while (op != 0xdf);
        }
    } else {
        x = D_800D2428[0];
        y = D_800D2428[1];
        z = D_800D2428[2];
        func_150A8050(base, D_800D2438[0] + 50.0f, -20.0f, D_800D2438[2] + -20.0f);
    }
    func_15043EC8(base, 1.0f, 1.0f, 1.0f, x, y, z);
    for (i = 0; i < count; i++) {
        if (!alternate)
            scale = D_800D2410[i];
        func_150A7CB0(model, scale, scale, scale);
        model[3][0] = D_8009DC90[i][0];
        model[3][1] = D_8009DC90[i][1];
        model[3][2] = D_8009DC90[i][2];
        func_150A7A48(model, base, model);
        guMtxF2L(model, &D_800D2590[i][D_800BE9C0]);
        gSPMatrix(cursor++, &D_800D2590[i][D_800BE9C0], G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
        gSPDisplayList(cursor++, list);
    }
    if (!alternate) {
        /* Only the regular pass includes the linked models. */
        for (node = D_800D245C; node; node = node->unk80) {
            func_15043E68(&((Mtx *)node)[D_800BE9C0], node->unk9C, node->unkA0, node->unkA4, node->unk84,
                          node->unk88, node->unk8C);
            gSPMatrix(cursor++, &((Mtx *)node)[D_800BE9C0], G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
            gSPDisplayList(cursor++, list);
        }
    }
    return (s32)cursor;
}

#undef MODEL_COMMAND

/* Shared texture and packet layouts from generated_C1D70.c. */
typedef struct {
    u32 unk0;
    u8 unk4;
    u8 pad5;
    u16 unk6;
    u16 unk8;
    u8 unkA;
    u8 unkB;
} structC1D70Source;

typedef struct {
    u32 unk0;
    u16 unk4;
    u16 unk6;
    u8 unk8;
    u8 unk9;
    u8 unkA;
    u8 padB;
} structC1D70Descriptor;

typedef struct {
    s16 coordinates[3];
    s16 extentX, extentY;
    u8 alpha;
    u8 animationStep;
    u8 animationFrame;
    u8 flipFlags;
    u8 paddingE[2];
    structC1D70Descriptor *descriptor;
} ProjectedPacket95B08;

typedef struct {
    s16 x, y;
    s16 originX;
    s16 size;
    s16 amplitude;
    s16 timer;
    u8 riseSpeed;
    u8 kind;
    u8 angle;
    u8 phase;
} HudSprite;

extern structC1D70Source D_800903D4, D_80091840;
extern s32 D_800BE9E4;
extern f32 D_8009DD20, D_8009DD24;
u32 func_1510D0EC(s32, s32 *, s32, s32);
s32 func_15094F70(s32, structC1D70Source *, s32, u8 *, s32, s32, s32, s32, s32);
Gfx *func_15095A48(Gfx *, ProjectedPacket95B08 *, f32, f32);

/* Draw pulsing sprites first, then the randomly flipped, timed sprites. */
Gfx *func_15090630(Gfx *cursor) {
    ProjectedPacket95B08 packet;
    HudSprite *sprite;
    s16 x, y, side;
    u8 first, flags;
    f32 wave, dx, dy, size;
    s32 extent;

    packet.alpha = 255;
    packet.flipFlags = 0;
    gDPPipeSync(cursor++);
    gDPSetCombineLERP(cursor++, 0, 0, 0, TEXEL0, PRIMITIVE, 0, TEXEL1, 0,
                      0, 0, 0, COMBINED, 0, 0, 0, COMBINED);
    gDPSetOtherMode(cursor++, G_CYC_2CYCLE | G_TF_BILERP | G_TC_FILT | 15,
                    G_ZS_PRIM | G_RM_PASS | G_RM_XLU_SURF2);

    /* D_800D24C0 marks the end of the six 16-byte records. */
    dx = D_8009DD24;
    dy = D_8009DD20;
    first = 1;
    sprite = (HudSprite *)D_800D2460;
    do {
        if (sprite->kind == 1 || sprite->kind == 2) {
            if (first) {
                /* Preload the second texture before binding the first one. */
                func_1510D0EC(D_80091840.unk0, &extent, 3, 0);
                first = 0;
                cursor = (Gfx *)func_15094F70((s32)cursor, &D_800903D4, 0, (u8 *)&packet,
                                             0, 0, 0, 2, 3);
            }
            wave = func_15048A40(sprite->phase);
            x = sprite->x;
            y = sprite->y;
            size = sprite->size;
            packet.extentX = size * (dx * wave + 1.0f);
            packet.extentY = size * (dy * wave + 1.0f);
            cursor = func_15095A48(cursor, &packet, x, y);
        }
        sprite++;
    } while (sprite < (HudSprite *)&D_800D24C0);

    first = 1;
    sprite = (HudSprite *)D_800D2460;
    do {
        flags = 0;
        if (sprite->kind == 3) {
            s32 timer;
            x = sprite->x;
            y = sprite->y;
            side = sprite->size;
            packet.extentX = side;
            packet.extentY = side;
            if ((func_150ADA20() & 255) < 128U) {
                flags = 1;
            }
            if ((func_150ADA20() & 255) < 128U) {
                flags |= 2;
            }
            packet.flipFlags = flags;
            if (first) {
                first = 0;
                cursor = (Gfx *)func_15094F70((s32)cursor, &D_80091840, 0, (u8 *)&packet,
                                             0, 0, 0, 2, 3);
            }
            cursor = func_15095A48(cursor, &packet, x, y);
            timer = sprite->timer;
            timer -= D_800BE9E4;
            if (timer < 0) {
                timer = 0;
            }
            sprite->timer = timer;
        }
        sprite++;
    } while (sprite != (HudSprite *)&D_800D24C0);
    return cursor;
}

/* Non-matching C placeholders for asm/nonmatchings/game_BC510/func_1509093C.s. */
s32 func_1509093C() {
    return 0;
}

typedef struct {
    Mtx matrix[2];
    Gfx *displayList;
    void *buffers[2];
    u8 pad8C[0x14];
    f32 angleX;
    f32 unkA4;
    f32 angleY;
    f32 unkAC;
    u16 resources[4];
    u8 padB8[2];
    u8 alpha;
    u8 padBB[5];
} HudModelState;

extern HudModelState D_800D24C8[];
extern Gfx D_80084160[], D_80084190[], D_80083440[], D_800835C0[];
extern f32 D_8009DD40, D_8009DD44, D_8009DD48;

/* Draw the HUD model with the active matrix and up to four resource segments. */
Gfx *func_150911F4(Gfx *cursor) {
    HudModelState *state;
    f32 x, y, scale;
    u32 address;
    s32 extent;
    u8 pad[4]; /* Keep the loader output at sp + 0x90. */

    state = (HudModelState *)(u32)D_800D24C8;
    if (state->alpha == 0) {
        return cursor;
    }
    gSPDisplayList(cursor++, D_80084160);
    gSPSetGeometryMode(cursor++, G_CULL_BACK);
    gSPClearGeometryMode(cursor++, G_ZBUFFER | G_CULL_FRONT | G_LIGHTING | G_TEXTURE_GEN | G_TEXTURE_GEN_LINEAR);
    gSPClearGeometryMode(cursor++, G_LIGHTING | 0x400000);
    if (state->alpha < 255) {
        gSPSegment(cursor++, 8, D_80083440);
    } else {
        gSPSegment(cursor++, 8, D_800835C0);
    }
    y = -11.0f;
    x = -1.0f;
    scale = D_8009DD40;
    y += state->angleY;
    x -= state->angleX;
    func_15043D90(&state->matrix[D_800BE9C0], x, y, 0.0f,
                  scale, scale, scale, D_8009DD44, 152.0f, D_8009DD48);
    gSPMatrix(cursor++, &state->matrix[D_800BE9C0], G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
    gDPSetFogColor(cursor++, 0, 0, 0, 255);
    gDPSetPrimColor(cursor++, 0xF2, 0, 0, 0, 0, 0);
    gDPSetEnvColor(cursor++, 0, 0, 0, state->alpha);
    gSPSegment(cursor++, 3, &state->matrix[D_800BE9C0]);
    gSPSegment(cursor++, 1, state->buffers[D_800BE9C0]);
    /* An absent resource leaves its segment unchanged. */
    if (state->resources[0]) {
        address = func_1510D0EC(state->resources[0], &extent, 3, 0);
        gSPSegment(cursor++, 6, address);
    }
    if (state->resources[1]) {
        address = func_1510D0EC(state->resources[1], &extent, 3, 0);
        gSPSegment(cursor++, 7, address);
    }
    if (state->resources[2]) {
        address = func_1510D0EC(state->resources[2], &extent, 3, 0);
        gSPSegment(cursor++, 10, address);
    }
    if (state->resources[3]) {
        address = func_1510D0EC(state->resources[3], &extent, 3, 0);
        gSPSegment(cursor++, 11, address);
    }
    gSPDisplayList(cursor++, state->displayList);
    gSPDisplayList(cursor++, D_80084190);
    return cursor;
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
    D_800D2448 = (s32)func_1518C900(0xBA);
    D_800D244C = allocate_memory(0x80, 1, 1, 0);
}

extern s32 D_800D2450;
extern u8 D_11AD[];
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

extern u8 D_800CC2D0[];

/* Advance the six HUD sprites. The frame driver leaves its display-list
 * cursor address in the incoming spawn slot (Working Note 3370). */
void func_1508F9F4(void) {
    struct {
        s32 pad;
        volatile s32 inactive;
        s32 reserved;
        volatile s32 enabled;
        s32 tail[2];
    } gate;
    s32 remaining, value;
    s32 lifetime;
    HudSprite *sprite;
    s32 i, delta, growth;
    f32 wave;

    value = D_800D24C0;
    if (value) {
        value = value - D_800BE9E4;
        if (value < 0) value = 0;
        D_800D24C0 = value;
    }

    value = ((u8 *)D_800CC2D0)[0xAD] ? *(u16 *)((u8 *)D_800CC2D0 + 0xB2) : 0;
    if (value > 90) {
        lifetime = value / 240;
        if (lifetime > 6) lifetime = 6;
        lifetime = 6 - lifetime;
        lifetime *= 9;
        /* A normal frame supplies a nonzero flag. The guest build keeps
         * the caller's word at sp+0x44 when lifetime is positive. */
        if (lifetime == 0) {
            gate.enabled = 0;
        } else {
            gate.enabled = lifetime;
        }
    } else {
        gate.enabled = 0;
        gate.inactive = 0;
        lifetime = gate.inactive;
    }

    sprite = (HudSprite *)D_800D2460;
    do {
        if (sprite->kind == 2) {
            remaining = sprite->timer - D_800BE9E4;
            if (remaining <= 0) {
                sprite->kind = 3;
                remaining = 6;
            }
            sprite->timer = remaining;
        }
        switch (sprite->kind) {
        case 0:
            if (gate.enabled && !D_800D24C0) {
                D_800D24C0 = 10;
                sprite->kind = 1;
                sprite->x = 252;
                sprite->y = 96;
                sprite->size = 0;
                sprite->riseSpeed = 0;
                sprite->angle = func_150ADA20();
                sprite->amplitude = 1280;
                sprite->originX = 252 - ((s32)(func_15048A40(sprite->angle) * sprite->amplitude) >> 8);
                sprite->phase = 0;
                sprite->timer = lifetime;
            }
            break;
        case 1:
            value = sprite->size + D_800BE9E4 * 200;
            if (value >= 0x666) {
                sprite->kind = 2;
                value = 0x666;
            }
            sprite->size = value;
            break;
        case 2:
            delta = D_800BE9E4;
            if (sprite->riseSpeed < 32) {
                value = sprite->riseSpeed + delta;
                if (value > 32) value = 32;
                sprite->riseSpeed = value;
            }
            sprite->y -= (delta * sprite->riseSpeed) >> 4;
            growth = sprite->size;
            i = 0;
            if (delta > 0) {
                do {
                    growth = (growth * 260) >> 8;
                    i++;
                } while (i < delta);
            }
            sprite->size = growth;
            sprite->angle += delta * 5;
            sprite->amplitude += delta * 30;
            wave = func_15048A40(sprite->angle);
            value = (s32)(wave * sprite->amplitude);
            sprite->phase += D_800BE9E4 * 10;
            sprite->x = (value >> 8) + sprite->originX;
            break;
        case 3:
            if (sprite->timer == 0) sprite->kind = 0;
            break;
        }
        sprite++;
    } while (sprite != (HudSprite *)(D_800D2460 + 6));
}
