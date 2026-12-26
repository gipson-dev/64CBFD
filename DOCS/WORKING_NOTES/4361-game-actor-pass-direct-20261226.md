# Actor opacity pass directly from C

func_151137D4 now has the native alias drawActorPass. It selects the actor's opacity pass, emits the draw and returns the original cursor if the display list exceeded its capacity. Both the indexed view loop in [Note 4360](4360-game-view-actors-direct-20261226.md) and the descriptor loop in generated_1B5CC0.c use its returned cursor.

The final geometry reset and pipe sync now reuse a single packet pointer. A local macro keeps the stores for each command on the same source line under IDO -g3. Scoping the overflow flag after both commands lets the compiler use v0 for the second packet pointer. The three v1-to-v0 guards are gone.

- All 301 words and 23 relocation sites match the production slot before padding. The other 33 functions kept their bytes and relocations.
- Under WSL, `python3 -B scripts/verify-game-actor-pass.py` checks compiler output and executes the linked function against the retail slot and the actor draw oracle. All 2,160 guest cases passed, including opacity selection, callback arguments, packet contents and rollback.
- The native32 fixture ran 4,608 cases across -O0, -O2 and -O3. It covered both buffers, all 256 opacity values and limits one short, exactly full and one over capacity. Helpers are modeled. No live rendering or hardware test was performed.

Independent padding and assembly reproduced the full fitted object. Focused Make preserved all 1,475 object hashes, ELF, map, binary and progress CSV. Existing duplicate recipe warnings remain. All 5,919 linked C functions match without drift. The retention audit passed for 132 assembly slots. The complete 67,108,864-byte US ROM matched SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

91,063 guard rows remain across 1,183 functions, including 1,124 Game, 58 Init and one Debugger function.
