#include <ultra64.h>
#include "functions.h"
#include "variables.h"

/* Decode signed little-endian script scales and update the current actor. */
void func_15076D3C(void) {
#ifdef __sgi
    /* IDO places the percentage factor in the retail literal pool. */
    f32 scale = 0.01f;
#else
    /* Native builds expose the same word through the mapped data symbol. */
    f32 scale = D_8009A144;
#endif
    s32 x;
    s32 y;

    x = (s16)(D_800D1890 | (D_800D1891 << 8));
    y = (s16)(D_800D1892 | (D_800D1893 << 8));
    D_800D154C->xz_scale = (f32)x * scale;
    D_800D154C->y_scale = (f32)y * scale;
    D_800D154C->unk154 = D_800D154C->xz_scale;
    D_800D154C->unk158 = D_800D154C->y_scale;
    func_15062BDC(D_800D154C, D_800D154C->xz_scale, D_800D154C->y_scale);
}
