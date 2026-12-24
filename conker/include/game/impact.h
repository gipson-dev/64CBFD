#ifndef GAME_IMPACT_H
#define GAME_IMPACT_H

#include <ultra64.h>

typedef struct { f32 x, y, z; } ImpactVector;
typedef struct { s16 m[9]; } ImpactRotation;

void func_15055A2C(s32, f32, f32, f32, s32);
void func_151C05A4(ImpactVector *, u8, s32);
void func_151C05F0(ImpactVector *, u8, s32);
void func_151C04F8(ImpactVector *, u8, s32);
void func_151BBEE4(ImpactVector *, u8, s32);
s32 func_150AC9C0(f32, f32, f32, f32, f32, f32, s32, void *,
                  f32 *, f32 *, f32 *, f32 *, s32 *, s32, f32);
u8 func_15145C90(s32);
void func_151BBFBC(ImpactRotation *, ImpactVector *, u8, s32);
s32 func_15144E80(s16 *, f32 *, f32 *, f32 *);
void func_151C0644(ImpactVector *, u8, s32);

#endif
