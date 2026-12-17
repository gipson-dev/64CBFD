# 3202 - Group camera framing

The dispatcher `func_15128540` calls `func_151219D0` at `0x15128600` with the camera pointer in the delay slot when flag `0x200000` is selected. The routine scans the active entries of `D_800CC2D0` twice. It aims at the highest X coordinate and the midpoint of the Z range, 150 units above the average Y coordinate. It then computes the camera offset with a minimum distance of 300 and an additional margin of 100.

## Why the match works

IDO emits all 140 words directly with the original 24-byte frame. The indexed loops retain the 0x32C record stride. The order of the four bound initializations and the integer assignment in the distance clamp both affect instruction selection. The routine preserves retail's division by the signed count, including the zero-count edge case.

The Makefile binds the compiler's read-only pool to `D_800A3420`. The second float at offset four corresponds to `D_800A3424`. The pool bytes match the original +10000 and -10000 values and padding. All ten relocation sites are present. Six independent symbol layouts, including the signed low-half boundary, produced identical code from the original assembly and the candidate. No word patches were added.

## Verification

- The retail, compact and padded routines agreed on 1,026 simulated cases. Tests reached 138 words. The remaining two implement the path for a Z magnitude smaller than the clamped X offset. With fixed finite inputs the first scan has already found the maximum X, so this offset is zero.
- The 32-bit native harness checked the entire camera structure at three optimization levels. It compared NaN classifications on zero-count inputs and rejected six intentional mutations.
- Private and production Make builds agreed with the independent full-image prediction. All 1,454 other linked objects, 5,947 other function bodies and 189,088 protected data bytes stayed unchanged. The original Makefile timestamp was preserved after isolating it from its old hard links and adding one target-specific mapping.
- Production ELF SHA-256 is `602cce6d1ea952637d3a0d31bcfb64a633e01c3655cadaeb6a615bfc7fbf0004`. Private evidence bank `group-qualified2.zip` has SHA-256 `7adceaf17694c23f8841c673fd3b52bc9e3ad86029083f6f4a5e77aff124700a`. Gameplay was not tested.

## Next function

The production recount is 5,166 / 5,527 overall (93.47%) and 4,493 / 4,854 for Game (92.56%). Init and Debugger remain exact. Address drift is zero. The 95% threshold is 5,251 matches, 85 away.

Continue with `func_15122170` in `generated_14F580.c`. Its 180-word slot has 162 differing words. Preserve its exact neighbor `func_151220D0`.
