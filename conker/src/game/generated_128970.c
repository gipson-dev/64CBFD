#include <ultra64.h>

/* Project 8,000 packed sky points through the view matrix. Each visible point
 * emits four fill rectangles weighted by its fractional screen coordinates.
 * The handwritten loop uses the uncached display-list alias for paired stores. */
#pragma GLOBAL_ASM("asm/nonmatchings/generated_128970/func_150FB4C0.s")
