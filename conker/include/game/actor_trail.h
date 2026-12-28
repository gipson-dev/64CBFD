#ifndef GAME_ACTOR_TRAIL_H
#define GAME_ACTOR_TRAIL_H

#include <ultra64.h>

typedef struct {
    f32 height; s16 vertices[9]; s16 pad16; u32 metadata;
    u8 flags, state; u16 pad1E; s32 value;
} Surface15194408;

typedef struct { s16 firstAngleBase, firstAngleRange, secondAngleBase, secondAngleRange; } Angles15194408;

typedef struct { f32 x,y,z; } TrailPoint151945CC;

typedef struct {
    TrailPoint151945CC position;
    f32 timeBase,timeRange,scaleBase,scaleRange,radiusBase,radiusRange;
    s16 countBase,countRange,requestSelectorBase,requestSelectorRange;
    s16 durationBase,durationRange,modeBase,modeRange;
    u8 selector,private35[3];f32 opaqueChance;s16 firstValue,secondValue;s32 requestValue;
} Trail151945CC;

void func_1504715C(void *, void *);

#endif
