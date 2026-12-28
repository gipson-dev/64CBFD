# Game actor projection direct match

[testReflectedActorProjection](../../conker/src/game/generated_61D10.c#L432) (func_15035714) now emits all 61 instructions directly. [Note 4601](4601-game-actor-projection-frame-20261227.md) left the half-width multiply at +0x64 guarded. Initializing halfWidth from the unsigned descriptor scale and multiplying it in place by the actor's horizontal scale gives IDO the retail operand order. The frame remains 0x40 bytes.

## Verification

- [verify-actor-projection.py](../../scripts/verify-actor-projection.py) checks fresh IDO output, absence of guards, all nine relocations, the fitted object, the caller instruction, linked ELF and US image. The guest model ran 23,040 cases on the identical raw and fitted instructions, checking all eight helper arguments, both returns and all 57 reachable words. Three unsigned conversion corrections and one annulled load are unreachable.
- Native 32-bit GCC with undefined behavior traps passed 5,760 cases each at -O0, -O2 and -O3. Each profile rejected a mutation that skipped reflection in mode 1. The helper was simulated. Live rendering and raw NaN payload behavior were outside the test.
- The other nine functions in the compiler output were unchanged. All 1,475 production object hashes, ELF bytes and 20,292 symbols, map, binary and progress CSV stayed identical. Make still warns about duplicate recipes. All 5,919 linked C functions match without drift, 132 assembly entries remain, and the 67,108,864-byte US ROM matched SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

83,877 guard rows remain across 932 Game, 56 Init and one Debugger function.
