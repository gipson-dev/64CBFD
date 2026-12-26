# Callback record initialization

Game `initializeCallbackRecords` (`func_1500FFCC`) emits all 79 words and 18 relocations directly from C. The two trailing alignment words remain intact. This removes all 15 scheduling guards from [Note 2266](2266-game-initialization-callback-match-20261111.md).

The first optional record receives a single zero float at offset 0x28. Only the second record needs a pair of floats. Declaring the two-element array at the second allocation restores the 72-byte frame with the first payload at SP+0x44 and the pair at SP+0x38. The compiler schedules both zero stores before the outgoing stack arguments.

## Verification

- `scripts/verify-callback-records.py` compares the unmodified IDO output with the padded object, resolves its relocations against the linked ELF and checks the result against retail at ROM 0x3D47C.
- Each of the retail, raw and padded streams passed 16 guest cases covering all 79 callback words, eight dispatcher cases through `D_80082D90[12]`, 16 cases with the sound wrapper and copy helper, and 16 cases with both allocator wrappers. The inner allocator and zeroing helper are modeled. The caller test covers the dispatch window in `func_1500E470`.
- Tools commit `cf0cd704` corrects the native fixture to use the installed void signature for `func_1500FE30`. Each of -O0, -O2 and -O3 passed 16 native cases and detected nine negative controls. The local allocator declarations still describe this callback's concrete arguments. The shared allocator prototypes and gameplay remain outside this check.
- All 1,475 production object hashes, the ELF, map, binary and progress rows were unchanged. All 5,919 linked C functions match and the inventory retains 132 assembly slots. Independent reproduction matched the 67,108,864-byte US ROM with SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`.

Direct matches total 4,580 of 5,919 (77.38%). Game has 3,978 of 5,246 (75.83%). The 1,339 remaining guarded functions use 93,509 rows.
