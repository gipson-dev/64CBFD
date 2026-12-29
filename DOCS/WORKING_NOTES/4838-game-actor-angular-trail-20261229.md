# Game actor angular trail

[emitActorAngularTrail](../../conker/src/game/generated_1DD500.c#L81) (func_151B01B8) emits 128 words and 18 relocations directly. After classification, the local source pointer holds the selected table entry across the transform call. This removes a union and restores the retail spill at sp+0x20. Initializing the count pair before the heading-dependent angles recovers the instruction order. The frame stays at 160 bytes. All 50 modifying rows are gone.

## Verification

After building US, use tools revision ed31376c and run these checks in WSL.

- `python3 -B scripts/verify-actor-angular-trail.py` compares the unmodified IDO output with the fitted object, ELF and retail slot at 0x1DD668. The 912 guest cases covered every instruction. The live and historical native fixtures each passed 912 cases per profile at O0, O2 and O3 and rejected eight mutations at O2. The helper calls are modeled. Native checks exclude three private padding bytes.
- `python3 -B scripts/verify-actor-trail-effect.py` checks the 31-word caller and two upstream sites with 2,048 guest cases and 1,024 native cases per profile. The callback also has direct uses in func_1507003C and func_15195650. Their objects stayed unchanged.
- `python3 -B scripts/verify-debugger-float.py` passed 6,144 cases per stream. Both partial guard removals failed their negative controls.

The private 16-function object including the paired scatter compile and the independent linked ELF matched the baseline. Production Make preserved the build plan, all 1,475 object hashes, ELF, map, extracted binary and progress. The assembly inventory passed. All 5,919 converted functions match with zero drift. The complete 67,108,864-byte US ROM matched SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a. Gameplay was not tested.
