#include <ultra64.h>

#include "structs.h"

extern f32 D_800A56C8;
f32 fabsf(f32);
#pragma intrinsic (fabsf)

/* Horizontal bounds are symmetric. The floor uses a separate limit. */
s32 func_1514672C(struct17 *point) {
    if ((19500.0f < fabsf(point->unk0)) || (19500.0f < fabsf(point->unk8)) ||
        (19500.0f < point->unk4) || (point->unk4 < D_800A56C8)) {
        return 0;
    } else {
        return 1;
    }
}
