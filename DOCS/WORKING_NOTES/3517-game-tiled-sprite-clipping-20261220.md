# Tiled sprite clipping and packet emission - 2026-12-20

Tools `8b082fd5` updates the standard IDO candidate for `func_1509629C`. Adjusting both screen coordinates before the column loop, combining the starting tile index calculation and using the literal 4096.0f divisor for the first row raises direct agreement from 179 to 189 of 422 words. The frame remains 344 bytes and the single texture call remains at word 270.

## Instruction ranges

Of words 281 through 391, 110 match directly. At 325 the shift uses t3 for the horizontal step and retail uses t5. The final 20 words also match. The test now checks both ranges explicitly. Earlier division checks moved away from retail, including the nonzero-divisor tests at 97 and 114 instead of 94 and 110. The [previous version](3516-game-tiled-sprite-owner-20261220.md) remains available in Tools commit `a7d8ce35`.

The loop branch at 401 still returns to 163 instead of 162. A separate trial reached 162 but moved the texture call to 271 and the row branch to 395. That trial was discarded. Investigate allocation of the initial texture pointer, flags and saved full width before revisiting the column loop.

## Checks

All three tests from Note 3516 passed. The full owner preserves its 18 neighbors. The paired MIPS runs passed 4,096 cases with a controlled loader. Both native optimization levels reproduced the 933,712-byte trace and all four mutations diverged. Production and the match totals are unchanged.
