# Timed map trail initialization - 2026-12-31

[emitTimedMapTrails](../../conker/src/game_131F30.c#L108)
(func_15104C44) enables the local packet before calculating the sample
height. Neither value depends on the other. IDO now matches 230 of
237 words directly, up from 229. Seven guards permute instructions in
the initialization block. All ten neighboring routines and all 132
object relocations were preserved.

## Verification

- The [schedule verifier](../../scripts/verify-map-trail-schedule.py)
  checks the seven-word permutation and six alternate link layouts.
  Raw IDO reads height before position.y. The symbolic comparison first
  verifies both adjacent loads and their entry conditions, then puts
  those reads in retail order. This assumes a valid, stable emitter
  in ordinary memory. The guest tests run the unmodified raw stream.
- Both streams covered all 237 words in 608 cases and agreed on all
  80 copied bytes. Another 61 caller scenarios covered 25 of the 45
  parent words. Native -O0, -O2 and -O3 passed 608 cases each.
  Hardware floating-point behavior was not tested.
- All 1,475 production objects, ELF, map, binary and progress CSV matched
  their snapshots. All 5,919 converted functions matched without drift.
  The 67,108,864-byte US ROM reproduced SHA-1
  `4cbadd3c4e0729dec46af64ad018050eada4f47a`.
