# Game effect curve callback

[updateEffectCurve](../../conker/src/game/generated_1CC440.c#L975) (func_151A175C) emits 59 of 96 words directly. Separate position and velocity variables for each axis let IDO schedule the coordinate loads earlier. Both size fields receive the same narrowed value. The fractional position bytes are unsigned, while each velocity uses two sign-extended curve halfwords. Unsigned arithmetic retains the wrapping 32-bit result.

This removes 38 modifying rows. All 37 remaining differences fall at previously guarded offsets. They cover temporary registers, the age reload schedule and two commutative multiplies. Both relocations to D_800BE9E4 are identical before and after fitting.

## Verification

After a US build, run `python3 -B scripts/verify-effect-curve.py` in WSL. The [verifier](../../scripts/verify-effect-curve.py) checks guard coverage, compiler and fitted bindings, linked and retail bytes, and callback D_8008C9C8[16] at ROM 0x2314C8. All 392 guest cases passed on both retail and raw code with all 96 words visited. A private replay also checked fitted code and 784 dispatch cases across the two original call windows in func_15167E0C and func_15168870.

Native SDK32 UBSan tests passed 392 cases and rejected 13 negative controls at each of -O0, -O2 and -O3. The tests assume aligned, disjoint effect and tick storage. They cover the callback and dispatch windows only. No live rendering test was performed.

Independent fitting reproduced the entire 39-function object and ELF. Production Make preserved all 1,475 object hashes, 20,292 ELF symbols, map, binary and progress. The inventory retained 132 assembly entries. All 5,919 converted functions match with zero drift. The 67,108,864-byte US ROM matched SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.
