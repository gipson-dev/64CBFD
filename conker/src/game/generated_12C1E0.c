#include <ultra64.h>
#include "structs.h"
extern s32 D_800A2130;
extern u8 D_80088BB0;
void func_15145EA4(void *, void *, s32, s32);
void func_15145740(s32, s32, s32, s32, f32);
s32 func_15081E0C(u8 *, u16, u8);
s32 func_1505D1C4(f32, f32, f32, s32, s32, u16, s32, s32);

/* Non-matching placeholders for the text-only asm slice asm/12C1E0.s. */

s32 func_1503195C(u8 *, s32, u32);
s32 func_150ADA20(void);
s32 func_151D3E6C();
s32 func_151D5A18();
void func_151D8868(void *, s32, s32, s32);
extern s32 D_8008FC8C;
extern u8 *D_8008FC94;
extern f32 D_800A211C;
extern u8 D_800CC2D0[];

#pragma GLOBAL_ASM("asm/nonmatchings/game_12C1E0/func_150FED30.s")


#pragma GLOBAL_ASM("asm/nonmatchings/generated_12C1E0/func_150FEFD0.s")


#pragma GLOBAL_ASM("asm/nonmatchings/game_12C1E0/func_150FF084.s")

u8 *func_150FF288(u8 *actor) {
    return (u8 *)func_1503195C(actor, 0x82, 0);
}

void func_150FF2AC(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    func_15145740(arg0, arg1, arg2, arg3, D_800A211C);
}

#pragma GLOBAL_ASM("asm/nonmatchings/game_12C1E0/func_150FF2D4.s")

#pragma GLOBAL_ASM("asm/nonmatchings/game_12C1E0/func_150FF474.s")

s32 func_150FF6B4(u8 *arg0, u8 arg1, u8 arg2) {
    if (*(arg0 + 4) == 0x98) {
        return 0;
    }
    return 1;
}

#pragma GLOBAL_ASM("asm/nonmatchings/game_12C1E0/func_150FF6E0.s")

s32 func_150FF840() {
    return 0;
}

void func_150FFB6C(f32 *arg0, s32 arg1, u8 *arg2, s32 arg3) {
    s32 actorIndex = (arg2 - D_800CC2D0) / 0x32C;
    u16 value = *(u16 *) (arg2 + 0x7A);

    func_1505D1C4(arg0[0], arg0[1], arg0[2], arg3 | 0x60000,
                  actorIndex, value, 0, arg1);
}


/* Submit the descriptor and index using the actor offset and global row. */
void func_150FFBDC(void *arg0, void * arg1, s32 arg2) {
    void * *sp1C;
    s32 sp18;

    sp1C = (void **)&D_800A2130;
    sp18 = arg2;
    func_15145EA4(&sp1C, &sp18, (*(s32 *)((char *)(arg0) + 0x1D4)) + (D_80088BB0 << 6), 1);
}


void func_150FFC3C(u8 *arg0) {
    s8 sp18[7];

    if (*(s32 *)(arg0 + 0x318) != 0) {
        sp18[0] = 1;
        *(s16 *)&sp18[2] = (func_150ADA20() % 11U) + 20;
        sp18[5] = 1 << *(u8 *)(*(s32 *)(arg0 + 0x318) + 0x23D);
        sp18[4] = (func_150ADA20() & 1) + 7;
        sp18[6] = -1;
        func_151D8868(sp18, 0, 0xFF, 1);
    }
}

s32 func_150FFCC8(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    func_151D5A18(arg0, arg1, arg2, arg3, arg4, D_8008FC8C, *D_8008FC94);
    return func_151D3E6C(arg0, arg1, arg1, 0x8003A);
}

void func_150FFD2C(s32 arg0, u8 *arg1, s32 arg2) {
    u8 type = arg1[4];

    if ((type == 0x9F || type == 0xA0) &&
        ((*(u32 *)(arg1 + 0x94) & 0x80) == 0)) {
        func_15081E0C(arg1, 4, 0);
    }
}

typedef struct {
    u32 flags, field04;
    s16 mode, lifetime;
    s32 field0C, field10;
    u8 color[9], style;
    s16 field1E, field20, field22;
    f32 scale, width, height;
    vertex position, velocity, acceleration;
    f32 field54;
    u32 renderFlags, field5C;
    s8 callbacks[6];
    u8 field66;
    u8 reserved67[9];
} Burst150FFD84;

typedef struct { s32 style[4]; } Styles150FFD84;
extern Styles150FFD84 D_800A2160;
extern vertex D_800A5480;

void func_15145974(struct17 *, f32 *, f32 *);
void func_15143794(s16, s16, f32, vertex *);
f32 func_150ADA68(void);
void *func_15130280(void *, u8, void *, s32, u8, s32);

/* Emit 10 to 18 particles using the direction's yaw and a fixed pitch. */
void func_150FFD84(vertex *position, struct17 *direction, u8 slot, s32 context) {
    Burst150FFD84 p;
    s32 count;
    s32 first;
    s16 yawBase, pitchBase;
    f32 yaw, pitch;
    Styles150FFD84 styles;
    s32 second;

    count = (u32)func_150ADA20() % 9 + 10;
    p.mode = 0x2203;
    p.flags = 0x200005;
    p.field04 = 0;
    p.field0C = 0;
    p.field10 = 0;
    p.color[0] = 255;
    p.color[1] = 255;
    p.color[2] = 255;
    p.color[3] = 255;
    p.color[4] = 255;
    p.color[5] = 255;
    p.color[6] = 255;
    p.color[8] = 255;
    p.position = *position;
    p.velocity = D_800A5480;
    p.field1E = 7;
    p.field20 = 36;
    p.field22 = 1;
    p.renderFlags = 0x4C207;
    p.callbacks[0] = 0;
    p.callbacks[1] = 7;
    p.callbacks[2] = -1;
    p.callbacks[3] = -1;
    p.callbacks[4] = -1;
    p.callbacks[5] = 0;
    p.field5C = 0;
    p.field66 = 255;
    p.scale = 1.0f;
    func_15145974(direction, &yaw, &pitch);
    pitch = 0.0f;
    /* Convert degrees to a signed turn byte, then center the 21-step spread. */
    yawBase = ((s16)(s32)(yaw * 182.04445f) >> 8) - 128;
    pitchBase = ((s16)(s32)(pitch * 182.04445f) >> 8) - 128;
    yawBase -= 10;
    pitchBase -= 10;
    do {
        styles = D_800A2160;
        p.style = styles.style[func_150ADA20() & 3];
        p.lifetime = (u32)func_150ADA20() % 13 + 10;
        p.color[7] = (u32)func_150ADA20() % 101 + 155;
        p.width = p.height = func_150ADA68() * 155.0f + 75.0f;
        first = func_150ADA20();
        second = func_150ADA20();
        func_15143794((u32)first % 21 + yawBase, (u32)second % 21 + pitchBase,
                      func_150ADA68() * 20.0f + 20.0f, &p.acceleration);
        p.field54 = func_150ADA68() * 0.62100005f + (-0.657f);
        p.renderFlags &= ~0xC0;
        first = (func_150ADA20() & 1) ? 0x80 : 0;
        second = (func_150ADA20() & 1) ? 0x40 : 0;
        p.renderFlags |= second | first;
        func_15130280(&p, 1, NULL, 0, slot, context);
    } while (--count > 0);
}
