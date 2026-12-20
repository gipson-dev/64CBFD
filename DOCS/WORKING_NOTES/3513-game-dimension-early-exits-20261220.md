# Actor dimension early exits - 2026-12-20

Tools `6891b518` advances the [previous private candidate](3480-game-dimension-double-radius-20261220.md) for `func_1507C3E0` from 126 to 130 direct matches in the 317-word body. The 160-byte frame, all 122 retail switch entries and the six branches to word 289 are preserved.

| Path | Reads | Stack writes by word index |
| --- | --- | --- |
| State 0x2D | Camera height at 0x960, then radius at 0x95C | 25 height, 27 base |
| State 4 | Signed height at 0xE6, then radius at 0xE4 | 44 height, 46 base |
| Type 5 | Signed height at 0xE6, then radius at 0xE4 | 67 base, 69 height |

The camera and state 4 paths now assign the live radius before writing either stack slot. Type 5 computes the doubled height before reading the radius. The new checks compare stack offsets and register roles in both instruction streams. The IDO owner layout test and Unicorn comparison passed, including 8,192 paired cases and caller checks. Native 32-bit GCC matched 49,152 bytes at each of -O0 and -O2. All four negative controls diverged.

## Next compiler experiment

Taking all three output argument addresses and using each pointer once removed the two repeated pointer loads, but that trial produced 313 words and moved the computed jumps one word early. Keep the existing retail switch tables fixed. Investigate the missing ra and f20 saves and restores together with the output branches at 287, 290, 298 and 306. The live production source and totals remain unchanged.
