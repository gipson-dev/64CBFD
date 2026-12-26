#ifndef GAME_RESOURCE_EFFECT_PAIR_H
#define GAME_RESOURCE_EFFECT_PAIR_H

#include "game/effect_preset.h"

typedef struct {
    s16 origin0;
    s16 origin1;
    s16 origin2;
    s16 radius;
    s16 heightOffset;
    u8 padA[6];
    f32 parameter10;
    u8 disabled;
    u8 flags;
    u8 pad16;
    u8 field17;
    s32 field18;
    s32 field1C;
    u32 field20;
    f32 coefficient0;
    f32 scale;
    f32 coefficient1;
    f32 coefficient2;
} GeneratedCDE80Record;

s32 func_150ADA20(void);
f32 func_150ADA68(void);
void func_150E83AC(struct17 *, s16, u8, s32);
u8 *func_151D8868(u8 *, s32, u8, s32);
void func_151D3FF4(struct17 *, u8, s32);
void func_151D5514(struct17 *, u8, s32);
u8 *func_151541B8(struct17 *, f32, f32, f32, f32, u8, s32);
void func_150EBC80(GeneratedCDE80Record *, u8, s32);

#endif
