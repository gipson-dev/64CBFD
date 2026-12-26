# Recursive dependency readiness and marking directly from C

Both list walkers now read through the cursor at the point of use and compare the next halfword directly with 0xFFFF. The compiler uses the existing no-unroll profile. Neither function needs instruction guards.

| Native name | Retail function | Words | Relocations | Frame bytes | Guards removed |
| --- | --- | ---: | ---: | ---: | ---: |
| areResourceDependenciesReady | func_1509CBD4 | 48 | 5 | 40 | 12 |
| visitAndMarkDependencies | func_1509CE64 | 49 | 4 | 56 | 16 |

[Note 1769](1769-recursive-dependency-readiness-match-20261028.md) describes the readiness contract. The function recurses before checking the current child's bit. It returns zero on the first failure and one for an empty list. The original recursion has no cycle limit.

[Note 1785](1785-dependency-visit-mark-match-20261028.md) describes the callback contract. A callback can replace the current entry or bitmap pointer. The state store can also overlap the list. Reloading the entry after each operation preserves the identifier selected for each write.

Run `python3 -B scripts/verify-game-dependency-walks.py` under WSL. The compiled and fitted bodies match the retail and linked slots. The readiness model passed 5,379 cases and 576 connected caller cases through all 52 words of func_1509B4A0. Both historical harness paths now use the same verified unguarded code. External helper effects are modeled. The visitor passed 464 cases covering all 49 words and 64 connected cases through the parent and wrapper. Native 32-bit UBSan checks passed 256 readiness masks and 65,535 callback argument cases per profile at -O0, -O2 and -O3. No live gameplay was tested.

All 17 neighboring functions retained their bytes and relocations. Independent padding reproduced the original object. Focused Make preserved all 1,475 object hashes, ELF, map, binary and progress CSV. Existing duplicate Make recipe warnings remain. All 5,919 linked C functions match without drift. The retention audit passed for 132 assembly slots. The complete 67,108,864-byte US ROM matched SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

90,912 guard rows remain across 1,172 functions, including 1,114 Game, 57 Init and one Debugger function.
