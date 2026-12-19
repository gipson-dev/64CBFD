#include <ultra64.h>

/* The five wave paths use 16-byte vertices and update the 12-bit phase at
 * A2+0x10. Their internal jumps preserve live registers across labels. */

/* Per-vertex amplitudes. Only positive entries displace the source height. */
#pragma GLOBAL_ASM("asm/nonmatchings/generated_D4450/func_150A6FA0.s")

/* Uniform amplitude at A2+4. The height conversion uses the active FPU rounding mode. */
#pragma GLOBAL_ASM("asm/nonmatchings/generated_D4450/func_150A70C0.s")

/* Uniform amplitude with three base and scale byte pairs in A3 for RGB. */
#pragma GLOBAL_ASM("asm/nonmatchings/generated_D4450/func_150A71C8.s")

/* Per-vertex amplitudes and RGB pairs. Inactive entries use the base colors. */
#pragma GLOBAL_ASM("asm/nonmatchings/generated_D4450/func_150A7360.s")

/* Per-vertex displacement and normals. Six continuations return through V0. */
#pragma GLOBAL_ASM("asm/nonmatchings/generated_D4450/func_150A751C.s")

/* Handwritten phase lookup: T4 is the byte phase, S6 the 65-word table,
 * S7/T9 the folding constants 128/256, and F8 the result. Returns through V0;
 * this register convention is deliberately not exposed as a C function. */
#pragma GLOBAL_ASM("asm/nonmatchings/generated_D4450/func_150A76F0.s")
