# 3201 - Camera orbit and spring follow

The camera dispatcher `func_151283B8` calls `func_15122440(struct108 *camera)` at `0x1512842C`. The recovered function replaces the zero-return placeholder in `generated_14F8F0.c`. It computes heading and pitch, rotates the offset around the tracked actor, resets or springs the camera toward the target, and enforces distance and terrain limits. The existing `func_15122980` remains unchanged.

## Matching evidence

- The slot runs from `0x15122440` to `0x15122980` exclusive. The 120-byte frame, all ten call sites and 28 relocations match.
- IDO emits 273 of 336 words directly. The other 63 use expected-word guards for floating-point register choices, instruction ordering, store forwarding and the spring branch delay. The damping load preserves its `R_MIPS_LO16` relocation. No words are inserted or omitted.
- IDO reloads two stored coordinates and branches past the spring constant load with an identical load in the likely delay slot. Retail copies all three coordinates into argument registers and branches to the constant load. The ordinary delay slot copies Z on both paths.
- The padded object matches the assembled retail slot and relocations. Independent links agreed at five symbol layouts. The original, unguarded and guarded versions agreed on writes and helper arguments in 4,096 simulated MIPS cases. Native 32-bit tests passed the same cases at three optimization levels and rejected six mutations. These tests simulate helper calls and replay trigonometric results. Gameplay remains untested.
- Private and production Make builds reproduced the predicted ELF. All 1,454 other linked objects, 5,947 other function bodies and 189,088 protected data bytes remained unchanged. The shared ledger timestamp was preserved after verifying its only additions were this function's 63 rows.
- Production ELF SHA-256 is `b4df4b932bbb2e8d2735b93270960e1abb434a1ac76ea4d804a3b1181078f502`. The private evidence bank `orbit-qualified.zip` has SHA-256 `3757b1e819ed823f1a91b3c3cfe742582c84c4d1e620999a4c569555d94e63fd`.

## Next function

The recount gives 5,165 / 5,527 (93.45%) overall and 4,492 / 4,854 (92.54%) for Game. Init and Debugger remain exact. No functions have address drift. Reaching 5,251 matches requires 86 more.

Start with `func_151219D0` in `generated_14EE80.c`. Its 140-word slot has 129 differing words. Check the argument at its call in `game_14FF90.c` before changing the placeholder.
