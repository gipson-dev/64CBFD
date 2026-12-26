# Effect record constructor directly from C

[Note 2260](2260-game-effect-record-constructor-guarded-match-20261111.md) recovered `func_151580B0` (`createEffectRecord`). Incrementing the index before each store clears 0xE0 through 0xEC using the incremented cursor and a 0xDC displacement. IDO now schedules the store in the loop branch delay slot. The 74 words, six relocation sites and 56-byte frame match with no guards.

The other 36 compact functions and the literal pool stayed fixed. Restoring just the former words at 0xA4 and 0xAC reproduced the previous complete text hash. [Tools 82542291](https://github.com/gipson-dev/64CBFD-Tools/commit/82542291984fe63529a85a4f6229e2657ca65fc4) pins the new text and function hashes. The checker accepted both profiles and rejected mutations of either word, a neighboring function and the literal pool.

Run `python3 -B scripts/verify-game-effect-record.py` in the configured WSL environment. Raw IDO and fitted code agree before binding and match the ELF and retail after binding. Guest checks reached every word in 896 cases. Two caller windows passed 448 cases each, and 128 cases exercised the connected copy and allocation helpers. SDK32 passed 896 cases and rejected ten controls at each of -O0, -O2 and -O3 with UBSan. The tests model allocator boundaries and exclude overlapping copies. They do not cover the entire second caller or live gameplay.

Focused Make preserved all 1,475 object hashes, ELF, map, binary and progress CSV. Existing duplicate recipe and nearby pointer/integer warnings remain. All 5,919 linked C functions match without drift and 132 assembly slots remain. Independent verification matched the complete 67,108,864-byte US ROM with SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`.

91,493 guard rows remain across 1,216 functions, including 1,155 Game, 59 Init and two Debugger routines.
