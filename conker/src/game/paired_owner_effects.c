#include "game/owner_packet.h"
#include "structs.h"

struct225 *func_15160A58(u8 *, u8, void *, u8, s16, s32, s32, s32, s32, s32, s32, s8, s32, u8, u8, s32);
s32 func_1514EC1C(s32, s32, s16);
u8 *func_15189FF0(u8 *, u8 *, const void *, u8, u8, u8, u8);

extern f32 D_800A5DF4, D_800A5DF8, D_800A5DFC, D_800A5E00;

/* Create two owner packets, attach keys 9/10, then spawn the final kind-5 effect. */
void func_1514D64C(u8 *owner) {
    PacketSource1514 source;
    PacketDescriptor1514 desc;
    PacketRuntime1514 runtime;

    desc.type = 3;
    desc.zero08 = 0;
    desc.zero0c = 0;
    desc.flags40 = 0x12012;
    desc.flags04 = 0;
    desc.strength = 255;
    desc.color[0] = 255;
    desc.color[1] = 0;
    desc.color[2] = 0;
    desc.color[3] = 255;
    desc.flags02 = 0x401;
    desc.vector[0] = 0.0f;
    desc.vector[1] = 0.0f;
    desc.vector[2] = 0.0f;
    desc.vector[3] = 0.0f;
    desc.vector[4] = 0.0f;
    desc.vector[5] = 0.0f;
    source.size[0] = 28.0f;
    source.size[1] = 28.0f;
    source.zero10 = 0.5f;
    source.zero14 = 0.5f;
    source.size[2] = 4.0f;
    source.size[3] = 17.0f;
    source.half18 = 0.75f;
    source.half1c = 0.25f;
    source.scalar20 = D_800A5DF4;
    runtime.identity = owner[0x3B];
    runtime.owner = owner;
    runtime.v[0] = 0.0f;
    runtime.v[1] = 0.0f;
    runtime.v[3] = 0.0f;
    runtime.v[4] = 0.0f;
    runtime.kind = 43;
    source.tail[0] = 0;
    source.tail[1] = 0;
    source.tail[2] = 0;
    source.tail[3] = 0;
    runtime.mode = 1;
    runtime.v[2] = 25.0f;
    runtime.v[5] = 75.0f;
    source.one48 = 1.0f;
    func_1514EC1C((s32)func_15189FF0((u8 *)&desc, (u8 *)&source, &runtime, 2, 0, 0, 0), (s32)owner, 9);

    desc.type = 3;
    desc.zero08 = 0;
    desc.zero0c = 0;
    desc.flags40 = 0x12012;
    desc.flags04 = 0;
    desc.strength = 255;
    desc.color[0] = 255;
    desc.color[1] = 0;
    desc.color[2] = 0;
    desc.color[3] = 255;
    desc.flags02 = 0x401;
    source.size[0] = 30.0f;
    source.size[1] = 30.0f;
    source.size[2] = 10.0f;
    /* IDO binds these round-two coefficients to the live retail pool. */
#if defined(__sgi) && !defined(__GNUC__)
    source.zero10 = 0.8f;
    source.zero14 = 0.8f;
#else
    source.zero10 = D_800A5DF8;
    source.zero14 = D_800A5DF8;
#endif
    desc.vector[0] = 0.0f;
    desc.vector[1] = 0.0f;
    desc.vector[2] = 0.0f;
    desc.vector[3] = 0.0f;
    desc.vector[4] = 0.0f;
    desc.vector[5] = 0.0f;
#if defined(__sgi) && !defined(__GNUC__)
    source.half18 = 0.6f;
    source.half1c = 0.6f;
#else
    source.half18 = D_800A5DFC;
    source.half1c = D_800A5DFC;
#endif
    source.size[3] = 16.0f;
    source.scalar20 = D_800A5E00;
    runtime.identity = owner[0x3B];
    runtime.owner = owner;
    runtime.kind = 5;
    source.tail[0] = 0;
    source.tail[1] = 0;
    source.tail[2] = 0;
    source.tail[3] = 0;
    runtime.mode = 0;
    runtime.v[1] = 10.0f;
    runtime.v[0] = 0.0f;
    runtime.v[3] = 0.0f;
    runtime.v[2] = -70.0f;
    runtime.v[4] = 20.0f;
    runtime.v[5] = -140.0f;
    source.one48 = 1.0f;
    func_1514EC1C((s32)func_15189FF0((u8 *)&desc, (u8 *)&source, &runtime, 2, 0, 0, 0), (s32)owner, 10);
    func_15160A58(owner, 5, runtime.v, 2, 300, 40, 255, 0, 0, 255, 0, 1, 0, 0, 255, 1);
}
