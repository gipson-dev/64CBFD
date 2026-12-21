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
void func_1509093C(void);
Gfx *func_150911F4(Gfx *);
Gfx *func_15091534(Gfx *, s32, u8 *);
void func_150916B4(s32, s32, s32, u8);
Gfx *func_150918EC(Gfx *);
Gfx *func_15093B58(Gfx *, s32, s16 *, u32, u8);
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
        cursor = func_150918EC(cursor);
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

typedef struct { s16 x, y, z; u8 r, g, b, a; } HudShape;

typedef struct {
    Mtx matrix[2];
    Gfx *displayList;
    Vtx *buffers[2];
    HudShape *shape[2];
    f32 morph, morphSpeed, target;
    f32 angleX;
    f32 speedX;
    f32 angleY;
    f32 speedY;
    u16 resources[4];
    s16 delay;
    u8 alpha;
    u8 vertexCount, padBC[4];
} HudModelState;

extern HudModelState D_800D24C8[];
extern f32 fabsf(f32);
#pragma intrinsic (fabsf)
extern u8 D_800CC2D0[];
extern u16 D_800CC382, D_8009026E, D_8009025A, D_80090272, D_80090266, D_80090262;
extern f32 D_8009DD28, D_8009DD2C, D_8009DD30, D_8009DD34, D_8009DD38, D_8009DD3C;
extern void *D_800D2558[];
s32 func_1502FE10(s32, u8 **, u8 *, u8 **, u8 **, u8 **, u32 *);
u32 func_1502B7F0(void **, u32, ...);

/* Native builds use the linked object. IDO rematerializes the US address
 * across calls. The object pass restores symbolic HI16/LO16 pairs. */
#ifdef __GNUC__
#define HUD_MODEL_STATE D_800D24C8
#else
#define HUD_MODEL_STATE ((HudModelState *)0x800D24C8)
#endif

/* Animate the HUD model and write the selected frame's positions and colors. */
void func_1509093C(void) {
    HudModelState *state;
    s32 r, g;
    s32 i;
    s32 b;
    f32 bound;
    s32 value;
    s32 red, green, blue;
    u8 *records;
    u8 count;
    Vtx *vertices;
    u8 *transform, *extra;
    u32 size;
    HudShape *base, *target;
    Vtx *out;
    f32 blend;
    /* Keeping the clamped weight in an array makes IDO hoist the accent tint. */
    s32 tint[1];
    s32 amount;
    u16 resource;
    s32 timer;
    f32 dt;

    if (D_800CC2D0[0xAD]) {
        value = *(u16 *)(D_800CC2D0 + 0xB2);
    } else {
        value = 0;
    }
    state = HUD_MODEL_STATE;
    if (value > 90) {
        if (state->alpha == 0) {
            state->alpha = 255;
            state->morph = 0;
            state->morphSpeed = D_8009DD28;
            state->angleX = 0.0f;
            state->speedX = D_8009DD2C;
            state->angleY = 0.0f;
            state->speedY = 0.0f;
            state->delay = (func_150ADA20() & 63) + 60;
        }
        resource = D_800CC382;
    } else {
        state->alpha = 0;
        return;
    }
    /* Preserve the single-precision store before clamping the target. */
    ((volatile HudModelState *)state)->target = (u32)resource / 720.0f;
    if (state->target > 1.0f) state->target = 1.0f;
    if (value <= 1440) {
        state->morph += state->morphSpeed * D_800BE9E4;
        bound = state->target - D_8009DD30;
        if (bound < 0.0f) bound = 0;
        if (state->morph <= bound) {
            state->morph = bound + bound - state->morph;
            state->morphSpeed = -state->morphSpeed;
        } else {
            bound = state->target + D_8009DD34;
            if (bound > 1.0f) bound = 1.0f;
            if (state->morph >= bound) {
                state->morph = bound + bound - state->morph;
                state->morphSpeed = -state->morphSpeed;
            }
        }
    }

    /* Only the first load needs to preserve the source positions and colors. */
    if (!state->displayList) {
        func_1502FE10(185, &records, &count, (u8 **)&vertices, &transform, &extra, &size);
        state->displayList = *(Gfx **)records;
        state->vertexCount = (u32)(records - (u8 *)vertices) >> 4;
        state->buffers[0] = vertices;
        state->buffers[1] = (Vtx *)allocate_memory(state->vertexCount * sizeof(Vtx), 1, 2, 0);
        bcopy(vertices, state->buffers[1], state->vertexCount * sizeof(Vtx));
        state->shape[0] = base = (HudShape *)allocate_memory(state->vertexCount * sizeof(HudShape), 1, 0, 0);
        for (i = 0; i < (HUD_MODEL_STATE)->vertexCount; i++) {
            base[i].x = vertices[i].v.ob[0];
            base[i].y = vertices[i].v.ob[1];
            base[i].z = vertices[i].v.ob[2];
            base[i].r = vertices[i].v.cn[0];
            base[i].g = vertices[i].v.cn[1];
            base[i].b = vertices[i].v.cn[2];
            base[i].a = vertices[i].v.cn[3];
        }
        for (i = 1; i < 2; i++) {
            func_1502B7F0(&D_800D2558[i - 1], 2, 24, i - 1);
        }
    }
    out = state->buffers[D_800BE9C0];
    base = state->shape[0];
    target = state->shape[1];
    blend = state->morph;
    for (i = 0; i < (HUD_MODEL_STATE)->vertexCount; i++) {
        out[i].v.ob[0] = base[i].x + ((f32)target[i].x - base[i].x) * blend;
        out[i].v.ob[1] = base[i].y + ((f32)target[i].y - base[i].y) * blend;
        out[i].v.ob[2] = base[i].z + ((f32)target[i].z - base[i].z) * blend;
    }

    /* Each texture is shared by a pair of display-list entries. */
    if (value < 480) {
        resource = D_8009026E;
        state->resources[3] = resource;
        state->resources[2] = resource;
        resource = D_8009025A;
        state->resources[1] = resource;
        state->resources[0] = resource;
    } else if (value < 960) {
        resource = D_80090272;
        state->resources[3] = resource;
        state->resources[2] = resource;
        resource = D_8009025A;
        state->resources[1] = resource;
        state->resources[0] = resource;
    } else if (value < 1200) {
        resource = D_80090272;
        state->resources[3] = resource;
        state->resources[2] = resource;
        resource = D_80090266;
        state->resources[1] = resource;
        state->resources[0] = resource;
    } else {
        resource = D_80090272;
        state->resources[3] = resource;
        state->resources[2] = resource;
        resource = D_80090262;
        state->resources[1] = resource;
        state->resources[0] = resource;
    }
    /* Scale the interval by 255 before taking the signed quotient. */
    amount = ((value - 720) * 256 - (value - 720)) / 480;
    if (amount < 0) amount = 0;
    else if (amount > 255) amount = 255;
    /* Vertices 208 through 219 use the second set of RGB values. */
    tint[0] = amount;
    red = 255 + ((-tint[0] * 151) >> 8);
    green = 255 + ((-tint[0] * 164) >> 8);
    blue = 255;
    r = 255 + ((-tint[0] * 97) >> 8);
    g = 255 + ((-tint[0] * 94) >> 8);
    b = 255 + ((-tint[0] * 91) >> 8);
    for (i = 0; i < (HUD_MODEL_STATE)->vertexCount; i++) {
        if (i < 208) {
            out[i].v.cn[0] = (base[i].r * red) >> 8;
            out[i].v.cn[1] = (base[i].g * green) >> 8;
            out[i].v.cn[2] = (base[i].b * blue) >> 8;
        } else if (i > 219) {
            out[i].v.cn[0] = red;
            out[i].v.cn[1] = green;
            out[i].v.cn[2] = blue;
        } else {
            out[i].v.cn[0] = r;
            out[i].v.cn[1] = g;
            out[i].v.cn[2] = b;
        }
    }
    dt = D_800BE9E4;
    if (value > 1440) {
        state->speedY = 0.0f;
    } else if (value > 1200) {
        if (fabsf(state->speedY) < D_8009DD38) state->speedY = D_8009DD38;
    } else if (state->delay) {
        timer = state->delay - D_800BE9E4;
        if (timer <= 0) {
            timer = 0;
            state->speedY = D_8009DD3C;
            state->angleY = state->speedY * dt;
        }
        state->delay = timer;
    }
    state->angleY += state->speedY * dt;
    if (state->angleY > 2.0f) {
        state->angleY = 4.0f - state->angleY;
        state->speedY = -state->speedY;
    } else if (state->angleY < -2.0f) {
        state->angleY = -4.0f - state->angleY;
        state->speedY = -state->speedY;
    } else if (!state->delay && value < 1200 && state->angleY >= 0.0f && state->angleY < state->speedY * dt) {
        state->delay = (func_150ADA20() & 63) + 60;
        state->angleY = 0.0f;
        state->speedY = 0.0f;
    }
    if (value >= 1440 && state->angleX > -22.0f) {
        state->speedX -= 0.25f * D_800BE9E4;
        state->angleX += state->speedX;
    }
}

#undef HUD_MODEL_STATE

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
#define HUD_EMIT(hi,lo) do { cmd = dl++; cmd->words.w0 = (hi); cmd->words.w1 = (lo); } while (0)
void func_15042D94(s32, s32, u8, u8 *, ...);
void func_1504332C(u8, u8, u8, u8);
s32 func_150859AC(s16, s16);
u32 func_1510D0EC(s32, s32 *, s32, s32);
extern u8 D_8009DCE8[], D_8009DCEC[], D_8009DCF4[], D_8009DCF8[];

extern s8 D_80087270[], D_800E0AC0[];
extern u8 D_800873B4[], D_800873BC[], D_800873C4[], D_800873C8[];
extern Gfx D_80087390[];
typedef struct { u8 reserved[0x24]; f32 top, bottom, left, right; u8 tail[0x14C]; } OverlayView;
extern u8 *D_800BE628;
typedef struct { u8 reserved[0x1C]; s32 value, score; u8 pad[3]; s8 rank; u8 tail[0x5C]; } ScoreRow;
extern s32 D_80082FA0;
extern ScoreRow *D_800872A0;
extern s32 D_800873B0;
extern s8 D_8008FD8C;
extern s8 D_8008FD90;
extern u16 D_8008FDBC;
extern u16 D_8008FDC0;
extern s16 *D_8008FDD4;
extern f32 D_8008FE1C;
extern u8 D_800BEAC1;
extern s32 *D_800E0BD8;
extern s8 D_800E0BE7;
extern u8 D_CF1;
extern u8 D_CF2[];
extern u8 D_D13;
extern u8 D_D14;

/* Append per-view HUD commands and return the first unused display-list slot.
 * The icon passes share textures across visible views. Draw their rectangles
 * only after the loader reports success. */
Gfx *func_150918EC(Gfx *dl) {
    /* Each union holds locals used by separate HUD passes. A pass writes
     * its own member before use. No pass reads another member's bits. */
    union { s32 itemTop; s32 statusX; s32 score; } pass4;
    s32 itemRow;
    s32 origin;
    union { s32 top; s32 grenadeType; } activeView;
    union { s32 left; s32 radarCenterX; s32 statusIcon; } pass6;
    s32 iconT;
    union { s32 barRight; s32 spriteOffset; } pass0;
    union { s32 secondSegment; s32 grenadeWidth; } pass11;
    union { s32 markerY; s32 itemCount; } pass7;
    s32 radarSize;
    union { s32 radarCenterY; s32 panelValue; } pass8;
    s32 counterOrigin;
    s32 viewWidth;
    s32 markerRadius;
    union { s32 radarInset; s32 itemRight; } pass15;
    s32 radarExtent;
    s32 player;

    s32 index;
    s32 rowDelta;
    s32 rectStart;
    s32 radarTop;
    union { s32 grenadeX; s32 atlasOffset; } pass3;
    s32 firstSegment;
    s32 textureStep;
    u8 textureReady;
    u8 textureRequested;
    u8 barMode;
    union {s32 word; u8 player[4];} status;
    s8 drawGrenades;
    s16 coords[33];
    u8 *radarResource;
    Gfx *cmd;

    OverlayView *view;
    f32 inset;
    f32 radarX, radarY;
    union { s32 scoreOrigin; s32 statusRight; } pass10;
    s32 segmentCount;
    s32 reserved0;
    s32 barInset;
    union { s32 grenadeIndex; s32 itemIcon; s32 barShift; } pass1;
    f32 radarScale;
    union { s32 itemX; s32 statusCount; s32 iconIndex; } pass5;
    union { s32 grenadeT; s32 panelOffset; } pass2;
    s32 textureOffset;
    s32 reserved1;
    s32 itemType;
    s32 statusRowOffset;
    s32 grenadeHeight;
    u8 *barWidth;
    s8 rank;
    s8 rankLimit;
    union { struct126 *weaponState; struct126 *itemState; } pass14;
    struct126 *statusState;
    struct126 *grenadeState;
    struct127 *itemActor;
    union { struct127 *statusActor; struct127 *radarActor; } pass12;
    struct127 *grenadeActor;
    u32 grenadeTexture;
    u32 radarTexture;
    u32 iconTexture;
    u8 weaponFlags;
    u8 actorId;
    ScoreRow *scoreRow;

    /* Preserve the original stack frame in IDO. */
    (void)sizeof(reserved0);
    (void)sizeof(reserved1);
    barMode = 0;
    drawGrenades = 0;
    status.word = D_800873B0;
    viewWidth = (s32) (((OverlayView *)D_800BE628)->right - ((OverlayView *)D_800BE628)->left);
    gSPDisplayList(dl++, D_80087390);
    func_1504332C(0xFFU, 0xFFU, 0xFFU, 0xFFU);

    /* Scale screen offsets once. Texture steps use the inverse scale with 10 fractional bits. */
    textureStep = 0x400;
    if (D_8008FE1C != 1.0f) {
        textureStep = (s32)((f32)textureStep / D_8008FE1C);
        for (index = 0; index < 33; index++)
            coords[index] = (s16)(s32)((f32)index * D_8008FE1C);
    } else {
        for (index = 0; index < 33; index++)
            coords[index] = index;
    }

    /* Each view may show the icon and either counter independently. */
    if (D_8008FDC0 & 0xC02) {
        textureRequested = 0;
        textureReady = 0;
        player = 0;
        if (D_80082FA0 >= 0) {
            do {
                if (D_80087270[player] != 0xA) {
                    view = &((OverlayView *)D_800BE628)[player];
                    pass6.left = (s32) view->left;
                    activeView.top = (s32) ((f32) coords[6] + view->top);
                    if (D_8008FDC0 & 2) {
                        if (textureRequested == 0) {
                            textureRequested = 1;
                            iconTexture = func_1510D0EC((s32) &D_D14, NULL, 3, 0);
                            if (iconTexture != 0x80000000) {
                                gDPLoadTextureBlockS(dl++, iconTexture, G_IM_FMT_RGBA, G_IM_SIZ_32b, 32, 32,
                                    0, G_TX_CLAMP, G_TX_CLAMP, 5, 5, 0, 0);
                                textureReady = 1;
                            }
                            HUD_EMIT(0xEF002C3F, 0x504244);
                            HUD_EMIT(0xE7000000, 0);
                            HUD_EMIT(0xFB000000, -0x80U);
                        }
                        origin = coords[5] + pass6.left;
                        pass5.iconIndex = func_150859AC(player, 3);
                        pass0.spriteOffset = D_800873C4[pass5.iconIndex & 3] << 5;
                        iconT = D_800873C8[pass5.iconIndex >> 2] << 5;
                        if (textureReady != 0) {
                            gSPScisTextureRectangle(dl++,
                                origin * 4, activeView.top * 4, (origin + coords[5]) * 4, (activeView.top + coords[7]) * 4,
                                0, pass0.spriteOffset, iconT, textureStep, textureStep);
                        }
                    }
                    if (D_8008FDC0 & 0x400) {
                        counterOrigin = ((viewWidth >> 1) + pass6.left) - 8;
                        origin = counterOrigin;
                        if (D_8008FE1C != 1.0f) {
                            origin = counterOrigin - 8;
                        }
                        func_15042D94(origin, activeView.top, 0x41U, D_8009DCE8, (s32) D_8008FDD4[35 + player]);
                    }
                    if (D_8008FDC0 & 0x800) {
                        pass10.scoreOrigin = (viewWidth >> 1) + pass6.left + 0x10;
                        origin = pass10.scoreOrigin;
                        if (D_8008FE1C != 1.0f) {
                            origin = pass10.scoreOrigin + 0x10;
                        }
                        func_15042D94(origin, activeView.top, 0x41U, D_8009DCEC, D_800E0BD8[8 + D_800E0AC0[player]]);
                    }
                }
                player += 1;
            } while (D_80082FA0 >= player);
        }
    }

    /* Select the item sprite and the optional two-part meter. */
    if (D_8008FDC0 & 0x14) {
        textureRequested = 0;
        textureReady = 0;
        player = 0;
        if (D_80082FA0 >= 0) {
            do {
                if (D_80087270[player] != 0xA) {
                    inset = (f32) coords[5];
                    view = &((OverlayView *)D_800BE628)[player];
                    pass6.left = (s32) (view->left + inset);
                    pass15.itemRight = (s32) (view->right - inset);
                    activeView.top = (s32) (view->top + inset);
                    if (D_8008FDC0 & 4) {
                        itemActor = &((struct127 *)D_800CC2D0)[player];
                        pass14.itemState = itemActor->unk31C;
                        pass7.itemCount = 1;
                        itemType = pass14.itemState->unk75 & 0x7F;
                        if (itemActor->interaction_state == 0x1F) {
                            itemType = 0;
                        }
                        switch (itemType) {
                        case 0x9:
                            pass1.itemIcon = 0;
                            break;
                        case 0x16:
                            pass1.itemIcon = 1;
                            break;
                        case 0x14:
                        case 0x3F:
                            pass1.itemIcon = 3;
                            break;
                        case 0x20:
                            pass1.itemIcon = 5;
                            break;
                        case 0x18:
                        case 0x41:
                            pass1.itemIcon = 6;
                            break;
                        case 0x15:
                            pass1.itemIcon = 7;
                            break;
                        case 0x22:
                            pass1.itemIcon = 9;
                            break;
                        case 0x23:
                            pass1.itemIcon = 0xA;
                            break;
                        case 0x21:
                            pass1.itemIcon = 0xC;
                            break;
                        case 0x24:
                            pass1.itemIcon = 0xD;
                            break;
                        case 0x25:
                            pass1.itemIcon = 0xE;
                            break;
                        case 0x26:
                        case 0x3A:
                            pass1.itemIcon = -1;
                            if (itemActor->health != 0) {
                                drawGrenades = 1;
                            }
                            break;
                        case 0x38:
                            pass1.itemIcon = -1;
                            break;
                        case 0x32:
                        case 0x33:
                            pass7.itemCount = ((s8 *)pass14.itemState)[0x1AE];
                            pass1.itemIcon = 0xB;
                            break;
                        case 0x40:
                            pass1.itemIcon = 4;
                            rowDelta = -3;
                            break;
                        default:
                            if (D_800BE9F0 == 0x1A) {
                                pass1.itemIcon = 4;
                                rowDelta = 4;
                            } else {
                                pass1.itemIcon = -1;
                            }
                            break;
                        }
                        if (itemActor->unk13C != 0) {
                            pass1.itemIcon = -1;
                        }
                        if (pass1.itemIcon >= 0) {
                            index = 0;
                            if (textureRequested == 0) {
                                textureRequested = 1;
                                dl = func_15091534(dl, 0, &textureReady);
                            }
                            itemRow = pass1.itemIcon / 3;
                            pass5.itemX = (pass15.itemRight - coords[25]) * 4;
                            pass3.atlasOffset = D_800873B4[itemRow] << 5;
                            pass0.spriteOffset = coords[D_800873BC[itemRow]] * 4;
                            if (pass1.itemIcon == 4) {
                                index = 4;
                                pass0.spriteOffset -= 8;
                                pass3.atlasOffset += rowDelta * 32;
                            }
                            if (pass1.itemIcon == 1) {
                                pass0.spriteOffset -= 4;
                            }
                            do {
                                if (textureReady != 0) {
                                    pass4.itemTop = activeView.top * 4;
                                    gSPTextureRectangle(dl++,
                                        pass5.itemX, pass4.itemTop + index, coords[22] * 4 + pass5.itemX, pass4.itemTop + pass0.spriteOffset + index,
                                        0, (pass1.itemIcon % 3) * 25 << 5, pass3.atlasOffset, textureStep, textureStep);
                                }
                                pass7.itemCount -= 1;
                                pass5.itemX -= 0x48;
                            } while (pass7.itemCount > 0);
                        }
                    }
                    if (D_8008FDC0 & 0x10) {
                        if (textureRequested == 0) {
                            dl = func_15091534(dl, 0, &textureReady);
                        }
                        segmentCount = func_150859AC(player, 4);
                        firstSegment = (s32) (segmentCount + 1) >> 1;
                        origin = coords[22] + pass6.left;
                        if (((firstSegment * 5) != 0) && (textureReady != 0)) {
                            pass2.panelOffset = activeView.top * 4;
                            gSPTextureRectangle(dl++,
                                (origin - coords[firstSegment * 5]) * 4, pass2.panelOffset, origin * 4, coords[4] * 4 + pass2.panelOffset,
                                0, 0x620, 0xA0, textureStep, textureStep);
                        }
                        pass11.secondSegment = segmentCount >> 1;
                        if (((pass11.secondSegment * 5) != 0) && (textureReady != 0)) {
                            pass8.panelValue = activeView.top * 4;
                            gSPTextureRectangle(dl++,
                                (origin - coords[pass11.secondSegment * 5]) * 4, coords[5] * 4 + pass8.panelValue, origin * 4, coords[9] * 4 + pass8.panelValue,
                                0, 0x620, 0xA0, textureStep, textureStep);
                        }
                    }
                }
                player += 1;
            } while (D_80082FA0 >= player);
        }
    }

    /* The second atlas uses the same three-column layout. */
    if (D_8008FDC0 & 4) {
        textureRequested = 0;
        textureReady = 0;
        player = 0;
        if (D_80082FA0 >= 0) {
            do {
                if (D_80087270[player] != 0xA) {
                    view = &((OverlayView *)D_800BE628)[player];
                    pass12.statusActor = &((struct127 *)D_800CC2D0)[player];
                    pass10.statusRight = (s32) (view->right - 5.0f);
                    pass2.panelOffset = (s32) (view->top + 5.0f);
                    pass5.statusCount = 1;
                    pass6.statusIcon = -1;
                    statusRowOffset = 0;
                    if (pass12.statusActor->interaction_state == 0x1E) {
                        pass14.weaponState = pass12.statusActor->unk31C;
                        weaponFlags = pass14.weaponState->unk128;
                        pass1.barShift = 4;
                        if (weaponFlags & 1) {
                            pass6.statusIcon = 6;
                        } else if (weaponFlags & 2) {
                            pass6.statusIcon = 3;
                        } else if (weaponFlags & 0x80) {
                            pass6.statusIcon = 0;
                            pass1.barShift = 6;
                        } else if (weaponFlags & 0x10) {
                            pass6.statusIcon = 9;
                            pass1.barShift = -3;
                        }
                        if ((pass6.statusIcon >= 0) && (pass6.statusIcon != 3)) {
                            barMode = 1;
                            barWidth = player + status.player;
                            if (pass1.barShift > 0) {
                                *barWidth = (u8) ((s32) (*(u16 *)((u8 *)pass14.weaponState + 0x12C)) >> pass1.barShift);
                            } else {
                                *barWidth = (*(u16 *)((u8 *)pass14.weaponState + 0x12C)) << -pass1.barShift;
                            }
                        }
                    } else {
                        statusState = pass12.statusActor->unk31C;
                        pass8.panelValue = statusState->unk75 & 0x7F;
                        switch (pass8.panelValue) {
                        case 0x37:
                            pass6.statusIcon = 7;
                            break;
                        case 0x38:
                            pass6.statusIcon = 4;
                            break;
                        case 0x39:
                            pass6.statusIcon = 0xA;
                            break;
                        case 0x30:
                        case 0x31:
                            pass5.statusCount = ((s8 *)statusState)[0x1AE];
                            pass6.statusIcon = 6;
                            break;
                        case 0x3E:
                            status.player[player] = (u8) ((s32) (*(u16 *)((u8 *)statusState + 0x12C)) >> 4);
                            barMode = 2;
                            break;
                        }
                        statusRowOffset = 3;
                    }
                    if (pass6.statusIcon >= 0) {
                        if (textureRequested == 0) {
                            textureRequested = 1;
                            dl = func_15091534(dl, 1, &textureReady);
                        }
                        pass3.atlasOffset = (pass6.statusIcon % 3) * 25 << 5;
                        pass6.statusIcon /= 3; /* The table below is indexed by row. */
                        textureOffset = (D_800873B4[pass6.statusIcon] + statusRowOffset) * 32;
                        pass4.statusX = pass10.statusRight - coords[25];
                        do {
                            pass5.statusCount -= 1;
                            if (textureReady != 0) {
                                gSPTextureRectangle(dl++,
                                    pass4.statusX * 4, pass2.panelOffset * 4, (pass4.statusX + coords[22]) * 4, (coords[D_800873BC[pass6.statusIcon]] + pass2.panelOffset) * 4,
                                    0, pass3.atlasOffset, textureOffset, textureStep, textureStep);
                            }
                            pass4.statusX -= 0x12;
                        } while (pass5.statusCount > 0);
                    }
                }
                player += 1;
            } while (D_80082FA0 >= player);
        }
    }

    /* Draw the player bars after the icon pass has collected the widths. */
    if (barMode != 0) {
        HUD_EMIT(0xE7000000, 0);
        HUD_EMIT(0xEF002C3F, 0x0F0A4004);
        HUD_EMIT(0xFCFFFFFF, 0xFFFDF6FB);
        HUD_EMIT(0xFA000000, 0xFF0000FF);
        player = 0;
        if (barMode == 2) {
            barInset = 0xF;
        } else {
            barInset = 0x1E;
        }

        if (D_80082FA0 >= 0) {
            do {
                if (status.player[player] != 0) {
                    view = &((OverlayView *)D_800BE628)[player];
                    pass0.barRight = (s32) view->right - barInset;
                    pass2.panelOffset = (s32) view->top + 0xA;
                    gDPFillRectangle(dl++, pass0.barRight - status.player[player], pass2.panelOffset, pass0.barRight, pass2.panelOffset + 4);
                }
                player += 1;
            } while (D_80082FA0 >= player);
        }
    }

    /* Draw one grenade per count, moving left from the edge of the view. */
    if (drawGrenades != 0) {
        player = 0;
        grenadeTexture = func_1510D0EC((s32) &D_D13, NULL, 3, 0);
        gDPLoadTextureBlockS(dl++, grenadeTexture, G_IM_FMT_RGBA, G_IM_SIZ_16b, 32, 32,
            0, G_TX_CLAMP, G_TX_CLAMP, 5, 5, 0, 0);
        HUD_EMIT(0xE7000000, 0);
        HUD_EMIT(0xEF002C3F, 0x504244);
        grenadeActor = ((struct127 *)D_800CC2D0);
        if (D_80082FA0 >= 0) {
            do {
                grenadeState = grenadeActor->unk31C;
                activeView.grenadeType = grenadeState->unk75 & 0x7F;
                if ((activeView.grenadeType == 0x26) || (activeView.grenadeType == 0x3A)) {
                    view = &((OverlayView *)D_800BE628)[player];
                    origin = (s32) view->top + 5;
                    rectStart = origin * 4;
                    pass3.grenadeX = ((s32) view->right - 0xF) * 4;
                    if ((D_800BE9F0 == 0x1A) || (D_800BE9F0 == 0x3F)) {
                        pass11.grenadeWidth = 0xB;
                        textureOffset = 0x200;
                        grenadeHeight = 0xE;
                        pass2.grenadeT = 0x1E0;
                    } else {
                        actorId = grenadeActor->id;
                        if ((actorId == 0x75) || (actorId == 0xB1)) {
                            grenadeHeight = 0x14;
                            textureOffset = 0xC0;
                            pass11.grenadeWidth = 5;
                            pass2.grenadeT = 0x100;
                        } else {
                            if (actorId == 0x3B) {
                                pass11.grenadeWidth = 0xB;
                                grenadeHeight = 0xE;
                                textureOffset = 0x200;
                                pass2.grenadeT = 0x1E0;
                            } else {
                                grenadeHeight = 9;
                                pass11.grenadeWidth = 8;
                                textureOffset = 0x240;
                                pass2.grenadeT = 0x60;
                            }
                        }
                    }
                    pass1.grenadeIndex = 0;
                    if ((s32) grenadeState->grenade_count > 0) {
                        do {
                            gSPScisTextureRectangle(dl++,
                                pass3.grenadeX, rectStart, pass3.grenadeX + coords[pass11.grenadeWidth] * 4, rectStart + coords[grenadeHeight] * 4,
                                0, textureOffset, pass2.grenadeT, 1024, textureStep);
                            pass1.grenadeIndex += 1;
                            pass3.grenadeX -= 0x2C;
                        } while (pass1.grenadeIndex < (s32) grenadeActor->unk31C->grenade_count);
                    }
                }
                player += 1;
                grenadeActor ++;
            } while (D_80082FA0 >= player);
        }
    }

    /* Draw the score panel only when the score rows are available. */
    if ((D_8008FDC0 & 0x80) && (D_800872A0 != 0)) {
        rankLimit = D_800E0BE7;
        player = 0;
        if (D_80082FA0 >= 0) {
            do {
                pass8.panelValue = (s32) ((OverlayView *)D_800BE628)[player].top + 5;
                func_1504332C(0xFFU, 0xFFU, 0xFFU, 0xFFU);
                scoreRow = D_800872A0 + player;
                pass4.score = scoreRow->score;
                if (pass4.score > 0) {
                    func_150916B4((s32) ((OverlayView *)D_800BE628)[player].left + 0x17, pass8.panelValue + 0x19, pass4.score, 0xC0);
                    scoreRow = D_800872A0 + player;
                }
                rank = scoreRow->rank + 1;
                pass2.panelOffset = (s32) ((OverlayView *)D_800BE628)[player].left + (viewWidth >> 1);
                if (rankLimit >= rank) {
                    func_15042D94(pass2.panelOffset, pass8.panelValue, 0xC1U, D_8009DCF4, D_800E0BD8[8 + D_800E0AC0[player]]);
                    func_15042D94((s32) ((OverlayView *)D_800BE628)[player].left + 0x1D, pass8.panelValue + 0xE, 0xC1U, D_8009DCF8, (s32) rank, (s32) rankLimit);
                    func_150916B4(pass2.panelOffset, (s32) ((OverlayView *)D_800BE628)[player].bottom - 0xC, (D_800872A0 + player)->value, 0xC0);
                }
                player += 1;
            } while (D_80082FA0 >= player);
        }
    }

    /* Project actor X and Z into the radar for each active viewport. */
    if ((D_800BEAC1 == 0) && (D_8008FDC0 & 0x1000)) {
        radarScale = 0.013f;
        player = 0;
        pass6.radarCenterX = ((s32) ((OverlayView *)D_800BE628)->right - coords[32]) * 4;
        if (D_8008FE1C != 1.0f) {
            markerRadius = 6;
            radarScale *= 1.56f;
            radarSize = 0x63;
        } else {
            markerRadius = 4;
            radarSize = 0x40;
        }
        if (D_8008FDBC & 0x40) {
            radarResource = D_CF2;
        } else {
            radarResource = &D_CF1;
        }
        radarTexture = func_1510D0EC((s32) radarResource, NULL, 3, 0);
        gDPLoadTextureBlockS(dl++, radarTexture, G_IM_FMT_IA, G_IM_SIZ_8b, 64, 64,
            0, G_TX_CLAMP, G_TX_CLAMP, 6, 6, 0, 0);
        HUD_EMIT(0xEF002C3F, 0x504244);
        if (D_8008FD90 > 0) {
            do {
                if (func_150859AC(player, 3) > 0) {
                    pass8.radarCenterY = (coords[24] + (s32) ((OverlayView *)D_800BE628)[player].top + coords[21]) * 4;
                    cmd = dl++;
                    cmd->words.w0 = 0xE7000000;
                    cmd->words.w1 = 0;
                    cmd = dl++;
                    cmd->words.w1 = -0x80U;
                    cmd->words.w0 = 0xFB000000;
                    cmd = dl++;
                    cmd->words.w0 = 0xFC129A25;
                    cmd->words.w1 = 0xFF37FFFF;
                    pass15.radarInset = coords[32];
                    rectStart = pass6.radarCenterX - pass15.radarInset * 4;
                    radarTop = pass8.radarCenterY - pass15.radarInset * 4;
                    radarExtent = radarSize * 4;
                    gSPScisTextureRectangle(dl++,
                        rectStart, radarTop, rectStart + radarExtent, radarTop + radarExtent,
                        0, 0, 0, textureStep, textureStep);
                    cmd = dl++;
                    cmd->words.w0 = 0xE7000000;
                    cmd->words.w1 = 0;
                    cmd = dl++;
                    cmd->words.w1 = -0x403U;
                    cmd->words.w0 = 0xFC62FEC5;
                    index = 0;
                    pass12.radarActor = ((struct127 *)D_800CC2D0);
                    do {
                        if ((index == player) || ((index < D_8008FD8C) && (func_150859AC(index, 3) > 0)) || ((s8) pass12.radarActor->pad328[0] != 0)) {
                            cmd = dl++;
                            cmd->words.w0 = 0xE7000000;
                            cmd->words.w1 = 0;
                            radarY = (f32)pass8.radarCenterY + 3.4f;
                            radarX = (f32)pass6.radarCenterX + 3.6f;
                            if (index == player) {
                                cmd = dl++;
                                cmd->words.w0 = 0xFB000000;
                                cmd->words.w1 = 0xFF00FF;
                            } else if (index < D_8008FD8C) {
                                cmd = dl++;
                                cmd->words.w0 = 0xFB000000;
                                cmd->words.w1 = 0xFF0000FF;
                            } else {
                                cmd = dl++;
                                cmd->words.w0 = 0xFB000000;
                                cmd->words.w1 = -1U;
                            }
                            pass0.spriteOffset = (s32) (radarX + (f32) (s32) (pass12.radarActor->x_position * radarScale));
                            pass7.markerY = (s32) (radarY + (f32) (s32) (pass12.radarActor->z_position * radarScale));
                            gSPScisTextureRectangle(dl++,
                                pass0.spriteOffset - markerRadius, pass7.markerY - markerRadius, pass0.spriteOffset + markerRadius, pass7.markerY + markerRadius,
                                0, 0, 0, 1024, 1024);
                        }
                        index += 1;
                        pass12.radarActor ++;
                    } while (index != 0x19);
                }
                player += 1;
            } while (player < D_8008FD90);
        }
    }
    if ((D_800BEAC1 == 0) && (D_8008FDC0 & 0x20)) {
        dl = func_15093B58(dl, textureStep, coords, 0x2C30U, 0U);
    }
    return dl;
}

#undef HUD_EMIT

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


extern s8 D_8008FD90, D_8008FD8C;
extern u8 D_CF2[], D_800CC2D0[], *D_800BE628, *D_800DBFF0, D_800AB62C[];
extern u16 D_800E0BCC;
extern f32 D_8009DE7C, D_8009DE80, D_8009DE84, D_8009DE88, D_8009DE8C, D_8009DE90;
s32 func_150859AC(s16, s16);
s32 func_15085DA8(f32);
f32 sinf(f32);
f32 cosf(f32);
#define RADAR_FIELD(t, p, o) (*(t *)((p) + (o)))
#define RADAR_POS(p, o) RADAR_FIELD(f32, p, o)
#define RADAR_ACTOR(i) (D_800CC2D0 + (i) * 0x32C)
/* Rotate nearby actors into each active viewport's radar and mark floor differences. */
Gfx *func_15093B58(Gfx *cursor, s32 step, s16 *coords, u32 mode, u8 inset) {
    f32 scale, zoom, centerX, centerZ, cosine, sine, angle, x, range, z;
    u32 texture;
    s32 i, j, spacing, radius, size;
    s8 other, floor;
    s32 focus;
    u8 *actor, *target, *view, *camera;
    s32 color;
    s32 px, py, width, increment;
    s32 compact;
    s32 cx, cy;
    scale = D_8009DE7C;
    range = 3136.0f;
    spacing = step;
    radius = coords[16];
    zoom = inset ? D_8009DE80 : 1.0f;
    if (D_8008FD90 == 1) {
        scale = D_8009DE84;
        range = 7744.0f;
        spacing = (step * 2) / 3;
        radius = coords[24];
    }
    scale *= D_8008FE1C;
    range *= D_8008FE1C;
    size = D_8008FE1C == 1.0f ? 4 : 6;
    texture = func_1510D0EC((s32)(D_CF2 + 1), 0, 3, 0);
    if (texture == 0x80000000)
        return cursor;
    gDPLoadTextureBlockS(cursor++, texture, G_IM_FMT_IA, G_IM_SIZ_8b, 32, 32, 0, G_TX_CLAMP, G_TX_CLAMP, 5,
                         5, 0, 0);
    gDPSetOtherMode(cursor++, mode | 15, 0x504244);
    for (i = 0; i < D_8008FD90; i++) {
        if (func_150859AC(i, 3) <= 0)
            continue;
        actor = RADAR_ACTOR(i);
        view = D_800BE628 + i * 0x180;
        compact = inset;
        cx = ((s32)RADAR_POS(view, 0x30) - coords[7] - radius) * 4;
        cy = ((s32)RADAR_POS(view, 0x24) + coords[21] + radius) * 4;
        if (compact) {
            cx -= 454;
            cy -= 70;
        }
        gDPPipeSync(cursor++);
        gDPSetEnvColor(cursor++, 255, 255, 255, 128);
        gDPSetCombine(cursor++, 0x129A25, 0xFF37FFFF);
        if (compact) {
            width = (s32)(radius * 4 * D_8009DE88);
            increment = (s32)((s32)(f32)spacing * D_8009DE8C);
        } else {
            width = radius * 4;
            increment = spacing;
        }
        gSPScisTextureRectangle(cursor++, cx - width, cy - width, cx + width, cy + width, 0, 0, 0,
                                increment, increment);
        gDPPipeSync(cursor++);
        gDPSetCombine(cursor++, 0x62FEC5, 0xFFFFFBFD);
        gDPSetEnvColor(cursor++, 255, 0, 0, 255);
        camera = D_800DBFF0 + i * 0x9A0;
        angle = RADAR_POS(camera, 0x37C) * D_8009DE90;
        sine = sinf(angle);
        cosine = cosf(angle);

        /* A spectator tracks one of the first two actor slots. */
        if (RADAR_FIELD(s32, actor, 0) != 0x25) {
            focus = -1;
            centerX = RADAR_POS(actor, 20);
            centerZ = RADAR_POS(actor, 28);
            floor = func_15085DA8(RADAR_POS(actor, 24));
        } else {
            focus = 0;
            if (RADAR_FIELD(u8 *, actor, 0x318) && RADAR_FIELD(u8 *, actor, 0x318)[0x23D] == 3)
                focus = 1;
            centerX = RADAR_POS(RADAR_ACTOR(focus), 20);
            centerZ = RADAR_POS(RADAR_ACTOR(focus), 28);
            floor = func_15085DA8(RADAR_POS(RADAR_ACTOR(focus), 24));
        }
        j = 0;
        do {
            if (j == i || j == focus)
                continue;
            target = RADAR_ACTOR(j);
            if (!RADAR_FIELD(s32, target, 0) || !RADAR_FIELD(s8, target, 0x328))
                continue;
            color = RADAR_FIELD(s8, target, 0x328) - 1;
            if (j < D_8008FD8C) {
                if (func_150859AC(j, 3) <= 0)
                    color = -1;
                else if (func_150859AC(j, 4) <= 0)
                    color = -1;
                else if (D_800E0BCC & (1 << j))
                    color = -1;
                else if (!target[0x1CA])
                    color = -1;
                else if ((RADAR_FIELD(u8 *, target, 0x31C)[0x75] & 127) == 33)
                    color = -1;
            }
            if (color == -1)
                continue;
            /* Each radar color occupies three bytes. */
            color += color + color;
            x = (RADAR_POS(target, 20) - centerX) * scale;
            z = (RADAR_POS(target, 28) - centerZ) * scale;
            if (x * x + z * z < range) {
                gDPPipeSync(cursor++);
                gDPSetEnvColor(cursor++, D_800AB62C[color], D_800AB62C[color + 1], D_800AB62C[color + 2],
                               255);
                px = (s32)((x * cosine - z * sine) * zoom) + cx;
                py = (s32)((x * sine + z * cosine) * zoom) + cy;
                gSPScisTextureRectangle(cursor++, px - size, py - size, px + size, py + size, 0, 0, 0, 1024,
                                        1024);
                other = func_15085DA8(RADAR_POS(target, 24));
                if (floor != other) {
                    gDPPipeSync(cursor++);
                    gDPSetEnvColor(cursor++, 0, 0, 0, 255);
                    if (floor < other) {
                        gSPScisTextureRectangle(cursor++, px - size, py - size - size, px + size, py - size,
                                                0, 0, 0, 1024, 1024);
                    } else if (other < floor) {
                        gSPScisTextureRectangle(cursor++, px - size, py + size, px + size, py + size + size,
                                                0, 0, 0, 1024, 1024);
                    }
                }
            }
        } while (++j < 25);
    }
    return cursor;
}
#undef RADAR_FIELD
#undef RADAR_POS
#undef RADAR_ACTOR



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
