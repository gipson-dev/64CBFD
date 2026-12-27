# Game model and glyph direct match

[createModelAndGlyphRow](../../conker/src/game/generated_126F60.c#L733) (func_150FAE18) now matches all 220 words and eight relocations from IDO. All 112 scheduling guards remaining in [Note 4481](4481-game-model-glyph-schedule-20261227.md) are gone.

The shared two-byte lifetime is initialized before the model block. A nested scope starts the glyph descriptor, index and table after the model allocation attempt. That inner scope alone recovered 73 words. Starting the model scope after the lifetime assignment recovered the remaining 39. The 288-byte frame, call order and field assignments are unchanged. The glyph table is still copied after the model attempt even on failure, and each successful allocation receives a lifetime copy.

## Verification

- Run `python3 -B -m unittest -v tools.tests.test_game_model_glyph_row` from the repository root. The updated test requires an empty guard list and compares every bound IDO instruction with the retail slot.
- Raw and linked code each passed all 512 allocation masks and 24 cases through the six-instruction dispatcher window. Native tests exercised all 512 masks at -O0 and -O2. Allocation helpers are modeled. Gameplay was not tested.
- The 18-function fitted object matched the previous build byte for byte. All 1,475 production object hashes, ELF bytes and 20,292 symbols, map, binary and progress CSV stayed identical. Existing pointer and duplicate recipe warnings remain. All 5,919 linked C functions match without drift, 132 assembly entries remain, and the 67,108,864-byte US ROM matched SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

84,785 guard rows remain across 947 Game, 56 Init and one Debugger function.
