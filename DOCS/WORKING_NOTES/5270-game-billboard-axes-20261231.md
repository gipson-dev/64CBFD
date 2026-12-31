# Billboard axis scheduling - 2026-12-31

[buildViewFacingBillboard](../../conker/src/game_16DC80.c#L75)
(func_151408A4) calculates the Y component of the up vector and the X
component of the side vector before upZ. Corner winding and the strict
visibility comparisons stay unchanged. Direct matches rose from 164 to
178 of 576 words. Twenty-one positions now match directly and seven
new guards cover changes in floating-point register allocation.

## Verification

- The [schedule generator](../../tools/experiments/game_billboard_schedule.py)
  maps the new axis evaluation order and scratch registers. It reproduced
  all 398 guard rows from the compact object without using the ROM.
- The [billboard tests](../../tools/tests/test_game_billboard_151408a4.py)
  rebuilt the source in isolation. The 280-byte frame, 19 relocation
  sites and all 15 neighbors were preserved. The horizontal tolerance
  still binds to D_800A51F8. All 576 fitted words matched.
- Both raw and fitted code matched retail in 768 guest cases, including
  512 rendered quads. Native -O0 and -O2 matched 146,116 trace bytes.
  Strict cutoff and threshold mutation tests passed. No hardware or
  live rendering test ran.
- All 1,475 production objects, ELF, map, binary and progress CSV matched
  their snapshots. All 5,919 converted functions matched without drift.
  The 67,108,864-byte US ROM reproduced SHA-1
  `4cbadd3c4e0729dec46af64ad018050eada4f47a`.
