# Game actor projection frame

[testReflectedActorProjection](../../conker/src/game/generated_61D10.c#L432) (func_15035714) now emits 60 of 61 words directly. Grouping the view and bounds in one local structure and naming the offset from the reflection plane restores the 0x40-byte frame, view spill, and floating-point register lifetimes. This removes 16 of the 17 guards from [Note 2031](2031-game-reflected-projection-probe-guarded-match-20261103.md). Only the half-width multiply at +0x64 needs its operands exchanged.

The sole direct call at 0x15035B0C in func_15035808 passes the mode, actor, primary projection and reflection height. Modes 0 and 1 reflect the center. Other modes use the original center. The probe returns one when func_150A6360 returns zero.

## Verification

- [verify-actor-projection.py](../../scripts/verify-actor-projection.py) checks fresh IDO output, the last guard, all nine relocations, the fitted object, the caller instruction, linked ELF and US image. The guest model ran 23,040 cases each for raw and fitted code, checking all eight helper arguments, both returns and all 57 reachable words. Three unsigned conversion corrections and one annulled load are unreachable.
- Native 32-bit GCC with undefined behavior traps passed 5,760 cases each at -O0, -O2 and -O3. Each profile rejected a mutation that skipped reflection in mode 1. The helper was simulated. Live rendering and raw NaN payload behavior were outside the test.
- The other nine functions in the compiler output were unchanged. All 1,475 production object hashes, ELF bytes and 20,292 symbols, map, binary and progress CSV stayed identical. Make still warns about duplicate recipes. All 5,919 linked C functions match without drift, 132 assembly entries remain, and the 67,108,864-byte US ROM matched SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

83,878 guard rows remain across 933 Game, 56 Init and one Debugger function.
