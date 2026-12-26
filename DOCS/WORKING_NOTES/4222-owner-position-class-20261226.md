# Owner position classification

Game `classifyOwnerPositionChange` (`func_15159230`) now emits all 34 words without relocations or guards. The three coordinate inequalities share one mismatch path. Matching coordinates return 0. A mismatch returns 2 for previous class 1 or 2 and 1 otherwise. This removes the 11 schedule guards described in [Note 417](417-game-coordinate-equality-classifier-match-20260928.md).

The only direct retail call is at 0x15158DF8 in `func_15158D2C`. It passes the owner, previous XYZ at record+32 and previous class at record+47. It stores the returned class before refreshing the three coordinates.

## Compact layout

The compiler symbol grew from 132 to 136 bytes. The final zero delay word consumes four bytes of trailing compact alignment. The 36 neighboring functions are unchanged. Of 262 relocation sites, 185 shifted by four bytes with their functions. The 12,016-byte compact text length and literal pool stayed fixed.

Tools commit `d56dbc43` verifies the new complete text and function hashes, shifted offsets and all 22 literal sites. Both old and new raw objects passed. Mutations to the classifier, another function, a literal and a relocation were rejected separately for both layouts.

## Verification

- `scripts/verify-owner-position-class.py` checked all eight XYZ mismatch patterns and 256 previous classes, including signed zero. Each retail and linked image passed 2,048 direct and 2,048 connected executions with the other classification services modeled and rule dispatch disabled. The caller copied the coordinates and stored the expected class.
- SDK32 passed 2,048 cases per profile at -O0, -O2 and -O3 and rejected three negative controls. The freestanding native harness uses -mstackrealign because optimized builds faulted without it. The existing release, glyph and clock regressions passed 641 raw words, 76 relocations, 17 guest cases per image and all three native profiles. Gameplay was not exercised.
- The padded object and ELF changed only in the predicted symbol-size byte. The other 1,474 objects, map, binary and progress rows stayed fixed. All 5,919 linked C functions match and the inventory retains 132 assembly slots. The independently reproduced 67,108,864-byte US ROM matched SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`.

Direct matches total 4,573 of 5,919 (77.26%). Game has 3,973 of 5,246 (75.73%). The 1,346 remaining guarded functions use 93,634 rows.
