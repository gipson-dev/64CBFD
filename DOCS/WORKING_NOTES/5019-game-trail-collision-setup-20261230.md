# Game trail collision setup

[updateTrailSegmentsAndEmitChildren](../../conker/src/game/generated_1C2C60.c#L2416)
is the opt-in native name for `func_1519A9A4`, timer action 0 at 0x8008A284.
It clips trail segments, updates opacity and texture coordinates, and
emits child effects. [Note 3504](3504-game-trail-update-guarded-match-20261220.md)
describes the original reconstruction.

## Schedule

After [note 5018](5018-game-trail-opacity-20261230.md), the collision
probe still assigned the endpoint and ring index to opposite registers.
Loading the signed cursor into the 32-bit index before decrementing it
in the wrap test preserves the one read and the negative-index fallback.
All 133 opening words now match directly, eliminating 11 guards.

Loading the width scale and clearing request byte +1 before the other
child request fields moves the two zero words and motion reads into
retail order. The 34 words at indices 436 through 469 are a permutation
of the previous instructions with the same relocation targets. This
removes 15 guarded offsets and introduces seven, saving eight rows.
All other compiler words outside these two blocks are unchanged.

IDO now matches 393 of 709 bound words directly, up from 374. The
528-byte frame, 33 relocations and 19 direct call targets remain intact.
The texture loop still begins two words early. The existing guards
preserve the linked layout.

## Verification

Tools commit `207df1e4` checks the direct opening sequence and the new
child setup ranges. The changed routine passed private owner, guest and
native checks. All six production tests passed. Reproduce them with

```sh
python3 -B -m unittest tools.tests.test_game_trail_update_1519a9a4_study tools.tests.test_game_trail_native_1519a9a4_study tools.tests.test_game_trail_feed_15199c34_study tools.tests.test_game_trail_feed_native_15199c34_study
```

The update suite checks 512 paired guest cases, native fixtures at three
optimization levels, six negative controls and separate MIPS scan misses.
As in [note 3503](3503-game-trail-trace-rounding-20261220.md), missed
scans can use unwritten position and direction vectors. Native fixtures
exclude those cases. The symbol check compiles this mixed owner with
legacy warnings allowed, including possibly uninitialized values, and
strict aliasing disabled. This applies only to the symbol probe.
No gameplay or hardware testing was performed.

All 68 neighbors and the literal pool survived all three IDO profiles.
The private object and linked ELF matched the baseline. Production
preserved all 1,475 object hashes, ELF, binary, map and progress CSV.
All 5,919 converted functions match retail. The 67,108,864-byte US ROM
retained SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`.
