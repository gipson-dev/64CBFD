# Game angular smoother direct match

[smoothWrappedAngleVelocity](../../conker/src/game/generated_76A60.c#L31) (func_15049688) matches all 85 words directly from C. This removes the 18 remaining guards from [Note 4604](4604-game-angular-smoother-20261227.md). The 0x28-byte frame and all three call relocations are unchanged.

The short-circuit condition skips the second angle calculation unless the absolute difference is strictly below ten degrees. If the direction changes, the routine stores the target before clearing velocity because both pointers can refer to the same float. IDO now emits the target reload without the explicit volatile read or either goto. The unsuffixed 0.0 reset matters for this build. With 0.0f the same source emitted only 84 instructions.

## Verification

[verify-angular-smoother.py](../../scripts/verify-angular-smoother.py) compares fresh IDO output, the fitted object, linked ELF and US image using the existing angular smoother models. It checks the retail angle helpers and caller func_15121C00.

- 1,072 model cases, 56 caller cases, 192 special floating-point cases and 796 interrupted-access checks passed.
- 112 stack-overlap cases completed without differences. Four cases pointed angle or velocity at the saved return address (incoming SP minus 0x14) and exhausted the instruction budget even on retail. These are incomplete.
- Native 32-bit GCC with undefined behavior traps passed 536 cases each at -O0, -O2 and -O3. All profiles rejected both reversing the snap stores and including exactly ten degrees in the overshoot check. Live gameplay and hardware exception behavior were outside the tests.

All 1,475 production object hashes, ELF bytes and 20,292 symbols, map, binary and progress CSV stayed identical. Make still warns about duplicate recipes. All 5,919 linked C functions match without drift, 132 assembly entries remain, and the 67,108,864-byte US ROM matched SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

83,807 guard rows remain across 929 Game, 56 Init and one Debugger function.
