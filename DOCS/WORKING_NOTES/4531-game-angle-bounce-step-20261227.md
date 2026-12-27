# Game angle bounce step

[stepActorAngleBounce](../../conker/src/game/generated_142560.c#L1026) (`func_15117518`) now emits all 150 words and nine relocations directly with a 64-byte frame. The previous C emitted 145 words. All 73 guard rows from [Note 2800](2800-game-angle-bounce-step-guarded-match-20261201.md) are gone, including the five inserted words.

The routine compares the signed angular error before and after each step. On crossing the target it snaps the angle to the target, reflects and damps velocity, then clears the error for the settling test. The selector and sound ID have separate lifetimes. Acceleration uses the timestep captured before the optional audio call, while the angle update reads the live timestep.

The declaration order restores the private stack locations. Clearing the error with integer zero after the reflection makes IDO load a separate floating-point zero in the original order. The earlier trial using 0.0f shared the zero register and emitted just 149 words.

## Verification

Run `python3 -B scripts/verify-angle-bounce-step.py` after building. The verifier rejects guards, compares direct and installed objects, and checks the linked ELF against all 600 retail bytes at ROM offset 0x1449C8.

- The private and production checks each passed 3,190 guest cases and 64 cases through the two axis callers. Execution covered all 146 reachable words. The four unreachable words match structurally.
- The original 24-word angle and 120-word sound helpers ran with modeled nested audio services. Four guest mutations failed as expected.
- Native 32-bit runs passed 3,046 cases at each of -O0, -O2 and -O3. Ten deliberate source changes produced observable failures.
- These tests cover finite normal or zero inputs and disjoint public objects. They do not qualify floating-point exceptions, fault prefixes, gameplay or hardware behavior.

Focused Make preserved the complete 84-function object, all 1,475 object hashes, ELF, map, binary and progress CSV. Existing duplicate recipe warnings remain. All 5,919 linked C functions match without drift. The assembly audit retained 132 entries. The reconstructed 67,108,864-byte US ROM matched SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

86,418 guard rows remain across 989 Game, 57 Init and one Debugger function.
