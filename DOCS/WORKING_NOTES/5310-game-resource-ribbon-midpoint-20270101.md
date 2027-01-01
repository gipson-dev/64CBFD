# Game resource ribbon midpoint scheduling

[drawResourceRibbon](../../conker/src/game/generated_1E26F0.c#L76)
continues [Note 3521](3521-game-resource-ribbon-guarded-match-20261220.md).
An IDO-only label separates the length calculation from the vector
between the eye and the segment midpoint. The coordinate order is
unchanged. Nine instructions now match directly and seven need new
guards. Direct matches rise from 307 to 309 of 477. The D_800AA41C
high address load moves from word 175 to 176. The frame stays at
320 bytes with 37 relocations and two unchanged neighbors.

The native ribbon regression checks the nine recovered words and
20 cases per profile at -O0 and -O2. The guest comparison matched
1,024 paired cases and detected a texture coordinate mutation.
The callback pointer at ROM 0x22F134 and the linked function both
match retail. Indirect dispatch and live rendering were not tested.

Production checks in conker/build/asm-5316-private compare 1,475
objects, ELF, binary, map and progress against 476d4ae38.
The US ROM retains SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.
