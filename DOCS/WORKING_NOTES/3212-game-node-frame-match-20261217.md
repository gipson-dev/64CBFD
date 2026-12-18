# 3212 - Node frame lookup

`func_150F56B0` returns zero without a write when the pointer at actor + 0x2D0 is null. Otherwise it writes the low halfword of a table entry at node + 0x18. The default index is 6. Actor type 0xAE selects a sequence of intervals from frame 36 through 150. The first interval includes 36. Shared boundaries belong to the earlier interval.

The retail dispatcher `func_15030468` reads the selector at node + 7. Slot 4 of `D_800841C0` at 0x800841D0 contains the callback address. At 0x15030598 the dispatcher calls through t9 with the node in a0 and actor in a1. The production table entry is correct. The dispatcher's own code remains unmatched.

## Match evidence

- The alternate source draft identified the sequence of ranges. The retail instructions require an unsigned halfword actor type and a floating-point frame field. Reading that field directly and using the integer literal in `2 * t` recovered the original IDO floating-point allocation and multiply sequence. All 233 words compile directly with no new guards. All 12 relocations match across five link layouts.
- The simulator replayed the original dispatch sequence with retail, raw, padded and linked callback bodies for 2,560 cases. These cover null and non-target inputs, fractional frames, the values adjacent to each boundary, infinities and a quiet NaN. It visited 224 of 233 instructions. Native 32-bit replay passed at -O0, -O2 and -O3 and caught six deliberate mutations. Hardware and gameplay remain untested.
- Private and production Make agreed with the predicted ELF. All 23 neighboring slots, 1,454 other objects, 5,947 other named functions and 189,088 protected bytes stayed unchanged.
- The production ELF SHA-256 is `ce0b7ac0faea7caffefa31b1b8392948a91097d739ffc369f4f4df4eb3971833`. The private archive `frame-qualified.zip` has SHA-256 `011ba70fd1c56c28d2f51d780cef81c9939f4687698154ef8e7adf384834e644`.

The production recount gives 5,176 / 5,527 overall (93.65%) and 4,503 / 4,854 Game (92.77%). Another 75 matches reach 5,251.
