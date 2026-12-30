#include <ultra64.h>
#include "structs.h"
#include <string.h>

/* Companion effects and point-payload recovery for asm/209B50.s. */

typedef struct {
    s16 field00, field02, field04, field06;
    vertex position;
    s16 field14, field16;
    f32 field18, field1C;
    s16 field20, field22;
    f32 field24, field28;
    u8 field2C, field2D;
    u8 padding2E[2];
    f32 field30, field34;
    u8 field38, field39;
    u8 padding3A[2];
    f32 field3C;
    u8 field40;
    u8 padding41[3];
    f32 field44;
} CompanionBand151DC6A0;

extern f32 D_800AB518, D_800AB51C, D_800AB520, D_800AB524;
s32 func_150ADA20(void);
f32 func_150ADA68(void);
void func_15103254(s16, u8, f32, vertex *, u8, u8, s32);
void func_15150178(void *, void *, s32, u8, s32);
void func_151D3F14(vertex *, u8, s32);
void func_15182670(u8, u8, u8, u8, s16, u8, u8, s32);

/* Submit the randomized point, band and companion presets in retail order. */
void func_151DC6A0(vertex *position, u8 group, s32 context) {
    CompanionBand151DC6A0 descriptor;
    f32 randomValue;
    u32 second, first;

    first = func_150ADA20();
    second = func_150ADA20();
    randomValue = func_150ADA68();
    func_15103254((s16)(first % 5 + 12), (u8)(second % 56 + 200),
                  randomValue * 600.0f + D_800AB518,
                  position, 255, group, context);

    {
        enum { FULL_ALPHA = 255 };

        descriptor.position = *position;
        descriptor.field14 = 12;
        descriptor.field16 = 7;
        descriptor.field18 = 8.0f;
        descriptor.field1C = 10.0f;
        descriptor.field00 = 0;
        descriptor.field02 = FULL_ALPHA;
        descriptor.field04 = -64;
        descriptor.field06 = 60;
        descriptor.field20 = 36;
        descriptor.field22 = 60;
        descriptor.field24 = D_800AB51C;
        descriptor.field28 = D_800AB520;
        descriptor.field2C = 200;
        descriptor.field2D = 55;
        descriptor.field30 = 280.0f;
        descriptor.field34 = 390.0f;
        descriptor.field38 = 0;
        descriptor.field39 = 12;
        descriptor.field3C = D_800AB524;
        descriptor.field40 = 1;
        descriptor.field44 = 1.0f;
        func_15150178(&descriptor, &descriptor.position, 0, group, context);
        func_151D3F14(position, group, context);
        first = func_150ADA20();
        second = func_150ADA20();
        func_15182670(255, 255, 255, (u8)(first % 51 + 150),
                      (s16)(second % 5 + 8), 0, group, context);
    }
}

typedef struct {
    vertex position;
    f32 accumulator;
    u8 flag;
    u8 reserved[3];
} Type91PointPayload;

void *func_15149130(s16, s8, s8, s8, u8, u8, s32, u8, s32);

/* Optionally run companion effects, then attach the point and flag to a type-0x5B effect. */
void func_151DC8BC(vertex *position, s16 lifetime, u8 companions, u8 flag, u8 group, s32 context) {
    Type91PointPayload payload;
    u8 *effect;

    if (companions) {
        func_151DC6A0(position, group, context);
    }
    payload.position = *position;
    payload.accumulator = 0.0f;
    payload.flag = flag;
    effect = func_15149130(lifetime, -1, 0x5B, -1, 1, 0, sizeof(payload), group, context);
    if (effect != NULL) {
        memcpy(effect + 0x28, &payload, sizeof(payload));
    }
}

typedef struct {
    u32 flags00, zero04;
    s16 code08, lifetime;
    u32 zero0C, zero10;
    u8 primary[4], secondary[4];
    u8 value1C, paletteIndex;
    s16 value1E, value20, value22;
    f32 scale, extentX, extentY;
    vertex position, velocity, acceleration;
    f32 parameter;
    u32 flags58, reserved5C;
    u8 value60, value61, value62;
    s8 value63, value64, value65;
    u8 reserved66[10];
} PointParticle209B50;

typedef struct {
    u8 first, second, width, height;
    f32 offsetX, offsetY, depth;
} PointParticleExtra209B50;

typedef struct { u8 red, green, blue; } PointColor209B50;
typedef struct { PointColor209B50 colors[3]; } PointPalette209B50;

extern PointPalette209B50 D_800AB500, D_800AB50C;
extern f32 D_800BE9A4;
void *func_15130280(void *, u8, void *, s32, u8, s32);

/* Emit particles at the saved point, optionally sampling a paired color palette. */
void func_151DC97C(struct260 *record) {
    register Type91PointPayload *emitter;
    PointParticle209B50 definition;
    PointParticleExtra209B50 extra;
    f32 zero;

    emitter = (Type91PointPayload *)((u8 *)record + 0x28);
    emitter->accumulator += (0.1360000074f + func_150ADA68() * 0.1210000068f) * D_800BE9A4;
    if (emitter->accumulator > 1.0f) {
        u8 selection;

        zero = 0.0f;
        extra.first = 0;
        extra.second = 0;
        extra.depth = 0.9704700112f;
        definition.paletteIndex = 0x6C;
        definition.code08 = 0x5103;
        definition.flags00 = 0x200005;
        definition.zero04 = 0;
        definition.zero0C = 0;
        definition.zero10 = 0;
        definition.value1E = 40;
        definition.value20 = 6;
        definition.flags58 = 0x80DE07;
        definition.value60 = 8;
        definition.value61 = 6;
        definition.value62 = 22;
        definition.value63 = -1;
        definition.value64 = -1;
        definition.value65 = 0;
        definition.value22 = 120;
        definition.value1C = 255;
        definition.scale = 1.006579041f;
        definition.position = emitter->position;
        definition.velocity.x = zero;
        definition.velocity.y = zero;
        definition.velocity.z = zero;
        definition.acceleration.x = zero;
        definition.acceleration.y = zero;
        definition.acceleration.z = zero;
        if (!emitter->flag) {
            definition.primary[0] = 239;
            definition.primary[1] = 224;
            definition.primary[2] = 205;
            definition.primary[3] = 255;
            definition.secondary[0] = 48;
            definition.secondary[1] = 48;
            definition.secondary[2] = 48;
        }
        do {
            extra.width = func_150ADA20() % 5U + 4;
            extra.height = func_150ADA20() % 5U + 4;
            extra.offsetX = func_150ADA68() * 50.0f;
            extra.offsetY = func_150ADA68() * 50.0f;
            definition.parameter = func_150ADA68() * 0.151000008f + 0.1910000145f;
            definition.flags58 &= ~0xC0U;
            selection = (func_150ADA20() & 1U) ? 0x80 : 0;
            definition.flags58 |= ((func_150ADA20() & 1U) ? 0x40 : 0) | selection;
            definition.secondary[3] = func_150ADA20() % 56U + 200;
            definition.lifetime = func_150ADA20() % 36U + 110;
            definition.extentX = definition.extentY = func_150ADA68() * 370.0f + 403.0f;
            if (emitter->flag != 0) {
                PointPalette209B50 primary = D_800AB500;
                PointPalette209B50 secondary = D_800AB50C;

                selection = func_150ADA20() % 3U;
                definition.primary[0] = primary.colors[selection].red;
                definition.primary[1] = primary.colors[selection].green;
                definition.primary[2] = primary.colors[selection].blue;
                definition.primary[3] = 255;
                definition.secondary[0] = secondary.colors[selection].red;
                definition.secondary[1] = secondary.colors[selection].green;
                definition.secondary[2] = secondary.colors[selection].blue;
            }
            {
                u8 *effect;

                effect = func_15130280(&definition, 0, NULL, sizeof(extra), record->pad0[12], record->pad0[1]);
                if (effect != NULL) {
                    memcpy(effect + 0xA8, &extra, sizeof(extra));
                }
            }
            emitter->accumulator -= 1.0f;
        } while (emitter->accumulator > 1.0f);
    }
}
