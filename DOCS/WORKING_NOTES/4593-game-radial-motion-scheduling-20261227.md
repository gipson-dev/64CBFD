# Game radial motion scheduling

[emitRadialMotionParticle](../../conker/src/game/generated_1E73B0.c#L863) (func_151BC370) emits 124 of 132 instructions directly, up from 112. Separating the random draw from the velocity calculation lets IDO load D_800BE9A8 at the retail position and reuse it across all three axes. The frame remains 144 bytes.

The eight remaining guards exchange f2 and f12 for the clock and velocity multiplier. The load at word 37 and product at word 52 define the two values. Words 55, 61 and 67 consume the clock. Words 57, 64 and 69 consume the multiplier.

## Verification

- Run `python3 -B scripts/verify-150c01dc-impact.py` after building. It checks the exact register fields, all 22 relocations, the 528 retail bytes and callback slot 4 of D_80089AFC at 0x80089B0C.
- The [Note 2942](2942-game-radial-motion-emitter-match-20261208.md) fixtures passed 512 cases each on raw, padded and retail MIPS, plus 106 paired access cuts on padded and retail. The retail parent func_151349D0 ran 256 cases with 226 callback calls. SDK32 passed 512 cases per optimization level (-O0, -O2 and -O3 with LTO and UBSan) and rejected four negative controls. These tests use modeled helpers and do not verify live rendering.
- All 55 other functions in the compact object retained their raw bytes and relocations. The separate impact spread unit also compiled. The fitted object matched the previous build byte for byte. All 1,475 production object hashes, ELF bytes and 20,292 symbols, map, binary and progress CSV stayed identical. Existing pointer and duplicate recipe warnings remain. All 5,919 linked C functions match without drift, 132 assembly entries remain, and the 67,108,864-byte US ROM matched SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

83,972 guard rows remain across 935 Game, 56 Init and one Debugger function.
