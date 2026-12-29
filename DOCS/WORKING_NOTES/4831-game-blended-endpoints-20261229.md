# Game blended endpoints

[advanceBlendedEndpoints](../../conker/src/game/generated_1BA1D0.c#L1246) (func_1518EF54) captures the updated position in Y, Z, X order after moving both points. This recovers the retail floating-point registers and leaves the two timestep reads in place. The three blends still run in X, Y, Z order. The callback retains its zero-byte frame and two timestep relocations.

IDO now emits 60 of 65 words directly, up from 14. Guards exchange the two independent X loads at words 39 and 40 and restore the operand order of the final additions at words 51, 57 and 61. The arithmetic grouping stays unchanged.

## Verification

After building US, run `python3 -B scripts/verify-blended-endpoints.py --replay` in WSL. The [verifier](../../scripts/verify-blended-endpoints.py) compares the raw and fitted routine, the linked bytes, the registered pointer at D_80089CB8[7] and the 16-word callback dispatch window against retail. The [original models](2087-game-blended-dual-point-motion-guarded-match-20261105.md) check 25 loads, 12 stores and 22 floating-point operations across 89 layouts.

- Each guest stream passed 7,568 cases covering all 65 words plus 1,584 cases spanning all 88 aligned timestep overlaps. The raw NaN comparisons use classification. No payload discrepancies were observed.
- All 288 dispatch cases and 185 fitted-versus-retail fault prefixes passed. The raw X loads have different fault ordering.
- Each 32-bit native build at -O0, -O2 and -O3 passed 4,096 direct and 4,096 typed callback cases under UBSan. The 16 negative bodies come from the original suite. Hardware floating-point flags and gameplay were outside this replay.

The full 61-function object and independently linked ELF matched the baseline. Production Make retained all 1,475 object hashes, the ELF, map, extracted binary and progress. All 5,919 converted functions match with zero address drift. The complete 67,108,864-byte US ROM matched SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.
