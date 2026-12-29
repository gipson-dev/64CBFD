# Game weighted target selection

[selectWeightedTarget](../../conker/src/game/generated_B3020.c#L2739) (func_1508B9BC) now builds with the retail 96-byte frame. Declaring the search temporaries before the captured context pointers puts the three saved array bases at sp+0x30, sp+0x2C and sp+0x28. Initializing the index before the count check and reusing the target scale for the final Z difference recovers the loop entry and floating-point register assignments.

## Remaining guards

The [previous recipe](1596-weighted-target-selection-complete-match-20261019.md) used 151 rows. The current eight rows handle the branch around the distance calculation, the actor base and stride schedule, and the separate distance store and return paths. IDO still emits 151 words for the 153-word slot. The padder inserts a nop and a zero return assignment. This retires 17 modifying rows and 126 check-only rows. The verifier checks the full raw digest, all 16 bindings and the transformation into the retail slot.

## Verification

Run `python3 -B scripts/verify-weighted-target.py` under WSL after building US. The original, compiled and fitted routines passed 214 comparisons over 107 fixtures and two stack phases. The runs reached 149 of 153 retail words. The fitted and retail versions also agreed at 1,060 interrupted memory accesses. The caller at 0x1509E12C passed 27 runs through the return window. A separate alias case confirms the second publication reloads the context after writing the selected index.

The 32-bit native harness passed 107 cases each under O0, O2 and O2 with UBSan. All eight mutations were detected. The two preparation helpers use modeled behavior. Full gameplay and hardware floating-point behavior were not tested.

The independent 73-function object and ELF matched the baseline. Production preserved all 1,475 object hashes, ELF, map, binary and progress. All 5,919 converted functions match without drift. The assembly inventory, cyclic weight builder, parallel array reset, Debugger float and native name checks passed. The 67,108,864-byte US ROM matched SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.
