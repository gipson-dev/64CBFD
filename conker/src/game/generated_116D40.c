#include <ultra64.h>

#include "structs.h"

typedef struct {
    void *descriptor;
    f32 baseRate;
    f32 rateRange;
    f32 baseScale;
    f32 scaleRange;
    f32 accumulator;
} EmitterState116D40;
typedef struct {
    struct260 header;
    u8 reserved24[4];
    EmitterState116D40 emitter;
} EmitterOwner116D40;
extern f32 D_800BE9A4;
s32 func_150ADA20(void);
f32 func_150ADA68(void);
void func_1514470C(void *, void *);
void func_15143794(s16, s16, f32, vertex *);

void *func_15130374(void *, u8, s32, u8, s32);
void *func_15132A4C(void *, s32, s32, s32, u8, s32);
struct225 *func_151602C0(Header *, Header2 *, s32, s32, s32, s32, u8, u8, s32, u8, s32);

typedef struct {
    u32 flags, phase;
    s16 type, life;
    s32 user, state;
    u8 start[4], end[4], alpha, step;
    s16 duration, fade, timer;
    f32 rate, width, height;
    vertex position, rotation, velocity;
    f32 angle;
    u32 options, reserved;
    s8 blend[4], tail[12];
} Flare116D40;

typedef struct {
    f32 phase, rate, width, height;
    vertex rotation, scale, position, velocity, spin;
    f32 gravity;
    u32 flags;
    s16 life, type;
    u8 mode, pad[3];
    s32 user;
    u8 alpha, active, params[7], unused, layer, padB;
    s32 state;
    u8 index, padC;
    s16 start, end;
    u8 tail[10];
} Spark116D40;

/* Submit the flare, scatter sparks, then return the final effect handle. */
s32 func_150E9890(vertex *position, vertex *velocity, f32 scale, u8 mode, u32 identity) {
    Flare116D40 flare;
    Spark116D40 spark;
    Header header;
    Header2 point;
    s32 remaining;

    flare.life = (u32)func_150ADA20() % 31 + 20;
    flare.timer = flare.life;
    flare.duration = flare.timer;
    flare.fade = 255 / flare.life;
    flare.end[3] = 255;

    flare.width = flare.height = (func_150ADA68() * 608.0f + 808.0f) * scale;
    flare.rate = (func_150ADA68() * 18.0f + 1016.0f) * 0.001f;
    flare.step = 22;
    flare.type = 0x2001;
    flare.flags = 0x200005;
    flare.phase = 0;
    flare.user = 0;
    flare.state = 0;
    flare.start[3] = 255;
    flare.alpha = 255;
    flare.options = 0x800E05;
    flare.blend[0] = 3;
    flare.blend[1] = 3;
    flare.blend[2] = -1;
    flare.blend[3] = -1;
    flare.rotation.x = 0.0f;
    flare.rotation.y = 0.0f;
    flare.rotation.z = 0.0f;
    if (func_150ADA20() & 1) flare.options |= 0x40;
    if (func_150ADA20() & 1) flare.options |= 0x80;
    flare.end[0] = 255;
    flare.end[1] = 142;
    flare.end[2] = 19;
    flare.start[0] = 47;
    flare.start[1] = 0;
    flare.start[2] = 0;
    flare.position = *position;
    flare.velocity = *velocity;
    flare.angle = 0.0f;
    func_15130374(&flare, 0, 0, mode, identity);

    remaining = (func_150ADA20() & 7) + 5;
    spark.flags = 0x21E8;
    spark.type = 27;
    spark.phase = 0.0f;
    spark.rotation.z = spark.rotation.y = spark.rotation.x = 0.0f;
    spark.spin.y = 0.0f;
    spark.mode = 0;
    spark.user = 0;
    spark.active = 1;
    spark.params[0] = 0;
    spark.params[1] = 0;
    spark.params[2] = 0;
    spark.params[3] = 0;
    spark.params[4] = 0;
    spark.params[5] = 0;
    spark.params[6] = 0;
    spark.layer = 2;
    spark.state = 0;
    spark.index = 0;
    spark.start = 20;
    spark.end = 12;
    spark.scale.z = spark.scale.y = spark.scale.x = 1.0f;
    spark.rate = 0.2f;
    while (remaining > 0) {
        spark.position = *position;
        spark.life = (u32)func_150ADA20() % 41 + 29;
        spark.alpha = (u32)func_150ADA20() % 76 + 180;
#if defined(__GNUC__)
        /* Native compilers may evaluate arguments in reverse order. */
        {
            u32 yaw = func_150ADA20();
            u32 pitch = func_150ADA20();
            func_15143794(yaw & 255, -(pitch % 65),
                          (func_150ADA68() * 2031.0f + 1641.0f) * 0.01f, &spark.velocity);
        }
#else
        func_15143794((u32)func_150ADA20() & 255, -((u32)func_150ADA20() % 65), (func_150ADA68() * 2031.0f + 1641.0f) * 0.01f, &spark.velocity);
#endif
        spark.width = spark.height = (func_150ADA68() * 3047.0f + 1016.0f) * 0.0001f * scale;
        spark.gravity = (func_150ADA68() * 99.0f + -206.0f) * 0.01f;
        spark.spin.x = func_150ADA68() * 101.0f + -49.0f;
        spark.spin.z = func_150ADA68() * 101.0f + -49.0f;
        func_15132A4C(&spark, 3, 255, 0, mode, identity);
        remaining--;
    }
    header.unk0 = 3;
    header.unk1 = -1;
    header.unk2 = (u32)func_150ADA20() % 13 + 8;
    header.unk4 = 0;
    point.unk0 = position->x;
    point.unk4 = position->y;
    point.unk8 = position->z;
    return (s32)func_151602C0(&header, &point, (u32)func_150ADA20() % 31 + 70,
                              255, 255, 255, 255, 0, 0, mode, identity);
}

/* Accumulate the emission rate and submit each completed particle. */
void func_150E9E34(struct260 *owner) {
    EmitterState116D40 *state;
    vertex position;
    vertex velocity;
    f32 scale;
    u32 first;
    u32 second;

    state = &((EmitterOwner116D40 *)owner)->emitter;
    state->accumulator += (state->baseRate + func_150ADA68() * state->rateRange) * D_800BE9A4;
    if (state->accumulator > 1.0f) {
        do {
            scale = func_150ADA68() * state->scaleRange + state->baseScale;
            func_1514470C(state->descriptor, &position);
            first = (u32)func_150ADA20();
            second = (u32)func_150ADA20();
            func_15143794((s16)(first & 255), (s16)(64 - second % 129),
                         func_150ADA68() * 600.0f * 0.01f, &velocity);
            func_150E9890(&position, &velocity, scale, owner->pad0[12], owner->pad0[1]);
            state->accumulator -= 1.0f;
        } while (state->accumulator > 1.0f);
    }
}
