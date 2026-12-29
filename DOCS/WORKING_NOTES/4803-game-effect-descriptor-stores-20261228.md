# Game effect descriptor stores

| Function | Store now emitted directly | Guard rows | Frame | Raw relocations |
| --- | --- | ---: | ---: | ---: |
| [createActorHitEffect](../../conker/src/game/generated_1E73B0.c#L2239) (func_151BEEE0) | +0x74, scaleY | 11 to 10 | 200 bytes | 8 |
| [createNumberPopup](../../conker/src/game/generated_1E73B0.c#L2453) (func_151BF340) | +0x1D8, field04 | 83 to 82 | 376 bytes | 20 |

Initialize scaleY before scaleX and field04 before field38. Each pair writes disjoint fields in a private descriptor with no intervening read or call. The raw object swaps just two adjacent stores per routine and retains all relocation sites. The guards at +0x78 and +0x1DC check the new second stores and apply their previous replacements. The functions still require guards.

## Verification

After a US build, run `python3 -B scripts/verify-paired-attachment-stores.py` in WSL. The expanded check compiles the owner once and checks guard offsets, relocation counts, direct stores and linked bytes against the prepared image for all three routines.

The execution, caller and native harnesses from [Note 2879](2879-game-actor-hit-provider-guarded-match-20261204.md) and [Note 2877](2877-game-number-popup-match-20261204.md) ran with the current source and retail, compiler and fitted instruction streams. The hit effect passed 728 guest cases and 336 caller cases. The popup passed 1,158 guest cases plus 12 physical frame cases, the hit scan and the status-reset tail. Native checks passed 876 and 1,344 cases per profile respectively, across four profiles. Both rejected all eight semantic mutations. Factory behavior is modeled. No visual or hardware test was performed.

The private fit preserved the complete 57-function object and ELF. Production Make retained all 1,475 object hashes, 20,292 ELF symbols, map, binary and progress. The existing pointer/integer warnings at calls to func_151BFB2C remain. All 5,919 converted functions match with zero drift and 132 assembly entries remain. The 67,108,864-byte US ROM matched SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.
