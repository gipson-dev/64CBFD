# Game region five scheduling

[func_1500DE88](../../conker/src/game_39750.c#L295) now calculates size
before copying it into the payload and both descriptor axes. This matches
the three size stores from [Note 3425](3425-game-region-emission-mode-five-match-20261219.md).
An explicit jump keeps the radius store ahead of the clock call. IDO
folds the jump away, retains the empty delay slot and fixes both loop
branch offsets. The compiler emits 376 words with a 280-byte frame and
46 bindings. Two padding words follow. The guard count falls from 91 to
84. Mode 0 retained its previous code because the same change swapped
two floating-point registers across eight instructions.

## Verification

[Mode 5](../../tools/tests/test_game_region_mode_five.py) and
[modes 0, 3 and 4](../../tools/tests/test_game_region_emission.py)
passed 256 linked cases each. A private 32-bit native harness used the
mode 5 fixtures at -O0, -O2 and -O3. All 256 cases per profile passed.
It checked clock and random order, 102 descriptor bytes, allocation
arguments and the 24 defined bytes of the 28-byte copy on success.
Four payload padding bytes are unspecified. No gameplay test ran.

All six neighboring functions retained code and bindings. The private
object and ELF matched baseline. Focused Make preserved 1,475 production
object hashes, the ELF, map, binary and progress CSV. All 5,919 converted
functions matched with zero drift. The 67,108,864-byte US ROM retained
SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`.
