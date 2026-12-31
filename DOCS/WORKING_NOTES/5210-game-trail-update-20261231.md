# Trail child and midpoint scheduling - 2026-12-31

[updateTrailSegmentsAndEmitChildren](../../conker/src/game/generated_1C2C60.c#L2424)
(func_1519A9A4) completes the child request's X and Y endpoints before
computing its Z endpoints. Two IDO-only labels separate allocation and
the midpoint check after the optional callback. The call order and all
19 direct call targets remain unchanged.

Compared with c887fb203, direct words rose from 403 to 417 of 709.
The 292 remaining guards include 291 word changes and one relocation
change at offset 0x418. The frame remains 528 bytes. All 33 relocations
and 68 neighbors were preserved across the three owner profiles.
The literal binder verified the six constants. No assembly was converted.

The tools regression in 7d99c36e writes fixtures separately from the earlier
[trail study](3504-game-trail-update-guarded-match-20261220.md).
Run the owner and dispatcher tests before native replay in WSL.

```sh
python3 -B -m unittest -v tools.tests.test_game_trail_update_1519a9a4_study tools.tests.test_game_trail_native_1519a9a4_study
```

The guest comparisons and native fixture replays passed 512 cases
each, with native runs at -O0, -O2 and -O3 and six negative controls.
The fixture hash stayed unchanged. The additional guest scan misses
still depend on prior stack contents and remain excluded from native
tests. Helpers are simulated. Nine neighboring ring spawn, trail feed
and view strip checks also passed.

All 1,475 production object hashes, ELF, map, binary and progress CSV
were unchanged. The US ROM matches SHA-1
4cbadd3c4e0729dec46af64ad018050eada4f47a.
