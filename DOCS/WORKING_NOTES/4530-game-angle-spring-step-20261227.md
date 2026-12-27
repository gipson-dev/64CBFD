# Game angle spring step

[stepActorAngleSpring](../../conker/src/game/generated_142560.c#L961) (`func_151172D8`) now emits all 114 words and eight relocations directly. This removes the 36 guards from [Note 2799](2799-game-angle-spring-step-guarded-match-20261201.md).

The low ten bits of the control word encode the signed target. The upper bits select a sound group. IDO combines the two source reads into the original single load. Separating the selector from the sound ID recovers the register allocation. Declaring velocity, difference, target and magnitude before damping and acceleration restores the four private float offsets in the 56-byte frame.

## Verification

Run `python3 -B scripts/verify-angle-spring-step.py` after building. The script rejects guards for this function and compares the raw object, installed object, linked ELF and 456 retail bytes at ROM offset 0x144788. It uses the current source and sound table layout with the historical test models.

- The private and production checks each passed 3,008 guest cases and 96 cases through three axis wrappers. They executed all 112 reachable words. The two unreachable words at 0x1511744C and 0x1511746C were checked structurally.
- The linked angle and sound helpers match the original 24 and 120 words. Nested audio services use bounded providers. Five deliberate guest mutations were detected.
- Native 32-bit runs passed 2,864 cases each at -O0, -O2 and -O3. Ten negative controls failed through output comparisons. Changing the selector shift to 11 keeps the mutation in bounds. The earlier shift of 9 could trap and was discarded.
- Scope is finite normal or zero inputs and ordinary disjoint objects. No fault-prefix, FCSR, gameplay or hardware checks are claimed.

Focused Make preserved the complete 84-function object, all 1,475 object hashes, ELF, map, binary and progress CSV. Existing duplicate recipe warnings remain. All 5,919 linked C functions match without drift. The assembly audit retained 132 entries. The reconstructed 67,108,864-byte US ROM matched SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

86,491 guard rows remain across 990 Game, 57 Init and one Debugger function.
