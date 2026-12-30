# Game surface and timed effect schedules

| Function | Direct words | Guard rows | Bindings |
| --- | ---: | ---: | ---: |
| [Create surface effect](../../conker/src/game/generated_129EE0.c#L203) | 312 to 321 of 336 | 24 to 15 | 27 |
| [Update timed effect](../../conker/src/game/generated_111670.c#L68) | 32 to 39 of 82 | 50 to 43 | 4 |

IDO folds the jump before the ground check in the creator and the jump before marking the timed effect expired. All relocation positions match directly. The remaining guards still adjust the instruction schedules.

## Verification

- The [surface creator](3761-game-surface-effect-creator-20261222.md) replay ran 512 combinations per stream with controlled query, audio and allocation helpers. Retail, raw and fitted MIPS agreed on call order, the effect buffer and the 456-byte frame. Cases included a disabled actor, missed ground and failed allocation. Native C passed 512 cases per profile and detected a wrong decal height and an inverted ground check.
- The [timed effect](2295-game-timed-effect-callback-match-20261112.md) replay covered all 82 words across 600 guest cases and ran 1,200 cases through the two dispatcher windows. Native C passed 600 cases and ten negative controls per profile. Both native tests ran at -O0, -O2 and -O3.
- All twelve other functions in the two primary raw objects were unchanged. Both fitted objects and the private ELF matched the baseline. Production Make preserved 1,475 object hashes, ELF, map, binary and progress CSV. All 5,919 converted functions match without drift. The 67,108,864-byte US ROM passed SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`.

All 16 removed guards modified instructions. Guard-free coverage remains 5,086 of 5,919. No assembly or host code changed. The checks cover the modeled inputs and helper behavior. Gameplay was not exercised.
