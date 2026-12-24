#include <ultra64.h>
#include <string.h>
#include "structs.h"
#include "game/event_payload.h"

extern f32 D_800BE9A4;
s32 func_150ADA20(void);
f32 func_150ADA68(void);
void func_151436B4(f32, f32, f32, vertex *);
void *func_15130374(void *, u8, s32, u8, s32);

typedef struct ChildEmissionDescriptor113D60 {
    u32 field00;
    u32 field04;
    s16 field08;
    s16 field0A;
    u32 field0C;
    u32 field10;
    u8 field14;
    u8 field15;
    u8 field16;
    u8 field17;
    u8 field18;
    u8 field19;
    u8 field1A;
    u8 field1B;
    u8 field1C;
    u8 field1D;
    s16 field1E;
    s16 field20;
    s16 field22;
    f32 field24;
    f32 field28;
    f32 field2C;
    vertex position;
    f32 field3C;
    f32 field40;
    f32 field44;
    f32 field48;
    f32 field4C;
    f32 field50;
    f32 field54;
    u32 flags;
    u8 reserved5C[4];
    u8 field60;
    u8 field61;
    u8 field62;
    s8 field63;
    u8 reserved64[0xC];
} ChildEmissionDescriptor113D60;

/* Emit a child for each full step strictly above the threshold. */
void func_150E8D5C(u8 *record) {
    EventPositionPayload113D60 *payload = (EventPositionPayload113D60 *)(record + 0x28);
    ChildEmissionDescriptor113D60 descriptor;
    f32 secondAngle;
    f32 bonus;
    f32 sample;

    /* Consume the first draw before reading the rates or accumulator. */
    sample = func_150ADA68();
    payload->parameters.field08 +=
        (payload->parameters.field00 + sample * payload->parameters.field04) * D_800BE9A4;
    if (payload->parameters.field08 > 1.0f) {
        const f32 savedBonus = 0.9701f;

        /* Reserved bytes have no retail initializer; write only defined fields. */
        descriptor.field1D = 0x16;
        descriptor.field08 = 0xE01;
        descriptor.field00 = 0x200005;
        descriptor.field04 = 0;
        descriptor.field0C = 0;
        descriptor.field10 = 0;
        descriptor.flags = 0x801E05;
        descriptor.field60 = 3;
        descriptor.field61 = 3;
        descriptor.field62 = 0x1A;
        descriptor.field63 = -1;
        descriptor.field3C = 0.0f;
        descriptor.field40 = 0.0f;
        descriptor.field44 = 0.0f;
        descriptor.field54 = 0.0f;
        descriptor.field17 = 255;
        descriptor.field1C = 255;
        descriptor.field1E = 30;
        descriptor.field20 = 8;
        descriptor.field48 = 0.0f;
        descriptor.field50 = 0.0f;

        do {
            void *result;
            s32 firstFlag;
            s32 secondFlag;

            /* Copy the bonus into a fresh payload for each allocation attempt. */
            bonus = savedBonus;
            descriptor.field22 = descriptor.field0A = ((u32)func_150ADA20() & 15) + 40;
            descriptor.field1B = (u32)func_150ADA20() % 119 + 100;
            sample = func_150ADA68() * 59.0f + 80.0f;
            descriptor.field28 = sample;
            descriptor.field2C = sample;
            sample = func_150ADA68();
            descriptor.field24 = (sample * 3727.0f + 99979.0f) * 0.00001f;
            descriptor.flags &= ~0xC0;
            firstFlag = (func_150ADA20() & 1) ? 0x80 : 0;
            secondFlag = (func_150ADA20() & 1) ? 0x40 : 0;
            descriptor.flags |= secondFlag | firstFlag;
            descriptor.field18 = 0x44;
            descriptor.field19 = 0x3C;
            descriptor.field1A = 0x27;
            descriptor.field14 = 0xF;
            descriptor.field15 = 0x11;
            descriptor.field16 = 5;
            sample = func_150ADA68();
            secondAngle = func_150ADA68();
            func_151436B4(sample * 6.2831855f, secondAngle * 6.2831855f,
                          func_150ADA68() * 20.0f, &descriptor.position);
            descriptor.position.x += payload->position.x;
            descriptor.position.y += payload->position.y;
            descriptor.position.z += payload->position.z;
            sample = func_150ADA68();
            descriptor.field4C = (sample * 471.0f + -1242.0f) * 0.01f;
            result = func_15130374(&descriptor, 0, 4, record[0xC], record[1]);
            if (result != NULL) {
                memcpy((u8 *)result + 0xA8, &bonus, 4);
            }
            payload->parameters.field08 -= 1.0f;
        } while (payload->parameters.field08 > 1.0f);
    }
}
