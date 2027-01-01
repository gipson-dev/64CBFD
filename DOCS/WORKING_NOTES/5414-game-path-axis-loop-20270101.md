# Path coefficient axis loop

[initializeCumulativePathLengths](../../conker/src/game/generated_49D30.c#L1112)
(func_15020388) computes cubic, tangent, quadratic and base values
for each of three axes. Advancing the axis at the end of a while loop
preserves the floating-point evaluation order. IDO now emits the retail
pointer increments at words 150 and 152. Words 149, 154 and 155 still
need guards. The routine retains 131 modifying rows and three relocation
checks. All 55 neighbors and the data sections matched across the four
compiler profiles.

## Verification

- [The path verifier](../../scripts/verify-path-lengths.py) checks all
  316 fitted words, 13 relocations and the three 0.01f literals.
  [The caller check](../../scripts/verify-cumulative-path-lengths.py)
  now checks the current profile, 352-byte frame and call at 0x1501D9E0.
  Its previous baseline predated [Note 5209](5209-game-path-lengths-20261231.md).
- The retail and raw routines passed 480 cases against the binary32
  reference with the connected coordinate helper. Each SDK32 profile
  (-O0, -O2 and -O3) passed 160 cases with three calls per case.
  All eight negative controls were effective.
- The private fitted object, ELF and code image matched production.
- Targeted Make preserved all 1,475 object hashes, ELF, map, binary and
  progress CSV. All 5,919 linked routines match. The complete US ROM
  retained SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

Private evidence is in conker/build/asm-5424-private.
