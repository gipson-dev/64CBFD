# Trail emitter index

[updateTrailEmitter](../../conker/src/game/generated_EDE60.c#L113) (func_150C0C38) takes the slot from the signed 16-bit freeHead field. It uses that slot to link the new child into the active chain after copying the owner pointer. Both active and next are signed 16-bit links with -1 as the terminator. See [Note 3420](3420-game-trail-emitter-match-20261219.md) for the owner and child layouts. The callback pointer at US ROM offset 0x2306EC was rechecked.

Matching the local index type to the links makes IDO spill and reload the scaled offset at sp + 0x60 across memcpy. Only +0x454 and +0x458 changed in the raw function. All 19 relocation sites and the 264-byte frame remain intact. The compiler now emits 327 of 344 words directly. Seventeen guards still exchange the sentinel and emit initializers or schedule the positive-zero stores.

## Verification

- `python3 -B scripts/verify-150c01dc-impact.py` checks the stack words, relocation positions, positive-zero reuse, instruction order differences, guard contents and bound retail bytes.
- `python3 -B -m unittest tools.tests.test_game_trail_emitter` passed on production. The private raw and padded MIPS replays each passed 768 cases. The 32-bit native harness passed 768 cases per profile at -O0, -O2 and -O3. Forcing slot zero or discarding the new active head failed at all three levels. Helpers were mocked. No gameplay test was performed.
- The seven-function object, all 1,475 production object hashes, ELF, map, binary and progress CSV matched the preceding build. All 132 assembly slots remain. The 67,108,864-byte US ROM matched with SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a. Duplicate Make recipes and pointer conversion warnings at calls to func_150C0A48 and func_150B02C0 remain.

There are 87,868 guard rows across 1,018 Game, 57 Init and one Debugger function.
