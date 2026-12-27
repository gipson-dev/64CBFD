# Timed interpolation from C

[updateTimedInterpolation](../../conker/src/game_16DC80.c#L309) (func_15141478) now emits all 59 words and six relocations directly. The callback pointer at US ROM offset 0x22E8A0 was verified. See [Note 1054](1054-game-timed-interpolation-match-20261006.md) for the original guarded implementation.

The state at actor + 0x170 holds three interval endpoints, the current target, the timer, its scale and the smoothing factor. A strictly negative timer causes a float draw, an integer draw to choose the interval, then another float draw. The value at payload + 0x48 approaches the target every tick.

IDO evaluates the right-hand random calls before reading live fields. Writing the target as the base plus the span times the draw yields the retail floating-point operands. The 48-byte frame now uses sp + 0x24 for the saved runtime pointer. All six stack guards and three operand guards are gone. GCC-compatible and MSVC builds sequence the draws explicitly because C leaves operand evaluation order unspecified.

## Verification

Run `python3 -B -m unittest -v tools.tests.test_game_timed_interpolation_match` with tools revision f1332df4. All nine tests passed. The suite compiles the production body, checks for zero guards and compares it with the historical control and retail. It covers all 59 words across 8,640 finite guest cases, 432 saved-pointer redirections and 1,008 special floating-point cases. The native fixture passed 4,320 finite and 504 special cases. It uses mocked callbacks. MSVC and gameplay were not tested.

The full 16-function object, all 1,475 production object hashes, ELF, map, binary and progress CSV matched the prior build. All 132 assembly slots were retained. The 67,108,864-byte US ROM matched with SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a. Existing duplicate Make recipe and sqrtf intrinsic warnings remain.

There are 87,859 guard rows across 1,017 Game, 57 Init and one Debugger function.
