# 3132. Camera-facing ribbon builder

2026-12-16 · Game · `func_150E63A0` · [generated_113480.c](../../conker/src/game/generated_113480.c)

The former zero-return stub now builds four vertices for the current view and returns the start of the selected buffer half. All **255 words** match directly from C. No word patches, padding changes or compiler overrides were needed.

## Callback and geometry

`func_1513DB00` indexes `D_80089E1C` with the byte at actor offset `0x73`. Slot 15 at `0x80089E58` points to this function in both the US ROM and the linked ELF. The indirect call at `0x1513DC24` passes the actor and signed view index and consumes a `Vtx *`.

`func_151D5D60` supplies a cursor and a freshness flag. A null cursor ends the callback before it reads the camera. On fresh storage, the function copies the actor's 64-byte vertex template into both buffer halves. It reloads the view's buffer pointer for the second copy. The test deliberately changes both that pointer and a template byte during the first copy.

The strip runs from the actor position to the position minus direction times length. Its width follows the cross product of that segment and the vector from the eye to its midpoint. A zero cross product collapses the width. The two vertices at the start retain the actor's alpha and the two at the far end are transparent. Both ends preserve texture coordinates and RGB.

## Verification

- The 160-byte frame and five relocation sites match. Ten GNU links checked five placements. All five functions in the 2,272-byte owner agree with the assembly listing and US ROM.
- [Ribbon tests](../../tools/tests/test_game_ribbon_builder.py) ran 220 cases at each of two stack alignments on both retail and compiler output, reaching all 255 instructions. The same cases passed in 32-bit C at `-O0` and `-O2`.
- The initial cases missed a change to the midpoint multiplier. Near 16,384, single-precision rounding can break collinearity. Adding that boundary made all 13 deliberate instruction changes detectable.
- The isolated and installed suites each passed 245 tests. The shared dependency audit checked 11,402 unchanged helpers and fixtures.
- The ordinary production build recompiled one owner. All 1,454 other objects stayed byte-identical. The complete ELF matched both an independent link and the predicted image. The 735 changed bytes comprise 733 code bytes and 2 symbol-table bytes. All 189,088 protected data bytes across 720 owners stayed fixed.
- The sampled PC-port output contains empty stubs for this function, its dispatcher and the buffer helper. That sample does not establish which code an active host build uses. No host code, Release files or saves changed. Gameplay was not tested.

Production ELF SHA-256 `1cb6bbbcad5cc39102cabac9ed9966b3c92ce9cbebe7148bdad81ca0af8ed4c6`

Private evidence archive SHA-256 `9578e83cd4d30712cc7932a06c5c2825dab6377b730e8ab3c9d35774b8cd64e4`

## Progress

Total **5,096 / 5,527 (92.20%)** and Game **4,423 / 4,854 (91.12%)**. All 431 remaining differences are in Game. Address drift is zero. Reaching 95% takes 155 more matches at this denominator.

Next inspect the 172-word `func_150E6B84` in `generated_113D60.c`, including both sine calls and the order of random draws.
