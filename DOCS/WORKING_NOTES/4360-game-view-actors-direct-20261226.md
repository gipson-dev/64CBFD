# View actor display pass directly from C

[Note 2867](2867-game-view-actor-display-pass-guarded-match-20261204.md) describes the original guarded match for func_151135C4. Its native name is drawViewActors.

A single loop index now selects each four-byte view item. IDO derives the byte offset and schedules the index update without nine word guards. The loop still reloads the live count after each draw, and the next draw uses the returned display-list cursor.

- The raw 132 words and 23 relocation sites match the fitted slot. All 33 other functions in generated_13D350 retained their bytes and relocations.
- Run `python3 -B scripts/verify-game-view-actors.py` under WSL. It compares the current compiler output with the fitted slot and checks the bound instructions against both retail and the linked ELF.
- All 1,814 guest cases passed with all 132 instruction addresses visited across the suite. The 972 native cases passed at -O0, -O2, -O3 and -O2 with LTO. These tests model the callbacks. No live rendering or hardware test was performed.

Independent padding and assembly reproduced the full fitted object. Focused Make preserved all 1,475 object hashes, ELF, map, binary and progress CSV. Existing duplicate recipe warnings remain. All 5,919 linked C functions match without drift. The retention audit passed for 132 assembly slots. The complete 67,108,864-byte US ROM matched SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

91,066 guard rows remain across 1,184 functions, including 1,125 Game, 58 Init and one Debugger function.
