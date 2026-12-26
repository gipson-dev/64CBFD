# Turn animation selection matches directly from C

The US Game function `func_15056A00` (`selectTurnAnimation`) now compiles to all 66 retail instructions and both original table relocations. This removes the nine register guards left after [Note 4383](4383-game-turn-animation-guards-20261226.md).

The selector reads the animation again after resetting the actor's pointer, timer, state and float field. This matters when the actor overlaps the selected row. Assigning that second read directly to the animation field and using two ordinary flag updates lets IDO keep the byte in t5 and schedule the halfword store last. IDO preserves both flag stores. The native tests check final state, while the object comparison checks the precise MIPS store order.

Run `python3 -B scripts/verify-game-turn-animation.py` under WSL with the tools submodule. It uses the production preprocessing and IDO recipe and the Note 2090 reference model. The retail, raw and fitted bodies passed 11,294 threshold and data cases, 4,224 alias cases and 512 cases across both caller windows. The 2,560-byte real data window is hash checked and does not establish the table's declared length. Native 32-bit tests passed all 65,536 magnitude and row combinations through direct and typed calls at each of -O0, -O2 and -O3. These checks cover the function and call windows only.

The other 88 functions in the padded unit retained their code and relocations. The production object matched the private build and 1,474 other object hashes stayed fixed. The independent and production links reproduced the baseline ELF byte for byte. The map, decompressed image and progress CSV were unchanged. IDO still warns about pointer and integer combinations in two unrelated routines. Existing duplicate Make recipe warnings remain. All 5,919 linked C functions match without drift. The retention audit passed for 132 assembly slots. The complete 67,108,864-byte US ROM matched SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

90,774 guard rows remain across 1,166 functions, including 1,108 Game, 57 Init and one Debugger function.
