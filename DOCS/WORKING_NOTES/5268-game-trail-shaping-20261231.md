# Actor trail trimming and fade - 2026-12-31

[shapeActorTrail](../../conker/src/game/generated_204660.c#L430)
(func_151D7CD0) applies the X and Y trims directly, names the retained
fraction of the segment and computes normalized alpha before scaling it
to 60. The vector passed to the length helper remains at SP + 0x98.
The running total still spills at SP + 0xAC.

Direct matches rose from 185 to 195 of 253 words. Fifteen words now
match directly and five new guards cover floating-point register choices
and load scheduling. The frame remains 184 bytes with 13 relocation sites.

## Verification

- The [current verifier](../../scripts/verify-actor-trail-shaping.py)
  checks the 58 guards, the direct instructions, the linked slot and
  callback table entry 4.
- A private driver ran cases 02, 03, 04, 06 and 08 from the
  [ring shaping suite](../../tools/tests/test_game_record_ring_shaping_recovery.py)
  against the current candidate. The 1,861 guest cases visited 248 of
  253 words. Separate checks covered 66 retail fault prefixes, three
  lazy gates and all 32 conversion instructions across 84 cases.
- The original dispatcher and complete magnitude and wrap routines ran
  48 cases per stream. The native -O2 test passed 155,964 cases with
  canaries, including all 65,536 flag values. No live rendering test ran.
- The other 22 compact functions preserved their code and bindings.
  All 1,475 production objects, ELF, map, binary and progress CSV matched
  their snapshots. All 5,919 converted functions matched without drift.
  The 67,108,864-byte US ROM reproduced SHA-1
  `4cbadd3c4e0729dec46af64ad018050eada4f47a`.
