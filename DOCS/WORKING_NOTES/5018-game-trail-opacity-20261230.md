# Game trail opacity

[updateTrailSegmentsAndEmitChildren](../../conker/src/game/generated_1C2C60.c#L2416)
is the opt-in native name for `func_1519A9A4`, timer action 0 at 0x8008A284.
It clips trail segments, updates opacity and texture coordinates, and
emits child effects. [Note 3504](3504-game-trail-update-guarded-match-20261220.md)
describes the original reconstruction.

## Schedule

Use a single-precision reciprocal for the fade, compare the ring limit
against the incremented cursor, use the same zero comparison in the two
length checks and initialize the child request fields in address order.
IDO now matches 374 of 709 bound words directly, up from 313. The frame
remains 528 bytes. Words 217 through 249 match directly, including the
unsigned opacity conversion and floating-point status restore.

The compiler stores opacity in a branch delay slot. Retail duplicates a
cursor load, so the next two texture calls and the following random draw
occur two words earlier in the compiler body. The 335 remaining guards
include this offset change and child setup. All 33 relocation targets
and the order of all 19 direct calls are preserved.

## Verification

Tools commit `0b75cb9c` checks the new direct ranges and call positions.
The update and feed tests passed privately for the changed routine and
together on the production build. Reproduce the production suite with

```sh
python3 -B -m unittest tools.tests.test_game_trail_update_1519a9a4_study tools.tests.test_game_trail_native_1519a9a4_study tools.tests.test_game_trail_feed_15199c34_study tools.tests.test_game_trail_feed_native_15199c34_study
```

The update suite checks 512 paired guest cases, native fixtures at three
optimization levels, six negative controls and separate MIPS scan misses.
As in [note 3503](3503-game-trail-trace-rounding-20261220.md), missed
scans can use unwritten position and direction vectors. Native fixtures
exclude those cases. The new symbol check compiles this mixed owner with
legacy warnings allowed, including possibly uninitialized values, and
strict aliasing disabled. This applies only to the symbol probe.
No gameplay or hardware testing was performed.

All 68 neighbors and the literal pool survived all three IDO profiles.
The private object and linked ELF matched the baseline. Production
preserved all 1,475 object hashes, ELF, binary, map and progress CSV.
All 5,919 converted functions match retail. The 67,108,864-byte US ROM
retained SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`.
