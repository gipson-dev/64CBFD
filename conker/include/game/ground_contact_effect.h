#ifndef GAME_GROUND_CONTACT_EFFECT_H
#define GAME_GROUND_CONTACT_EFFECT_H

#include <ultra64.h>
#include "structs.h"

typedef struct {
    f32 scale;
    u8 reserved4[0xC];
    f32 groundHeight;
    u8 burstInput[0x12];
    u8 preset;
} GroundContactMotion1BF090;

typedef struct {
    u8 reserved0;
    u8 context;
    u8 reserved2[0xA];
    u8 channel;
    u8 reservedD[0x1E];
    u8 mode;
    u8 reserved2C[0x14];
    vertex position;
    u8 reserved4C[0x5C];
    GroundContactMotion1BF090 motion;
} GroundContactEffect1BF090;

s32 func_15192358(GroundContactEffect1BF090 *, s32);

#endif
