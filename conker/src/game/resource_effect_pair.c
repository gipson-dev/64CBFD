#include "game/resource_effect_pair.h"

extern f32 D_800A14FC;

typedef struct {
    u8 flags, reserved1;
    s16 duration;
    u8 level, players;
    s8 callback;
    u8 reserved7;
} TimedLevelRequest1188E0;

/* Snapshot the resource and submit its paired effects at two vertical offsets. */
void func_150EBC80(GeneratedCDE80Record *record, u8 effect, s32 active) {
    struct17 position;
    f32 halfHeight;
    f32 sample;
    TimedLevelRequest1188E0 request;
    f32 burstParameter;
    u8 i;
    position.unk0 = (f32)record->origin0;
    position.unk4 = (f32)record->origin1;
    position.unk8 = (f32)record->origin2;
    halfHeight = (f32)record->heightOffset * 0.5f;
    func_150E83AC(&position, (s16)((u32)func_150ADA20() % 101U + 300U), effect, active);
    request.flags = 1;
    request.duration = (s16)((u32)func_150ADA20() % 21U + 15U);
    request.level = 0;
    request.callback = -1;
    request.players = 1;
    func_151D8868((u8 *)&request, 0, effect, active);
    func_15164F0C(0, 0, 0, effect, active);
    /* IDO binds this literal to the same backing word as the native port. */
#if defined(__sgi) && !defined(__GNUC__)
    burstParameter = 1.640999913f;
#else
    burstParameter = D_800A14FC;
#endif
    for (i = 0; i < 2; i++) {
        func_151D3FF4(&position, effect, active);
        func_151D5514(&position, effect, active);
        sample = func_150ADA68();
        func_151541B8(&position, sample * 4.0f + 12.0f, burstParameter,
                     (f32)((u32)func_150ADA20() % 56U + 200U), 0.0f, effect, active);
        position.unk4 += halfHeight;
    }
}
