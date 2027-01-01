# Game projected quad divisor scheduling

[projectQuadOntoTriangle](../../conker/src/game/generated_19F150.c#L253)
continues [Note 3347](3347-game-projected-quad-guarded-match-20261219.md).
An IDO-only label separates fallback divisor selection from solving
the second axis. The D_800A7144 address pair now occupies retail
offsets 0xCC and 0xD0. Words 49 through 51 match directly, and word
58 needs a new guard. Direct matches rise from 267 to 269 of 329.
All six neighboring functions and the 168-byte frame are unchanged.

[scripts/verify-projected-quad.py](../../scripts/verify-projected-quad.py)
checks raw and fitted words, all 60 guards, relocation metadata and both
retail calls with delay slots. The private symbolic check passed 32
branch combinations and rejected five mutations. It treats floating
addition and multiplication as commutative and does not establish
exception timing or NaN payload identity.

Guest replay compared returns and vertex buffers across 2,048 cases
including 316 slope failures. Native replay passed those fixtures at
-O0, -O2 and -O3 with recorded helper results. Four mutations were
detected at -O2. No live rendering test was run.

Production evidence in conker/build/asm-5307-private matches 1,475
objects, ELF, binary, map and progress against 1a8c0ec3b.
The US ROM retains SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.
