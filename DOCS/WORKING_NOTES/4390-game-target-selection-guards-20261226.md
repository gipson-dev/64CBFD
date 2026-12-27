# Target selection and visibility argument scheduling

`func_1505DADC` (`selectVisibleActorTarget`) now reads the actor X and target Z coordinates into locals after the pitch check. The visibility ray starts 80 units above the actor and uses the unraised Y coordinate for the difference. The 240-byte frame, calling convention and compiler profile from [Note 3900](3900-game-target-selection-20261223.md) are unchanged.

The visibility query now needs 14 scheduling guards instead of 22. The remaining 17 saved-register guards are unchanged. The function still counts as guarded. Run `python3 -B scripts/verify-game-target-selection.py` under WSL to check the register mapping, permutation of whole instructions, all nine relocations and the complete 179-word slot against the linked ELF and retail image.

Separate private tests ran 900 cases per implementation through three original call sites. Retail, raw IDO and padded code agreed with the model on 376 selections and 524 misses. Checks covered the slot, heading, actor memory and query order. Native 32-bit tests matched retail at -O0, -O2 and -O3. All profiles rejected changes to the pitch cutoff, obstruction equality and stunned preference. The tests controlled angle and collision responses. Live gameplay remains untested.

The other 88 functions in the padded unit retained their code and relocations. The production object matched the private build and 1,474 other object hashes stayed fixed. The independent and production links reproduced the baseline ELF byte for byte. The map, decompressed image and progress CSV were unchanged. IDO still warns about pointer and integer combinations in two unrelated routines. Existing duplicate Make recipe warnings remain. All 5,919 linked C functions match without drift. The retention audit passed for 132 assembly slots. The complete 67,108,864-byte US ROM matched SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

90,702 guard rows remain across 1,165 functions, including 1,107 Game, 57 Init and one Debugger function.
