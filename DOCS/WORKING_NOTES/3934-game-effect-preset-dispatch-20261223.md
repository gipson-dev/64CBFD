# Effect preset dispatch - 2026-12-23

Recovered func_15164F0C and shared its effect pointer return and typed range input across seven caller files. The nine direct Game callers ignore the return value. Valid IDs are 0 through 7. An out-of-range ID skips creation and leaves the result unspecified, so callers must not consume it.

Preset 7 is first in code order. Presets 7 and 0 through 3 pass mode -1, preset 4 passes 0 and presets 5 and 6 pass 1. The last two reserve 24 bytes and copy the position, inner and outer distances and scale only after a successful allocation. Each case keeps the original profile constants and calls the constructor in [Note 3933](3933-game-effect-profile-20261223.md).

## Compiler and caller verification

IDO emits all 455 words directly with a 528-byte frame. The compact jump table rebases to all eight retail targets. Its two relocations bind to jtbl_800A6B38_game through the Makefile. All 146 bindings match with no guard rows added.

The first typed call changed register allocation in func_151D5334. Preserving the stack address conversion through size_t recovered the original caller object. A forced header rebuild compiled all eight files. All 1,475 objects, the ELF, map, decompressed image and 189,088 protected Game bytes match the frozen baseline.

Retail, raw and padded MIPS each passed 512 preset cases, 288 tests entering the nine external calls with prepared registers and 64 full func_151D5334 cases with one through four players. These used the real constructor and descriptor setup with modeled allocation and memcpy. Native SDK32 builds at -O0 and -O2 reproduced the 512 result and payload traces and detected changes to two profile values and the range copy length. The native harness disabled the missing-return warning for the unsupported ID path. Gameplay was not tested.

Independent US ROM verification passed for 67,108,864 bytes with SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a. All 5,878 converted functions match. The original 541 slots include 173 remaining assembly routines totaling 132,364 bytes with 37 frames awaiting review.
