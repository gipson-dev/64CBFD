# Game transition particle pairs

[emitTransitionEffects](../../conker/src/game/generated_DFBF0.c#L131) now emits 422 of 477 instructions directly. Keep the three particle assignment pairs on shared lines. IDO with -O2 -g3 exchanges three pairs of independent instructions while C statement order stays the same. The constant 85 at word 366 and stores at words 374 and 376 now match retail. The corresponding guards at words 367, 373 and 375 check the new order. The 504-byte frame and 65 relocation sites are unchanged.

[The regression check](../../scripts/verify-transition-effects.py) verifies the caller at 0x1511CA70, the literal pool, the direct instructions from [Note 4903](4903-game-transition-particle-stores-20261229.md), the three new direct words, the remaining guards and the linked retail slot.

## Checks

- Raw and fitted MIPS tests checked the packet fields across three presets and two random outcomes. The production transition test passed. The native harness exercised 1,024 cases each at O0, O2 and O3. Mutations to fields 0x36, 0x32 and 0x35 were detected at every level. Engine calls were simulated.
- Eight raw and eight fitted GNU rebased links passed. All five other owner functions and 1,475 production objects remained byte-identical. The private and production ELF files agreed. The full 67,108,864-byte US ROM retained SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`.
