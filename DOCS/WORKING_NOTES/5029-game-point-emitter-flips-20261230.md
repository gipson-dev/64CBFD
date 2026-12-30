# Game point emitter flips

[func_150FA520](../../conker/src/game/generated_126F60.c#L470) emits a trail,
a burst and a particle at one of three animation points. The three
[callers](../../conker/src/game_981E0.c#L2542) select indices 0 through 2.

## Two random draws

After the [angle scheduling pass](5028-game-point-emitter-angles-20261230.md),
the first flip bit still spilled at 0x28 instead of 0x24. Name both
results and calculate each in a separate statement. The first draw still
selects bit 0x40 and the second selects 0x80. Both calls run before
combining the results with 0x4C000.

IDO now stores and reloads the first result at 0x24. Only words 265
and 268 changed. Removing the two corresponding guards leaves 298 of
328 words matching directly. The remaining 30 guards schedule the two
angle clears and packet constants. All 33 relocations are unchanged.

## Verification

The [point emitter tests](../../tools/tests/test_game_point_emitter.py)
passed on both the relocated raw candidate and the linked build. They
covered 27 direct and 27 caller cases, including all four flip combinations,
all three point selections and both allocation outcomes. The native
harness passed 48 cases per profile at -O0 and -O2 with simulated helpers.

The 16 neighboring functions and literal pool were unchanged. The
private padded object and linked ELF matched the baseline. Focused Make
preserved all 1,475 object hashes, ELF, map, binary and progress CSV.
All 5,919 converted functions matched with zero drift. The 67,108,864-byte
US ROM retained SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`.
