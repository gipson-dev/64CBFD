# Game cylinder intersection - 2026-12-31

[intersectSegmentWithRotatedCylinder](../../conker/src/game/generated_CDE80.c#L1055)
(func_150A3504) now emits 138 of 346 instructions directly, up from 106.
The function is in production. [Note 3507](3507-game-cylinder-study-20261220.md)
describes the earlier candidate. Local declaration order, the order of
independent endpoint assignments and three IDO-only labels improve the
schedule without changing the floating-point expressions. The frame
remains 176 bytes with eight relocations and a trailing zero word.

Tools commit 103d15c3 verifies all 208 guards and writes the new fixtures
to a separate regression directory. Run the following from the repository
root in WSL with a built US image.

```sh
python3 -B -m unittest -v tools.tests.test_game_cylinder_150a3504_study tools.tests.test_game_cylinder_native_150a3504_study
```

The retail caller, angle setup and sine and cosine routines ran with
1,024 segments. Raw IDO agreed with retail for 151 hits and 873 misses,
including tangency and axis-parallel motion. All four trigonometric calls
retain their positions. Native replay used captured responses at -O0,
-O2 and -O3 and rejected six mutations. Gameplay and hardware were not tested.

The other 27 raw functions and data sections stayed unchanged under both
compiler profiles. Production preserved all 1,475 object hashes, ELF, map,
binary and progress CSV. All 5,919 linked functions match without address
drift. The ledger contains 65,931 modifying rows and 2,704 checks.
The US ROM matched all 67,108,864 bytes and SHA-1
`4cbadd3c4e0729dec46af64ad018050eada4f47a`.
