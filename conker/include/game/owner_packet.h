#ifndef GAME_OWNER_PACKET_H
#define GAME_OWNER_PACKET_H

#include <ultra64.h>

typedef struct { f32 x, y, z; } GameEffectVector;

typedef struct {
    f32 size[4], zero10, zero14, half18, half1c, scalar20;
    u8 pad24[36]; f32 one48; u8 pad4c[8], tail[4], pad58[4];
} PacketSource1514;

typedef struct { f32 v[6]; u8 *owner; u8 kind, identity; s8 mode; u8 pad; } PacketRuntime1514;
typedef struct {
    u8 type, pad01; s16 flags02, flags04; u8 pad06[2];
    u32 zero08, zero0c; u8 color[4], pad14[8]; f32 vector[6];
    u8 pad34[12]; u32 flags40; u8 pad44, strength, pad46[18];
} PacketDescriptor1514;
typedef struct { PacketRuntime1514 runtime; PacketDescriptor1514 desc; PacketSource1514 source; } Packet1514;

#endif
