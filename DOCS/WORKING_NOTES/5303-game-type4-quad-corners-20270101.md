# Game type-4 quad corners

[emitType4Quad](../../conker/src/game/generated_193430.c#L161)
continues [Note 3510](3510-game-quad-guarded-match-20261220.md).
An IDO-only label separates the four corner initializers from the
first pitch call. The stack stores at words 219 and 222 now match
directly. The other five changed instructions use a different
floating-point temporary to convert and store the radius.
The raw function matches 290 of 404 words directly. The 224-byte
frame, ten relocation sites and four neighbors are unchanged.

The type-4 quad regression in tools/tests/test_game_quad_15166268_study.py
checks the raw code digest and the two recovered stores. The 69,632
paired guest cases include every byte pitch and yaw combination.
The dispatcher and native tests passed, including -O0, -O2 and -O3.
The retail packet and record digest stayed unchanged. On-screen
rendering was not tested.

Production evidence in conker/build/asm-5309-private matches 1,475
objects, ELF, binary, map and progress against da346bc03.
The US ROM retains SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.
