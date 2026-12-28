# Game EEPROM reader - 2026-12-28

[readEepromSavePage](../../conker/src/game_33990.c#L65) (func_15006590) emits 401 of 407 words directly. A do-while loop accumulates the checksum over bytes 2 through 127. Widening the slot index before the three-slot bounds check and storing the generation before the page number reproduces the retail schedule.

Seven of 13 guard rows were deleted. The expected word at +0xEC now masks the checksum before the loop comparison. Four remaining guards assign the checksum to v0 instead of a0. Two swap the independent D_800D2E60 cursor and limit address instructions at +0x240 and +0x244.

## Verification

Run [verify-eeprom-reader.py](../../scripts/verify-eeprom-reader.py) with Unicorn and the 32-bit SDK test environment after building the US image.

- The 176-byte frame, all 60 relocations and the 17 neighboring functions were checked. The owner was compiled with both production profiles, including the separate no-unroll function.
- The original three-instruction caller window at 0x1501C678 supplied page numbers 0 through 3. The raw, fitted and retail streams passed 40 synthetic cases each covering slot indices 0, 1, 2, 3 and 255, checksum overflow and corrupt pages. The existing packed-field regression also passed.
- The 32-bit SDK fixture passed 40 cases per profile at -O0, -O2 and -O3 with undefined-behavior traps and strict aliasing disabled. It detected checksum, slot-bound and page-number mutations. The native fixture stores the checksum in host byte order. EEPROM and cache operations are modeled. No real saves or hardware were accessed.
- The fitted owner and all 1,475 production objects, ELF with 20,292 symbols, map, binary and progress CSV remained identical. Duplicate Make recipe warnings remain.
- All 5,919 linked C functions matched with zero drift. The assembly audit retained 132 entries. Independent reproduction matched all 67,108,864 bytes of the US ROM with SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

The ledger now contains 82,624 rows across 964 functions (908 Game, 55 Init and one Debugger). The compiler-only function count stays unchanged.
