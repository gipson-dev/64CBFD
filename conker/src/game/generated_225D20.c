#include <ultra64.h>

/* Bitstream decoding and long-block audio synthesis from asm/225D20.s. */

/* Handwritten Huffman pair decoder. A0/T0 are the byte/bit cursors,
 * A2 selects the lookup bank, S5 holds the fast tables, and S0 the tree.
 * Returns V0/T1 and advances A0/T0; keep this custom register interface. */
#pragma GLOBAL_ASM("asm/nonmatchings/generated_225D20/func_151F8870.s")

/* Original handwritten unaligned bitstream helpers. */
#pragma GLOBAL_ASM("asm/nonmatchings/generated_225D20/func_151F892C.s")
#pragma GLOBAL_ASM("asm/nonmatchings/generated_225D20/func_151F8960.s")

/* Handwritten Huffman pair/sign parent. A0 is the byte cursor, A1 the
 * bit-counter pointer, A2 the bank and A3 the output index. Incoming stack
 * words select escapes, limit and the two output cursors; V0 returns the
 * updated index. Child calls use the custom A0/T0 and S0/S5 protocol. */
#pragma GLOBAL_ASM("asm/nonmatchings/generated_225D20/func_151F8994.s")

/* Handwritten Huffman quad/sign parent. A0 is the byte cursor, A1 the
 * bit-counter pointer, A2 the bank and A3 the output index. Incoming stack
 * words supply the bit limit and two output cursors; V0 returns the index.
 * Preserve custom child registers, signed traps and both saved RA words. */
#pragma GLOBAL_ASM("asm/nonmatchings/generated_225D20/func_151F8B4C.s")

/* Long-block IMDCT. A0 is the in-place 18-float input, A1 the band,
 * A2 the output and A3 the overlap buffer. The fifth argument selects
 * the 36 window coefficients. Odd bands invert odd output samples. */
#pragma GLOBAL_ASM("asm/nonmatchings/generated_225D20/func_151F8CF0.s")
