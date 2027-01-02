#include <ultra64.h>
#include "game/hud_sprite.h"

extern s32 D_800D24C0;
extern u8 D_800D2460[6][16];
f32 func_15048A40(u8);
s32 func_150ADA20(void);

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

extern structC1D70Source D_800903D4, D_80091840;
extern s32 D_800BE9E4;
u32 func_1510D0EC(s32, s32 *, s32, s32);
s32 func_15094F70(s32, structC1D70Source *, s32, u8 *, s32, s32, s32, s32, s32);
Gfx *func_15095A48(Gfx *, ProjectedPacket95B08 *, f32, f32);

/* Draw pulsing sprites first, then the randomly flipped, timed sprites. */
Gfx *func_15090630(Gfx *cursor) {
    ProjectedPacket95B08 packet;
    HudSprite *sprite;
    s16 x, y, side;
    s16 first;
    u32 flags;
    f32 wave, size, scaleX;
    s32 extent;

    packet.alpha = 255;
    packet.flipFlags = 0;
    gDPPipeSync(cursor++);
    gDPSetCombineLERP(cursor++, 0, 0, 0, TEXEL0, PRIMITIVE, 0, TEXEL1, 0,
                      0, 0, 0, COMBINED, 0, 0, 0, COMBINED);
    gDPSetOtherMode(cursor++, G_CYC_2CYCLE | G_TF_BILERP | G_TC_FILT | 15,
                    G_ZS_PRIM | G_RM_PASS | G_RM_XLU_SURF2);

    /* D_800D24C0 marks the end of the six 16-byte records. */
    first = 1;
    /* Keep the first loop header with its base for IDO address scheduling. */
    sprite = (HudSprite *)D_800D2460; do {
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
            /* Reuse the wave sample for the vertical scale after computing X. */
            scaleX = 0.2f * wave + 1.0f;
            wave = -0.2f * wave + 1.0f;
            packet.extentX = size * scaleX;
            packet.extentY = size * wave;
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
