# Game direction strip stack

[drawCameraFacingStrip](../../conker/src/game/generated_1D4E00.c#L164)
names `func_151A7D6C`. See [Note 2432](2432-game-polyline-strip-renderer-guarded-match-20261114.md)
for the indirect caller windows and helper contracts.

Moving the loop owner, vector offsets and endpoint pointers recovered the
retail stack layout in the original 200-byte frame. All 70 changed stack
operands now use their retail offsets. Of those, 47 still require register
changes or rescheduling. Reversing the source operands of the render-table OR also lets IDO
load the two words in retail order. The remaining schedule and register
changes affect 134 of 373 words. All 14 relocation sites are unchanged.

The [test](../../tools/tests/test_game_direction_strip_151a7d6c_match.py)
compares the current owner with and without the renderer and verifies all
22 fitted neighbors against production. This accounts for changes since
the older snapshot, including `func_151A7950`. Both padders passed across
four layouts and 12 GNU links. All 374 corruption controls were detected.

The 379 simulated MIPS cases covered all 373 instructions. Checks included
16 caller cases and 1,299 public state access prefixes. Each of six native
SDK32 profiles passed 199 cases with all nine negative controls detected.
Helpers were modeled. No live rendering test was run.

Focused production Make preserved 1,475 object hashes, ELF, map, binary
and progress. The US ROM matched all 67,108,864 bytes with SHA-1
`4cbadd3c4e0729dec46af64ad018050eada4f47a`.
