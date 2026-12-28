#ifndef GAME_OWNER_PACKET_H
#define GAME_OWNER_PACKET_H

#include <ultra64.h>

typedef struct { f32 x, y, z; } GameEffectVector;

typedef struct {
    f32 size[4], zero10, zero14, half18, half1c, scalar20;
    u8 pad24[36]; f32 one48; u8 pad4c[8], tail[4], pad58[4];
} PacketSource1514;

#endif
