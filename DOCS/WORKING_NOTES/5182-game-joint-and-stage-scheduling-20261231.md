# Joint and stage callback scheduling - 2026-12-31

[followOwnerJointPosition](../../conker/src/game_18D770.c#L366)
(func_15160B74) now emits 87 of 90 words directly. An IDO-only label
separates fallback coordinate stores from the signed tag load. Both
paths now read the tag into v0. Three guards still move the table HI16
across the sentinel branch and adjust its displacement.

[updateFourStageTransition](../../conker/src/game_18D770.c#L1188)
(func_15162B28) emits 242 of 244 words directly. The IDO boundary at the
rising stage reload restores the retail order of the FCSR restore and
stage constant. Two guards still move the previous stage from a2 to v1.

## Verification

- The [joint verifier](../../scripts/verify-joint-follow.py) checks both
  raw and fitted functions, the five remaining guards, relocations and
  linked ROM slots. Retail and raw joint code each passed 2,048 direct
  calls and 2,048 dispatch cases through the expiration decision.
  Native SDK32 passed 65,536 cases at each of -O0, -O2 and -O3 and
  detected three mutations. Matrix math and callbacks were modeled.
- The [stage tests](../../tools/tests/test_game_stage_transition.py)
  check the dispatcher, factory, callbacks, FCSR order and remaining
  register pair. The [Note 3214](3214-game-stage-transition-match-20261217.md)
  interpreter covered 167 of 244 words in 2,560 scenarios for retail,
  previous raw, new raw, fitted and linked streams. Native replay passed
  the same cases at all three optimization levels and rejected six
  mutations. These scenarios use valid byte conversions, positive periods
  and tags -1, 0 and 1. Hardware and gameplay were not tested.
- Both frames remain 56 bytes. The other 76 raw functions and the complete
  fitted object stayed unchanged. Production preserved 1,475 object hashes,
  ELF, map, binary and progress CSV. All 5,919 linked functions match with
  zero drift. There are 66,602 modifying rows and 2,704 checks. The full
  67,108,864-byte US ROM matched SHA-1
  `4cbadd3c4e0729dec46af64ad018050eada4f47a`.
