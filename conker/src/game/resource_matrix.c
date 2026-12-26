#include <ultra64.h>
/* Submit zero offsets and matching horizontal and vertical scales. */
typedef struct {
    f32 unk0;
    f32 unk4;
    f32 unk8;
    f32 unkC;
    f32 unk10;
} struct_150FB188_params;

void func_15157DEC(u8 *, void *);

s32 func_150FB188(u8 *arg0) {
    struct_150FB188_params params;

    *(f32 *) (arg0 + 0x5C) = 0.0f;
    *(f32 *) (arg0 + 0x54) = -95.0f;
    *(f32 *) (arg0 + 0x58) = -80.0f;
    params.unk0 = 0.0f;
    params.unk4 = 0.0f;
    params.unk8 = 0.0f;
    params.unkC = 0.3f;
    params.unk10 = 0.3f;
    func_15157DEC(arg0, &params);
    return 1;
}
