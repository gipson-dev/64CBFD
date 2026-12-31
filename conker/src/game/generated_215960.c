#include <ultra64.h>
#include "variables.h"
u32 func_1510D0EC(s32, s32 *, s32, s32);
void func_1504332C(u8, u8, u8, u8);
void func_15042D94(s32, s32, u8, u8 *, ...);
s32 func_150859AC(s16 slot, s16 field);
extern s16 D_8008FDCC;
extern s32 D_800E0A90;
extern u8 D_800E0B94;
extern u8 D_800BE616;
extern u8 D_800BE740;
extern s8 D_8008FD90;
extern s8 D_800E0BD3;
extern u8 **D_800E0BD8;
extern Gfx *(*D_8008FFF4[])(Gfx *);
extern Gfx *(*D_8008FFC0[])(Gfx *);
extern s16 D_800E0C78;
extern s32 D_800BEBA4;
extern Gfx *D_800BE9C8[];
extern f32 D_8008FE1C;
extern f32 D_8008FE20;
extern u16 D_8008FDC0;
extern Gfx D_80090028;
extern u8 D_8009006C[];
extern u8 D_80090070[];
extern u8 D_800ABA90[][4];
extern u8 D_800ABAA0;
extern u8 D_800ABAA4;
s32 func_15086D48(s32);
s32 func_15086CBC(s32, f32 *, f32 *, f32 *);
extern s8 D_80087268;
extern s8 *D_8008FDD4;
extern s32 D_800BE9AC;
extern s16 D_800E0AA0[];
extern s8 D_800E0BB0;
extern u16 D_800E0BCC;
extern s8 D_800E0C00[];
extern u8 D_D10;
extern u8 D_D14;
extern u8 D_D16;
Gfx *func_151ED1E0(Gfx *);
Gfx *func_151E966C(Gfx *, s32, s32, s8, volatile u8);
Gfx *func_151E9D18(Gfx *, s32, s32);
void func_1503F7B8(u8 *);

typedef struct {
    u8 *sourceLists;
    u32 *entries[4];
    u8 count;
    u8 textureCountdown;
    u8 pad16[6];
    u8 *source;
    u8 *transform;
    u8 *resource;
    f32 matrices[2][4][4];
} ResourceOwner215960;

extern ResourceOwner215960 *D_80090058;

/* Run the active display callback and draw the status text on its frame interval. */

Gfx *func_151E84B0(Gfx *commands) {
    s32 index = 0;
    Gfx *(*callback)(Gfx *);

    D_8003C8E0 = 0x09000001;
    commands = func_151ED1E0(commands);
    callback = D_8008FFF4[D_800E0B94];
    if (callback != NULL) {
        commands = callback(commands);
    }

    if (D_80000300 != 0) {
        if ((D_800BE616 != 0) && (D_8008FD90 >= 2)) {
            if ((D_800BE740 & 0xF) == 0) {
                if (D_800E0BD3 == 1) {
                    index = 0x33;
                } else if (D_800E0BD3 == 2) {
                    index = 0x16;
                }
            }
        } else if ((D_800BE740 & 1) == 0) {
            if (D_800E0BD3 == 1) {
                index = 0x32;
            } else if (D_800E0BD3 == 2) {
                index = 0x15;
            }
        }
    }

    if (index != 0) {
        func_1504332C(0xFF, 0xFF, 0xFF, 0xFF);
        func_15042D94(0x94, 0xC8, 0x81, D_800E0BD8[index]);
    }

    D_8003C8E0 = 0;
    return commands;
}

Gfx *func_151E8620(Gfx *cursor) {
    s32 mode;
    Gfx *original;
    Gfx *(*callback)(Gfx *);
    s32 overflow;

    mode = D_800E0B94;
    original = cursor;
    D_8003C8E0 = 0x09000000;
    callback = D_8008FFC0[mode];
    if (callback != NULL) {
        cursor = callback(cursor);
    }

    if (D_800E0B94 != 0) {
        D_80090058 = 0;
        D_800E0C78 = 0;
    }

    D_8003C8E0 = 0;
    if (D_800BEBA4 < (cursor - D_800BE9C8[D_800BE9C0])) {
        overflow = 1;
    } else {
        overflow = 0;
    }
    if (overflow != 0) {
        return original;
    }
    return cursor;
}

Gfx *func_151E86E4(Gfx *display_list, s32 ulx, s32 uly, s32 lrx, s32 lry,
                   s32 tile, s32 s, s32 t, s32 dsdx, s32 dtdy) {
    f32 scaleX;
    if (D_8008FE1C != 1.0f) {
        scaleX = D_8008FE1C;
        ulx = (s32) ((f32) ulx * scaleX);
        lrx = (s32) ((f32) lrx * scaleX);
        uly = (s32) ((f32) uly * D_8008FE20);
        lry = (s32) ((f32) lry * D_8008FE20);
        dsdx = (s32) ((f32) dsdx / scaleX);
        dtdy = (s32) ((f32) dtdy / D_8008FE20);
    }

    gSPScisTextureRectangle(display_list++, ulx, uly, lrx, lry, tile,
                            s, t, dsdx, dtdy);
    return display_list;
}

Gfx *func_151E89A0(Gfx *display_list, s32 unused, s32 alpha) {
    u32 texture;
    s32 row_x;
    s32 hud_y;
    s32 index;
    s32 score;
    s32 divisor;
    s32 digit;
    s32 row_step;
    s32 digit_x;
    s8 started;
    s8 done;
    s32 selected;
    s32 icon_width;
    s32 icon_flag;
    s32 icon_t;
    s32 kind;
    volatile u8 nearby;
    u8 status_flags;
    struct127 *object;
    u8 *owner;
    f32 target_x;
    f32 target_y;
    f32 target_z;
    s32 icon_row;
    s32 bit;
    s32 u, v;

    status_flags = 0;
    D_8008FDBC &= ~0x10;

    gSPDisplayList(display_list++, &D_80090028);
    gDPSetCombine(display_list++, 0x12FE25, 0xFFFFF3F9);

    if (D_80082FA0 == 0) {
        hud_y = 0x320;
    } else {
        hud_y = 0x198;
    }

    row_step = 0x124;
    if (D_800E0BB0 > 0) {
        row_step = 0x124 / D_800E0BB0;
    }

    /* A selection can survive a player change. Keep the signed -1 sentinel. */
    D_800E0BCC = 0;
    nearby = 0;
    selected = -1;
    index = 0;
    if (D_8008FD8C > 0) {
        object = D_800CC2D0;
        do {
            bit = 1 << index;
            owner = (u8 *) object->unk31C;
            kind = owner[0x75] & 0x7F;
            if ((object->unk13C != 0) || (owner[0x128] & 0x20)) {
                selected = *((u8 *) object + 0x128);
                D_800E0BCC |= bit;
            }

            if ((selected != -1) && (D_8008FDC0 & 0x8000)) {
                if (selected == 0) {
                    status_flags |= 2;
                } else {
                    status_flags |= 1;
                }
                selected = -1;
            }

            if ((*((u8 *) object + 0x128) == 1) && (object->unk2E4 != 0) &&
                (D_8008FDC0 & 0x4000)) {
                status_flags |= 4;
            }

            if (kind == 0x25) {
                func_15086CBC(func_15086D48(0x49), &target_x, &target_y, &target_z);
                target_x -= object->x_position;
                target_z -= object->z_position;
                target_z = target_x * target_x + target_z * target_z;
                /* Compare squared horizontal distance with a 2500-unit radius. */
                if (target_z < 6250000.0f) {
                    /* Finish the distance comparison before updating the nearby flags. */
                    goto markNearby;
markNearby:
                    nearby = 1;
                    D_8008FDBC |= 0x10;
                }
                D_800E0BCC |= bit;
            }

            index++;
            object++;
        } while (index < D_8008FD8C);
    }

    texture = 0;
    if ((D_800BE9AC & 0x1F) < 0xB) {
        D_800E0BCC = 0;
        nearby = 0;
        selected = -1;
        status_flags = 0;
    }

    if (D_8008FDC0 & 9) {
        texture = func_1510D0EC((s32)(u32)&D_D14, 0, 3, 0);
        if (texture != 0x80000000) {
            gDPSetTextureImage(display_list++, G_IM_FMT_RGBA, G_IM_SIZ_32b, 1,
                               texture);
            gDPSetTile(display_list++, G_IM_FMT_RGBA, G_IM_SIZ_32b, 0, 0,
                       G_TX_LOADTILE, 0, G_TX_CLAMP, 5, 0, G_TX_CLAMP, 5, 0);
            gDPLoadSync(display_list++);
            gDPLoadBlock(display_list++, G_TX_LOADTILE, 0, 0, 0x3FF, 0);
            gDPPipeSync(display_list++);
            gDPSetTile(display_list++, G_IM_FMT_RGBA, G_IM_SIZ_32b, 8, 0,
                       G_TX_RENDERTILE, 0, G_TX_CLAMP, 5, 0, G_TX_CLAMP, 5, 0);
            gDPSetTileSize(display_list++, G_TX_RENDERTILE, 0, 0, 0x7C, 0x7C);
            gDPSetOtherMode(display_list++, 0x00002C3F, 0x00504244);
        } else {
            texture = 0;
        }
    }

    /* Texture loading and score rendering can change the HUD flags. */
    if ((D_8008FDC0 & 8) && (texture != 0)) {
        row_x = row_step >> 1;
        if (D_800E0BB0 > 0) {
            index = 0;
            do {
                started = 0;
                done = 0;
                score = func_150859AC((s16) index, 6);
                gDPPipeSync(display_list++);
                gDPSetEnvColor(display_list++,
                               ((u8 *)D_800ABA90 + (index << 2))[0],
                               ((u8 *)D_800ABA90 + (index << 2))[1],
                               ((u8 *)D_800ABA90 + (index << 2))[2], alpha);

                display_list = func_151E86E4(display_list, (row_x + 3) << 2,
                                             hud_y, (row_x + 0xA) << 2, hud_y + 0x1C, 0,
                                             0x1C0, 0x200, 0x400, 0x400);
                digit_x = (row_x + 0xA) << 2;
                divisor = 10000;
                do {
                    digit = score / divisor;
                    if ((digit != 0) || (started != 0) || (divisor == 1)) {
                        started = 1;
                        u = D_8009006C[digit & 3];
                        v = D_80090070[digit >> 2];
                        display_list = func_151E86E4(
                            display_list, digit_x, hud_y, digit_x + 0x14,
                            hud_y + 0x1C, 0, u << 5,
                            v << 5, 0x400, 0x400);
                        digit_x += 0x18;
                    }
                    score -= digit * divisor;
                    if (divisor == 1) {
                        done = 1;
                    }
                    divisor /= 10;
                } while (done == 0);

                row_x += row_step;
                index++;
            } while (index < D_800E0BB0);
        }
    }

    if (D_8008FDC0 & 1) {
        display_list = func_151E966C(display_list, hud_y, selected, 0, 1);
    }

    if ((nearby != 0) || (selected != -1)) {
        if (D_8008FDC0 & 0x4000) {
            index = (s32)(u32)(&D_D16 + 1);
        } else {
            index = (s32)(u32)&D_D16;
        }
        texture = func_1510D0EC(index, 0, 3, 0);
        if (texture != 0x80000000) {
            gDPSetTextureImage(display_list++, G_IM_FMT_CI, G_IM_SIZ_16b, 1, texture);
            gDPSetTile(display_list++, G_IM_FMT_CI, G_IM_SIZ_16b, 0, 0,
                       G_TX_LOADTILE, 0, G_TX_CLAMP, 6, 0, G_TX_CLAMP, 6, 0);
            gDPLoadSync(display_list++);
            gDPLoadBlock(display_list++, G_TX_LOADTILE, 0, 0, 0x3FF, 0);
            gDPPipeSync(display_list++);
            gDPSetTile(display_list++, G_IM_FMT_CI, G_IM_SIZ_4b, 4, 0,
                       G_TX_RENDERTILE, 0, G_TX_CLAMP, 6, 0, G_TX_CLAMP, 6, 0);
            gDPSetTileSize(display_list++, G_TX_RENDERTILE, 0, 0, 0xFC, 0xFC);
            gDPSetTextureImage(display_list++, G_IM_FMT_RGBA, G_IM_SIZ_16b, 1, texture + 0x800);
            gDPLoadSync(display_list++);
            gDPLoadTLUTCmd(display_list++, 6, 15);
            gDPSetOtherMode(display_list++, 0x00AC3F, 0x00504244);
            gDPSetEnvColor(display_list++, 255, 255, 255, alpha);

            if (nearby != 0) {
                display_list = func_151E86E4(display_list, 0x238, 0xC, 0x268,
                                             0x48, 0, 0x640, 0x660, 0x400,
                                             0x400);
            }
            if (selected != -1) {
                if (D_8008FDC0 & 0x4000) {
                    display_list = func_151E86E4(display_list, 0x220, 0xC,
                                                 0x250, 0x48, 0, 0x600,
                                                 0x540, 0x400, 0x400);
                } else {
                    icon_row = 0;
                    if (D_8008FDC0 & 1) {
                        icon_t = 0x1A;
                    } else {
                        icon_t = 0x26;
                        icon_row = 0xB;
                    }
                    display_list = func_151E86E4(
                        display_list, 0x238, (icon_row + 3) << 2, 0x268,
                        (icon_row + 0xE) << 2, 0, 0x640, icon_t << 5,
                        0x400, 0x400);
                }
            }
        }
    }

    /* The third warning bit selects the narrow icon texture. */
    icon_width = 0x20;
    icon_flag = status_flags & 4;
    if (status_flags != 0) {
#if defined(__sgi) && !defined(__GNUC__)
        /* Keep IDO's texture selection separate from the warning flag test. */
selectWarningTexture:
#endif
        if (icon_flag != 0) {
            index = (s32)(u32)&D_D10 + 1;
            icon_width = 0x10;
        } else {
            index = (s32)(u32)&D_D10;
        }
        texture = func_1510D0EC(index, 0, 3, 0);
        if (texture != 0x80000000) {
            gDPPipeSync(display_list++);
            gDPSetTextureImage(display_list++, G_IM_FMT_RGBA, G_IM_SIZ_32b, 1,
                               texture);
            gDPSetTile(display_list++, G_IM_FMT_RGBA, G_IM_SIZ_32b, 0, 0,
                       G_TX_LOADTILE, 0, G_TX_CLAMP, 5, 0, G_TX_CLAMP, 5, 0);
            gDPLoadSync(display_list++);
            gDPLoadBlock(display_list++, G_TX_LOADTILE, 0, 0, (icon_width << 5) - 1, 0);
            gDPPipeSync(display_list++);
            gDPSetTile(display_list++, G_IM_FMT_RGBA, G_IM_SIZ_32b, ((icon_width * 2) + 7) >> 3, 0,
                       G_TX_RENDERTILE, 0, G_TX_CLAMP, 5, 0, G_TX_CLAMP, 5, 0);
            gDPSetTileSize(display_list++, G_TX_RENDERTILE, 0, 0, (icon_width - 1) << 2, 0x7C);
            gDPSetOtherMode(display_list++, 0x00000C3F, 0x00504244);
            gDPSetEnvColor(display_list++, 255, 255, 255, 255);

            if (status_flags & 1) {
                icon_row = hud_y - 0x10;
                display_list = func_151E86E4(display_list, 0xA0, icon_row,
                                             0xE0, icon_row + 0x40, 0, 0,
                                             0x200, 0x400, 0x400);
            }
            if (status_flags & 2) {
                icon_row = hud_y - 0x10;
                /* Keep the adjusted row live for both edges of this icon. */
                goto drawRightIcon;
drawRightIcon:
                display_list = func_151E86E4(display_list, 0x3B0, icon_row,
                                             0x3F0, icon_row + 0x40, 0,
                                             0x200, 0x200, 0x400, 0x400);
            }
            if (icon_flag != 0) {
                display_list = func_151E86E4(display_list, 0x250, 0xC, 0x280,
                                             0x48, 0, 0, 0x200, 0x400,
                                             0x400);
            }
        }
    }

    if (D_8008FDC0 & 0x6340) {
        display_list = func_151E9D18(display_list, hud_y, 1);
    }
    return display_list;
}

Gfx *func_151E966C(Gfx *display_list, s32 y, s32 selected_row,
                   s8 load_texture, volatile u8 refresh_counts) {
    s8 hidden_mask;
    s32 first_center;
    s32 life_count;
    s32 player;
    s32 box;
    s32 box_x;
    s32 icon_center;
    s32 row_step;
    s32 texture;
    u8 *color;

    hidden_mask = 0;
    if (load_texture != 0) {
        texture = func_1510D0EC((s32)(u32)&D_D14, 0, 3, 0);
        if (texture == 0x80000000) {
            return display_list;
        }

        gDPPipeSync(display_list++);
        gDPSetCombine(display_list++, 0x12FE25, 0xFFFFF3F9);
        gDPSetTextureImage(display_list++, G_IM_FMT_RGBA, G_IM_SIZ_32b, 1,
                           texture);
        gDPSetTile(display_list++, G_IM_FMT_RGBA, G_IM_SIZ_32b, 0, 0,
                   G_TX_LOADTILE, 0, G_TX_CLAMP, 5, 0, G_TX_CLAMP, 5, 0);
        gDPLoadSync(display_list++);
        gDPLoadBlock(display_list++, G_TX_LOADTILE, 0, 0, 0x3FF, 0);
        gDPPipeSync(display_list++);
        gDPSetTile(display_list++, G_IM_FMT_RGBA, G_IM_SIZ_32b, 8, 0,
                   G_TX_RENDERTILE, 0, G_TX_CLAMP, 5, 0, G_TX_CLAMP, 5, 0);
        gDPSetTileSize(display_list++, G_TX_RENDERTILE, 0, 0, 0x7C, 0x7C);
        gDPSetOtherMode(display_list++, 0x00002C3F, 0x00504244);
    }

    row_step = 0x124;
    if (D_800E0BB0 > 0) {
        row_step = 0x124 / D_800E0BB0;
    }

    if (refresh_counts != 0) {
        hidden_mask = 0xF;
        player = 0;
        if (D_8008FD8C > 0) {
            do {
                if (func_150859AC((s16)player, 3) != 0) {
                    hidden_mask &= ~(1 << D_800E0C00[player]);
                }
                player++;
            } while (player < D_8008FD8C);
        }
    }

    player = 0;
    first_center = row_step >> 1;
    icon_center = first_center;
    if (D_800E0BB0 > 0) {
        do {
            if (refresh_counts != 0) {
                life_count = func_150859AC((s16)player, 6);
                D_800E0AA0[player] = life_count;
            } else {
                life_count = D_800E0AA0[player];
            }

            if (!(hidden_mask & (1 << player))) {
                if (player == selected_row) {
                    life_count++;
                }

                gDPPipeSync(display_list++);
                color = (u8 *)&D_800ABA90 + (player << 2);
                gDPSetEnvColor(display_list++, color[0], color[1], color[2], 0xFF);

                box_x = icon_center - (D_80087268 * 4);
                box = 0;
                if (D_80087268 > 0) {
                    do {
                        if (box == life_count) {
                            gDPPipeSync(display_list++);
                            gDPSetEnvColor(display_list++, 0x40, 0x40, 0x40,
                                           0x40);
                        }
                        display_list = func_151E86E4(
                            display_list, box_x << 2, y, (box_x + 7) << 2,
                            y + 0x1C, 0, 0x1C0, 0x200, 0x400, 0x400);
                        box++;
                        box_x += 8;
                    } while (box < D_80087268);
                }
            }

            /* Keep these increments together for IDO loop scheduling. */
            icon_center += row_step; player++;
        } while (player < D_800E0BB0);
    }

    if (hidden_mask != 0) {
        texture = func_1510D0EC((s32)(u32)&D_D16 + 1, 0, 3, 0);
        if (texture == 0x80000000) {
            return display_list;
        }

        gDPPipeSync(display_list++);
        gDPSetTextureImage(display_list++, G_IM_FMT_CI, G_IM_SIZ_16b, 1,
                           texture);
        gDPSetTile(display_list++, G_IM_FMT_CI, G_IM_SIZ_16b, 0, 0,
                   G_TX_LOADTILE, 0, G_TX_CLAMP, 6, 0, G_TX_CLAMP, 6, 0);
        gDPLoadSync(display_list++);
        gDPLoadBlock(display_list++, G_TX_LOADTILE, 0, 0, 0x3FF, 0);
        gDPPipeSync(display_list++);
        gDPSetTile(display_list++, G_IM_FMT_CI, G_IM_SIZ_4b, 4, 0,
                   G_TX_RENDERTILE, 0, G_TX_CLAMP, 6, 0, G_TX_CLAMP, 6, 0);
        gDPSetTileSize(display_list++, G_TX_RENDERTILE, 0, 0, 0xFC, 0xFC);
        gDPSetTextureImage(display_list++, G_IM_FMT_RGBA, G_IM_SIZ_16b, 1,
                           texture + 0x800);
        gDPLoadSync(display_list++);
        gDPLoadTLUTCmd(display_list++, 6, 15);
        gDPSetOtherMode(display_list++, 0x0000AC3F, 0x00504244);

        player = 0;
        icon_center = first_center;
        if (D_800E0BB0 > 0) {
            do {
                if (hidden_mask & (1 << player)) {
                    gDPPipeSync(display_list++);
                    gDPSetEnvColor(display_list++, D_800ABA90[player][0],
                                   D_800ABA90[player][1],
                                   D_800ABA90[player][2], 0xFF);
                    display_list = func_151E86E4(
                        display_list, (icon_center - 8) << 2, y - 0x18,
                        (icon_center + 8) << 2, y + 0x28, 0, 0x600, 0x280,
                        0x400, 0x400);
                }
                player++;
                icon_center += row_step;
            } while (player < D_800E0BB0);
        }
    }

    gDPPipeSync(display_list++);
    return display_list;
}

Gfx *func_151E9D18(Gfx *display_list, s32 arg1, s32 arg2) {
    u8 stack_pad_top[4];
    s32 texture_t;
    u8 stack_pad_middle[0x14];
    s32 panel_y;
    s32 texture_s_left;
    s32 texture_s_right;
    u8 stack_pad_bottom[0x28];
    s32 object_save;
    u8 *resource;
    struct127 *object;
    s32 value;
    s32 left_total;
    s32 right_total;
    s32 player;
    s32 texture_width;
    s32 text_y;
    s32 texture;
    s8 *record;
    s8 *team;

    panel_y = arg1 - 0x10;
    if ((D_8008FDC0 & 0x4000) || (D_8008FDD4[0x42] == 8)) {
        resource = (D_8008FDD4[0x42] == 8) ? &D_D10 + 2 : &D_D10 + 1;
        texture_width = 0x10;
        texture_s_left = 0;
        texture_s_right = 0x200;
    } else {
        resource = &D_D10;
        texture_width = 0x20;
        texture_s_left = 0x200;
        texture_s_right = 0;
    }

    texture = func_1510D0EC((s32)(u32)resource, 0, 3, 0);
    if (texture == 0x80000000) {
        return display_list;
    }

    gDPPipeSync(display_list++);
    gDPSetTextureImage(display_list++, G_IM_FMT_RGBA, G_IM_SIZ_32b, 1,
                       texture);
    gDPSetTile(display_list++, G_IM_FMT_RGBA, G_IM_SIZ_32b, 0, 0,
               G_TX_LOADTILE, 0, G_TX_CLAMP, 5, 0, G_TX_CLAMP, 5, 0);
    gDPLoadSync(display_list++);
    gDPLoadBlock(display_list++, G_TX_LOADTILE, 0, 0,
                 (texture_width << 5) - 1, 0);
    gDPPipeSync(display_list++);
    gDPSetTile(display_list++, G_IM_FMT_RGBA, G_IM_SIZ_32b,
               ((texture_width * 2) + 7) >> 3, 0,
               G_TX_RENDERTILE, 0, G_TX_CLAMP, 5, 0, G_TX_CLAMP, 5, 0);
    gDPSetTileSize(display_list++, G_TX_RENDERTILE, 0, 0,
                   (texture_width - 1) << 2, 0x7C);
    gDPSetOtherMode(display_list++, 0x00000C3F, 0x00504244);
    gDPSetEnvColor(display_list++, 0xFF, 0xFF, 0xFF, 0xFF);

    texture_t = 0;
    left_total = 0;
    right_total = 0;
    if (arg2 != 0) {
        if (D_8008FDC0 & 0x6040) {
            left_total = func_150859AC(0, 6);
            right_total = func_150859AC(1, 6);
        } else if (D_8008FDC0 & 0x100) {
            object = D_800CC2D0;
            player = 0;
            if (D_8008FD8C > 0) {
                do {
                    object_save = (s32) object;
                    value = func_150859AC((s16) player, 3);
                    if (value < 0) {
                        value = 0;
                    }
                    if (*((u8 *) object + 0x128) == 0) {
                        left_total += value;
                    } else {
                        right_total += value;
                    }
                    player++;
                    object++;
                } while (player < D_8008FD8C);
            }
        } else {
            texture_t = 0x200;
            if (D_8008FD8C > 0) {
                /* Keep both cursors with the loop for IDO end-pointer scheduling. */
                record = D_8008FDD4; team = D_800E0C00; do {
                    value = *(s16 *) (record + 0x46);
                    if (value < 0) {
                        value = 0;
                    }
                    if (*team == 0) {
                        left_total += value;
                    } else {
                        right_total += value;
                    }
                    team++;
                    record += 2;
                } while (team < &D_800E0C00[D_8008FD8C]);
            }
        }
        D_800E0AA0[0] = left_total;
        D_800E0AA0[1] = right_total;
    } else {
        left_total = D_800E0AA0[0];
        right_total = D_800E0AA0[1];
    }

    display_list = func_151E86E4(display_list, 0x108, panel_y, 0x148,
                                 panel_y + 0x40, 0, texture_s_left,
                                 texture_t, 0x400, 0x400);
    display_list = func_151E86E4(display_list, 0x318, panel_y, 0x358,
                                 panel_y + 0x40, 0, 0,
                                 texture_t + texture_s_right, 0x400, 0x400);
    func_1504332C(0xC0, 0xC0, 0xC0, 0xFF);
    text_y = (panel_y >> 2) + 1;
    func_15042D94(0x4F, text_y, 0x80, &D_800ABAA0, right_total);
    func_15042D94(0xD3, text_y, 0x80, &D_800ABAA4, left_total);
    return display_list;
}

typedef struct {
    u8 *player;
    u8 pad[0x328];
} PanelSlot151EA15C;

extern PanelSlot151EA15C D_800CC5EC[];
extern s8 D_8008FE44[4];
extern s8 D_8008FDC8, D_8008FD7C;
extern s8 D_800E0AC0[];
extern s16 D_800E0AD0[];
extern u8 D_800ABAA8, D_800ABAAC, D_800ABAB0, D_800ABAB8;
extern u8 D_800ABABC, D_800ABAC0, D_800ABAC4;

/* Draw the multiplayer results. Modes 11 and 12 use only the slot icons. */
Gfx *func_151EA15C(Gfx *commands, s32 startY, s32 alpha, s32 paused) {
    typedef struct {
        s16 numerator;
        s16 unk02;
        s16 columnValue;
        s16 denominator;
        s16 unk08[2];
    } ResultRow;
    extern u8 D_843, D_887, D_888;
    s32 y;
    s32 i;
    s32 x;
    s32 cell;
    u32 texture;
    s32 origin;
    s32 team;
    s32 percentage;
    s32 nameBase;
    s32 headingX;
    s32 denominator;
    s32 nameOffset;
    s16 *lastColumn;
    s8 showZero;
    s8 headerDone;
    s8 compact;
    s8 index;

    if (D_8008FDD4[0x42] == 11 || D_8008FDD4[0x42] == 12) {
        if (paused) {
            return commands;
        }
        gDPPipeSync(commands++);
        gDPSetEnvColor(commands++, 255, 255, 255, alpha);
        gDPSetCombine(commands++, 0x12D225, 0xFFA7FFFF);
        texture = func_1510D0EC((s32)(u32)&D_843, 0, 3, 0);
        if (texture == 0x80000000) {
            return commands;
        }
        gDPSetTextureImage(commands++, G_IM_FMT_RGBA, G_IM_SIZ_32b, 1, texture);
        gDPSetTile(commands++, G_IM_FMT_RGBA, G_IM_SIZ_32b, 0, 0,
                   G_TX_LOADTILE, 0, G_TX_CLAMP, 5, 0, G_TX_CLAMP, 5, 0);
        gDPLoadSync(commands++);
        gDPLoadBlock(commands++, G_TX_LOADTILE, 0, 0, 1023, 0);
        gDPPipeSync(commands++);
        gDPSetTile(commands++, G_IM_FMT_RGBA, G_IM_SIZ_32b, 8, 0,
                   G_TX_RENDERTILE, 0, G_TX_CLAMP, 5, 0, G_TX_CLAMP, 5, 0);
        gDPSetTileSize(commands++, G_TX_RENDERTILE, 0, 0, 0x7C, 0x7C);
        gDPSetOtherMode(commands++, 0x002C3F, 0x00504244);
        y = 72;
        for (i = 0; i < 4; i++) {
            if (D_8008FE44[i] >= 0) {
                cell = D_8008FE44[i] & 3;
                commands = func_151E86E4(commands, 288, ((y - 2) << 2), 352, ((y + 14) << 2),
                                          0, (cell & 1) << 9, (cell >> 1) << 9, 1024, 1024);
                y += 18;
            }
        }
        return commands;
    }

    y = startY;
    if (D_8008FDC0 & 1) {
        origin = 26;
    } else {
        origin = 52;
    }
    if (D_800E0B94 && D_8008FDC8) {
        y -= 40;
    }
    func_1504332C(255, 255, 255, alpha);
    if (D_800E0BD3 == 2) {
        nameBase = 9;
        compact = 1;
    } else {
        nameBase = 94;
        compact = 0;
    }
    if (D_8008FDD4[0x42] == 8) {
        showZero = 0;
    } else {
        showZero = 1;
    }
    gDPPipeSync(commands++);
    gDPSetEnvColor(commands++, 255, 255, 255, alpha);
    gDPSetCombine(commands++, 0x12D225, 0xFFA7FFFF);
    headerDone = 0;
    for (i = 0; i < 4; i++) {
        if (D_8008FE44[i] < 0 || D_80087270[i] == 10) {
            continue;
        }
        team = D_800E0C00[i];
        if (team != 0 || (team == 0 && showZero)) {
            /* Load the column headings only for the first visible row. */
            if (!headerDone) {
                texture = func_1510D0EC((s32)(u32)&D_887, 0, 3, 0);
                if (texture == 0x80000000) {
                    return commands;
                }
                gDPSetTextureImage(commands++, G_IM_FMT_RGBA, G_IM_SIZ_32b, 1, texture);
                gDPSetTile(commands++, G_IM_FMT_RGBA, G_IM_SIZ_32b, 0, 0,
                           G_TX_LOADTILE, 0, G_TX_CLAMP, 5, 0, G_TX_CLAMP, 5, 0);
                gDPLoadSync(commands++);
                gDPLoadBlock(commands++, G_TX_LOADTILE, 0, 0, 1023, 0);
                gDPPipeSync(commands++);
                gDPSetTile(commands++, G_IM_FMT_RGBA, G_IM_SIZ_32b, 8, 0,
                           G_TX_RENDERTILE, 0, G_TX_CLAMP, 5, 0, G_TX_CLAMP, 5, 0);
                gDPSetTileSize(commands++, G_TX_RENDERTILE, 0, 0, 0x7C, 0x7C);
                gDPSetOtherMode(commands++, 0x000C3F, 0x00504244);
                headingX = ((u32)(origin - 40) << 2);
                if (D_8008FDC0 & 1) {
                    commands = func_151E86E4(commands, headingX + 468, ((y - 17) << 2), headingX + 532,
                                              ((y - 17) << 2) + 64, 0, 512, 0, 1024, 1024);
                    headingX += 120;
                }
                headingX += 468;
                if (D_8008FDD4[0x42] == 1) {
                    headingX -= 120;
                }
                commands = func_151E86E4(commands, headingX + 356, ((y - 17) << 2), headingX + 420,
                                          ((y - 17) << 2) + 60, 0, 0, 512, 1024, 1024);
                if (D_8008FDD4[0x42] == 1) {
                    headingX += 120;
                }
                gDPPipeSync(commands++);
                texture = func_1510D0EC((s32)(u32)&D_888, 0, 3, 0);
                if (texture == 0x80000000) {
                    return commands;
                }
                gDPSetTextureImage(commands++, G_IM_FMT_RGBA, G_IM_SIZ_32b, 1, texture);
                gDPSetTile(commands++, G_IM_FMT_RGBA, G_IM_SIZ_32b, 0, 0,
                           G_TX_LOADTILE, 0, G_TX_CLAMP, 5, 0, G_TX_CLAMP, 5, 0);
                gDPLoadSync(commands++);
                gDPLoadBlock(commands++, G_TX_LOADTILE, 0, 0, 1023, 0);
                gDPPipeSync(commands++);
                gDPSetTile(commands++, G_IM_FMT_RGBA, G_IM_SIZ_32b, 8, 0,
                           G_TX_RENDERTILE, 0, G_TX_CLAMP, 5, 0, G_TX_CLAMP, 5, 0);
                gDPSetTileSize(commands++, G_TX_RENDERTILE, 0, 0, 0x7C, 0x7C);
                commands = func_151E86E4(commands, headingX, ((y - 17) << 2), headingX + 64,
                                          ((y - 17) << 2) + 64, 0, 512, 0, 1024, 1024);
                headingX += 116;
                commands = func_151E86E4(commands, headingX, ((y - 17) << 2), headingX + 64,
                                          ((y - 17) << 2) + 64, 0, 0, 0, 1024, 1024);
                if (D_8008FDD4[0x42] != 1) {
                    headingX += 76;
                    commands = func_151E86E4(commands, headingX, ((y - 17) << 2), headingX + 128,
                                              ((y - 17) << 2) + 64, 0, 0, 512, 1024, 1024);
                }
                gDPPipeSync(commands++);
                texture = func_1510D0EC((s32)(u32)&D_843, 0, 3, 0);
                if (texture == 0x80000000) {
                    return commands;
                }
                gDPSetTextureImage(commands++, G_IM_FMT_RGBA, G_IM_SIZ_32b, 1, texture);
                gDPSetTile(commands++, G_IM_FMT_RGBA, G_IM_SIZ_32b, 0, 0,
                           G_TX_LOADTILE, 0, G_TX_CLAMP, 5, 0, G_TX_CLAMP, 5, 0);
                gDPLoadSync(commands++);
                gDPLoadBlock(commands++, G_TX_LOADTILE, 0, 0, 1023, 0);
                gDPPipeSync(commands++);
                gDPSetTile(commands++, G_IM_FMT_RGBA, G_IM_SIZ_32b, 8, 0,
                           G_TX_RENDERTILE, 0, G_TX_CLAMP, 5, 0, G_TX_CLAMP, 5, 0);
                gDPSetTileSize(commands++, G_TX_RENDERTILE, 0, 0, 0x7C, 0x7C);
                gDPSetOtherMode(commands++, 0x002C3F, 0x00504244);
                headerDone = 1;
            }

            func_1504332C(D_800ABA90[team][0], D_800ABA90[team][1], D_800ABA90[team][2], alpha);
            cell = D_8008FE44[i] & 3;
            commands = func_151E86E4(commands, ((origin + 8) << 2), ((y - 2) << 2),
                                      ((origin + 24) << 2), ((y + 14) << 2), 0,
                                      (cell & 1) << 9, (cell >> 1) << 9, 1024, 1024);

            /* Pausing uses the live player count instead of the stored result. */
            percentage = 0;
            if (paused) {
                denominator = *(s16 *)(D_800CC5EC[i].player + 0x1AA);
            } else {
                denominator = ((ResultRow *)(D_8008FDD4 + 0x66))[i].denominator;
            }
            if (denominator > 0) {
                percentage = ((ResultRow *)(D_8008FDD4 + 0x66))[i].numerator * 100 / denominator;
            }
            if (percentage > 9999) {
                percentage = 9999;
            }
            if (D_8008FDC8) {
                team = i;
            }
            nameOffset = nameBase * sizeof(u8 *);
            lastColumn = &D_800E0AD0[i];
            x = origin;
            index = D_800E0AC0[team] - 1;
            if (index < 0) {
                index = 0;
            }
            func_15042D94(origin + 60, y, 0x81, &D_800ABAA8,
                          *(u8 **)((u8 *)D_800E0BD8 + index * sizeof(u8 *) + nameOffset));
            if (D_8008FDC0 & 1) {
                func_15042D94(origin + 84, y, 0x81, &D_800ABAAC, D_800E0AA0[team]);
                x += 30;
            }
            x += 88;
            func_15042D94(x, y, 0x81, &D_800ABAB0, percentage);
            x += 26;
            func_15042D94(x, y, 0x81, &D_800ABAB8, ((s16 *)(D_8008FDD4 + 0x46))[i]);
            x += 30;
            if (D_8008FDD4[0x42] != 1) {
                if (D_80087270[i] == 9 || (i == 0 && D_8008FD7C == 9)) {
                    func_15042D94(x, y, 0x81, &D_800ABABC);
                } else {
                    func_15042D94(x, y, 0x81, &D_800ABAC0, ((ResultRow *)(D_8008FDD4 + 0x66))[i].columnValue);
                }
                x += 30;
            }
            func_15042D94(x, y, 0x81, &D_800ABAC4, *lastColumn);
            y += 15;
        }
    }
    if (D_8008FDC0 & 0x6340) {
        gSPDisplayList(commands++, &D_80090028);
        gDPSetCombine(commands++, 0x12FE25, 0xFFFFF3F9);
        commands = func_151E9D18(commands, 800, compact);
    }
    if (paused && (D_8008FDC0 & 1)) {
        commands = func_151E966C(commands, 800, -1, 1, compact);
    }
    return commands;
}

typedef struct {
    s32 place[7];
} DecimalPlaces215960;

extern s32 D_80090074[10];
extern DecimalPlaces215960 D_8009009C;

/* Suppress leading zeroes, but reserve space for every significant digit
 * even when its texture cannot be loaded. */
Gfx *func_151EADFC(Gfx *display_list, s32 x, s32 y, s32 value) {
    s32 i;
    s32 digit;
    s32 started;
    u32 texture;
    DecimalPlaces215960 divisors = D_8009009C;

    x *= 4, y *= 4;
    if (value > 9999999) {
        value = 9999999;
    }
    if (value < 0) {
        value = 0;
    }

    started = 0;
    for (i = 6; i >= 0; i--) {
        digit = value / divisors.place[i];
        value %= divisors.place[i];
        if (digit > 0 || started || i == 0) {
            texture = func_1510D0EC(D_80090074[digit], 0, 3, 0);
            started = 1;
            if (texture != 0x80000000) {
                gDPSetTextureImage(display_list++, G_IM_FMT_RGBA, G_IM_SIZ_32b, 1,
                                   texture);
                gDPSetTile(display_list++, G_IM_FMT_RGBA, G_IM_SIZ_32b, 0, 0,
                           G_TX_LOADTILE, 0, G_TX_CLAMP, 5, 0, G_TX_CLAMP, 5, 0);
                gDPLoadSync(display_list++);
                gDPLoadBlock(display_list++, G_TX_LOADTILE, 0, 0, 1023, 0);
                gDPPipeSync(display_list++);
                gDPSetTile(display_list++, G_IM_FMT_RGBA, G_IM_SIZ_32b, 8, 0,
                           G_TX_RENDERTILE, 0, G_TX_CLAMP, 5, 0, G_TX_CLAMP, 5, 0);
                gDPSetTileSize(display_list++, G_TX_RENDERTILE, 0, 0, 0x7C, 0x7C);
                display_list = func_151E86E4(display_list, x, y, x + 0x80,
                                             y + 0x80, 0, 0, 0, 0x400, 0x400);
            }
            x += 0x60;
        }
    }
    return display_list;
}

typedef struct {
    u32 resource;
    u8 pad04[2];
    u16 width;
    u16 height;
    u8 format;
    u8 size;
} HudPanelImage151EC3E8;

extern HudPanelImage151EC3E8 D_80090060;
extern ResourceOwner215960 *D_8009005C;
extern s8 D_8008FEF0, D_800900B8;
extern s16 D_800C3C9E, D_800E0C30;
extern Mtx D_800E0C38;
extern f32 D_800ABADC, D_800ABAE0, D_800ABAE4;
extern s32 *D_800891BC[];
extern u8 D_1647, D_1648, D_1653, D_1654;
extern u8 D_7D3, D_7D4, D_7FC, D_7F1, D_7F2, D_82F, D_830, D_80E, D_891, D_7F6;
s32 func_151E564C(void);
void func_1510D694(s32);
s32 func_1509BE40(s32, ...);
u16 *func_1509B570(s32);
s32 func_150900F0(Gfx *, s32);
void func_151EF954(Mtx *, f32, f32, f32, f32, f32, f32, f32);
ResourceOwner215960 *func_151ED90C(s32, s32, s32, f32);
void func_151EDB58(ResourceOwner215960 *);
Gfx *func_151EDBDC(Gfx *, ResourceOwner215960 *, f32, f32, f32);
Gfx *func_151ED430(Gfx *, u8 *, s32, s32, s32, s32, f32, s32);

/* Draw the slot-zero HUD and the delayed pause overlay. */
Gfx *func_151EB06C(Gfx *commands) {
    s32 lives;
    s32 amount;
    /* The US code leaves this stack word untouched if the first model fails.
     * Give native builds a one-digit fallback for that path. */
#ifdef __GNUC__
    s32 offset = -16;
#else
    s32 offset;
#endif
    s32 showAmount;
    s32 i;
    s32 first;
    s32 resource;
    /* Two unused words keep IDO's extent and flag homes in their original slots. */
    f32 stackPad[2];
    s32 extent;
    s32 showLives;
    u16 *object;
    s32 count;

    showLives = (D_800D2E4C->unk19 & 4) || D_8008FDA8 < 0;
    if (D_800BE616 && !D_800BEAC0 && !D_800BEAC1) {
        if (!func_151E564C() || D_8008FDD4[0x42] == 1) {
            commands = func_151E89A0(commands, 0, 255);
        }
    } else {
        D_800E0C78 = 0;
    }
    if (!D_800BEAC0 || D_8008FEF0) {
        if (D_80090058) {
            func_151EDB58(D_80090058);
            func_151EDB58(D_8009005C);
            D_80090058 = 0;
        }
        D_8008FDCC = 0;
        D_800900B8 = 0;
        return commands;
    }
    if (D_800B0DF0->unk8 == 4 && !D_800900B8) {
        /* Scene 19 retains six individual resources and the range 72 through 77. */
        if (D_800BE9F0 == 19) {
            resource = D_800891BC[D_800B0DF0->unk9][2];
            for (i = 0; i < 72; i++, resource++) {
                if (resource != (s32)&D_1647 && resource != (s32)&D_1648 &&
                    resource != (s32)(&D_1648 + 1) && resource != (s32)&D_1653 &&
                    resource != (s32)&D_1654 && resource != (s32)(&D_1654 + 1)) {
                    func_1510D694(resource);
                }
            }
            first = 78;
            /* These labels preserve IDO block boundaries and delay slots. */
        endSpecialRange: ;
        } else {
            first = 0;
        }
        for (i = first; i < 360; i++) {
            func_1510D694(D_800891BC[D_800B0DF0->unk9][2] + i);
        }
    }

    /* The delay is tested as a signed byte, including on wraparound. */
    if ((s8)*(u8 *)&D_800900B8 < 5) {
        D_800900B8 = D_800900B8 + 1;
        return commands;
    }
    D_8008FDCC += 32;
    if (D_8008FDCC > 255) {
        D_8008FDCC = 255;
    }
    gSPDisplayList(commands++, &D_80090028);
    gDPSetEnvColor(commands++, 255, 255, 255, D_8008FDCC);
    D_80090060.resource = (u32)&D_891;
loadIcons:
    func_1510D0EC((s32)&D_7D3, &extent, 3, 0);
    func_1510D0EC((s32)&D_7D4, &extent, 3, 0);
    func_1510D0EC((s32)&D_7FC, &extent, 3, 0);
    func_1510D0EC((s32)(&D_7FC + 1), &extent, 3, 0);
    func_1510D0EC((s32)&D_7F1, &extent, 3, 0);
    func_1510D0EC((s32)&D_7F2, &extent, 3, 0);
    func_1510D0EC((s32)&D_82F, &extent, 3, 0);
    func_1510D0EC((s32)&D_830, &extent, 3, 0);
    if (D_800BE616) {
        func_1510D0EC((s32)&D_80E, &extent, 3, 0);
        func_1510D0EC((s32)(&D_80E + 1), &extent, 3, 0);
    }
    if (!D_800BE616) {
        amount = func_150859AC(0, 6);
        if (amount == 32000) {
            amount = 1000000;
        }
        if (func_1509BE40(0, 0x5082, 26) && !func_1509BE40(0, 0x5083, 26)) {
            object = func_1509B570(0x83);
            if (object) {
                count = *(s32 *)(object + 0x32);
                if (count == 0) {
                    amount = 0;
                } else if (count < 3) {
                    amount = (s32)((u32)amount * (u32)count) / 3;
                }
            } else {
                amount = 0;
            }
        }
        if (D_800C35EA == 1 && D_800C3C9E != -1) {
            if (D_800C3C9E == 0) {
                amount = 0;
            } else if (D_800C3C9E == 32000) {
                amount = 1000000;
            } else {
                amount -= D_800C3C9E;
            }
        }
        if (amount > 0) {
            showAmount = 1;
        } else {
            showAmount = 0;
        }
        commands = func_151ED430(commands, (u8 *)&D_80090060, 148, 60, 3, 1, 1.0f, 0);
        if (!D_80090058) {
            D_80090058 = func_151ED90C(164, 23, 0, 1.0f);
            D_8009005C = func_151ED90C(162, 8, 0, 1.0f);
        }
        gSPSetGeometryMode(commands++, G_SHADE | G_SHADING_SMOOTH | G_CULL_BACK | G_LIGHTING);
        gDPSetEnvColor(commands++, 255, 255, 255, 255);
        commands = (Gfx *)func_150900F0(commands, 1);

        func_151EF954(&D_800E0C38,
                      -(((f32 *)D_800BE628)[1] * 0.5f), ((f32 *)D_800BE628)[1] * 0.5f,
                      -(((f32 *)D_800BE628)[2] * 0.5f), ((f32 *)D_800BE628)[2] * 0.5f,
                      1.0f, D_800ABADC, 1.0f);
        D_800E0C30 = D_8008FDCC;
        if (D_80090058 && showAmount) {
            i = 10;
            offset = -16;
            for (; i < amount; i *= 10) {
                offset -= 16;
            }
            commands = func_151EDBDC(commands, D_80090058,
                                     offset + -10.0f, -83.0f, D_800ABAE0);
        }
        if (D_8009005C && showLives) {
            commands = func_151EDBDC(commands, D_8009005C,
                                     70.0f, 80.0f, D_800ABAE4);
        }
        gSPDisplayList(commands++, &D_80090028);
        gDPSetOtherMode(commands++, 0x002C3F, 0x00504244);
        if (showLives) {
            lives = func_150859AC(0, 3);
            if (lives) {
                lives--;
            }
            if (lives > 99) {
                lives = 99;
            }
            gDPSetEnvColor(commands++, 255, 255, 255, D_8008FDCC);
            commands = func_151EADFC(commands, 236, 30, lives);
        }
        if (showAmount) {
            gDPPipeSync(commands++);
            gDPSetEnvColor(commands++, 255, 255, 255, D_8008FDCC);
            D_80090060.resource = (u32)&D_7F6;
            commands = func_151ED430(commands, (u8 *)&D_80090060, offset + 165, 170, 1, 1, 1.0f, 0);
            commands = func_151EADFC(commands, offset + 173, 155, amount);
        endAmount: ;
        }
    } else {
        commands = func_151ED430(commands, (u8 *)&D_80090060, 148, 18, 3, 1, 1.0f, 0);
        commands = (Gfx *)func_151EA15C(commands, 133, D_8008FDCC, 1);
    }
    return commands;
}

u8 *func_151EB930(u8 *arg0) {
    s16 temp = D_8008FDCC;

    if (temp != 0) {
        arg0 = (u8 *) func_151EA15C((Gfx *)arg0, 0x6A, temp, 0);
    }
    return arg0;
}

/* Draw a centered, fading list of text up to its '*' terminator. */
Gfx *func_151EB96C(Gfx *commands) {
    extern s16 D_800E0A80;
    s32 y;
    s16 index;
    s32 rows;
    s32 initial_y;
    s32 spacing;
    u8 *text;
    s16 opacity;
    u8 alpha;

    if (D_800E0A80 < 0) {
        return commands;
    }
    /* Arithmetic wraps before the original signed-halfword narrowing. */
    if (D_800E0A90 < 360) {
        opacity = (s16)((u32)D_800E0A90 << 2);
        if (opacity >= 256) {
            opacity = 255;
        }
    } else {
        /* Keep the remaining fade ticks in the signed halfword before scaling. */
        opacity = (s16)(425U - (u32)D_800E0A90);
        opacity = (s16)(opacity * 4);
        if (opacity < 0) {
            opacity = 0;
        }
        if (opacity >= 256) {
            opacity = 255;
        }
    }
    alpha = opacity;
    index = D_800E0A80;
    rows = 0;
    while (D_800E0BD8[index][0] != '*') {
        index = (s16)(index + 1);
        rows++;
    }
    if (rows >= 14) {
        spacing = 11;
    } else {
        spacing = 17;
    }
    func_1504332C(255, 0, 0, (u8)alpha);
    index = D_800E0A80;
    y = (208 - rows * spacing) >> 1;
    initial_y = y;
    while ((text = D_800E0BD8[index])[0] != '*') {
        func_15042D94(148, y, 1, text);
        func_1504332C(255, 255, 255, (u8)alpha);
        /* The first row receives an additional gap after it is drawn. */
        if (y == initial_y) {
            y = (s32)((u32)y + 12U);
        }
        index = (s16)(index + 1);
        y = (s32)((u32)y + (u32)spacing);
    }
    return commands;
}

extern u8 D_89C[], D_85D;
extern u8 D_800917EC[], D_800917F8[];
extern f32 D_800ABAE8;
extern s32 D_800BE620;
extern s32 D_800BE624;
Gfx *func_1501A6CC(Gfx *, s32, s32, s32, s32);
void func_150432BC(f32);

/* Menu slot 11 draws the opening text, notice panel and final red image. */
Gfx *func_151EBB50(Gfx *commands) {
    s32 alpha;
    f32 scale;

    /* Retail computes this fade before clearing, then reads the timer again. */
    alpha = 255 - (s32)(((u32)D_800E0A90 - 240U) << 3);
    if (alpha < 0) {
        alpha = 0;
    }
    if (alpha > 255) {
        alpha = 255;
    }
    gDPPipeSync(commands++);
    gDPSetOtherMode(commands++, G_CYC_1CYCLE | G_TP_PERSP | G_TF_BILERP |
        G_TC_FILT | G_CD_MAGICSQ | G_AD_DISABLE | (0xF << G_MDSFT_BLENDMASK),
        G_AC_NONE | G_ZS_PIXEL | G_RM_CLD_SURF | G_RM_CLD_SURF2);
    gDPSetCombineLERP(commands++, 0, 0, 0, ENVIRONMENT, 0, 0, 0, ENVIRONMENT,
        0, 0, 0, ENVIRONMENT, 0, 0, 0, ENVIRONMENT);
    gDPSetEnvColor(commands++, 0, 0, 0, 255);
    commands = func_1501A6CC(commands, 0, 0, D_800BE620, D_800BE624);
    if (D_80000300 == 0) {
        return commands;
    }

    gSPDisplayList(commands++, &D_80090028);
    if (D_800E0A90 < 240) {
        alpha = 255 - (s32)(((u32)D_800E0A90 - 180U) << 3);
        if (alpha < 0) {
            alpha = 0;
        }
        if (alpha > 255) {
            alpha = 255;
        }
        scale = (f32)D_800E0A90 / 180.0f + 0.75f;
        if (scale > 1.5f) {
            scale = 1.5f;
        }
        func_150432BC(scale);
        func_1504332C(255, 0, 0, (u8)alpha);
        func_15042D94(148, 105, 1, D_800E0BD8[142]);
        func_150432BC(1.0f);
        return commands;
    }

    if (D_800E0A90 < 540) {
        if (D_800E0A90 < 300) {
            alpha = (D_800E0A90 - 240) << 3;
            if (alpha > 255) {
                alpha = 255;
            }
        } else {
            alpha = 255 - (s32)(((u32)D_800E0A90 - 480U) << 3);
            if (alpha < 0) {
                alpha = 0;
            }
            if (alpha > 255) {
                alpha = 255;
            }
        }
        gDPPipeSync(commands++);
        gDPSetEnvColor(commands++, 255, 255, 255, alpha >> 2);
        commands = func_151ED430(commands, D_800917F8, 146, 103, 5, 6, 1.0f, 0);
        gDPPipeSync(commands++);
        gDPSetEnvColor(commands++, 255, 255, 255, alpha);
        commands = func_151ED430(commands, D_800917EC, 146, 28, 2, 1, 1.0f, 0);
        func_1504332C(255, 255, 255, (u8)alpha);
        func_15042D94(148, 157, 1, D_800E0BD8[129]);
        func_15042D94(148, 170, 1, D_800E0BD8[130]);
        func_15042D94(148, 188, 1, D_800E0BD8[131]);
        func_150432BC(D_800ABAE8);
        func_15042D94(148, 45, 1, D_800E0BD8[132]);
        func_15042D94(148, 55, 1, D_800E0BD8[133]);
        func_15042D94(148, 65, 1, D_800E0BD8[134]);
        func_15042D94(148, 75, 1, D_800E0BD8[135]);
        func_15042D94(148, 85, 1, D_800E0BD8[136]);
        func_15042D94(148, 95, 1, D_800E0BD8[137]);
        func_15042D94(148, 105, 1, D_800E0BD8[138]);
        func_15042D94(148, 115, 1, D_800E0BD8[139]);
        func_15042D94(148, 125, 1, D_800E0BD8[140]);
        func_15042D94(148, 135, 1, D_800E0BD8[141]);
        func_150432BC(1.0f);
        gDPPipeSync(commands++);
        gDPSetEnvColor(commands++, 255, 255, 255, alpha);
        D_80090060.resource = (u32)&D_89C;
        D_80090060.width = 16;
        D_80090060.height = 16;
        commands = func_151ED430(commands, (u8 *)&D_80090060, 199, 176, 1, 1, 1.0f, 0);
        D_80090060.width = 32;
        D_80090060.height = 32;
    } else {
        if (D_800E0A90 < 600) {
            alpha = (D_800E0A90 - 540) << 3;
            if (alpha > 255) {
                alpha = 255;
            }
        } else {
            alpha = 255 - (s32)(((u32)D_800E0A90 - 780U) << 3);
            if (alpha < 0) {
                alpha = 0;
            }
            if (alpha > 255) {
                alpha = 255;
            }
        }
        gDPSetEnvColor(commands++, 255, 0, 0, alpha);
        D_80090060.format = G_IM_FMT_I;
        D_80090060.size = G_IM_SIZ_8b;
        D_80090060.resource = (u32)&D_85D;
        D_80090060.width = 64;
        D_80090060.height = 64;
        commands = func_151ED430(commands, (u8 *)&D_80090060, 148, 105, 3, 1, 1.0f, 0);
        D_80090060.width = 32;
        D_80090060.height = 32;
        D_80090060.format = G_IM_FMT_RGBA;
        D_80090060.size = G_IM_SIZ_32b;
    }
    return commands;
}

Gfx *func_151EC178(Gfx *displayList) {
    s32 alpha;

    /* Fade text entry 116 in by eight alpha units per tick after tick 1500. */
    if (D_800E0A90 > 1500) {
        alpha = D_800E0A90 - 1500;
        alpha = (s32)((u32)alpha << 3);
        if (alpha >= 256) {
            alpha = 255;
        }
        func_1504332C(255, 255, 255, (u8)alpha);
        func_15042D94(220, 304, 1, D_800E0BD8[116]);
    }
    return displayList;
}

extern u8 D_800917F8[], D_80091804[], D_80091810[];
extern s32 D_800E0A74;
extern u8 D_800E0B96, D_800E0B97;
u8 *func_15096934(u8 *);

/* Draw the timed HUD panels and update the following fade after submission. */
Gfx *func_151EC1F0(Gfx *commands) {
    s32 alpha;

    if (D_800BE9F0 == 0x21) {
        return commands;
    }
    gSPDisplayList(commands++, &D_80090028);
    alpha = D_800E0A90;
    if (D_800E0A90 >= 301) {
        alpha = (s32)(428u - (u32)alpha);
        alpha = (s32)((u32)alpha << 1);
        if (alpha < 0) alpha = 0;
    } else {
        alpha = (s32)((u32)D_800E0A90 << 3);
        if (alpha >= 256) alpha = 255;
    }
    if (alpha != 0) {
        gDPSetEnvColor(commands++, 255, 255, 255, alpha);
        commands = func_151ED430(commands, D_800917F8, 146, 99, 5, 6, 1.0f, 0);
    }
    gDPSetEnvColor(commands++, 255, 255, 255, 255);
    commands = func_151ED430(commands, D_80091804, 146, 203, 5, 2, 1.0f, 0);
    gDPSetCombine(commands++, 0xFFD3FF, 0xFFA6FF7F);
    gDPSetEnvColor(commands++, 32, 255, 32, D_800E0B97);
    commands = func_151ED430(commands, D_80091810, 146, 203, 5, 2, 1.0f, 0);
    commands = (Gfx *)func_15096934((u8 *)commands);
    /* The finalizer may advance the counter. Read it after the call. */
    alpha = (s32)(490u - (u32)D_800E0A74);
    if (alpha < 0) {
        alpha = 0;
    } else {
        alpha = (s32)((u32)alpha << 4);
        if (alpha >= 256) alpha = 255;
    }
    alpha = (s32)(255u - (u32)alpha);
    D_800E0B96 = alpha;
    return commands;
}

typedef struct {
    f32 phase;
    u8 pad04[4];
    f32 progress;
    f32 delta;
    u8 pad10[0x1C];
    s8 style;
    u8 pad2D[0x11];
    s8 state;
    u8 pad3F;
    s8 mode, selection;
} HudPanelState151EC3E8;

extern u8 D_800900D4, D_800E0A95;
extern s8 D_8008FEF8;
extern u32 D_800900BC[];
Gfx *func_151EC648(Gfx *);
Gfx *func_151EE184(Gfx *);
Gfx *func_151EEBE8(Gfx *, s32);

/* Render the selected record's HUD and append its active menu indicator. */
Gfx *func_151EC3E8(Gfx *commands) {
    HudPanelState151EC3E8 *record;
    s32 alpha;
    s32 style;
    u8 *selection;

    if (D_800C35EA == 1) {
        D_800900D4 = 0;
        goto done;
    }
    alpha = (s32)((u32)D_800900D4 + ((u32)D_800BE9E4 << 2));
    if (alpha >= 256) alpha = 255;
    D_800900D4 = alpha;
    gSPDisplayList(commands++, &D_80090028);
    record = (HudPanelState151EC3E8 *)D_8008FDD4;
    if (record->state == 1) {
        return func_151EC648(commands);
    }
    if (record->state == 0) {
        style = record->style;
        if (style == 1 && D_8008FEF8 != 0) {
            commands = func_151EE184(commands);
        } else {
            alpha = (s32)((record->phase - 0.5f) * 512.0f);
            if (alpha < 0) alpha = (s32)(0u - (u32)alpha);
            if (alpha >= 256) alpha = 255;
            if (D_800900D4 < alpha) alpha = D_800900D4;
            if (style == 1) {
                alpha = (s32)((u32)D_800E0A95 * (u32)alpha) >> 8;
                if (alpha >= 254) alpha = 255;
            }
            gDPSetEnvColor(commands++, 255, 255, 255, alpha);
            gDPSetOtherMode(commands++, 0x00002C3F, 0x00504244);
            D_80090060.resource = D_800900BC[((HudPanelState151EC3E8 *)D_8008FDD4)->style];
            commands = func_151ED430(commands, (u8 *)&D_80090060, 148, 30, 3, 1, 1.0f, 0);
        }
        /* A renderer may replace the selected record; reload it afterward. */
        record = (HudPanelState151EC3E8 *)D_8008FDD4;
        if (record->progress >= 0.5f) {
            style = record->style;
            if (style >= 3) {
                /* Three 16-byte selection slots have status at +8 and icon at +12. */
                selection = (u8 *)&D_800BE3F8 + ((style - 3) * 16);
                if (*(s32 *)(selection + 8) != -1) {
                    commands = func_151EEBE8(commands, selection[12]);
                }
            }
        }
    }

done:
    return commands;
}

extern s8 D_800900F8, D_8008FE2C, D_8008FE40, D_800E0B90[];
extern u32 D_800900D8[], D_800900FC[];
extern u8 D_88C, D_87B, D_800E0A94, D_800E0C88[];
extern u8 D_800ABAC8, D_800ABACC, D_800ABAD0;
extern f32 D_800ABAEC, D_800ABAF0, D_800ABAF4, D_800ABAF8, D_800ABAFC, D_800ABB00;
extern f32 D_8008FDE8;
extern struct127 *D_800E0BA0[];
s32 func_151E24F0(s32 *);
void func_151E7F60(s32, s32);
void func_15060F28(struct127 *, s32);
f32 cosf(f32);
f32 sinf(f32);

#define HUD_PANEL ((HudPanelState151EC3E8 *)D_8008FDD4)

/* Draw the multiplayer menu heading, rotating options and player slots. */
Gfx *func_151EC648(Gfx *commands) {
    s32 alpha, fade, y;
    s32 width, height;
    f32 scale;
    s32 i, index;
    s8 slots;
    s32 previous, next, center;
    f32 angle;
    s32 pulse, x, player, direction, remaining;
    s32 scan, iconAlpha;
    u32 *entry;
    s32 span;

    fade = (s32)((HUD_PANEL->phase - 0.5f) * 512.0f);
    if (fade < 0) fade = -fade;
    if (fade > 255) fade = 255;
    gDPPipeSync(commands++);
    if (HUD_PANEL->progress == 0.0f && HUD_PANEL->delta == 0.0f) {
        D_800900F8 = HUD_PANEL->style;
    } else if (!HUD_PANEL->style && HUD_PANEL->delta < 0.0f) {
        D_800900F8 = 4;
    }
    if (HUD_PANEL->style == 0) {
        y = 106;
        alpha = 255 - (s32)(HUD_PANEL->progress * 300.0f);
    } else {
        alpha = fade;
        y = 106 - (s32)(HUD_PANEL->progress * (D_800900F8 == 4 ? 68.0f : 76.0f));
    }
    if (HUD_PANEL->mode != 3) {
        if (alpha > 0 && *(entry = &D_800900D8[D_800900F8])) {
            gDPSetEnvColor(commands++, 255, 255, 255, alpha);
            width = 2;
            if (D_800900F8 == 4) {
                scale = D_800ABAEC;
                height = 2;
            } else {
                scale = 1.0f;
                height = 1;
                width = D_800900F8 ? 3 : 2;
            }
            D_80090060.resource = *entry;
            commands = func_151ED430(commands, (u8 *)&D_80090060, 148, y, width, height, scale, 0);
        }
        alpha = 255 - (s32)(HUD_PANEL->progress * 300.0f);
        if (alpha > 0) {
            gDPPipeSync(commands++);
            gDPSetEnvColor(commands++, 255, 255, 255, alpha);
            D_80090060.resource = (u32)&D_88C;
            commands = func_151ED430(commands, (u8 *)&D_80090060, 148, 30, 3, 1, 1.0f, 0);
        }
    }
    switch (HUD_PANEL->mode) {
    case 0:
        /* Reset slot fades and draw only the front-facing arc of the carousel. */
        D_800E0C88[0] = 0;
        D_800E0C88[1] = 255;
        D_800E0C88[2] = 255;
        D_800E0C88[3] = 255;
        if (HUD_PANEL->progress >= 0.5f && HUD_PANEL->style == 4) {
            iconAlpha = (D_800E0A94 * D_800E0A95) >> 8;
            if (iconAlpha >= 254) iconAlpha = 255;
            angle = D_800ABAF0 + (D_800ABAF0 + D_800ABAF0 * D_8008FDE8);
            previous = 126 - (s32)(cosf(angle) * 52.0f);
            index = HUD_PANEL->selection - 4;
            if (index < 0) index += 5;
            for (i = 1; i != 8; i++) {
                angle -= D_800ABAF4;
                next = 126 - (s32)(cosf(angle) * 52.0f);
                if (previous < next) {
                    span = next - previous;
                    gDPPipeSync(commands++);
                    gDPSetEnvColor(commands++, 255, 255, 255, iconAlpha);
                    scale = span * 0.03125f;
                    center = (span >> 1) + previous;
                    D_80090060.resource = D_800900FC[index];
                    commands = func_151ED430(commands, (u8 *)&D_80090060, 83, center, 2, 1, scale, -1);
                    if (D_8008FDE8 == 0.0f && i == 5 && !D_8008FE2C) {
                        pulse = ((u32)D_800BE9AC << 1) & 127;
                        if (pulse >= 64) pulse = 127 - pulse;
                        pulse = (iconAlpha * (pulse * 3 + 63)) >> 8;
                        if (pulse > 255) pulse = 255;
                        gDPSetEnvColor(commands++, 255, 255, 255, pulse);
                        D_80090060.resource = D_800900FC[index] + 2;
                        commands = func_151ED430(commands, (u8 *)&D_80090060, 83, center, 2, 1, scale, -1);
                    }
                }
                if (++index >= 5) index -= 5;
                previous = next;
            }
        }
        break;
    case 4: {
        s32 highlight;
        s32 slotY, cursor;
        s32 suggestions[3];
        s32 slot;

        /* Fade each empty slot in and retire its preview once fully visible. */
        highlight = (D_800E0A95 * (s32)((sinf((D_800BE9AC & 63) * D_800ABAF8 + D_800ABAFC) + 1.0f) * 127.0f)) >> 8;
        if (HUD_PANEL->style == 7) {
            x = 112;
            slots = 2;
        } else {
            x = 40;
            slots = 4;
        }
        /* The roster helper returns at most two suggestions. */
        remaining = func_151E24F0(suggestions);
        if (remaining) cursor = 0;
        for (slot = 0; slot < slots; slot++) {
            player = -1;
            direction = 1;
            for (scan = 0; scan < D_8008FE40; scan++) {
                if (D_8008FE44[scan] == slot) {
                    player = scan;
                    scan = D_8008FE40;
                    direction = -1;
                }
            }
            if (slot && D_800E0BA0[0]) {
                if (D_800E0C88[slot] != 255) {
                    if (!D_800E0BA0[slot] && player != -1) func_151E7F60(slot, D_800E0B90[player]);
                } else if (D_800E0BA0[slot]) {
                    func_15060F28(D_800E0BA0[slot], 1);
                    D_800E0BA0[slot] = NULL;
                }
            }
            alpha = D_800E0C88[slot] + direction * (s32)((u32)D_800BE9E4 << 3);
            if (alpha > 255) alpha = 255;
            else if (alpha < 0) alpha = 0;
            D_800E0C88[slot] = alpha;
            gDPPipeSync(commands++);
            gDPSetEnvColor(commands++, 255, 255, 255, D_800E0A95);
            D_80090060.resource = (u32)&D_89C[2];
            slotY = 140 - (s32)(alpha * D_800ABB00);
            commands = func_151ED430(commands, (u8 *)&D_80090060, x, slotY, 1, 1, 1.0f, 0);
            if (alpha > 0) {
                gDPPipeSync(commands++);
                gDPSetEnvColor(commands++, 255, 255, 255, highlight);
                commands = func_151ED430(commands, (u8 *)&D_80090060, x, slotY, 1, 1, 1.0f, 1);
            }
            if (alpha > 0) {
                gDPPipeSync(commands++);
                alpha = (D_800E0A95 * alpha) >> 8;
                if (alpha >= 254) alpha = 255;
                gDPSetEnvColor(commands++, 255, 255, 255, alpha);
                D_80090060.resource = (u32)&D_87B;
                commands = func_151ED430(commands, (u8 *)&D_80090060, x, 130, 1, 1, 1.0f, 0);
            }
            func_1504332C(255, 255, 255, D_800E0A95);
            func_15042D94(x, 65, 128, &D_800ABAC8, slot + 1);
            if (remaining && player >= 0 && D_8008FE44[player] >= 0) {
                remaining--;
                func_15042D94(x, 168, 0, &D_800ABACC, 56);
                func_15042D94(x, 162, 129, &D_800ABAD0, suggestions[cursor] + 1);
                cursor++;
            }
            x += 72;
        }
    }
        break;
    case 3:
        commands = func_151EA15C(commands, 106, 255, 0);
        break;
    }
    return commands;
}
#undef HUD_PANEL

extern u8 D_800E0B97;
extern u8 D_8009181C[], D_80091828[];
u8 *func_15096934(u8 *);

/* Draw the two timed fade graphics and finish the display list. */
Gfx *func_151ED09C(Gfx *commands) {
    s32 alpha;
    gSPDisplayList(commands++, &D_80090028);
    alpha = (s32)((u32)D_800E0A90 << 2);
    if (alpha >= 256) alpha = 255;
    gDPSetEnvColor(commands++, 255, 255, 255, alpha);
    commands = func_151ED430(commands, D_8009181C, 146, 108, 8, 3, 1.0f, 0);
    gDPPipeSync(commands++);
    gDPSetCombine(commands++, 0xFFD3FF, 0xFFA6FF7F);
    /* Sample the live fade after the draw. The SDK packs the low eight bits. */
    gDPSetEnvColor(commands++, 255, 128, 32, ((s32)((u32)D_800E0B97 * ((u32)alpha + 1u)) >> 8));
    commands = func_151ED430(commands, D_80091828, 146, 108, 8, 3, 1.0f, 0);
    return (Gfx *)func_15096934((u8 *)commands);
}

extern u8 D_800E0B96;

/* Append a black screen overlay using the current fade alpha and screen bounds. */
Gfx *func_151ED1E0(Gfx *commands) {
    if (D_800E0B96 == 0) {
        return commands;
    }
    gDPPipeSync(commands++);
    /* Preserve the retail reserved blend-mask bits. */
    gDPSetOtherMode(commands++, G_CYC_1CYCLE | G_TP_PERSP | G_TF_BILERP |
        G_TC_FILT | G_CD_MAGICSQ | G_AD_DISABLE | (0xF << G_MDSFT_BLENDMASK),
        G_AC_NONE | G_ZS_PIXEL | G_RM_CLD_SURF | G_RM_CLD_SURF2);
    gDPSetCombineLERP(commands++, 0, 0, 0, ENVIRONMENT, 0, 0, 0, ENVIRONMENT,
        0, 0, 0, ENVIRONMENT, 0, 0, 0, ENVIRONMENT);
    gDPSetEnvColor(commands++, 0, 0, 0, D_800E0B96);
    return func_1501A6CC(commands, 0, 0, D_800BE620, D_800BE624);
}


#ifdef __GNUC__
#define TILE_151ED29C_ALIAS __attribute__((__may_alias__))
#else
#define TILE_151ED29C_ALIAS
#endif
typedef struct TILE_151ED29C_ALIAS {
    u8 pad00[6];
    u16 width;
    u16 height;
    u8 format;
    u8 size;
} TextureTile151ED29C;
extern u8 D_8009DEB0[];
extern u8 D_8009DEB4[];
extern u8 D_8009DEB8[];
extern u8 D_8009DEBC[];

/* Emit load and render tiles and report the texture byte footprint. */
Gfx *func_151ED29C(Gfx *commands, TextureTile151ED29C *image, s32 *bytes) {
    s32 widthMask;
    s32 heightMask;
    s32 power;
    s32 width;
    s32 value;
    s32 format;

    widthMask = 1;
    value = (s32)((u32)image->width * image->height + D_8009DEB0[image->size]);
    /* The four SDK size codes select shifts of 2, 1, 0 and 0. */
#if defined(__sgi) && !defined(__GNUC__)
    value >>= D_8009DEB4[image->size];
#else
    value >>= D_8009DEB4[image->size] & 31;
#endif
    *bytes = value;

    /* The byte output may overlap the descriptor. Reload both dimensions. */
    width = image->width;
    power = 2;
    if (width >= 3) {
        do { power *= 2; widthMask++; } while (power < width);
        power = 2;
    }
    heightMask = 1;
    value = image->height;
    if (value >= 3) {
        do { power *= 2; heightMask++; } while (power < value);
    }
    /* The sync write can overlap the image descriptor. */
    format = image->format;
    gDPPipeSync(commands++);
    gDPSetTile(commands++, format, D_8009DEBC[image->size], 0, 0, G_TX_LOADTILE, 0,
               0, 0, 0, 0, 0, 0);
    gDPSetTile(commands++, format, image->size, (D_8009DEB8[image->size] * image->width + 7) >> 3, 0,
               G_TX_RENDERTILE, 0, G_TX_CLAMP, heightMask, 0, G_TX_CLAMP, widthMask, 0);
    gDPSetTileSize(commands++, G_TX_RENDERTILE, 0, 0, (u32)(image->width - 1) << 2, (u32)(image->height - 1) << 2);
    return commands;
}


/* Draw a column-major grid. Large resources contain consecutive tiles. */
Gfx *func_151ED430(Gfx *commands, u8 *image, s32 x, s32 y, s32 width, s32 height, f32 scale, s32 flags) {
    s32 column;
    s32 row;
    s32 tileWidth;
    s32 tileHeight;
    s32 top;
    s32 length;
    u32 resource;
    s32 dsdx;
    s32 dtdy;
    u32 texture;
    s32 reuse = 0;
    s32 remaining;
    f32 scaleX;

    commands = func_151ED29C(commands, (TextureTile151ED29C *)image, &length);
    /* A negative offset scales only the vertical axis. */
    if (flags < 0) {
        scaleX = 1.0f;
        flags = 0;
    } else {
        scaleX = scale;
    }
    resource = *(u32 *)image + (u32)flags;
    tileWidth = (u32)((TextureTile151ED29C *)image)->width * scaleX * D_8008FE1C;
    tileHeight = (u32)((TextureTile151ED29C *)image)->height * scale * D_8008FE20;
    dtdy = 1024.0f / (scale * D_8008FE20);
    dsdx = 1024.0f / (scaleX * D_8008FE1C);
    x = (s32)(x * D_8008FE1C);
    y = (s32)(y * D_8008FE20);
    x -= (tileWidth * width) >> 1;
    top = y - ((tileHeight * height) >> 1);

    for (column = 0; column < width; column++) {
        y = top;
        for (row = 0; row < height; row++) {
            if (reuse == 0) {
                texture = func_1510D0EC(resource, &remaining, 3, 0);
            }
            if (texture != 0x80000000) {
                gDPPipeSync(commands++);
                gDPSetTextureImage(commands++, ((TextureTile151ED29C *)image)->format,
                                   D_8009DEBC[((TextureTile151ED29C *)image)->size], 1, texture);
                gDPLoadBlock(commands++, G_TX_LOADTILE, 0, 0, length - 1, 0);
                gSPScisTextureRectangle(commands++, x * 4, y * 4,
                                        (x + tileWidth) * 4, (y + tileHeight) * 4,
                                        G_TX_RENDERTILE, 0, 0, dsdx, dtdy);
            }
            y += tileHeight;
            /* Continue within this resource until the last 4 KiB. */
            if (remaining > 4096) {
                reuse = 1;
                if (texture != 0) {
                    texture += (s32)((u32)length << ((TextureTile151ED29C *)image)->size) >> 1;
                }
                remaining -= (s32)((u32)length << ((TextureTile151ED29C *)image)->size) >> 1;
            } else {
                reuse = 0;
                resource++;
            }
        }
        x += tileWidth;
    }
    gDPPipeSync(commands++);
    return commands;
}

void *allocate_memory(s32, s32, s32, s32);
void func_10004074(void *);
s32 func_1503F62C(s32, s32, u8 **, u8 *, u8 **, u8 **, u8 **);
void func_1503F5B8(u8 *, s32, s32, f32, f32, s32);

/* Copy a loaded resource's display lists into privately patched buffers. */
ResourceOwner215960 *func_151ED90C(s32 kind, s32 selector, s32 mode, f32 scale) {
    ResourceOwner215960 *owner;
    u32 *source;
    u32 *destination;
    s32 index;
    s32 bytes;
    s32 opcode;

    owner = allocate_memory(0xA8, 1, 0, 1);
    if (owner == NULL) return NULL;
    owner->textureCountdown = 1;
    if (func_1503F62C(kind, selector, &owner->sourceLists, &owner->count,
            &owner->source, &owner->transform, &owner->resource) != 0) {
        func_10004074(owner);
        return NULL;
    }
    guMtxIdentF(owner->matrices[0]);
    guMtxIdentF(owner->matrices[1]);
    *(void **)(owner->resource + 0x3E0) = owner->matrices[0];
    *(void **)(owner->resource + 0x3E4) = owner->matrices[1];
    func_1503F5B8(owner->resource, 1, mode, scale, 0.0f, 0);

    /* Allocate every destination before copying any list. The count stays live. */
    for (index = 0; index < owner->count; index++) {
        source = ((u32 **)owner->sourceLists)[index];
        bytes = 0;
        do {
            opcode = (u8)(*source >> 24);
            source += 2;
            bytes = (s32)((u32)bytes + 8u);
        } while (opcode != 0xDF);
        owner->entries[index] = allocate_memory(bytes, 1, 1, 1);
        if (owner->entries[index] == NULL) {
            for (bytes = 0; bytes < index; bytes++) {
                func_10004074(owner->entries[bytes]);
            }
            func_10004074(owner);
            return NULL;
        }
    }

    for (index = 0; index < owner->count; index++) {
        source = ((u32 **)owner->sourceLists)[index];
        destination = owner->entries[index];
        do {
            destination[0] = source[0];
            destination[1] = source[1];
            /* Patch only the copied render-mode and combine commands. */
            opcode = (u8)(destination[0] >> 24);
            if (opcode == 0xEF) {
                destination[0] &= 0xFFFEFFFF;
                destination[1] = 0x005041C8;
            }
            if (opcode == 0xFC) destination[0] = 0;
            source += 2;
            destination += 2;
        } while (opcode != 0xDF);
    }
    return owner;
}

void func_151EDB58(ResourceOwner215960 *arg0) {
    s32 i;

    if (arg0 != NULL) {
        func_1503F7B8(arg0->resource);
        func_100043B4((s32 *)arg0, 4);

        for (i = 0; i < arg0->count; i++) {
            func_100043B4((s32 *)arg0->entries[i], 4);
        }
    }
}

void func_1503F4B0(u8 *);
s32 func_150ADA20(void);
extern Mtx D_80089470;
extern Mtx D_800E0C38;
extern Gfx D_80090110[];
extern Gfx D_80090128[];
extern s16 D_800E0C30;
/* Each matrix-field store observes the live page byte again. */
#define ResourcePage151EDBDC (*(volatile u8 *)&D_800BE9C0)

Gfx *func_151EDBDC(Gfx *commands, ResourceOwner215960 *owner, f32 x, f32 y, f32 scale) {
    /* Linker aliases encode the two fixed numeric texture IDs. */
    extern u8 D_507;
    extern u8 D_508;
    s32 index;
    Gfx *original;
    u32 texture;
    s32 countdown;

    original = commands;
    if (D_8008FE1C != 1.0f) {
        x *= D_8008FE1C;
        y *= D_8008FE20;
        scale *= D_8008FE1C;
    }
    guMtxIdentF(owner->matrices[ResourcePage151EDBDC]);
    owner->matrices[ResourcePage151EDBDC][3][0] = x;
    owner->matrices[ResourcePage151EDBDC][3][1] = y;
    owner->matrices[ResourcePage151EDBDC][3][2] = -100.0f;
    owner->matrices[ResourcePage151EDBDC][0][0] = scale;
    owner->matrices[ResourcePage151EDBDC][1][1] = scale;
    owner->matrices[ResourcePage151EDBDC][2][2] = scale;
    func_1503F4B0(owner->resource);

    gSPMatrix(commands++, &D_80089470, G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
    gSPMatrix(commands++, &D_800E0C38, G_MTX_PROJECTION | G_MTX_LOAD | G_MTX_NOPUSH);
    gSPDisplayList(commands++, D_80090110);
    gDPSetCombineLERP(commands++, TEXEL0, 0, ENVIRONMENT, 0, 0, 0, 0, ENVIRONMENT,
        TEXEL0, 0, ENVIRONMENT, 0, 0, 0, 0, ENVIRONMENT);
    gSPClearGeometryMode(commands++, 0xFFFFFFFF);
    gSPSetGeometryMode(commands++, G_SHADE | G_SHADING_SMOOTH | G_CULL_BACK);
    gDPSetPrimColor(commands++, 0, 0, 255, 255, 255, 255);
    gDPSetEnvColor(commands++, 255, 255, 255, D_800E0C30);
    gDPSetFogColor(commands++, 0, 0, 0, 255);
    gSPSegment(commands++, 3, ((u8 **)(owner->resource + 0x3E8))[ResourcePage151EDBDC]);
    gSPSegment(commands++, 1, owner->source);

    if (owner == (ResourceOwner215960 *)D_80090058) {
        countdown = (owner->textureCountdown = owner->textureCountdown - 1);
        if (countdown == 0) {
            countdown = (func_150ADA20() & 0x7F) + 15;
            countdown = (owner->textureCountdown = countdown);
        }
        texture = func_1510D0EC(countdown < 7 ? (s32)(u32)&D_507 : (s32)(u32)&D_508, NULL, 3, 0);
        /* Failure rolls the cursor back; the matrix/packet writes already happened. */
        if (texture == 0x80000000) return original;
        gSPSegment(commands++, 6, texture);
        gSPSegment(commands++, 7, texture);
    }

    for (index = 0; index < owner->count; index++) {
        gSPDisplayList(commands++, owner->entries[index]);
    }
    gSPDisplayList(commands++, D_80090128);
    return commands;
}

typedef struct {
    u32 *commands;
    u32 *allocation;
    s32 textures;
} MenuResource151EDF4C;
extern MenuResource151EDF4C *D_80090138;
extern u8 *D_800E0C7C;
extern s8 D_800E0C80;
extern s8 D_800E0C81;
extern s8 D_800E0C82;
extern s8 D_800E0C83;
extern s8 D_800E0C84;
void *func_1502B6BC(s32 *, s32, s32 *, s32, ...);
s32 func_1510CE60(void *, s32, s32, s32, s32 *);

void func_151EDF4C(void) {
    s32 resourceId;
    u32 *resource;
    volatile u32 *command;
    u8 *vertices;
    u32 word;
    u32 opcode;
    u32 otherMode;
    s32 index;

    D_80090138 = NULL;
    D_800E0C7C = allocate_memory(0x1A8, 1, 0, 0);
    if (D_800E0C7C != NULL) {
        D_80090138 = (MenuResource151EDF4C *)(D_800E0C7C + 0x40);
        /* The 30 records follow two 32-byte headers. */
        index = 0;
        otherMode = 0x0F0A4000;
        for (resourceId = 0x1C5; resourceId < 0x1E3; resourceId++, index++) {
            resource = func_1502B6BC(NULL, 1, NULL, 2, 9, resourceId);
            D_80090138[index].allocation = resource;
            D_80090138[index].commands = (u32 *)resource[0];
            func_1510CE60(D_80090138[index].commands,
                0, 1, 0x3E,
                &D_80090138[index].textures);
            command = D_80090138[index].commands;
            do {
                opcode = (u8)(command[0] >> 24);
                if (opcode == 1) {
                    command[1] += (u32)resource;
                    /* Retail reads the relocated word back before vertex writes. */
                    vertices = (u8 *)(command[1] | 0x80000000);
                    vertices[13] = vertices[12] = 0;
                    vertices[14] = 0;
                    vertices[15] = 0xFF;
                    vertices += 0x10;
                    vertices[12] = 0;
                    vertices[13] = 0;
                    vertices[14] = 0;
                    vertices[15] = 0xFF;
                }
                if (opcode == 0xFC) {
                    command[0] = 0xFC127E05;
                    command[1] = 0xFFFFF3F8;
                }
                if (opcode == 0xEF) {
                    /* Publish the low word before updating the flags. */
                    word = command[0] | 0x00100000;
                    command[1] = otherMode;
                    command[0] = word;
                }
                command += 2;
            } while (opcode != 0xDF);
        }
        D_800E0C80 = 0;
        D_800E0C81 = 0;
        D_800E0C82 = 0;
        D_800E0C83 = 0;
        D_800E0C7C[0] = 0;
        D_800E0C7C[0x20] = 0;
        D_800E0C84 = 0;
    }
}

extern f32 D_800ABB04, D_800ABB08;
extern u8 D_800ABAD4[];
u16 func_10010F30(s32, u16, u8, s16, u8);
void func_1001263C(s32, s32, s32);
struct127 *func_15083E90(s32);
s32 func_1507BB28(s32, s32);
void func_15043E68(Mtx *, f32, f32, f32, f32, f32, f32);
void func_150A7D00(volatile s16 *, f32, f32, f32);
void func_150428D4(u8 *, s32 *, s32 *, s32 *);

/* Handle the cheat keyboard and draw its thirty key models. */
Gfx *func_151EE184(Gfx *commands) {
    s32 i, j, changed, columns;
    s32 selected;
    u32 candidates;
    Mtx *matrices;
    u32 flag;
    u8 *word;
    u16 norm;
    s32 sound = 0, animation;
    struct127 *actor;
    s32 width, height, offset;
    u8 ch, *input;

    if (D_80090138 == NULL) return commands;
    changed = 0;
    if (*(u16 *)(D_8008FDD4 + 0x20) & 1) {
        D_800E0C81--;
        changed = 1;
    }
    if (*(u16 *)(D_8008FDD4 + 0x20) & 2) {
        D_800E0C81++;
        if (D_800E0C81 == 4 && D_800E0C80 >= 5) D_800E0C80 = 4;
        changed = 1;
    }
    if (D_800E0C81 < 0) D_800E0C81 = 5;
    if (D_800E0C81 >= 6) D_800E0C81 = 0;
    if (*(u16 *)(D_8008FDD4 + 0x20) & 8) {
        D_800E0C80++;
        changed = 1;
    }
    if (*(u16 *)(D_8008FDD4 + 0x20) & 4) {
        D_800E0C80--;
        changed = 1;
    }
    if (D_800E0C81 == 4) columns = 5;
    else if (D_800E0C81 == 5) columns = 1;
    else columns = 6;
    if (D_800E0C80 < 0) D_800E0C80 = columns - 1;
    if (D_800E0C80 >= columns) D_800E0C80 = 0;
    if (changed) func_10010F30(0x62D, 18000, 64, 0, 0);
    selected = D_800E0C81 * 6 + D_800E0C80;
    if (D_800E0C81 == 5) selected--;
    matrices = allocate_memory(128, 4, 2, 0);
    if (D_800BE748[0] & 0x8000) D_800E0C82 += 8;
    else D_800E0C82 -= 8;
    if (D_800E0C82 < 0) D_800E0C82 = 0;
    if (D_800E0C82 > 12) D_800E0C82 = 12;
    /* The last two rows contain delete, period, Y, Z, submit and space. */
    i = selected + 'A';
    if (*(u16 *)(D_8008FDD4 + 0x20) & 16) {
        func_10010F30(0x500, 32000, 64, 0, 0);
        if (D_800E0C81 == 5) i = ' ';
        else if (D_800E0C81 == 4) {
            if (D_800E0C80 == 0) {
                if (D_800E0C83 > 0) D_800E0C83--;
                D_800E0C7C[D_800E0C83] = 0;
                i = 0;
            } else if (D_800E0C80 == 1) i = '.';
            else if (D_800E0C80 == 4) {
                /* Each column in the nineteen character rows represents one code. */
                candidates = 0xFFC3FFFE;
                for (i = 144; i < 163; i++) {
                    input = D_800E0BD8[i];
                    j = i - 144;
                    ch = j < D_800E0C83 ? D_800E0C7C[j] : ' ';
                    for (j = 0; j < 32; j++) {
                        if (input[j] != ch) candidates &= ~(1U << j);
                    }
                }
                j = -1;
                for (i = 0; i < 33; i++) {
                    if (candidates & 1) j = i;
                    candidates >>= 1;
                }
                if (j >= 0) {
                    flag = 1U << j;
                    D_800E9D00 |= flag;
                    if (flag == 0x400) D_800E9D00 &= ~0x800;
                    else if (flag == 0x800) D_800E9D00 &= ~0x400;
                    animation = 16;
                    sound = (func_150ADA20() & 1) + 195;
                    /* Finish the sound ID before IDO reloads the input buffer. */
                    goto cheatAccepted;
cheatAccepted:
                    ;
                } else {
                    animation = 17;
                    /* Look for a complete word before checking the previous entry. */
                    for (i = 163; i < 200 && !sound; i++) {
                        input = D_800E0C7C;
                        while (input && (word = D_800E0BD8[i])) {
                            j = 0;
                            while (word[j] == *input && *input && word[j]) {
                                input++;
                                j++;
                            }
                            if (!word[j] && (*input == ' ' || !*input)) {
                                sound = (func_150ADA20() & 1) + 193;
                                input = NULL;
                            } else if (*input == ' ') input++;
                            else {
                                while (*input && *input != ' ') input++;
                                if (!*input) input = NULL;
                            }
                        }
                    }
                    if (!sound) {
                        sound = (func_150ADA20() & 1) + 197;
                        for (i = 0; D_800E0C7C[i+32] && D_800E0C7C[i] &&
                             D_800E0C7C[i+32] == D_800E0C7C[i]; i++) {}
                        if (!D_800E0C7C[i+32] && !D_800E0C7C[i]) {
                            D_800E0C84++;
                            if (D_800E0C84 == 1) sound = 199;
                        } else {
                            D_800E0C84 = 0;
                        }
                    } else D_800E0C84 = 0;
                }
                for (i = 0; D_800E0C7C[i]; i++) D_800E0C7C[i+32] = D_800E0C7C[i];
                D_800E0C7C[i+32] = 0;
                if (sound) func_1001263C(sound, 32000, 64);
                actor = func_15083E90(9);
                if (actor) {
                    actor->unk232 = animation;
                    D_800D154C = actor;
                    D_800C3E78 = D_800D154C - D_800CC2D0;
                    actor->unk218 = (struct216 *)func_1507BB28(0, actor->unk232);
                    actor->unk21C = 0;
                }
                D_800E0C83 = 0;
                D_800E0C7C[D_800E0C83] = 0;
                i = 0;
            } else i -= 2;
        }
        if (i > 0) {
            D_800E0C7C[D_800E0C83] = i;
            if (D_800E0C83 < 19) D_800E0C83++;
            D_800E0C7C[D_800E0C83] = 0;
        }
    }
    func_15043E68(matrices, -30.0f, -10.0f, 0.0f, -115.0f, 10.0f, D_800ABB04);
    func_150A7D00((volatile s16 *)&matrices[1], 0.0f, 0.0f, -(f32)D_800E0C82);
    guPerspective(&D_800E0C38, &norm, 50.0f, 60.6f, 53.0f, D_800ABB08, 1.0f);
    gSPPerspNormalize(commands++, norm);
    gSPMatrix(commands++, &D_800E0C38, G_MTX_PROJECTION | G_MTX_LOAD | G_MTX_NOPUSH);
    gSPClearGeometryMode(commands++, 0xFFFFFF);
    gSPSetGeometryMode(commands++, 0x200404);
    gSPMatrix(commands++, matrices, G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
    for (i = 0; i < 30; i++) {
        gDPPipeSync(commands++);
        if (i == selected) {
            gDPSetEnvColor(commands++, 255, 0, 255, D_800E0A95);
            gSPMatrix(commands++, &matrices[1], G_MTX_MODELVIEW | G_MTX_MUL | G_MTX_NOPUSH);
        } else {
            gDPSetEnvColor(commands++, 255, 255, 255, D_800E0A95);
        }
        gSPDisplayList(commands++, D_80090138[i].commands);
        if (i == selected) {
            gSPMatrix(commands++, matrices, G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
        }
    }
    func_1504332C(255, 177, 30, D_800E0A95);
    func_150428D4(D_800E0C7C, &width, &height, &offset);
    i = 75 - (width >> 1);
    if (i < 10) i = 10;
    func_15042D94(i, 180, 128, D_800E0C7C);
    if ((D_800BE9AC & 31) >= 10) {
        width = i + width + 2;
        func_1504332C(255, 255, 255, 255);
        func_15042D94(width, 180, 128, D_800ABAD4);
    }
    return commands;
}

extern u8 D_800E0A94;
extern u8 D_800E0C85;
extern u32 D_8009013C;
u32 func_1502B7F0(void **, u32, ...);

/* Draw the mirrored panel and cache the selected icon by its one-based key. */
Gfx *func_151EEBE8(Gfx *commands, s32 icon) {
    extern u8 D_7FB;
    extern u8 D_887;
    u32 texture;

    gDPPipeSync(commands++);
    gDPSetEnvColor(commands++, 255, 255, 255, D_800E0A94);
    texture = func_1510D0EC((s32)(u32)&D_7FB, 0, 3, 0);
    if (texture != 0x80000000) {
        gDPSetTextureImage(commands++, G_IM_FMT_RGBA, G_IM_SIZ_16b, 1, texture);
        gDPSetTile(commands++, G_IM_FMT_RGBA, G_IM_SIZ_16b, 0, 0,
                   G_TX_LOADTILE, 0, G_TX_MIRROR, 5, 0, G_TX_CLAMP, 6, 0);
        gDPLoadSync(commands++);
        gDPLoadBlock(commands++, G_TX_LOADTILE, 0, 0, 1535, 0);
        gDPPipeSync(commands++);
        gDPSetTile(commands++, G_IM_FMT_RGBA, G_IM_SIZ_16b, 12, 0,
                   G_TX_RENDERTILE, 0, G_TX_MIRROR, 5, 0, G_TX_CLAMP, 6, 0);
        gDPSetTileSize(commands++, G_TX_RENDERTILE, 0, 0, 0xBC, 0x7C);
        gDPSetOtherMode(commands++, 0x00002C3F, 0x00504244);
        commands = func_151E86E4(commands, 400, 256, 592, 512, 0, 0, 0, 1024, 1024);
        commands = func_151E86E4(commands, 592, 256, 784, 512, 0, 1504, 0, -1024, 1024);
    }

    gDPPipeSync(commands++);
    texture = func_1510D0EC((s32)(u32)&D_887, 0, 3, 0);
    if (texture != 0x80000000) {
        gDPSetTextureImage(commands++, G_IM_FMT_RGBA, G_IM_SIZ_32b, 1, texture);
        gDPSetTile(commands++, G_IM_FMT_RGBA, G_IM_SIZ_32b, 0, 0,
                   G_TX_LOADTILE, 0, G_TX_CLAMP, 5, 0, G_TX_CLAMP, 5, 0);
        gDPLoadSync(commands++);
        gDPLoadBlock(commands++, G_TX_LOADTILE, 0, 0, 1023, 0);
        gDPPipeSync(commands++);
        gDPSetTile(commands++, G_IM_FMT_RGBA, G_IM_SIZ_32b, 8, 0,
                   G_TX_RENDERTILE, 0, G_TX_CLAMP, 5, 0, G_TX_CLAMP, 5, 0);
        gDPSetTileSize(commands++, G_TX_RENDERTILE, 0, 0, 0x7C, 0x7C);
        commands = func_151E86E4(commands, 592, 188, 656, 252, 0, 0, 0, 1024, 1024);
        commands = func_151E86E4(commands, 384, 188, 464, 252, 0, 512, 512, 1024, 1024);
    }

    if (D_800E0C85 != (u32)icon + 1) {
        void *table = NULL;
        u32 size;

        size = func_1502B7F0(&table, 1, 29);
        if ((u32)icon < size / sizeof(u16)) {
            D_8009013C = ((u16 *)table)[icon];
        } else {
            D_8009013C = 0;
        }
        func_10004074(table);
        D_800E0C85 = (u32)icon + 1;
    }
    if (D_8009013C != 0) {
        gDPPipeSync(commands++);
        commands = func_151ED430(commands, (u8 *)&D_8009013C, 148, 96, 1, 2, 1.0f, 0);
    }
    return commands;
}

void func_151EEFF0(void) {
    D_800E9D00 = 0;
}
