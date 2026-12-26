# Actor water physics and stun recovery match directly from C

`func_150585F0` (`updateActorWaterStun`) now emits all 170 retail words, the 40-byte frame and 18 relocation sites from C. The slot spans 0x150585F0 through 0x15058898 (exclusive). This removes all eleven guards recorded in [Note 2239](2239-game-actor-water-stun-update-guarded-match-20261110.md).

The seven callers still supply a float. The routine overwrites it with the scaled actor byte before reading it. Using that parameter for the result keeps the scale in F14 and removes an unnecessary argument home store. The movement helper receives zero in F12 and the scale in A3. On dry recovery the source now sets gravity before clearing the actor flag. IDO schedules the gravity constant earlier and retains the retail store order.

Run `python3 -B scripts/verify-game-water-stun.py` under WSL. The verifier compares fresh compiler output to the padded object, linked ELF and retail slot, then exercises 428 guest cases, 12 rebased cases and 108 paths across the seven original caller windows. Guest execution reached 166 of the 170 instructions. Words 10?12 implement an unsigned conversion correction that an unsigned byte cannot trigger. Word 152 duplicates the flag load in the delay slot of word 119, which branches directly to word 153. All four words were compared statically.

The native SDK32 harness passed 425 cases and rejected 19 mutations at each of -O0, -O2 and -O3. Its reaction helper mock uses the current signed slot declaration. Helper effects are modeled. This verifies the routine and caller windows without claiming full gameplay or hardware coverage.

The other 88 functions in the padded unit retained their code and relocations. The production object matched the private build and 1,474 other object hashes stayed fixed. The independent and production links reproduced the baseline ELF byte for byte. The map, decompressed image and progress CSV were unchanged. IDO still warns about pointer and integer combinations in two unrelated routines. Existing duplicate Make recipe warnings remain. All 5,919 linked C functions match without drift. The retention audit passed for 132 assembly slots. The complete 67,108,864-byte US ROM matched SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

90,763 guard rows remain across 1,165 functions, including 1,107 Game, 57 Init and one Debugger function.
