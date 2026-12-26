# Random duration selector directly from C

[Note 572](572-game-random-duration-selector-match-20260930.md) recovered func_1507F4C0. Its native alias is selectRandomDuration. Separate unsigned draw, signed base and signed span locals preserve the mode argument. Assigning both base and span in each case recovers the retail 40-byte frame, base at sp+0x20 and span at sp+0x1C. All 35 words and three relocation sites match without the six previous guards.

Mode zero yields 180 through 239. When D_800BE9F0 equals 0x31, nonzero modes return zero without touching the RNG. Otherwise mode one yields 60 through 119 and other modes yield 0 through 29. The unsigned draw preserves high-bit PRNG values.

Run python3 -B scripts/verify-game-random-duration.py under WSL after linking. The verifier compiles the owner with the Make profile, compares the raw target and relocation records to the fitted object, then binds them with the ELF symbols and checks against the ROM. The original nine-word window at 0x1507F164 in func_1507EFD0 passes state[12] and compares the unsigned halfword timer to the signed result. All 765 guest cases passed with a modeled RNG clobbering caller-saved registers. The redundant immediate load and zero-divisor trap are unreachable. Native SDK32 with UBSan passed 92,880 cases per optimization level at -O0, -O2 and -O3. Incorrect range and extra RNG call controls failed at all three levels. Full parent execution and live gameplay were not tested.

Independent owner compilation preserved all 15 neighbors and reproduced the fitted object byte for byte. Focused Make preserved all 1,475 object hashes, ELF, map, binary and progress CSV. Existing duplicate Make recipe warnings remain. All 5,919 linked C functions match without drift and 132 assembly slots remain. The complete 67,108,864-byte US ROM matched SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

91,452 guard rows remain across 1,211 functions, including 1,150 Game, 59 Init and two Debugger routines.
