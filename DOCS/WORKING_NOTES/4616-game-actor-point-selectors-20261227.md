# Game actor point selectors direct match - 2026-12-27

Both height selectors in [generated_EBE60.c](../../conker/src/game/generated_EBE60.c) now compile directly with IDO. Moving the default point assignment into the switch and sharing it with case 7 recovers the retail branch delay slots. Neither the volatile pointer nor the register hint is needed. Each 56-byte frame, 62-word body and three call relocations match. This removes all 34 guards from [Note 2015](2015-game-actor-point-selector-pair-guarded-match-20261102.md), including two inserted words.

| Function | Caller | Mode 4 | Mode 5 | Mode 6 | Mode 7 and default |
| --- | --- | --- | --- | --- | --- |
| queryActorPointHeight (func_150BE9B0) | func_150BEACC | 0x17 | 0x14 | 0x0C | 0x10 |
| queryAlternateActorPointHeight (func_150BEC30) | func_150BED4C | 0x19 | 0x16 | 0x0C | 0x10 |

The four-argument O32 interface stays unchanged. Both routines resolve the position even if the optional result pointer is null. A null result returns success immediately. Otherwise the vertical query starts ten units above the resolved point and uses a lower bound fifty units below it.

## Verification

Run [verify-actor-point-selectors.py](../../scripts/verify-actor-point-selectors.py) with Python 3 under WSL. The verifier reuses the original paired test corpus with the current C bodies, fresh IDO object and production object.

- The sole direct calls at ROM 0xEBFAC and 0xEC22C and their surrounding instructions match the ELF. The two full slots match the US image. All five other functions in the raw object and the entire fitted object stayed unchanged.
- 9,152 MIPS cases passed including all mode bytes, optional queries, aliasing layouts and helper mutations. Two alternate link layouts added 96 cases. The duplicate load at +0x90 in each body is unreachable and was verified by byte comparison.
- The 32-bit native harness passed 2,048 cases per profile at -O0, -O2 and -O3 and detected six mutations per profile. Helpers were modeled. No live gameplay test ran.
- Focused Make preserved all 1,475 production object hashes, ELF bytes, 20,292 symbols, map, binary and progress. Existing duplicate Make recipe warnings remain. All 5,919 linked C functions match without drift. The assembly audit retained 132 entries. The 67,108,864-byte US ROM matched SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

## Progress

Compiler-only matches now total 4,937 of 5,919 (83.41%), including 4,320 of 5,246 Game functions (82.35%). The remaining 83,522 guards cover 926 Game, 55 Init and one Debugger function.
