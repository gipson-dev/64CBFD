#include <ultra64.h>
#include "structs.h"
#include <string.h>

extern f32 D_800BE9A4;
s32 func_150ADA20(void);
f32 func_150ADA68(void);
extern f32 D_800A1368, D_800A136C, D_800A1370;

typedef struct { f32 x, y, z; } ParticlePoint113D60;

typedef struct {
    u32 flags00, zero04;
    s16 code08, lifetime;
    u32 zero0C, zero10;
    u8 rgba14[4], rgba18[4];
    u8 value1C, paletteIndex;
    s16 value1E, value20, value22;
    f32 scale, extentX, extentY;
    ParticlePoint113D60 position, velocity, acceleration;
    f32 parameter;
    u32 flags58, reserved5C;
    u8 value60, value61, value62;
    s8 value63, value64, value65;
    u8 reserved66[2];
    s16 reserved68;
    u8 reserved6A[2];
    f32 reserved6C;
} PointParticleDefinition113D60;

typedef struct {
    u8 first, second, width, height;
    f32 offsetX, offsetY;
} PointParticleExtra113D60;

typedef struct {
    ParticlePoint113D60 position;
    f32 accumulator;
} PointParticleEmitter113D60;

void *func_15130280(void *, u8, void *, s32, u8, s32);

/* Callback 40 emits particles at the saved point and retains the fractional remainder. */
void func_150E8470(struct260 *record) {
    f32 zero;
    PointParticleDefinition113D60 definition;
    PointParticleExtra113D60 extra;
    register PointParticleEmitter113D60 *emitter;
    u8 *effect;

    emitter = (PointParticleEmitter113D60 *)((u8 *)record + 0x28);
    emitter->accumulator += (D_800A1368 + func_150ADA68() * D_800A136C) * D_800BE9A4;
    if (emitter->accumulator > 1.0f) {
        u8 firstFlag;

        zero = 0.0f;
        extra.first = 0;
        extra.second = 0;
        definition.paletteIndex = 0x6C;
        definition.code08 = 0x5103;
        definition.flags00 = 0x200005;
        definition.value1E = 115;
        definition.value20 = 2;
        definition.flags58 = 0x80DE07;
        definition.value60 = 8;
        definition.value61 = 6;
        definition.zero04 = 0;
        definition.zero0C = 0;
        definition.zero10 = 0;
        definition.value62 = 25;
        definition.value63 = -1;
        definition.value64 = -1;
        definition.value65 = 0;
        definition.value22 = 115;
        definition.rgba14[0] = 36;
        definition.rgba14[1] = 34;
        definition.rgba14[2] = 17;
        definition.rgba14[3] = 255;
        definition.rgba18[0] = 123;
        definition.rgba18[1] = 147;
        definition.rgba18[2] = 170;
        definition.value1C = 255;
        definition.scale = D_800A1370;
        definition.position = emitter->position;
        definition.velocity.x = zero;
        definition.velocity.y = zero;
        definition.velocity.z = zero;
        definition.acceleration.x = zero;
        definition.acceleration.y = zero;
        definition.acceleration.z = zero;
        do {
            extra.width = func_150ADA20() % 5U + 4;
            extra.height = func_150ADA20() % 5U + 4;
            extra.offsetX = func_150ADA68() * 13.0f;
            extra.offsetY = func_150ADA68() * 13.0f;
            definition.parameter = (func_150ADA68() * 40.0f + 68.0f) * 0.001f;
            definition.flags58 &= ~0xC0U;
            firstFlag = (func_150ADA20() & 1U) ? 0x80 : 0;
            definition.flags58 |= ((func_150ADA20() & 1U) ? 0x40 : 0) | firstFlag;
            definition.rgba18[3] = func_150ADA20() % 156U + 100;
            definition.lifetime = func_150ADA20() % 34U + 141;
            definition.extentX = definition.extentY = func_150ADA68() * 71.0f + 80.0f;
            effect = func_15130280(&definition, 1, 0, sizeof(extra), ((u8 *)record)[0xC], ((u8 *)record)[1]);
            if (effect != 0) {
                memcpy(effect + 0xA8, &extra, sizeof(extra));
            }
            emitter->accumulator -= 1.0f;
        } while (emitter->accumulator > 1.0f);
    }
}
