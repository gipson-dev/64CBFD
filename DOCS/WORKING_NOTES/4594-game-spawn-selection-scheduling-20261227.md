# Game spawn selection scheduling

[selectActorSpawnPoint](../../conker/src/game/generated_B21B0.c#L71) (func_15084D70) emits 408 of 424 instructions directly, up from 406. Choosing the team mask before initializing the candidate count and best index lets IDO load the linked state at word 101 and clear the best index in the branch delay slot at word 104. The frame remains 152 bytes. Sixteen guards remain at words 13-14 and within 221-235.

## Verification

- Run [verify-spawn-selection.py](../../scripts/verify-spawn-selection.py) after building. It checks the recovered sequence, both remaining instruction permutations including the branch-likely delay slots, the guard manifest, 54 relocations and all 1,696 bytes against the linked ELF and retail. The tools test test_game_actor_placement_15084d70 also passed.
- The raw MIPS routine agreed with retail over 8,192 cases covering team masks, previous and saved selections, alternate points and missing tables. Random and trigonometric helpers used fixed responses. The [Note 3458](3458-game-actor-placement-match-20261220.md) native 32-bit fixture passed 4,096 cases each at -O0, -O2 and -O3. Each build rejected a reversed score comparison. Gameplay remains untested.
- All seven other functions in the compact object retained their raw bytes and relocations. The fitted object matched the previous build byte for byte. All 1,475 production object hashes, ELF bytes and 20,292 symbols, map, binary and progress CSV stayed identical. Make still reports duplicate recipes. All 5,919 linked C functions match without drift, 132 assembly entries remain, and the 67,108,864-byte US ROM matched SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

83,970 guard rows remain across 935 Game, 56 Init and one Debugger function.
