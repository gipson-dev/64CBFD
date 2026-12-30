# Game staged coordinate resets

[updateStagedCoordinates](../../conker/src/game/generated_142560.c#L3923) clears the second counter before the first on the initialization branch outside mode 3. Both assignments set independent locals to zero. IDO now emits retail words 42 and 43 directly. The function still uses 77 guards across 166 words and retains its 40-byte frame. A separate variant with 76 guards failed symbolic comparison and was rejected.

## Verification

- The raw object comparison found only those two changed words. Symbols and relocations stayed identical. The fitted object and 1,474 other production objects remained byte-identical.
- [The function verifier](../../scripts/verify-staged-coordinate-transition.py) checks callback slot 64 and 32 symbolic paths. Guest tests ran 1,408 cases and caller tests covered 192 scenarios through func_15113E54. Native tests exercised 1,180 distinct inputs across O0, O2, O3 and LTO.
- Sixteen rebased links passed. The private and production ELF files matched. All 5,919 linked C functions matched with zero address drift. The 67,108,864-byte US ROM retained SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`.

The [README verifier](../../scripts/verify-guard-counts.py) now reports guard rows next to the guarded-function bar. These two removals leave the function count unchanged at 845.
