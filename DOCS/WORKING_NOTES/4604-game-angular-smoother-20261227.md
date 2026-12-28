# Game angular smoother scheduling

[smoothWrappedAngleVelocity](../../conker/src/game/generated_76A60.c#L31) (func_15049688) now compiles to 85 words with the 0x28-byte retail frame and all three calls in place. This supersedes the 80-word implementation from [Note 2350](2350-game-wrapped-angle-velocity-smoother-match-20261112.md). The guard count falls from 39 to 18 with no inserted words. Of the 85 words, 67 match directly.

Scaling the wrapped difference before damping the velocity and testing an explicit near-target flag recovers the opening schedule. Below ten degrees the second wrapped difference tests whether the step crosses the target. The target reload before that decision preserves the public state at modeled access boundaries. A shorter rewrite failed this check at cut 27. On overshoot the target store must precede the velocity clear because the pointers may alias.

## Verification

[verify-angular-smoother.py](../../scripts/verify-angular-smoother.py) compares fresh IDO output, the fitted object, linked ELF and US image using the existing angular smoother models. It checks the retail angle helpers and caller func_15121C00.

- 1,072 model cases, 56 caller cases, 192 special floating-point cases and 796 interrupted-access checks passed.
- 112 stack-overlap cases completed without differences. Four cases pointed angle or velocity at the saved return address (incoming SP minus 0x14) and exhausted the instruction budget even on retail. These are incomplete.
- Native 32-bit GCC with undefined behavior traps passed 536 cases each at -O0, -O2 and -O3. All profiles rejected reversing the snap stores. Live gameplay and hardware exception behavior were outside the tests.

All 1,475 production object hashes, ELF bytes and 20,292 symbols, map, binary and progress CSV stayed identical. Make still warns about duplicate recipes. All 5,919 linked C functions match without drift, 132 assembly entries remain, and the 67,108,864-byte US ROM matched SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

83,825 guard rows remain across 930 Game, 56 Init and one Debugger function.
