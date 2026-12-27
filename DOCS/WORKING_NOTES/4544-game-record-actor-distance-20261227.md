# Game record actor distance

[measureRecordActorDistance](../../conker/src/game/generated_1A5440.c#L417) (func_15178C9C) now emits all 66 words directly at -O2 -g3, with the original 0x18 frame and three relocations. Squaring the three truncated deltas in place recovers the actor pointer and product registers. This removes all 16 guards from [Note 2051](2051-game-record-actor-distance-guarded-match-20261103.md).

Unsigned squares and addition implement 32-bit wraparound. The result is interpreted as signed before conversion to float and square root. The query still returns 1 when the record lookup fails. The regression covers finite deltas in signed conversion range and nonnegative wrapped sums. It does not establish native behavior for negative square roots or out-of-range float conversions.

## Verification

- The [regression](../../scripts/verify-record-actor-distance.py) compares raw IDO output and relocations to the installed object, linked ELF and retail image. The aligned image scan found one JAL at ROM 0xCB3A4 and no entry pointer. The caller passes a masked byte ID and a resolved actor index. The old experiment expected an earlier source spelling of the packet access.
- The MIPS oracle covered all 66 instructions across 248 cases with a modeled lookup and two stack alignments. Cases include fractional deltas, absent records and wraparound.
- Native 32-bit tests with undefined behavior checks used the production list lookup and queried all 256 record IDs, including empty and missing lists. Each of -O0, -O2 and -O3 passed 2,304 queries. The -O3 harness rejected a missing Z square and a wrong fallback. Gameplay and hardware were not tested.

Focused Make preserved the complete 11-function object, all 1,475 object hashes, ELF, map, binary and progress CSV. Existing duplicate Make recipe warnings and a pointer conversion warning in the adjacent function at line 458 remain. All 5,919 linked C functions match with zero drift. The audit retained 132 assembly entries. The reconstructed 67,108,864-byte US ROM matched SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

86,095 guard rows remain across 977 Game, 57 Init and one Debugger function. Direct matches total 4,269 Game, 435 Init and 180 Debugger.
