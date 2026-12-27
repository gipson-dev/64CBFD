# Randomized velocity effect

[createRandomizedVelocityEffect](../../conker/src/game/generated_1D92F0.c#L1184) (func_151AE984) now emits 69 of 76 words directly. [Note 2292](2292-game-randomized-effect-constructor-match-20261112.md) recorded 17 guards. Seven remain at +0x04 through +0x1C to schedule the high and low parts of the scale load around argument transfers and saves.

A shared scale precedes the velocity array. Declaring the four samples in reverse order places the vector at sp + 0x58 and the first three draws at +0x48, +0x4C and +0x50 in the 104-byte frame. The random calls still execute in float, integer, integer, float order. The constructor forwards the effect pointer returned by func_151D9014.

## Verification

- Run `python3 -B scripts/verify-150c01dc-impact.py` for the raw schedule, 11 relocation bindings and complete retail slot. The remaining guards only reorder the opening sequence.
- With tools revision f3a85c02 run `python3 -B -m unittest tools.tests.test_game_randomized_effect_constructor_current`. The new test compiles current source in a temporary directory. The historical qualification is separate. Raw and fitted MIPS each passed 216 cases and 96 caller-window cases with modeled helpers. The retail trace reached all 76 words. Native SDK32 builds passed 216 cases and rejected 12 mutations at each of -O0, -O2 and -O3 with undefined-behavior checks.
- `python3 -B scripts/verify-random-effect-router.py` passed 240 synthetic and 224 retail-threshold guest cases plus three native profiles and two negative controls. These tests do not exercise live gameplay.
- The complete 33-function object and all 1,475 production object hashes were unchanged, as were the ELF, map, binary and progress CSV. The assembly audit retained 132 slots. The 67,108,864-byte US ROM matched with SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a. Existing Make recipe and unrelated pointer conversion warnings remain.

There are 87,845 guard rows across 1,017 Game, 57 Init and one Debugger function.
