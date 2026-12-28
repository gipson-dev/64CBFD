# Game animation event walker scheduling - 2026-12-28

[dispatchDueAnimationEvents](../../conker/src/game_981E0.c#L109) (func_1506AD30) now emits 137 of 145 words directly with all 20 relocations intact. This removes 54 of the 62 guards from [Note 2941](2941-game-animation-event-walker-match-20261208.md).

The walker indexes the command filter with a signed word. A zero entry suppresses the command and ends the scan. The next iteration reloads the actor's event list so a callback can change sequences. IDO reloads the published payload as a float. The native path reads the event union to preserve the same bits without aliasing an integer pointer. The ABI and 80-byte frame are unchanged.

The eight remaining guards exchange s3 and s4 at word indices 40, 41, 55, 57, 68, 69, 80 and 118. The verifier checks the exact register fields against a fresh IDO object before comparing the fitted bytes and linked code.

## Verification

- Run `python3 -B scripts/verify-animation-event-walker-scheduling.py` under WSL with the production build, US image and local N297 and N298 fixtures. The 926 guest cases covered 144 reachable words, all mode and cursor bytes and 156 callback targets with modeled services. Word 111 is unreachable. A separate check using the N298 LoopCode model observed four loop entries without callbacks in each of five cases at or above frame 900 across all three streams.
- The three retail parents exercised all four sites in 1,536 cases, including both outcomes of the result check at 0x1507BF0C. The 32-bit native tests passed 926 cases each at -O0, -O2 and -O3. Five compiled mutations failed as expected. Gameplay and hardware were not tested.
- The other 325 raw functions retained their bytes and relocations versus f57e045c0. All 764 native aliases are distinct. Existing IDO warnings, duplicate Make recipes and native return warnings remain.
- Independent linking and production preserved all 1,475 fitted objects, the ELF including 20,292 symbols, map, binary and progress CSV. All 5,919 linked functions match without drift. The inventory retains 132 assembly entries. The 67,108,864-byte US ROM verified against SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.
