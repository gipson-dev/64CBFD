#include <ultra64.h>
#include "structs.h"
#include "game/height_result_71820.h"

extern f32 D_800BE9A4;
extern s32 D_80082FA0;
f32 func_150ADA68(void);
s32 func_150ADA20(void);

typedef struct {
    s16 x, y, z;
    s16 radiusX, height, radiusZ;
    u8 padding[4];
    f32 angle;
    u8 reserved;
    u8 flags;
} TrailBounds151432BC;

typedef struct {
    s16 reserved;
    s16 visibleViews;
} GroundEmitterGate151CE6D0;

typedef struct {
    TrailBounds151432BC *bounds;
    f32 rate;
    f32 accumulator;
    GroundEmitterGate151CE6D0 *gate;
    HeightResult71820 ground;
} GroundEmitter151CE6D0;

typedef struct {
    struct260 header;
    u8 pad24[4];
    GroundEmitter151CE6D0 emitter;
} GroundEmitterRecord151CE6D0;

typedef struct {
    u8 type;
    u8 variant;
    u16 settings;
    s16 lifetime;
    u8 reserved06[2];
    s32 field08, field0C;
    u8 red, green, blue, alpha;
    f32 parameter14, parameter18;
    f32 position[3];
    f32 field28, field2C, field30;
    f32 field34, field38, scale;
    u32 flags;
    u8 intensity, field45, field46, field47;
    GroundEmitterGate151CE6D0 *gate;
    u8 reserved4C[12];
} GroundEffect151CE6D0;

extern f32 D_800AAFF0, D_800AAFF4, D_800AAFF8;
extern s32 D_800A4AA0;
void func_151432BC(TrailBounds151432BC *, f32 *, f32 *, f32 *, f32 *);
s32 func_1504530C(f32 *, f32, HeightResult71820 *);
/* The effect allocator passes this address to func_151400D0. IDO keeps it
 * in pointer form. The SDK32 C declaration in functions.h takes an s32. */
#if defined(__sgi) && !defined(__GNUC__)
typedef s32 *GroundEffectTable151CE6D0;
#else
typedef s32 GroundEffectTable151CE6D0;
#endif
void *func_1513D2F0(void *, GroundEffectTable151CE6D0, u8, u8, u8, u8, u8,
                    s32, s32, s32, u8, s32);

/* Consume one accumulated unit per attempt. A hidden emitter still spends its
 * units, and a failed ground query skips only the current effect. */
void func_151CE6D0(struct260 *record) {
    GroundEmitter151CE6D0 *emitter;
    s32 view;
    s16 visible;
    GroundEffect151CE6D0 effect;

    emitter = &((GroundEmitterRecord151CE6D0 *)record)->emitter;
    emitter->accumulator += (D_800AAFF0 + func_150ADA68() * D_800AAFF4)
                          * D_800AAFF8 * D_800BE9A4 * emitter->rate;
    if (emitter->accumulator > 1.0f) {
        for (view = 0, visible = 0; view <= D_80082FA0; view++) {
            visible |= 1U << view;
        }
        if (!(emitter->gate->visibleViews & visible)) {
            do {
                emitter->accumulator -= 1.0f;
            } while (emitter->accumulator > 1.0f);
        } else {
            f32 top;

            /* The consumer copies 0x58 bytes. Keep the unused bytes untouched. */
            effect.type = 0x6A;
            effect.variant = 0;
            effect.settings = 0x2203;
            effect.lifetime = 100;
            effect.field08 = 0;
            effect.field0C = 0;
            effect.red = 255;
            effect.green = 255;
            effect.blue = 255;
            effect.alpha = 255;
            effect.field2C = 0.0f;
            effect.field30 = 0.0f;
            effect.field38 = 0.0f;
            effect.scale = 1.0f;
            effect.flags = 0x01CC0061;
            effect.field45 = 255;
            effect.field46 = 0;
            effect.field47 = 7;
            effect.gate = emitter->gate;

            do {
                effect.field28 = (func_150ADA68() * 409.0f + (-1308.0f)) * 0.001f;
                effect.field34 = (func_150ADA68() * 121.0f + 23.0f) * 0.001f;
                effect.parameter14 = func_150ADA68() * 25.0f + 10.0f;
                effect.parameter18 = func_150ADA68() * 60.0f + 60.0f;
                func_151432BC(emitter->bounds, &effect.position[0], &effect.position[2],
                              &top, &effect.position[1]);
                if (func_1504530C(effect.position, top, &emitter->ground)) {
                    effect.position[1] = emitter->ground.height;
                    effect.intensity = (u32)func_150ADA20() % 101U + 155;
                    func_1513D2F0(&effect, (GroundEffectTable151CE6D0)&D_800A4AA0,
                                  0x1C, 0, 0, 0x22, 0, 0, 0, 0,
                                  record->pad0[0xC], record->pad0[1]);
                }
                emitter->accumulator -= 1.0f;
            } while (emitter->accumulator > 1.0f);
        }
    }
}
