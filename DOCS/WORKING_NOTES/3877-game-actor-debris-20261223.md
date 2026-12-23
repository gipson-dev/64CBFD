# Actor debris - 2026-12-23

The only Game JAL is at 0x1507D93C in func_1507D754. The caller passes the actor from s0, slot 255 and context 1. No aligned address literal was found in the decompressed image.

The burst runs before the matrix and state checks. A null matrix or state low nibble 15 skips the debris. Otherwise the routine decomposes the matrix at +0x40 and emits resources 39 and 40. Four random decisions control resource 41, two control 43 and four control 44. Resource 43 shares a single transformed origin. Each piece consumes four floating random draws including a discarded draw before the constant gravity assignment. The factory copies 124 descriptor bytes.

## Matching evidence

All 57 routines in generated_1E73B0.c now have C definitions. Make compiled this file once without the assembly processor. IDO emitted 715 words in a 488-byte frame with 99 relocations. The loop counters have independent lifetimes. With separate counters, all instructions from word 193 through the return match directly.

Of the 715 words, 673 match directly. The 42 new guards reorder the matrix arguments (16 positions), descriptor stores (18) and owner identity and initial speed calculation (8). Comparing the instruction and relocation multisets within each group confirmed no additions, omissions or register changes. All 42 stale words and 42 wrong relocation expectations were rejected. Recovering the compiler schedule remains open. Total guard rows are 93,932.

## Validation

Retail, resolved raw C and padded MIPS each passed 1,048 cases, alternating direct invocation and the retail call sequence at 0x1507D930. Tests exercised all 1,024 optional-piece masks and 24 disabled paths. Instrumented callees compared the complete descriptor bytes and random and transform traces. Native 32-bit tests passed 1,048 cases at each of -O0 and -O2 and rejected changes to the first rotation and final resource ID. These tests do not verify rendering.

All 1,475 production object hashes, the ELF, map, decompressed binary and 189,088 protected bytes stayed identical. Only this routine changed language in the progress data. All 5,821 converted functions match with zero drift. Independent US ROM verification matched 67,108,864 bytes with SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

All 541 original slots are accounted for. The 230 remaining assembly functions occupy 193,080 bytes with 91 frames for further review.
