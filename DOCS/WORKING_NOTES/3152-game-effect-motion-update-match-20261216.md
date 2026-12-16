# 3152. Effect motion update

On 2026-12-16, `func_1518A5F4` replaced the zero-return placeholder in `conker/src/game/generated_1B7870.c`. All three routines now match across the entire 1,616-byte slice. The production recount reached **5,116 / 5,527 (92.56%)** overall and **4,443 / 4,854 (91.53%)** in Game. All 411 remaining differences are in Game, with zero address drift. Another **135** matches reach the 95% threshold of 5,251.

## Motion and dispatch

The 41-word dispatcher `func_15158224` reads a signed callback index at offset `0x12` and skips the call for -1. Entry 1 of `D_8008AE00` points to this routine at `0x8008AE04` (ROM `0x22F8C4`). The indirect call at `0x15158290` passes the record pointer. Returning zero requests removal. This callback returns one.

The constructor copies a 48-byte dynamics record to offset `0x100`. After calling `func_15158AFC`, the update saves the initial velocity, applies vertical acceleration, and multiplies each velocity component by the drag factor once per elapsed tick. It uses the initial velocity and half the scaled change to advance position. It also advances rotation on all three axes.

## Matching and verification

- IDO emits the full 200 words with a 72-byte frame. Of those, 153 match directly. The 47 scheduling guards include seven rows that move relocation information. The neighboring functions and their existing guard rows are unchanged.
- The compiler duplicates a velocity load in a branch-likely delay slot. Retail duplicates the load of the high half of the constant 0.5. The independence check compared the executed instructions separately for the normal exit and taken branch, including register, floating-point status and memory dependencies. The padder rejected a stale instruction and a stale relocation at each guarded offset.
- The padded object and an independent assembly reference agreed at five placements across ten GNU links. The raw schedule produced the same bound words after the checked permutation.
- The raw, padded and reference versions each passed 70 direct guest cases and 28 dispatcher cases with the original timer helper. Cases cover zero ticks, the remainder loop, groups of four, and the sentinel. All 23 instruction mutations were detected. The native test uses a simulated helper that changes velocity to check the snapshot order. It passed 90 cases each at `-O0` and `-O2`.
- Both isolated and installed suites passed 338 tests. The tools comparison fingerprinted 11,418 prior files. Both builds matched the complete predicted ELF. Of 611 changed bytes, 609 were code and 2 were symbol size metadata. The other 1,454 objects, 5,947 named functions and 189,088 protected data bytes stayed fixed.
- The sampled PC-port scene contains an empty callback definition. Its use in the active host build remains unverified. No gameplay test was run. The port, Release files and saves were untouched.

The production ELF SHA-256 is `0642183df58d453f9ebf18793156257b5cf6f5575fbabe931998ed70057e1c01`. The private archive SHA-256 is `0bed0c4d756dcc2d7d4ec0422cc85f0f7586a6ab90d6540b7f83851bfd085fff`.

## Next

Check the endpoint transforms and effect creation in `func_150DAE70`. Its original caller passes index zero. The current build still has a placeholder for that caller, so the original call site needs separate verification.
