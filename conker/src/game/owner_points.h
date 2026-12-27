#ifndef GAME_OWNER_POINTS_H
#define GAME_OWNER_POINTS_H

#include <ultra64.h>

typedef struct { f32 x, y, z; } OwnerRibbonPosition32C8;

typedef struct { OwnerRibbonPosition32C8 position, velocity; } OwnerPointRecord3A7C;
typedef struct {
    u8 header[0x10];
    u8 flags;
    u8 gap11[3];
    OwnerRibbonPosition32C8 start, end;
    u8 metadata[0x1C];
    OwnerPointRecord3A7C points[10];
} OwnerPoints3A7C;

s32 func_151B4B78(OwnerPoints3A7C *owner);

#endif
