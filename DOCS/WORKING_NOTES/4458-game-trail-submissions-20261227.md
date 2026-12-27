# Two angular trail submissions now match directly

| Function | Direct words | Relocations | Guards removed |
| --- | ---: | ---: | ---: |
| [submitPointTrailByType](../../conker/src/game_161520.c#L1557) (func_151382E0) | 81 | 13 | 4 |
| [submitLocalizedTrailPreset](../../conker/src/game_2062D0.c#L1228) (func_151DBAA8) | 75 | 9 | 68 |

Both routines use a 112-byte frame with the angular settings at sp+36 and the localized settings at sp+44. The three bytes following the selector remain unwritten. The former checks the category table directly and skips category 2. The latter copies the full position before setting the count and angles. Its two sequence call sites now use struct17 for the source position.

## Interface

[Note 2369](2369-game-point-descriptor-frame-abi-screen-20261113.md) found a match with an incompatible byte declaration. The [shared interface](../../conker/include/game/angular_trail.h) now takes the channel as an unsigned 32-bit word, with the low byte consumed by emitAngularTrails (func_15153F18). This recovers the incoming group mask without an extra local. The point input uses vertex to agree with both actor dispatchers. All native callers share the declaration. The existing IDO-specific surface pointer and byte declarations in generated_DDB60 and generated_EB340 remain separate. The production rebuild preserved both objects, but this does not establish portable cross-unit type compatibility for those two IDO branches.

## Verification

[verify-trail-submissions.py](../../scripts/verify-trail-submissions.py) checks fresh unpadded IDO output against the fitted words and relocations, four linked calls, both functions and the helper against the US image. The 256 MIPS cases check stack offsets, channel truncation, suppressed submissions and packet bytes including the unwritten gap. At -O0, -O2 and -O3 the SDK32 harness passed 1,024 paired cases per profile and caught mutations to the category gate and count. The helper is modeled. No gameplay or hardware run was performed.

All 13 privately rebuilt owners matched their previous objects. Production executed 34 compiler commands. All 1,475 object hashes, the ELF, map, extracted image and progress CSV stayed identical. Existing Make recipe and IDO pointer warnings remain. The independent 67,108,864-byte ROM comparison and SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a passed.

All 5,919 linked C functions match with zero drift. The 88,739 remaining guards cover 1,044 Game, 57 Init and one Debugger function. The inventory retains 84 Game, 47 Init and one Debugger assembly slot.
