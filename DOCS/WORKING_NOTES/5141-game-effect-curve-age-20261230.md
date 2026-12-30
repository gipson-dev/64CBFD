# Effect curve age reload

[updateEffectCurve](../../conker/src/game/generated_1CC440.c#L975)
(`func_151A175C`) updates positions with eight fractional bits. The
fraction bytes are stored in X, Z, Y order in memory. The computation
visits X, Y, Z and must retain signed velocity components.

IDO folds the jump immediately before the Z fraction store. This moves
the age reload from word 58 to word 75, after the position stores. The
other 17 instructions in this interval retain their relative order.
The packed Z velocity now occupies v1 in place of a3 at its definition
and multiply. All other raw words and relocations stayed unchanged.
Words 58 and 75 no longer need guards. The remaining 35 sites are
register and operand differences. The fitted object is unchanged.

Run `python3 -B scripts/verify-effect-ramps.py` after the US build.
The [verifier](../../scripts/verify-effect-ramps.py) covers the three
effect callbacks. For the curve it checks all 96 words, 392 guest cases
and 784 dispatch cases through slot 16 of D_8008C9C8 in the two caller
windows. These checks do not cover the entire calling functions.
The 32-bit native runs at -O0, -O2 and -O3 used 392 disjoint-record
cases and 13 negative controls per profile with undefined behavior checks.

The other 35 functions in the compilation unit retained their raw payloads
and references. All 1,475 object hashes, ELF, map, binary and progress
matched the baseline. All 5,919 converted functions matched with zero
address drift. The 67,108,864-byte US ROM retained SHA-1
`4cbadd3c4e0729dec46af64ad018050eada4f47a`.
