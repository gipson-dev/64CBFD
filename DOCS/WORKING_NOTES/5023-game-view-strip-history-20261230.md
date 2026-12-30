# Game view strip history

[drawViewFacingTrailStrip](../../conker/src/game/generated_1C2C60.c#L2660)
is selector 12, retail symbol `func_1519B4B8`. This continues
[the allocation pass](5021-game-view-strip-allocation-20261230.md).

## What changed

The history flag selects either the live owner position or the previous
ring entry. Both paths wrap negative indices to the last entry. Explicit
zero comparisons on the flag and the three initial wrap tests preserve
those decisions and change IDO register allocation through the vertex loop.
The loop's own decrement and wrap are unchanged.

Of 601 words, 352 now match directly, up from 299. All 53 removed guards
were modifying rows. No new offsets needed guards. The remaining 249
rows still matter for linked identity. The 312-byte frame, 22 relocations,
eight calls and first 157 direct words are unchanged.

## Verification

The [regression](../../tools/tests/test_game_view_strip_1519b4b8_study.py)
checks the bound body and newly direct ranges. It passed 125 setup paths,
16 loop paths, 18 mutation controls and 288 paired MIPS dispatch cases.
A separate private SDK32 harness compared 288 cases per profile at -O0,
-O2 and -O3. Reversing the history flag or wrapping index zero failed
the comparison. These tests use simulated helpers. The host port and
hardware gameplay were outside the compiler scheduling change.

All three IDO profiles preserved 68 neighboring bodies and the literal
pool. The padded object and private link matched baseline. Focused Make
preserved 1,475 object hashes, ELF, map, binary and progress CSV. Eleven
strip and trail tests passed. All 5,919 converted functions matched without
address drift. The 67,108,864-byte US ROM matched retail with SHA-1
`4cbadd3c4e0729dec46af64ad018050eada4f47a`.
