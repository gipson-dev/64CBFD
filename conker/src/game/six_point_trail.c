#include <ultra64.h>
#include "structs.h"

s32 func_150ADA20(void);
f32 func_150ADA68(void);
extern u8 D_800A4AA0[];
void *func_1513D2F0(void *, s32, u8, u8, u8, u8, u8, s32, s32, s32, u8, s32);

typedef struct {
    u8 kind, mode;
    s16 type, life, pad06;
    s32 user, phase;
    u8 color[4];
    f32 width, height;
    struct17 position, reference, scale;
    u32 flags;
    u8 opacity, alpha, zero46, mask;
    s32 zero48;
    u8 value4C, pad4D[11];
} TrailPointRequest;

/* Share one lifetime across the six trail points. Each point gets its own
 * dimensions, opacity and variant, even if an earlier allocation failed. */
void func_150FF474(struct17 *origin, struct17 *points, u8 slot, s32 context) {
    u8 i;
    u8 variant;
    TrailPointRequest request;

    request.kind = 0x5F;
    request.mode = 5;
    request.type = 0x2203;
    request.user = 0;
    request.phase = 0;
    request.color[0] = 255;
    request.color[1] = 255;
    request.color[2] = 255;
    request.color[3] = 255;
    request.position = *origin;
    request.scale.unk0 = 0.0f;
    request.scale.unk4 = 0.0f;
    request.scale.unk8 = 0.0f;
    request.flags = 0x40CC0009;
    request.alpha = 255;
    request.zero46 = 0;
    request.mask = 7;
    request.value4C = 255;
    request.zero48 = 0;
    request.life = (func_150ADA20() & 3) + 3;
    for (i = 0; i < 6; i++) {
        request.width = func_150ADA68() * 11.1f + 5.0f;
        request.height = func_150ADA68() * 0.99900007f + 2.483f;
        request.reference = points[i];
        request.opacity = (u32)func_150ADA20() % 156 + 100;
        variant = (func_150ADA20() & 1) ? 2 : 0;
        func_1513D2F0(&request, (s32)D_800A4AA0, 0, 0, 0, 27,
                      variant + 1, 0, 0, 0, slot, context);
    }
}
