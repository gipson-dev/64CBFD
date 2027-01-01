# Interpolated quad matches directly

[buildViewFacingInterpolatedQuad](../../conker/src/game/generated_1C2C60.c#L3077)
(`func_1519C56C`) declares the scale factor inside the nonzero cross-product
branch. This restores the retail multiply timing and coordinate load schedule.
The compiler now generates all 233 words and five relocation sites, including
the coordinate load previously inserted by the padder.

The default, scan and preset compilations preserved the other 68 functions
byte for byte with their function-relative relocations. The extra raw word
moves later compact offsets by four bytes. The owner manifest records
the new layout. Production addresses remain unchanged.

[The quad fixture](../../tools/tests/test_game_interpolated_quad.py) compiles
the current source, rejects guards and compares the raw object with the
production slot and retail. It exercises all 233 instructions, checks
the selector 26 binding and runs the native geometry fixture at -O2.
The [dispatcher tests](../../tools/tests/test_game_quad_dispatcher.py)
also pass. [Note 3112](3112-game-interpolated-quad-match-20261216.md)
describes the original geometry recovery.

All 1,475 production objects, the ELF, map, binary and progress CSV retained
their previous hashes. The linked recount reported 5,919 matches and zero
differences. The 67,108,864-byte US image retained SHA-1
`4cbadd3c4e0729dec46af64ad018050eada4f47a`.
