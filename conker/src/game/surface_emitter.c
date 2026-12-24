#include <ultra64.h>

extern f32 D_800BE9A4;
s32 func_150ADA20(void);
f32 func_150ADA68(void);

typedef struct {
    u8 *owner;
    u8 id;
    f32 fraction;
} SurfaceEmitterFC5F0;
extern f32 D_800A0840, D_800A0844;
void func_1515C244(void *, f32 *, f32 *, f32 *);
void func_1504715C(void *, void *);
void func_15143794(s16, s16, f32, f32 *);
/* Argument 12 forwards the ground pointer to func_15130280 in a single o32 word. */
void *func_151D9014(void *, f32 *, u8, f32, s16, u8, f32, u8,
                  f32, f32, u8, void *, u8, u8, u8, s32);

/* Emit from a random point around the owner's center using its ground information. */
void func_150CF140(u8 *record) {
    SurfaceEmitterFC5F0 *state;
    u8 *owner;
    f32 center[3];
    f32 distance;
    u32 ground[9];
    f32 radius, height;
    f32 position[3], velocity[3];
    s32 heading;
    u32 secondDraw, firstDraw;
    f32 draw, scale;

    state = (SurfaceEmitterFC5F0 *)(record + 0x28);
    owner = state->owner;
    if (*(s32 *)owner == 0 || state->id != owner[0x3B]) {
        *(s16 *)(record + 0xE) = -1;
        return;
    }
    if (*(s32 *)(owner + 0x1D4) != 0) {
        draw = func_150ADA68();
        state->fraction += (D_800A0840 + draw * D_800A0844) * D_800BE9A4;
        func_1515C244(owner, center, &radius, &height);
        distance = (radius + height) * 0.5f;
        func_1504715C(ground, owner);
        while (state->fraction > 1.0f) {
            /* Keep the low byte as the shared heading for both vectors. */
            firstDraw = func_150ADA20();
            firstDraw &= 255;
            heading = (u8)firstDraw;
            secondDraw = func_150ADA20();
            func_15143794(heading, secondDraw % 76U - 64, distance, position);
            position[0] += center[0];
            position[1] += center[1];
            position[2] += center[2];
            secondDraw = func_150ADA20();
            draw = func_150ADA68();
            func_15143794(heading, secondDraw % 54U - 56, draw * 1.443000078f + 2.268000126f, velocity);
            /* Draw scale, duration, alpha and size in that order. */
            scale = func_150ADA68();
            firstDraw = func_150ADA20();
            secondDraw = func_150ADA20();
            draw = func_150ADA68();
            func_151D9014(position, velocity, 5, scale * 0.2860000134f + -0.7870000601f,
                          firstDraw % 21U + 30, secondDraw % 156U + 100, draw * 50.0f + 48.0f,
                          1, 1.0f, 1.0f, 0, ground, 1, 0, record[12], record[1]);
            state->fraction -= 1.0f;
        }
    }
}
