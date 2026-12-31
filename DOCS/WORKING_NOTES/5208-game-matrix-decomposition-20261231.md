# Matrix decomposition scheduling - 2026-12-31

[decomposeTransformMatrix](../../conker/src/game/generated_6B320.c#L220)
(func_1503E5F8) extracts translation, Euler angles and signed scales.
The reflection loop visits rows 0 through 2 with the same upper bound
as normalization. Both start at the first row and advance by exactly
one row. The IDO-only label before bcopy changes register allocation.

Since [Note 1288](1288-game-matrix-decomposer-guarded-c-conversion-20261011.md),
direct words increased from 78 to 97 of 141. All 44 remaining guards
modify words. The 192-byte frame, 14 relocations, 20 other primary
functions, data and fitted object were preserved.

Run `python3 -B scripts/verify-matrix-decomposition.py` from the repo
root in WSL with the built US image. The check recompiles the owner,
checks each guard and relocation, and compares the fitted slot against
the ELF and original image. It exercises the raw routine in 288 guest
cases plus pointer lifetime controls with four linked vector helpers.
Copy and trig calls use the existing model. Retail coverage was 140 of
141 words with offset 0xCC unvisited. The native harness passed 432
cases at each of -O0, -O2 and -O3.

The production rebuild preserved all 1,475 object hashes, ELF, map,
linked binary and progress CSV. All 5,919 converted routines still
match without drift. The 67,108,864-byte US ROM passed SHA-1
4cbadd3c4e0729dec46af64ad018050eada4f47a.
