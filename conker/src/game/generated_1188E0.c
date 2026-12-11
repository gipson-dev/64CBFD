#include <ultra64.h>
#include "structs.h"

/* Recovered record queries and remaining placeholders from asm/1188E0.s. */

typedef struct {
    s16 origin0;
    s16 origin1;
    s16 origin2;
    s16 radius;
    s16 heightOffset;
    u8 padA[6];
    f32 parameter10;
    u8 disabled;
    u8 flags;
    u8 pad16;
    u8 field17;
    s32 field18;
    s32 field1C;
    u32 field20;
    f32 coefficient0;
    f32 scale;
    f32 coefficient1;
    f32 coefficient2;
} GeneratedCDE80Record;

extern GeneratedCDE80Record *D_800D3098;
extern s32 D_80088AA0[];
extern s32 D_80088AB0[];
/* The float immediately following the eight-index secondary table. */
extern f32 D_80088AD0;
u8 *func_15083E90(u8);
s32 func_150A34B0(u8 *, f32 *, f32 *, f32 *);
void func_150A2864(u32, s32);
void func_150EBC80(GeneratedCDE80Record *, u8, s32);

s32 func_150EB484(f32 *, f32 *, f32 *);

void func_150EB430(f32 *arg0, f32 *arg1, f32 *output) {
    f32 sum[3];

    sum[0] = arg1[0] + arg0[0];
    sum[1] = arg1[1] + arg0[1];
    sum[2] = arg1[2] + arg0[2];
    func_150EB484(arg0, sum, output);
}

/* Test the priority group first, retaining its selected index across callbacks.
 * The null-context fallback marks record 76 but still returns zero. */
s32 func_150EB484(f32 *start, f32 *end, f32 *output) {
    u8 *context;
    s32 *cursor;
    s32 i;
    s32 index;

    context = func_15083E90(9);
    if (context != NULL) {
        cursor = D_80088AA0;
        for (i = 0; i < 4; i++, cursor++) {
            index = *cursor;
            if (func_150A34B0((u8 *)&D_800D3098[index], start, end, output)) {
                func_150A2864(index, 1);
                *(s32 *)(context + 0x2E8) = i + 1;
                func_150EBC80(&D_800D3098[index], 255, 1);
                return 1;
            }
        }
        cursor = D_80088AB0;
        do {
            if (func_150A34B0((u8 *)&D_800D3098[*cursor], start, end, output)) {
                return 1;
            }
            cursor++;
        } while (cursor != (s32 *)&D_80088AD0);
    } else if (func_150A34B0((u8 *)&D_800D3098[76], start, end, output)) {
        D_800D3098[76].field18 = 1;
    }
    return 0;
}


s32 func_150EB614() {
    return 0;
}

s32 func_150EB8C4() {
    return 0;
}

typedef struct {
    u8 flags, reserved1;
    s16 duration;
    u8 level, players;
    s8 callback;
    u8 reserved7;
} TimedLevelRequest1188E0;

s32 func_150ADA20(void);
f32 func_150ADA68(void);
void func_150E83AC(struct17 *, s16, u8, s32);
u8 *func_151D8868(u8 *, s32, u8, s32);
void func_15164F0C(u8, u8, s32, u8, s32);
void func_151D3FF4(struct17 *, u8, s32);
void func_151D5514(struct17 *, u8, s32);
u8 *func_151541B8(struct17 *, f32, f32, f32, f32, u8, s32);
extern f32 D_800A14FC;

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
    burstParameter = D_800A14FC;
    for (i = 0; i < 2; i++) {
        func_151D3FF4(&position, effect, active);
        func_151D5514(&position, effect, active);
        sample = func_150ADA68();
        func_151541B8(&position, sample * 4.0f + 12.0f, burstParameter,
                     (f32)((u32)func_150ADA20() % 56U + 200U), 0.0f, effect, active);
        position.unk4 += halfHeight;
    }
}
