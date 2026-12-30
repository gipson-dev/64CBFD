# Game sky batch loop

[drawSkyTileBatch](../../conker/src/game/generated_13D350.c#L323)
is the sky tile renderer `func_15110CFC` described in
[Note 3564](3564-game-sky-tile-batcher-match-20261220.md).

[Note 5010](5010-game-sky-batch-coordinates-20261230.md) recovered the
coordinate stores. Initializing px and u together at the inner loop header
now places the zero store at word 117 and the origin load in the branch
delay slot at word 119. Both still execute on a zero-width row. Those
are the only changed words. IDO matches 371 of 652 words directly, with
the same 368-byte frame and 16 relocations.

Using a fourth local vertex pointer suppressed a copy but shifted the
following instructions. The production vertex writes are unchanged.

## Verification

Tools commit `0e5ac5b6` removes the initializer swap from the independent
schedule. Run `python3 -B -m unittest tools.tests.test_game_sky_batch_15110cfc`
to check the caller at 0x151122E8, the complete schedule, 128 guest cases,
native output at -O0 and -O2 and two negative controls.

## Production build

The private object and independent link matched the baseline. Production
reproduced all 1,475 object hashes, the ELF, map, binary and progress CSV.
All 5,919 converted functions still match. The reconstructed US ROM is
67,108,864 bytes with SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`.
