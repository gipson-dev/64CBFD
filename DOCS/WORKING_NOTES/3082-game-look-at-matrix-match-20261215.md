# 3082. Look-at matrix normalization

15 December 2026

## Resolution

[Note 781](781-game-look-at-matrix-semantic-recovery-20261003.md) recovered the camera basis and three zero-length fallbacks. That source emitted 188 instructions and two padding words, with 171 positions different from retail.

In [generated_71820.c](../../conker/src/game/generated_71820.c), `func_15047390` now keeps `len` for the square-root result and uses `inverseLength` for the signed reciprocal. That single change to variable lifetimes gives the compiler the retail 80-byte frame and all 190 instructions. It preserves the negative look-axis scale, both positive scales and the separate exact-zero tests. No new word guards, compiler options or assembler substitutions were needed.

## Evidence

- The US ROM range `[0x74840, 0x74B38)` matches `[0x15047390, 0x15047688)`. Both padders agreed and all ten relocation sites matched. Fifteen links across five placements preserved the identity helper, three square-root calls and three fallback loads.
- The fixed-matrix wrapper at `0x15047688` and the trajectory routine at `0x150E1570` match retail and pass the matrix plus nine floats. The calls at `0x150577A8` and `0x15184938` belong to callers that still differ. Neither gained credit.
- The [guest comparison](../../tools/tests/test_game_look_at_match.py) covers five cameras, each with ordinary square roots and three separate forced negative-zero results. The 20 runs reached all 190 instructions. Native C agreed bit for bit on all 16 matrix entries and three squared lengths per run. The [existing camera suite](../../tools/tests/test_game_look_at_matrix.py) also covers near-zero lengths, NaNs, helper mutations and conversion to a fixed matrix. The first installed run overlapped linking and one objdump check failed. The full rerun verified the ELF hash before and after testing. The isolated and completed production builds each passed 71 tests and 15 mutation checks. Both shared checks passed with 11,352 prior fingerprints verified.
- The private link, independent prediction and ordinary production Make output agreed. Of 507 changed bytes, 506 were inside the routine. The remaining byte records its symbol size increasing from 752 to 760. No symbol moved. All eight image mutation checks failed as intended. All 42 neighbors, the other 1,454 objects, 189,088 protected data bytes across 720 owners, conversion rows and existing guards stayed fixed. The final dry run scheduled no further compiles.
- The sampled host scene output contains empty entries for the builder and wrapper. The active PC build was not established. No PC source, Release or save changes were made. The evidence covers compiled code and controlled tests, with gameplay untested.

Production ELF SHA-256 is `17797cf26c0783a663ea36361bd9f712242eb7c54f64070a9a2020ca91dd69ff`. The pre-install archive SHA-256 is `62e710cce23fd11e0c551b97bfb0df8a80a975e7e8ed369bef667f3b3fe3643b`.

## Recount

The installed ELF has 5,044 of 5,527 exact functions (91.26%) and 4,371 of 4,854 in Game (90.05%). Init and Debugger remain exact. There are 483 differences and no address drift. Another 207 matches would reach 95%. Next inspect `func_15096A68`.
