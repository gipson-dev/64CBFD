# Game record damping direct match

[integrateDampedRecordMotion](../../conker/src/game_169510.c#L1157) (func_1513F728) now emits all 193 instructions and six bindings directly from IDO. This removes the 57 guards from [Note 2165](2165-game-record-damping-update-match-20261107.md).

The unsigned counter is local to the damping loop and velocity snapshot. The three acceleration components are local to the midpoint calculation. The original 48-byte frame, damping before vertical acceleration, angular updates and return value are unchanged.

## Verification

- Run `python3 -B scripts/verify-record-damping.py` after building. The live verifier checks the raw object against the fitted slot and compares the linked function with the US image. It reuses the behavioral tests with current inputs.
- All 193 instructions ran across 523 guest cases. The original 195-word updater passed 288 cases through callback slot 25. The test also compared machine state at 577 memory access boundaries.
- Native SDK32 passed 171 cases each at -O0, -O2 and -O3. Nine changed bodies failed as expected. The guest cases cover aliasing and additional floating-point edge cases. No hardware floating-point or gameplay claims are made.
- The fitted object matched the previous build byte for byte. All 1,475 production object hashes, ELF bytes and 20,292 symbols, map, binary and progress CSV stayed identical. Existing pointer and duplicate recipe warnings remain. All 5,919 linked C functions match without drift, 132 assembly entries remain, and the 67,108,864-byte US ROM matched SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

84,515 guard rows remain across 941 Game, 56 Init and one Debugger function.
