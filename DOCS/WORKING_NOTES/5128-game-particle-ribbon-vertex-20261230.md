# Particle ribbon starting vertex

[drawParticleRingRibbon](../../conker/src/game/generated_E1280.c#L277)
(`func_150B4710`) packs the starting U coordinate into the low 16 bits.
The source angle is an unsigned byte. Shifting it left six bits yields at
most 16,320, so the explicit mask preserves every input.

IDO now loads the high V coordinate (0x43C0) at word 285 instead of 300.
The [instruction check](../../tools/tests/test_game_ribbon_150b4710_study.py)
undoes that move, then follows the temporary register changes through the
loop. At word 308 the shift still consumes the original angle in t4. Only
its destination changes. The 288-byte frame, 596 words and relocations
are unchanged. Direct matches rose from 354 to 382. The padder retired
36 offsets and added eight in the first vertex setup. It rejected a stale
expected word at each of those eight offsets in separate private trials.

## Verification

With tools revision `630258b3`, run
`python3 -B -m unittest -v tools.tests.test_game_ribbon_150b4710_study`
under WSL with Unicorn. All three tests passed. The guest test compares
256 dispatch cases with simulated helpers. The new SDK32 fixture checks
both starting vertices over 256 phases and two head modes at -O0, -O2
and -O3. It rejects a five-bit shift. The separate
`python3 -B scripts/verify-ribbon-fades.py` test covers 28,400 fade
cases at each optimization level.

The nine compact neighbors and padded object matched the baseline.
Production preserved 1,475 object hashes, ELF, map, binary and progress.
All 5,919 converted functions match with zero drift. The 67,108,864-byte
US ROM retained SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`.
This is a decompilation change only. No PC-port or visual test was run.
