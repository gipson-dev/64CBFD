# Actor anchor coordinates match directly from C

`func_15060BE0` (`updateActorAnchor`) now emits all 93 retail words, the 24-byte frame and four relocation sites directly. The zero-distance path uses `x = y = z = 0`. IDO shares one positive zero across the offsets and recovers the following floating-point register sequence. All 27 guards from [Note 2246](2246-game-actor-anchor-updater-guarded-match-20261110.md) were removed. The compiler profile and one-pointer interface are unchanged.

Run `python3 -B scripts/verify-game-actor-anchor.py` under WSL. The verifier compares the fresh IDO output and bindings to the production object, linked ELF and retail slot. It exercises 961 guest cases and 16 rebased cases. Of the main cases, 891 return normally and 70 stop before an invalid float-to-integer conversion. These cases verify the state up to that point only. Guest execution covers 92 words. Word 53 duplicates the zero load at 29 and is skipped by branches at 28 and 51. It matches statically.

The image census found no aligned direct jump, call or literal pointer to the routine. Indirect reachability, gameplay and hardware behavior remain unproven. Native SDK32 tests passed 619 valid cases at each of -O0, -O2 and -O3. Of 15 native mutations, ten gave different output and five trapped under instrumentation. Independent IDO guest tests found normal, valid-domain witnesses for all 17 controls, including the two alias-sensitive changes.

The other 88 functions in the padded unit retained their code and relocations. The production object matched the private build and 1,474 other object hashes stayed fixed. The independent and production links reproduced the baseline ELF byte for byte. The map, decompressed image and progress CSV were unchanged. IDO still warns about pointer and integer combinations in two unrelated routines. Existing duplicate Make recipe warnings remain. All 5,919 linked C functions match without drift. The retention audit passed for 132 assembly slots. The complete 67,108,864-byte US ROM matched SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

90,675 guard rows remain across 1,164 functions, including 1,106 Game, 57 Init and one Debugger function.
