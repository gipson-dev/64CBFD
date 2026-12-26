# Oriented player overlap

`testOrientedPlayerOverlap` (`func_15044B78`) now compiles directly to all 91 words and four relocations with the original 72-byte frame. Storing the absolute vertical distance in a local before testing the three bounds gives IDO the correct slots for the signed dimensions. This removes the six stack offsets guarded in [Note 757](757-game-oriented-record-overlap-match-20261002.md).

The player coordinates and dimensions are still sampled before the two angle helpers. The extents are read afterwards. The comparisons remain strict, so contact at a boundary fails the overlap test.

## Verification

- `scripts/verify-oriented-player-overlap.py` checks the raw IDO output of both callbacks. It runs the record walker through entries 0 and 1 of `D_80085E80`, including [the position and scale wrapper](4196-position-scale-overlap-20261225.md), the actual angle helpers and the predicate. All 4,096 cases per image passed across all 256 angles. The secondary callback is modeled. The harness checks its dispatch and the complete 32-byte record.
- The prior wrapper regression passed 416 cases per image. The native suite passed 22 tests, including negative dimensions, adjacent floating-point boundaries and mutations across helper calls. The separate wrapper test passed all 65,536 signed scales at each of -O0, -O2 and -O3 with the predicate modeled. No gameplay test was run.
- The private build used the assembly processor before and after IDO for the mixed owner. The padded object, all 1,475 production object hashes, ELF, map, extracted image and progress rows were unchanged. The assembly audit retained 132 slots. All 5,919 linked C functions match. The independent 67,108,864-byte US ROM rebuild matched SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`.

Game reaches 3,963 of 5,246 direct matches. Across all sections 4,562 of 5,919 (77.07%) match without word guards. The other 1,357 C functions use 93,744 guard rows.
