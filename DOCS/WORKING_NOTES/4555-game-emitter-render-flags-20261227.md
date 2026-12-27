# Game emitter render flags

Expressing the fixed 0x4000 and 0x8000 bits separately restores the retail IDO schedule in five emitters. Four also separate 0x200. The attached-owner effect now sequences its 0x40 and 0x80 draws explicitly on host compilers, matching the order observed in the US code. The two point emitters retain their existing sequenced host paths.

| Routine | IDO words | Frame | Relocations | Guards removed |
| --- | ---: | ---: | ---: | ---: |
| [emitRandomSpriteParticle](../../conker/src/game/generated_12FDD0.c#L316) (func_15103254) | 118 | 160 | 6 | 19 |
| [emitAttachedOwnerEffect](../../conker/src/game/generated_11C2B0.c#L1074) (func_150F0BEC) | 151 | 176 | 17 | 24 |
| [emitSampledParticleAndBurst](../../conker/src/game/generated_1368C0.c#L221) (func_15109848) | 246 | 272 | 21 | 94 |
| [emitPointImpactEffects](../../conker/src/game/generated_1EF500.c#L655) (func_151C329C) | 271 | 320 | 17 | 42 |
| [emitShortPointBurstEffects](../../conker/src/game/generated_1EF500.c#L778) (func_151C36D8) | 269 | 320 | 17 | 42 |

The sprite emitter has one additional alignment word. The sampled burst is a callback registered at ROM offset 0x22D724. The other four routines have direct calls checked against the linked image.

## Verification

- The [emitter regression](../../scripts/verify-emitter-render-flags.py) compares raw IDO instructions and relocations with the fitted objects, independently binds the code, then compares all 1,055 instructions with the ELF and US ROM.
- Each emitter passed 24 MIPS cases covering four flag combinations, three random seeds and both factory outcomes. Each 112-byte packet remained identical outside the flags field across the four combinations for a given seed and outcome. The attached-owner test also checks the 20-byte copy on success.
- All five routines passed eight SDK32 cases each at -O0, -O2 and -O3 with UBSan. Swapping the two bit assignments failed at -O3 for each routine. The [point regression](../../scripts/verify-point-particle-flags.py) also checks the spill and reload locations. External services are modeled. Hardware and gameplay were not tested.
- The production build compiled four owners and the ring motion companion. All 1,475 object hashes and the ELF, map, binary and progress CSV stayed identical. All 5,919 linked C functions match with zero drift. The audit retained 132 assembly entries. The complete 67,108,864-byte US ROM matched SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a. Existing duplicate Make recipe warnings remain.

85,576 guard rows remain across 960 Game, 56 Init and one Debugger function. Compiler-only matches total 4,286 Game, 436 Init and 180 Debugger.
