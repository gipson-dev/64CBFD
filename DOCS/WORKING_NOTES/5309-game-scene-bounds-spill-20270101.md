# Game scene bounds spill scheduling

[loadScenePlacements](../../conker/src/game_30E90.c#L88)
continues [Note 5280](5280-game-scene-loader-20261231.md).
An IDO-only label before clearing the primary placement count preserves
the order of all three failure-path stores. Saving boundsPlacement after
the first scale copy moves the stack store from word 114 to word 141.
That store still needs a register and offset correction. Words 142
through 156 and word 159 now match directly, with no new guards.
Direct matches rise from 564 to 580 of 741.

The 184-byte frame and eight neighboring functions are unchanged.
Two high address loads move within the 90 raw relocations.
The scene loader regression in tools/tests/test_game_scene_loader_150039e0.py
derives all 161 remaining rows. The adjusted words and relocation map
agree with the fitted object. The caller and 1,024 guest cases passed,
covering 732 retail words and 35,124 modeled calls. Native replay
matched 512 cases per profile at -O0 and -O2. Five source mutations
changed the output. No live scene loading test ran.

Production checks in conker/build/asm-5315-private compare 1,475
objects, ELF, binary, map and progress against b3edd17e7.
The US ROM retains SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.
