# Camera-facing ribbon vectors - 2026-12-31

[drawCameraFacingRingRibbon](../../conker/src/game/generated_1D0840.c#L345)
(func_151A3BE4) computes the direction in X, Y, Z order, then forms the
eye vector. Both vectors feed the same cross product. The six independent
subtractions have 720 source orderings. One produced 450 direct matches
out of 619 words, up from 426. All 24 recovered positions dropped out of
the ledger without any new guards or changes to the other 169 rows.

## Verification

- The [ribbon verifier](../../scripts/verify-camera-ribbon.py) now checks
  the current compact hash, all 24 recovered instructions and the four
  earlier wrap matches. The composed proof covered all 618 reachable
  words. See [Note 5257](5257-game-ring-ribbon-20261231.md) for word 199.
- Each of 1,052 guest cases agreed on retail, prior raw, candidate raw
  and fitted streams, including floating-point order, memory, helper
  arguments and return values. The dispatcher suite exercised 2,048
  cases per stream, including both buffer pages and allocation failure.
- Native checks passed 992 cases at each of -O0 and -O2 and rejected
  13 mutations. The tests used modeled graphics services. No hardware
  or live rendering test ran.
- The frame stayed at 296 bytes. All 14 relocation sites and 22 other
  compact functions were preserved. All 1,475 production objects, ELF,
  map, binary and progress CSV matched their snapshots. All 5,919
  converted functions matched without drift. The 67,108,864-byte US ROM
  reproduced SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`.
