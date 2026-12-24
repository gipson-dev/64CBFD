#ifndef GAME_HEIGHT_RESULT_71820_H
#define GAME_HEIGHT_RESULT_71820_H

#include <ultra64.h>

typedef struct HeightResult71820 {
    f32 height;
    s16 vertices[9];
    s16 pad16;
    u32 metadata;
    u8 flags, state;
    u16 pad1E;
    s32 value;
} HeightResult71820;

#endif
