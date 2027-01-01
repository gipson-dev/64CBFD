# Game particle extents scheduling

[drawProjectedParticle](../../conker/src/game/generated_15D730.c#L266)
continues [Note 5217](5217-game-projected-particle-20261231.md).
An IDO-only label separates the scale load from the projected width and
height calculation. Words 103 through 105 now match directly. Word 91
needs a new guard for the scale address. Direct matches rise from 400
to 402 of 568. The scale and view table address pairs move within the
26 raw relocation sites. The 256-byte frame and 30 neighbors are unchanged.

The particle regression in tools/tests/test_game_particle_draw_15130a9c.py
now applies its instruction permutation to the raw relocation map and
checks both against the fitted object. All three callbacks, 768 guest
traces including 322 long traces, and native command output at -O0
and -O2 passed. Depth, environment color and texture flip mutations
changed the output. Live rendering was not tested.

Production checks in conker/build/asm-5314-private compare 1,475
objects, ELF, binary, map and progress against f3b6fc462.
The US ROM retains SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.
