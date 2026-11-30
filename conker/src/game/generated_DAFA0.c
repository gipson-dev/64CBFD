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

s32 func_150AE36C() {
    return 0;
}
