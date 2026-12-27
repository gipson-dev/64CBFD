# Model and glyph row initialization

[createModelAndGlyphRow](../../conker/src/game/generated_126F60.c#L733) (func_150FAE18) now emits 108 of 220 words without guards. Moving the count and first color assignments after the lifetime and zero fields keeps all eight color writes together. The fields are independent and the model descriptor is still private until the allocation call. This recovers offsets 0xE4 through 0xF4 and reduces the guard count from 117 to 112. The 288-byte frame, eight relocation sites and all calls remain unchanged.

## Verification

Run `python3 -B -m unittest -v tools.tests.test_game_model_glyph_row` with tools a1eb5815. The new raw IDO test checks all unguarded instructions after binding and explicitly excludes guards at the five recovered offsets. Both the linked and raw versions passed all 512 allocation masks and 24 cases through the six-instruction dispatcher window. The linked window now matches the retail caller from [Note 3148](3148-game-model-glyph-row-match-20261216.md). The native fixture passed at -O0 and -O2. Allocation helpers are modeled. No gameplay test was performed.

The complete 18-function object, all 1,475 production object hashes, ELF, map, binary and progress CSV matched the prior build. Existing duplicate Make recipe warnings remain. The complete 67,108,864-byte US ROM passed byte comparison and SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

The 88,060 guard rows cover 1,021 Game, 57 Init and one Debugger function. All 5,919 linked C functions match with zero drift. The audit retains 132 assembly slots.
