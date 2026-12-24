#ifndef GAME_ACTOR_PARTS_H
#define GAME_ACTOR_PARTS_H

#include "structs.h"
#include "game/emitter.h"

struct ActorEffectSurface;

typedef struct {
    s32 count;
    s32 countRange;
    Position161520 position;
    s16 angle;
    s16 angleRange;
    s16 pitch;
    s16 pitchRange;
    f32 speed;
    f32 speedRange;
    f32 vertical;
    f32 verticalRange;
    s16 lifetime;
    s16 lifetimeRange;
    f32 scale;
    f32 scaleRange;
    f32 spread;
} Configuration161520;

typedef struct {
    f32 size, drag, width, height;
    Position161520 axis, scale, position, velocity, spin;
    f32 angle;
    s32 value;
    s16 life, id;
    u8 flag;
    s32 data;
    u8 bytes[12];
    u8 *owner;
    u8 group;
    s16 first, last;

} PointSpawn161520;

void func_1503F404(void *, f32 *, f32 *, f32 *, f32 *, f32 *, f32 *, f32 *, f32 *, f32 *);
void func_15143134(f32 *, f32 *, u8 *);
void func_15143794(s16, s16, f32, Position161520 *);
void *func_1513264C(void *, s32, s32, void *, s32, u8, s32);
void *func_15132A4C(void *, s32, s32, s32, u8, s32);
void func_15152190(Configuration161520 *, s32 *, f32 *, s32, f32, u8, u8, s32);
void func_1513A5E0(Position161520 *, u8, s32);

#endif
