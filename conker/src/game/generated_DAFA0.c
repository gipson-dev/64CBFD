#include <ultra64.h>

/* The update callback reads its embedded phases and writes planar outputs. */
typedef struct {
    f32 reserved[2];
    f32 phaseX, phaseZ;
} PlanarOscillatorState150AE2A0;
typedef struct {
    u8 reserved00[0x20];
    f32 x;
    u8 reserved24[4];
    f32 z;
    u8 reserved2C[0x144];
    PlanarOscillatorState150AE2A0 oscillator;
} PlanarOscillatorActor150AE2A0;
extern f32 D_800BE9A4;
extern f32 D_8009F750, D_8009F754, D_8009F758, D_8009F75C;
f32 func_15144B68(f32);
f32 sinf(f32);

/* The script interpreter and its nonlocal stack unwind remain handwritten. */
#pragma GLOBAL_ASM("asm/nonmatchings/generated_DAFA0/func_150ADAF0.s")
#pragma GLOBAL_ASM("asm/nonmatchings/generated_DAFA0/func_150AE280.s")

/* Advance both phases with fresh timestep reads, wrap, then publish X/Z. */
s32 func_150AE2A0(PlanarOscillatorActor150AE2A0 *actor) {
    PlanarOscillatorState150AE2A0 *state;

    actor->oscillator.phaseX += D_8009F750 * D_800BE9A4;
    actor->oscillator.phaseZ += D_8009F754 * D_800BE9A4;
    state = &actor->oscillator;
    state->phaseX = func_15144B68(state->phaseX);
    state->phaseZ = func_15144B68(state->phaseZ);
    actor->x = sinf(state->phaseX) * D_8009F758;
    actor->z = sinf(state->phaseZ) * D_8009F75C;
    return 1;
}

s32 func_150AE35C(s32 arg0) {
    return 1;
}

/* Partial view of the matrix builder's scale, orientation and translation. */
typedef struct {
    u8 retained00[0x18];
    f32 scaleXZ, scaleY;
    f32 orientation[3];
    u8 retained2C[0x0C];
    f32 translation[3];
} QuadTransform150AE36C;

extern f32 D_800DD1D8[], D_800DD1E8[];
void func_151D5D60(void *, s16, s32, Vtx **, u8 *);
void *memcpy(void *, const void *, u32);
void func_15142914(f32 *, f32, f32, f32, f32, f32, f32, f32, f32);
void func_150A7960(f32 *, f32, f32, f32, f32 *, f32 *, f32 *);

/* Transform the actor position and fill a view-aligned cached vertex quad. */
Vtx *func_150AE36C(u8 *actor, s16 view) {
    Vtx *cursor, *first;
    f32 side, forward;
    f32 z, y, x;
    /* The final two workspace words retain their original unwritten bytes. */
    struct { f32 values[4][4]; u32 retained40[2]; } matrix;
    u8 fresh;

    func_151D5D60(actor + 0x100, view, 0x40, &cursor, &fresh);
    first = cursor;
    if (cursor != NULL) {
        if (fresh) {
            memcpy(*(u8 **)(actor + 0x100 + view * 4), actor + 0xC0, 0x40);
            memcpy(*(u8 **)(actor + 0x100 + view * 4) + 0x40, actor + 0xC0, 0x40);
        }
    } else {
        return NULL;
    }
    func_15142914((f32 *)matrix.values,
                 (*(QuadTransform150AE36C **)(actor + 0x160))->scaleXZ,
                 (*(QuadTransform150AE36C **)(actor + 0x160))->scaleY,
                 (*(QuadTransform150AE36C **)(actor + 0x160))->orientation[0],
                 (*(QuadTransform150AE36C **)(actor + 0x160))->orientation[1],
                 (*(QuadTransform150AE36C **)(actor + 0x160))->orientation[2],
                 (*(QuadTransform150AE36C **)(actor + 0x160))->translation[0],
                 (*(QuadTransform150AE36C **)(actor + 0x160))->translation[1],
                 (*(QuadTransform150AE36C **)(actor + 0x160))->translation[2]);
    func_150A7960((f32 *)matrix.values, *(f32 *)(actor + 0x34),
                 *(f32 *)(actor + 0x38), *(f32 *)(actor + 0x3C), &x, &y, &z);
    side = *(f32 *)(actor + 0x2C) * D_800DD1E8[view];
    forward = *(f32 *)(actor + 0x2C) * D_800DD1D8[view];
    cursor[0].v.flag = 0;
    cursor[1].v.flag = 0;
    cursor[2].v.flag = 0;
    cursor[3].v.flag = 0;
    cursor[0].v.ob[0] = cursor[3].v.ob[0] = (s32)(x + side);
    cursor[0].v.ob[1] = cursor[1].v.ob[1] = (s32)y;
    cursor[0].v.ob[2] = cursor[3].v.ob[2] = (s32)(z - forward);
    cursor[1].v.ob[0] = cursor[2].v.ob[0] = (s32)(x - side);
    cursor[2].v.ob[1] = cursor[3].v.ob[1] = (s32)(*(f32 *)(actor + 0x30) + y);
    cursor[1].v.ob[2] = cursor[2].v.ob[2] = (s32)(z + forward);
    return first;
}
