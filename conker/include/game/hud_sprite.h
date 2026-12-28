#ifndef CBFD_HUD_SPRITE_H
#define CBFD_HUD_SPRITE_H

#include <ultra64.h>

typedef struct {
    s16 x, y;
    s16 originX;
    s16 size;
    s16 amplitude;
    s16 timer;
    u8 riseSpeed;
    u8 kind;
    u8 angle;
    u8 phase;
} HudSprite;

#endif
