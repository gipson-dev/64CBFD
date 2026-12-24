#include <ultra64.h>
#include "structs.h"

#include "libc/string.h"

s32 func_150ADA20(void);

extern u8 D_800A4AA0[];
void *func_1513D2F0(void *, s32, u8, u8, u8, u8, u8, s32, s32, s32, u8, s32);

typedef struct {
    u8 kind, mode;
    s16 type, life, pad06;
    s32 user, phase;
    u8 color[4];
    f32 zero14, zero18;
    struct17 start, end, scale;
    u32 flags;
    u8 opacity, alpha, zero46, mask;
    s32 zero48;
    u8 pad4C[8];
    s16 first, second;
} Request1514B8E4;

typedef struct {
    f32 scaled[7], initial[7];
    struct17 offset;
    f32 x, y, z;
} Payload1514B8E4;

/* Create an effect with an optional offset and append its 0x50-byte payload. */
u8 *func_1514B8E4(f32 *position, f32 *size, s16 life, u8 opacity, void *offset,
    f32 x, f32 y, f32 z, u8 effectKind, u8 effectMode, u8 effectFirst, s32 kind, u8 flags,
    s16 first, s16 second, s32 extra, u8 channel, s32 context) {
    u8 *result;
    /* Retail leaves bytes 06-07 and 4C-53 of the copied descriptor untouched. */
    Request1514B8E4 request;
    Payload1514B8E4 payload;

    if (offset) {
        payload.offset = *(struct17 *)offset;
    } else {
        payload.offset.unk0 = 0.0f;
        payload.offset.unk4 = 0.0f;
        payload.offset.unk8 = 0.0f;
    }
    payload.x = x;
    payload.y = y;
    payload.z = z;
    payload.initial[0] = 0.0f;
    payload.initial[1] = 0.0f;
    payload.initial[5] = 0.0f;
    request.phase = 0x3E3F;
    payload.initial[6] = 15935.0f;
    payload.initial[4] = 15935.0f;
    payload.initial[2] = 6733.0f;
    payload.initial[3] = 18404.0f;
    payload.scaled[0] = size[0] * 15.04527187f;
    payload.scaled[2] = size[0] * 5.867655754f;
    payload.scaled[4] = size[0] * 12.11144447f;
    request.zero14 = 0.0f;
    payload.scaled[1] = size[1] * 0.3961740136f;
    payload.scaled[3] = size[1] * 0.1042563021f;
    payload.scaled[6] = size[1] * 0.5197371244f;
    payload.scaled[5] = size[1] * 0.3440458775f;
    request.zero18 = 0.0f;
    request.kind = kind;
    request.mode = 0;
    request.type = 0x2203;
    request.life = life == -1 ? 300 : life;
    request.user = 0;
    request.color[0] = 255;
    request.color[1] = 255;
    request.color[2] = 255;
    request.color[3] = 255;
    request.start = *(struct17 *)position;
    request.end.unk0 = position[0];
    request.end.unk4 = position[1] + 100.0f;
    request.end.unk8 = position[2];
    request.scale.unk0 = request.scale.unk4 = request.scale.unk8 = 1.0f;
    request.flags = (flags & 1 ? 0x800000 : 0) |
        ((life == -1 ? 0 : 1) | (flags & 2 ? 0x2000000 : 0) |
         0x40000 | 0x80000 | 0x200000 | 0x400000) | 0x40000000;
    /* Keep the byte argument in its incoming stack slot. */
    request.opacity = *(&opacity);
    request.alpha = 255;
    request.zero46 = 0;
    request.mask = 7;
    request.zero48 = 0;
    request.first = first;
    request.second = second;
    result = func_1513D2F0(&request, (s32)D_800A4AA0, effectKind, effectMode, effectFirst, 28,
        (func_150ADA20() & 1 ? 1 : 0) | 2, 0, 0, (s32)((u32)extra + 0x50), channel, context);
    if (result) {
        memcpy(result + 0x110, &payload, sizeof(payload));
    }
    return result;
}
