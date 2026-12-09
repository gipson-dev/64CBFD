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
    descriptor.position = *position;
    descriptor.field14 = 12;
    descriptor.field16 = 7;
    descriptor.field18 = 8.0f;
    descriptor.field1C = 10.0f;
    descriptor.field00 = 0;
    descriptor.field02 = 255;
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

s32 func_151DC97C() {
    return 0;
}
