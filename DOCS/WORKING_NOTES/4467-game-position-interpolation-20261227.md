# Actor position interpolation matches with the standard compiler settings

[advanceActorPositionInterpolation](../../conker/src/game/generated_EB340.c#L154) (func_150BE2E8) now emits all 84 words and four relocations directly. The 24-byte frame is unchanged. The compound progress update and the unsuffixed 1.0 assignment in the final clamp recover IDO's operand order and constant reuse. The comparison stays single precision. Coordinates use the full progress value before the upper clamp is applied to the stored Q14 progress.

Removed ten guards and the extra -Wo,-no_const_in_reg compile and function override from [Note 2308](2308-game-position-interpolation-guarded-match-20261112.md). The eight-function owner now uses the standard generated-slice recipe. A comparison of full forced Make plans found only EB340 commands changed.

## Verification

Run `python3 -B scripts/verify-position-interpolation.py` from the repository root with a US build. The installed check replaces the historical experiment for this checkpoint. That experiment expects the previous ten guards and special compiler invocation.

Fresh IDO output and relocations matched the fitted slot. Bound code matched the ELF and US image. The verifier checked entry 56 of D_80088C90 and executed the callback directly and through both four-instruction indirect call windows at 0x15113EE0 and 0x15113FB8. Each entry passed 401 finite cases against independently rounded single-precision calculations. All 84 callback instructions executed. The SDK32 native test passed 401 cases per profile with UBSan at -O0, -O2 and -O3. Both an early clamp and an incorrect scale failed in each profile. These tests do not cover the entire parent, nonfinite conversions or live gameplay.

The private eight-function object and all 1,475 production object hashes matched the prior build. ELF, map, extracted binary and progress CSV stayed identical. The entire 67,108,864-byte US ROM matched by comparison and SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a. Existing Make recipe warnings remain.

The 88,352 guard rows cover 1,036 Game, 57 Init and one Debugger function. All 5,919 linked C functions match with zero drift. The retention audit still accounts for 132 assembly slots.
