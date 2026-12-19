#include <ultra64.h>

/* Handwritten short-block IMDCT. A0 holds three six-float windows, modified
 * in place. A1 selects subband parity. A2 receives 18 samples and A3
 * supplies the previous overlap before receiving the next 18 samples. */
#pragma GLOBAL_ASM("asm/nonmatchings/generated_2270A0/func_151F9BF0.s")
