# Game timed flight

[emitTimedFlightBetweenEndpoints](../../conker/src/game/generated_10B7D0.c#L215) (func_150DE7C0) now emits the original 256-byte frame, all stack offsets and all 24 relocation bindings. This removes 72 of the 79 guards from [Note 3276](3276-game-flight-callback-match-20261218.md).

The callback uses the emitter pointer to sample the endpoints, then reuses the same local slot for the child pointer. It restores the emitter pointer after the optional copy and before resetting the timer. The two union members are never read across a change of active member. Reusing the scale variable for the fixed dimensions recovers the speed calculation's register assignments. The remaining seven differences exchange f2 and f12 for dimensions and unit scale at words 123, 125, 128, 129 and 164 through 166.

## Verification

Run `python3 -B scripts/verify-timed-flight.py` after building. It compiles the current owner, checks the seven register fields independently and compares the entire padded object with production.

- Private and installed checks passed 128 guest cases covering all 195 instructions. The raw, linked and retail streams agree on timer, request and copied payload. This includes the ten successful allocations with coincident endpoints where the normalization helper leaves velocity and length untouched. The guest checks use seeded stack contents. Native execution alone cannot establish that inherited-byte behavior.
- Native 32-bit checks passed at -O0, -O2 and -O3. Six deliberate mutations failed at -O2. No live gameplay was tested.
- The nine-function object and all 1,475 production object hashes were unchanged, as were the ELF, map, binary and progress CSV. Duplicate Make recipe warnings remain.
- All 5,919 linked C functions match without drift. The audit retained 132 assembly slots. The 67,108,864-byte US ROM matched SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

87,604 guard rows remain across 1,015 Game, 57 Init and one Debugger function.
