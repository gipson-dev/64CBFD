#include <ultra64.h>

#include "functions.h"
#include "variables.h"

extern u8 D_800A1C00[];
u8 *func_151149AC(u8);
void *memcpy(void *, const void *, size_t);

typedef struct {
    s16 x, y, z, radius, height, width;
    f32 valueC, value10;
    u8 value14, flags, value16, value17;
    s32 word18, word1C, word20;
    u8 pad24[16];
} TaggedQuery15011D60;
TaggedQuery15011D60 *func_151438D8(s32, s32, u16, TaggedQuery15011D60 *);

typedef struct {
    u8 *source;
    u8 tag, alternate;
    s16 lifetime;
    u8 zero08, reserved09[3];
    u8 *resources[8];
    f32 zero2C, zero30, zero34, zero38;
    s16 zero3C;
    u8 reserved3E[2];
    struct17 values;
} TaggedPayload15011D60;


void func_15011D40(void) {
    func_15103800();
}

/* Build a tagged resource payload and attach it to a newly allocated effect. */
s32 func_15011D60(u8 *source) {
    TaggedPayload15011D60 payload;
    TaggedQuery15011D60 *match;
    u8 *resource;
    s32 index;
    TaggedQuery15011D60 query;
    u8 alternate;

    bzero(&payload, sizeof(payload));
    payload.zero08 = 0;
    payload.lifetime = (u32)func_150ADA20() % 121U + 300;
    payload.source = source;
    payload.tag = *(s32 *)(source + 0x1C);
    alternate = payload.tag >= 4 ? 1 : 0;
    payload.alternate = alternate;
    for (index = 0; index < 8; index = (u8)(index + 1)) {
        resource = func_151149AC(D_800A1C00[index * 8 + payload.tag]);
        payload.resources[index] = resource;
    }
    payload.zero2C = 0.0f;
    payload.zero30 = 0.0f;
    payload.zero34 = 0.0f;
    payload.zero38 = 0.0f;
    payload.zero3C = 0;
    {
        struct260 *effect;

        query.flags = 3;
        query.value17 = 21;
        query.word18 = payload.tag;
        match = func_151438D8(0, D_800D3094, 0x11A0, &query);
        if (match != NULL) {
            payload.values.unk0 = match->x;
            payload.values.unk4 = match->z;
            payload.values.unk8 = match->radius;
        } else {
            payload.values.unk8 = 10.0f;
        }
        /* The legacy factory API carries its byte count in a pointer parameter. */
        effect = func_15149130(300, -1, -1, -1, 0, 56, (struct37 *)sizeof(payload), 255, 1);
        if (effect != NULL) {
            memcpy((u8 *)effect + 0x28, &payload, sizeof(payload));
        }
    }
    return 1;
}
