#include <ultra64.h>
#include "structs.h"

extern f32 D_800AAC74, D_800AAC78;
u8 *func_151407D0(void *, s32, u8 *, u8, u8, u8, u8, s8, u8, s32);
void *memcpy(void *, const void *, size_t);

typedef struct {
    u8 model, mode;
    s16 parameter, lifetime;
    u8 reserved06[2];
    s32 zero08, zero0C;
    u8 color[4];
    f32 zero14, zero18;
    struct17 position, endpoint;
    f32 scale[3];
    u32 flags;
    u8 channel0, channel1, zero46, kind;
    s32 leaf;
    u8 reserved4C[12];
} SegmentDescriptor151C8FCC;

typedef struct {
    f32 width0, width1, height0, height1;
    f32 parameter0, parameter1, weight0, weight1, parameter2;
    u8 reserved24[36];
    f32 unit;
    u8 reserved4C[8];
    u8 zero54, zero55, zero56, zero57, behavior;
    u8 reserved59[3];
} SegmentSource151C8FCC;

/* Construct a segment child and attach its owner on success. */
u8 *func_151C8FCC(u8 *owner, struct17 *point0, struct17 *point1,
        u8 red, u8 green, u8 blue, s32 leaf, u8 flag, u8 channel, s32 context) {
    u8 *result;
    SegmentSource151C8FCC source;
    SegmentDescriptor151C8FCC descriptor;
    u8 *ownerValue;

    descriptor.position = *point0;
    descriptor.endpoint = *point1;
    ownerValue = owner;
    source.width0 = 30.1f;
    source.width1 = 30.1f;
    source.weight1 = D_800AAC74;
    source.height0 = 40.0f;
    source.height1 = 40.0f;
    source.weight0 = 1.0f;
    source.parameter0 = 0.0f;
    source.parameter1 = 0.0f;
    descriptor.model = 0x15;
    descriptor.parameter = 0x3403;
    descriptor.lifetime = 300;
    descriptor.zero08 = 0;
    descriptor.zero0C = 0;
    descriptor.color[0] = red;
    descriptor.color[1] = green;
    descriptor.color[2] = blue;
    descriptor.color[3] = 255;
    descriptor.zero14 = 0.0f;
    descriptor.zero18 = 0.0f;
    descriptor.scale[0] = 1.0f;
    descriptor.scale[1] = 1.0f;
    descriptor.scale[2] = 1.0f;
    descriptor.flags = (flag ? 0x01000000 : 0) | 0x024D2006 | 0x40000000;
    descriptor.channel1 = 255;
    descriptor.channel0 = 255;
    descriptor.zero46 = 0;
    descriptor.kind = 6;
    descriptor.mode = 3;
    source.zero54 = 0;
    source.zero55 = 0;
    source.zero56 = 0;
    source.zero57 = 0;
    source.unit = 1.0f;
    source.behavior = 0;
    descriptor.leaf = leaf;
    source.parameter2 = D_800AAC78;
    result = func_151407D0(&source, 100, (u8 *)&descriptor, 0, 0, 0, 0, 1, channel, context);
    if (result != NULL) {
        memcpy(result + 0x170, &ownerValue, 4);
    }
    return result;
}
