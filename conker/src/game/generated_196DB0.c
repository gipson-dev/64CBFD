#include <ultra64.h>

/* Recovered effect constructors, phase update and sprite renderer for asm/196DB0.s. */

void *func_15167A68(s32 arg0, s32 arg1, s32 arg2, s32 arg3, u8 arg4, u8 arg5);

void *func_15169900(void *arg0, s32 arg1) {
    void *ret;

    ret = func_15167A68(0x5E, 0, 0x4C, 0, arg1, 1);
    if (ret != NULL) {
        bcopy(arg0, (u8 *) ret + 0x10, 0x3C);
    }

    return ret;
}

/* Return the record allocated from the copied descriptor. */
void *func_15169968(register void *arg0) {
    return func_15169900(arg0, 0xFF);
}

#include "structs.h"
typedef void (*RecordPhaseCallback)(void *);
extern RecordPhaseCallback D_8008CA20[];
extern s32 D_800BE9E4;
void func_1516972C(struct102 *);

/* Run the optional record callback, advance its phase once, and expire its lifetime. */
void func_15169988(u8 *record) {
    s32 selector = *(s8 *)(record + 0x40);
    u32 value;
    s32 period;
    s32 lifetime;

    if (selector != 0) {
        D_8008CA20[selector](record);
    }
    value = *(s16 *)(record + 0x26);
    value += (u32)*(s16 *)(record + 0x28) * (u32)D_800BE9E4;
    period = record[0x41] << 8;
    if ((s32)value >= period) {
        value = (s32)((u32)value - (u32)period);
    } else if ((s32)value < 0) {
        value = (s32)((u32)value + (u32)period);
    }
    lifetime = *(s16 *)(record + 0x24);
    *(s16 *)(record + 0x26) = value;
    if (lifetime != 0) {
        lifetime = (s32)((u32)lifetime - (u32)D_800BE9E4);
        if (lifetime <= 0) {
            func_1516972C((struct102 *)record);
        } else {
            *(s16 *)(record + 0x24) = lifetime;
        }
    }
}

typedef struct {
    u32 unk0;
    u8 unk4;
    u8 pad5;
    u16 unk6;
    u16 unk8;
    u8 unkA;
    u8 unkB;
} structC1D70Source;

/* The constructor allocates 0x4C bytes and copies its 0x3C-byte effect tail. */
typedef struct {
    u8 retained00[0x10];
    structC1D70Source *texture, *source;
    u8 retained18[0xE];
    s16 phase;
    u8 retained28[4];
    f32 x, y;
    s16 textureOffsetX, textureOffsetY, scaleX, scaleY;
    u16 sourceWidth, sourceHeight;
    u8 retained40[2];
    u8 red, green, blue, alpha, renderMode, combiner, depthMode, flags;
    u8 retained4A[2];
} SpriteDraw15169A48;

extern u32 D_800D2C9C, D_800A4AC8[][2];
Gfx *func_1513F4E4(Gfx *, u8, u8 *);
s32 func_15094F70(s32, structC1D70Source *, s32, u8 *, s32, s32, s32, s32, s32);
Gfx *func_15142FBC(Gfx *, u32, u32, u8 *);
Gfx *func_1509629C(Gfx *, structC1D70Source *, f32, f32, f32, f32,
                   s32, s32, s32, s32, s32, s32);

/* Set sprite render state and return the complete advanced display-list cursor. */
Gfx *func_15169A48(Gfx *commands, void *record, s16 view) {
    SpriteDraw15169A48 *state = record;
    s32 flags;
    u8 dirty;
    s32 offset;
    u32 depth;
    u32 (*modes)[2] = D_800A4AC8;

    if (state->scaleX == 0 || state->scaleY == 0) {
        return commands;
    }
    dirty = 1;
    commands = func_1513F4E4(commands, state->combiner, &dirty);
    gDPSetPrimColor(commands++, 1, 0, state->red, state->green, state->blue, state->alpha);
    if (state->flags & 1) {
        offset = (state->flags & 2) ? (state->textureOffsetX * 4) >> 5 : 0;
        commands = (Gfx *)func_15094F70((s32)commands, state->source, 0, NULL,
                                       256, 1, offset, 2, 3);
    }
    flags = (state->flags & 0x10) ? 1 : 0;
    if (state->flags & 4) {
        flags |= 2;
    }
    if (state->flags & 8) {
        flags |= 4;
    }
    if (state->flags & 0x20) {
        gDPSetPrimDepth(commands++, 0x795A, 0);
    }
    depth = state->depthMode == 2 ? 0x100000 : 0;
    commands = func_15142FBC(commands, depth | D_800D2C9C | 0x20 | 0x80 | 0x400 | 0x2800,
                            modes[state->renderMode][0] | modes[state->renderMode][1] | 4, &dirty);
    return func_1509629C(commands, state->texture, (f32)state->scaleX, (f32)state->scaleY,
                         state->x, state->y, state->sourceWidth, state->sourceHeight,
                         flags, state->textureOffsetX, state->textureOffsetY, state->phase >> 8);
}
