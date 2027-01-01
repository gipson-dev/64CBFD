# Game ribbon edge scheduling

[drawActorRibbon](../../conker/src/game/generated_1FA770.c#L2160) now emits
151 of 489 words with their retail bindings directly, up from 143 in
[Note 5274](5274-game-actor-ribbon-20261231.md). The IDO-only label
separates the first vertex from the opposite edge projection.
The remaining 338 guards include four relocation-only rows.

The [ribbon verifier](../../scripts/verify-actor-ribbon.py) checks the
eight recovered offsets and the high half of the float address that moved
from +0x434 to +0x4E0. All seven literal pairs resolve to the US floats.
The primary object retained its 48 neighboring functions and constant pool.
The ribbon kept its 328-byte frame and 38 relocation sites.

Guest comparisons covered the raw, fitted and US routines in 544 cases,
including 256 modeled draws. Direct US runs covered 487 of 489 words and
dispatcher runs covered all 20 caller words. The native harness ran 256
vectors directly and through the caller at -O0, -O2 and -O3. All 30 negative
controls were detected. These checks model graphics helpers and do not
establish visual or hardware behavior.

All 1,475 production objects, ELF, binary, map and progress matched fab941b84.
The 67,108,864-byte US ROM retained SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.
