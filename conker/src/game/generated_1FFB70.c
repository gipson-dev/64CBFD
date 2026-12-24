#include <ultra64.h>
#include "structs.h"
extern u8 *D_800DD0E0;

void *func_15167A68(s32, s32, s32, s32, u8, u8);

typedef struct {
    u8 header[0xE];
    s16 age, id, phase, alpha;
    s8 state;
} Entry1FFB70;

/* Create the active entry later located by ID in func_151D2718. */
void func_151D26C0(s16 id) {
    Entry1FFB70 *entry = func_15167A68(0x3C, 1, sizeof(Entry1FFB70), 0, 0xFF, 1);

    entry->alpha = 0;
    entry->phase = 0;
    entry->age = 0;
    entry->state = 1;
    entry->id = id;
}

void func_151D2718(arg0)
s16 arg0;
{
    u8 *ptr = D_800DD0E0;
    s32 val = -2;

    if (ptr != 0) {
        do {
            if (arg0 == *(s16 *) (ptr + 0x10)) {
                *(s8 *) (ptr + 0x16) = val;
            }
            ptr = *(u8 **) (ptr + 8);
        } while (ptr != 0);
    }
}

extern s32 D_800BE9E4;
void func_1516972C(struct102 *);

/* Advance the entry fade and cycle its phase until it leaves the active range. */
void func_151D275C(Entry1FFB70 *entry) {
    entry->age += D_800BE9E4 * entry->state;
    if (entry->state > 0 && entry->age > 236) {
        entry->alpha = (u32)(296 - entry->age) << 2;
        if (entry->alpha < 0) {
            entry->alpha = 0;
        }
    } else {
        entry->alpha = entry->age * 2;
    }
    if (entry->alpha >= 128) {
        entry->alpha = 128;
    }
    entry->phase++;
    if (entry->phase >= 256) {
        entry->phase -= 256;
    }
    if (entry->age > 300 || entry->age < 0) {
        func_1516972C((struct102 *)entry);
    }
}

extern u8 D_A48;
u32 func_1510D0EC(s32, s32 *, s32, s32);

/* Scroll two translucent layers over the matching view at different scales. */
Gfx *func_151D2830(Gfx *commands, void *node, s16 view) {
    Entry1FFB70 *entry = node;
    u32 texture;

    if (view != entry->id || !entry->alpha) {
        return commands;
    }
    gSPTexture(commands++, 0xFFFF, 0xFFFF, 0, G_TX_RENDERTILE, G_ON);
    gDPPipeSync(commands++);
    gDPSetCombine(commands++, 0x12D225, 0xFFA7FFFF);
    gDPSetOtherMode(commands++, 0x2C3F, 0x504244);
    texture = func_1510D0EC((s32)(u32)&D_A48, 0, 3, 0);
    gDPLoadTextureBlockS(commands++, texture, G_IM_FMT_IA, G_IM_SIZ_8b, 64, 64, 0,
                         G_TX_WRAP, G_TX_WRAP, 6, 6, 0, 0);
    gDPSetEnvColor(commands++, 0, 255, 0, entry->alpha);
    gSPTextureRectangle(commands++, 0, 0, 320 << 2, 240 << 2, G_TX_RENDERTILE,
                        (u32)entry->phase << 3, 1024, 1024, 1024);
    gDPPipeSync(commands++);
    gDPSetEnvColor(commands++, 255, 0, 0, entry->alpha >> 1);
    gSPTextureRectangle(commands++, 0, 0, 320 << 2, 240 << 2, G_TX_RENDERTILE,
                        (u32)entry->phase << 3, 0, 512, 512);
    return commands;
}
