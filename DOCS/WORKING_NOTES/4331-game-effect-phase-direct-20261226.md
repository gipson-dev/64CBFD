# Effect phase and scale callback directly from C

[Note 297](297-game-phase-scale-updater-match-20260927.md) recorded the earlier guarded match of func_151DADA0. Its native alias is updateEffectPhaseScales. Updating the phase byte in place before applying the quarter-turn bias recovers the original argument register and the extra move that a guard previously inserted. Multiplication uses an unsigned timestep so the low byte wraps predictably even for extreme signed inputs.

All 34 instructions and five relocation sites now match directly. Four guard rows were removed. The raw body grew from 132 to 136 bytes. The other 61 functions retained their raw words and relative relocations. An older dry-run plan incorrectly included the last four alignment bytes in the size of func_151DC484. The live Make recipe correctly leaves them as section padding. Independent padding and assembly reproduced the full fitted object including its symbol table.

Run python3 -B scripts/verify-game-effect-phase.py after linking. The verifier checks both raw functions and compares the Game code and data sections with retail. It executes the original 13-word dispatch window in func_1513CFE4, using D_80089D60[20] at 0x80089DB0, the recovered callback and the real cosine helper func_151423D8. Across 7,680 cases the caller retained the record pointer and prior removal flag, the callback returned one and the full record matched the reference bytes.

Native SDK32 tests exercised all 256 phase values and all 256 signed rates with six timesteps, including both signed 32-bit extremes. Each of -O0, -O2 and -O3 passed 393,216 cases and rejected two incorrect implementations. No full parent or gameplay run.

Focused Make preserved all 1,475 object hashes, ELF, map, binary and progress CSV. Existing duplicate Make recipe warnings remain. All 5,919 linked C functions match without drift. The retention audit passed for 132 assembly slots. The complete 67,108,864-byte US ROM matched SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

91,424 guard rows remain across 1,204 functions, including 1,143 Game, 59 Init and two Debugger routines.
