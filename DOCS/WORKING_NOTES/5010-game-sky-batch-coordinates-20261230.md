# Game sky batch coordinates

[drawSkyTileBatch](../../conker/src/game/generated_13D350.c#L323)
is the sky tile renderer `func_15110CFC` described in
[Note 3564](3564-game-sky-tile-batcher-match-20261220.md).

[Note 5009](5009-game-sky-batch-stack-20261230.md) recovered the stack
slots. This follow-up changes only the order of independent assignments
in each axis case. Each assignment chain still writes the same coordinates
from the same inputs. The X, Y and Z cases recover 3, 6 and 5 stores
respectively. Of 23 changed instructions, 14 now match directly and nine
still need guards. No new offsets need guards. IDO now matches 369 of
652 words with the same 368-byte frame and 16 relocations.

## Verification

Tools commit `cce46461` removes the Y store permutation and simplifies
the X and Z permutations in the independent schedule. Run `python3 -B -m unittest tools.tests.test_game_sky_batch_15110cfc`
to check the caller at 0x151122E8, the complete schedule, 128 guest cases,
native output at -O0 and -O2 and two negative controls.

## Init screening

A separate screen of `replacePlayerSequence` (`func_10008CE8`) tried all
six local declaration orders and eight combinations of register hints.
None improved the three stack accesses at words 16, 61 and 102. Init
source is unchanged.

## Production build

The private object and independent link matched the baseline. Production
reproduced all 1,475 object hashes, the ELF, map, binary and progress CSV.
All 5,919 converted functions still match. The reconstructed US ROM is
67,108,864 bytes with SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`.
