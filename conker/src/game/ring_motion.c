#include <ultra64.h>
#include "structs.h"

s32 func_150ADA20(void);
f32 func_150ADA68(void);

typedef struct {
    u8 *source;
    f32 accumulator;
} RingEmitterState;

typedef struct {
    vertex position;
    s16 life, type;
    s32 kind;
    u8 reserved14, count;
    u8 tail[6];
} RingEmitterHeader;

typedef struct {
    f32 decayValue;
    vertex velocity;
    f32 accelerationY;
    u8 flags, mode, rate, red, green, blue, alpha, reserved1B;
    u8 fields1C[6], reserved22[2];
    s32 field24, field28;
    s16 limitBefore, lifetimeScale, decayBefore;
    u8 decayStopped, reserved33;
    f32 decayFactor;
    s8 callback, decayCallback;
    u8 reserved3A[2];
} RingEmitterParameters;
extern f32 D_800A1824;
void func_15143794(s16, s16, f32, vertex *);
void *func_1515C2F0(u8 *, u8 *, void *, s32, u8, s32);

/* Accumulate ring emissions even when the source suppresses their creation. */
void func_150EFB80(struct260 *record) {
    f32 draw;
    u32 heading, pitch;
    RingEmitterHeader header;
    RingEmitterParameters parameters;
    RingEmitterState *state;

    state = (RingEmitterState *)((u8 *)record + 0x28);
    draw = func_150ADA68();
    state->accumulator += (364.0f + draw * 300.0f) * D_800A1824;
    if (state->accumulator > 1.0f) {
        if (state->source[0x128] & 1) {
            header.position = *(vertex *)(state->source + 0x40);
            header.type = 5;
            header.kind = 10;
            parameters.flags = 4;
            parameters.mode = 2;
            parameters.rate = 3;
            parameters.red = 157;
            parameters.green = 114;
            parameters.blue = 46;
            parameters.reserved1B = 0;
            parameters.fields1C[0] = 0;
            parameters.fields1C[1] = 0;
            parameters.fields1C[2] = 0;
            parameters.fields1C[3] = 255;
            parameters.fields1C[4] = 3;
            parameters.fields1C[5] = 36;
            parameters.field24 = 0x200005;
            parameters.field28 = 0x60600;
            parameters.limitBefore = 12;
            parameters.lifetimeScale = 21;
            parameters.decayBefore = 1;
            parameters.decayStopped = 0;
            parameters.decayFactor = 1.0f;
            parameters.callback = -1;
            parameters.decayCallback = 0;
            do {
                header.count = func_150ADA20() % 3U + 3;
                header.life = (func_150ADA20() & 15) + 40;
                parameters.decayValue = func_150ADA68() * 10.0f + 22.0f;
                heading = func_150ADA20();
                pitch = func_150ADA20();
                func_15143794(heading & 255, pitch % 31U - 55, func_150ADA68() * 15.0f + 25.0f,
                              &parameters.velocity);
                parameters.accelerationY = (func_150ADA68() * 740.0f + (-1761.0f)) * 0.001f;
                parameters.alpha = func_150ADA20() % 101U + 155;
                func_1515C2F0((u8 *)&header, NULL, &parameters, 0, record->pad0[12], record->pad0[1]);
                state->accumulator -= 1.0f;
            } while (state->accumulator > 1.0f);
        } else {
            do {
                state->accumulator -= 1.0f;
            } while (state->accumulator > 1.0f);
        }
    }
}
