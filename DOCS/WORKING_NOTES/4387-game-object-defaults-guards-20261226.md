# Actor defaults and gravity register allocation

`func_1505F188` (`initializeActorDefaults`) now assigns `D_80099630` directly to the gravity field. IDO loads the value into F4 at +0x5C and stores it at +0x9C in the original order. The 68-word slot and 24-byte stack frame from [Note 2112](2112-game-object-default-initializer-guarded-match-20261105.md) are unchanged.

Two guards were removed. IDO now emits 61 of 68 bound words directly. The seven remaining guards exchange F0 and F2 for the unit and shared default values. Their expected inputs were updated and their replacement instructions stayed fixed. The function remains in the guarded count.

Run `python3 -B scripts/verify-game-object-defaults.py` under WSL. It compares the new compiler output, the seven guarded words, the production object and the retail slot. Each of the four instruction streams passed 778 guest cases with coverage of all 68 words and both original helpers. The test checks the 203-word clear, helper observations and the final object bytes. Ten additional cases exercised aliased constant addresses in raw and fitted code.

All six original call sites were covered through 16 full parent cases and 80 cases across five shorter windows per stream. Native 32-bit tests passed 776 cases at each of -O0, -O2 and -O3. All three profiles rejected the control that assigned unit gravity. These checks do not cover entire gameplay sequences.

The other 88 functions in the padded unit retained their code and relocations. The production object matched the private build and 1,474 other object hashes stayed fixed. The independent and production links reproduced the baseline ELF byte for byte. The map, decompressed image and progress CSV were unchanged. IDO still warns about pointer and integer combinations in two unrelated routines. Existing duplicate Make recipe warnings remain. All 5,919 linked C functions match without drift. The retention audit passed for 132 assembly slots. The complete 67,108,864-byte US ROM matched SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

90,755 guard rows remain across 1,165 functions, including 1,107 Game, 57 Init and one Debugger function.
