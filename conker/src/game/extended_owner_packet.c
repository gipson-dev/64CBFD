#include "game/owner_packet.h"
#include "structs.h"

struct225 *func_15160A58(u8 *, u8, void *, u8, s16, s32, s32, s32, s32, s32, s32, s8, s32, u8, u8, s32);
s32 func_1514EC1C(s32, s32, s16);
u8 *func_15189FF0(u8 *, u8 *, const void *, u8, u8, u8, u8);

/* Extended descriptor fields used by the owner effect packet. */
typedef struct {
    u8 type, mode;
    s16 flags02, duration;
    u8 pad06[2];
    s32 zero08, zero0C;
    u8 color[4];
    f32 size[2], vector[6], scale[3];
    u32 flags40;
    u8 alpha, strength, zero46, subtype;
    s32 zero48;
    u8 count, pad4D[3];
    s32 zero50;
    s16 kind;
    u16 extra;
} PacketDescriptor1514EECC;
extern GameEffectVector D_800A5934, D_800A5940, D_800A594C;
extern f32 D_800A5E48, D_800A5E4C, D_800A5E50, D_800A5E54;

typedef struct {
    GameEffectVector first, second;
    u8 *owner;
    u8 kind, identity;
    s8 mode;
    u8 pad1F;
} PacketRuntime1514EECC;

/* Attach the initial effect, then construct its extended owner packet. */
/* The allocator copies 128 bytes: the source and the first 36 descriptor bytes. */
typedef struct {
    PacketSource1514 source;
    PacketDescriptor1514EECC desc;
} PacketDefinition1514EECC;
typedef struct {
    PacketRuntime1514EECC runtime;
    PacketDefinition1514EECC definition;
} ExtendedPacket1514EECC;

void func_1514EECC(u8 *owner) {
    {
        struct225 *created;
        created = func_15160A58(owner, 1, &D_800A5934, 2, 300,
        2, 255, 0, 0, 255, 0, 3, 0, 0, 255, 1);
        func_1514EC1C((s32)created, (s32)owner, 0x19);
    }
    {
        ExtendedPacket1514EECC packet;
        packet.definition.desc.type = 105;
        packet.definition.desc.flags40 = 0x04ED200A;
        packet.definition.desc.duration = 300;
        packet.definition.desc.zero08 = 0;
        packet.definition.desc.zero0C = 0;
        packet.definition.desc.strength = 255;
        packet.definition.desc.color[0] = 255;
        packet.definition.desc.color[1] = 0;
        packet.definition.desc.color[2] = 0;
        packet.definition.desc.color[3] = 255;
        packet.definition.desc.flags02 = 0x4403;
        packet.definition.desc.vector[0] = 0.0f;
        packet.definition.desc.vector[1] = 0.0f;
        packet.definition.desc.vector[2] = 0.0f;
        packet.definition.desc.vector[3] = 0.0f;
        packet.definition.desc.vector[4] = 0.0f;
        packet.definition.desc.vector[5] = 0.0f;
        packet.definition.desc.mode = 3;
        packet.definition.desc.size[1] = 100.0f;
        packet.definition.desc.size[0] = 100.0f;
        packet.definition.desc.scale[0] = 1.0f;
        packet.definition.desc.scale[1] = 1.0f;
        packet.definition.desc.scale[2] = 1.0f;
        packet.definition.desc.alpha = 255;
        packet.definition.desc.zero46 = 0;
        packet.definition.desc.subtype = 6;
        packet.definition.desc.zero48 = 0;
        packet.definition.desc.count = 255;
        packet.definition.desc.zero50 = 0;
        packet.definition.desc.kind = 1;
        packet.definition.desc.extra = 255;
        packet.definition.source.size[1] = 95.0f;
        packet.definition.source.size[0] = 95.0f;
        packet.definition.source.size[3] = 65.0f;
        packet.definition.source.size[2] = 65.0f;
        /* IDO pools both stores at D_800A5E48. Portable callers can change the coefficient. */
#if defined(__sgi) && !defined(__GNUC__)
        packet.definition.source.zero10 = 0.15f;
        packet.definition.source.zero14 = 0.15f;
#else
        packet.definition.source.zero10 = D_800A5E48;
        packet.definition.source.zero14 = D_800A5E48;
#endif
        packet.definition.source.half18 = D_800A5E4C;
        packet.definition.source.half1c = D_800A5E50;
        packet.definition.source.scalar20 = D_800A5E54;
        packet.runtime.identity = owner[0x3B];
        packet.runtime.owner = owner;
        packet.runtime.first = D_800A5940;
        packet.runtime.second = D_800A594C;
        packet.runtime.kind = 1;
        packet.definition.source.tail[0] = 0;
        packet.definition.source.tail[1] = 0;
        packet.definition.source.tail[2] = 0;
        packet.definition.source.tail[3] = 0;
        packet.definition.source.one48 = 1.0f;
        packet.runtime.mode = 3;
        func_15189FF0((u8 *)&packet.definition.desc, (u8 *)&packet.definition, &packet.runtime, 2, 0, 0, 0);
    }
}
