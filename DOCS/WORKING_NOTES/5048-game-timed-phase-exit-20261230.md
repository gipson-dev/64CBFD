# Game timed phase exit

[func_15108658](../../conker/src/game/generated_135780.c#L148) now emits 70 of 105 words and bindings directly, up from 59 in [Note 2704](2704-game-timed-phase-update-match-20261125.md). The cooldown and normal countdown paths share the final success return. IDO schedules the three comparisons against integer zero differently while C still converts zero to float. The cooldown distance subtraction remains unconditional.

This removes 11 modifying rows and updates 12 existing expectations. All 35 remaining offsets were already guarded. A trial with 31 differences moved the frame delta load's high relocation at word 9 and required an adjacent jump. The shared exit preserves that binding and avoids the jump.

## Verification

- Compiled both versions with the production IDO profile. Both other functions in the object retained their instructions and relocations. The 40-byte frame and 420-byte slot remain unchanged.
- Compared the raw callback against the fitted and original objects using the Note 2704 guest harness. All 2,592 finite cases with traps disabled agreed on memory, return value, RNG observations, FP status and ordered arithmetic. The fitted and original streams were identical. The cases reached 101 retail words. This does not establish raw fault-prefix equivalence.
- Adapted the historical native harness privately to the current D_800A2460 declaration boundary and integer-zero comparison. All 2,608 cases passed at each of -O0, -O2 and -O3. Seven negative controls failed as expected.
- The private link and focused production build reproduced the baseline ELF. All 1,475 object hashes, map, binary and progress CSV were unchanged. All 5,919 converted functions matched with zero drift. The 67,108,864-byte US ROM matched SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

Private evidence lives in conker/build/asm-5048-private. This IDO scheduling change requires no host gameplay change.
