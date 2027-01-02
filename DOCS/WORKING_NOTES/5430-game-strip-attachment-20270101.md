# Strip attachment point count

Starting at cf72f306b, func_151AE0E4 now computes skippedPoints after
func_151AE2BC returns. Truncate 140.0f / record->spacing to s32 before
subtracting it and the endpoint from the count. The later conversion of
the scaled index stays separate. Keep the original unordered comparison
and the stationary loop on a failed lookup.

## Profile selection

The default profile keeps the existing 95 raw words, 56-byte frame and
all four raw relocations. It needs 33 modifying guards, down from 49.
One of those rows still inserts the NOP after raw word 74 to fill
the 96-word slot. The 96-word -noxbb trial also needed 33 changes and
moved the key load. A 26-site trial reordered the actor coordinates.
Keep the original X, Y, Z reads. No Makefile changes or guard-free credit.

## Verification

- Proved the previous and new raw streams equivalent with the existing
  strip attachment symbolic model across five returns and one spin.
  Checked 72 private bytes, ordered public and floating-point effects,
  reloads, calls and saved registers. The fitted stream equals retail.
- Passed 624 guest cases and 128 dispatcher cases per stream. All 30
  dispatcher words executed. The packet-address mutation failed as expected.
- Ran the native fixture with the new body at O0, O2 and O3, 616 cases
  each. Adapted the wrong-span control to skippedPoints. All four
  controls failed as expected. Null lookup spins are guest-only.
- Each guard was necessary in the projection. Changing the expected word
  or binding at each site rejected all 66 mutations.
- The private fitted object, ELF and binary matched. Targeted Make
  preserved all 1,475 object hashes, ELF, map, progress CSV and binary.
  All 5,919 functions matched. The 67,108,864-byte US ROM retained
  SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.
  The independent clean-build audit is still pending.

Private evidence is in conker/build/asm-5442-private.
