# Actor contact scan matches directly from C

[Note 3901](3901-game-actor-contact-scan-20261223.md) documents the four callers and contact rules for func_1505D6F0, now named scanActorContacts. Moving the combined-radius calculation next to the other actor's radius read lets IDO allocate the vertical separation and radius in the retail registers. The overlap test, chase timer and special secondary volume are unchanged.

Eight register guards and two address guards were removed. IDO references D_800CC2D0 + 0x31C for the state pointer. The retail assembly names that field D_800CC5EC. The raw and padded function have identical code and relocations. All 251 words match retail after linking. The 136-byte frame and 17 relocation sites remain intact.

Run python3 -B scripts/verify-game-actor-contact-scan.py under WSL to recompile with the Make profile, check for guards and compare the linked code with retail across six actor-table layouts. These include the two aligned bases immediately below and at the signed low-half carry for the state pointer.

The private Note 3901 harness replayed 800 cases across all four caller windows for retail, raw and fitted MIPS, including 1,841 helper calls and 154 chase timer updates. The saved results matched the original fixture. Native 32-bit tests passed at -O0, -O2 and -O3 and detected changes to the restricted scan, chase timer and secondary selector. These tests use a 90-degree orientation and unit scale. Live gameplay was not tested.

The other 88 functions in the padded unit retained their code and relocations. The production object matched the private build and 1,474 other object hashes stayed fixed. The independent and production links reproduced the baseline ELF byte for byte. The map, decompressed image and progress CSV were unchanged. IDO still warns about pointer and integer combinations at lines 199 and 2368, outside the changed routine. Existing duplicate Make recipe warnings remain. All 5,919 linked C functions match without drift. The retention audit passed for 132 assembly slots. The complete 67,108,864-byte US ROM matched SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

90,792 guard rows remain across 1,169 functions, including 1,111 Game, 57 Init and one Debugger function.
