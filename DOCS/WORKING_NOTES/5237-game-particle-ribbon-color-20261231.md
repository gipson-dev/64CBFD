# Particle ribbon vertex stores - 2026-12-31

[drawParticleRingRibbon](../../conker/src/game/generated_E1280.c#L277)
(func_150B4710) writes the first vertex's red channel before its V
coordinate. The byte at offset 12 and the halfword at offsets 10?11
are disjoint. Both use the same vertex cursor, which advances only
after the remaining channels and flag have been written.

Relative to [Note 5233](5233-game-particle-ribbon-wrap-20261231.md),
11 words now match directly and four new guard sites are needed.
IDO emits 404 of 596 words directly. The remaining 192 rows modify
words. The ledger change affects 25 raw instructions.

## Verification

- All nine neighboring functions, data sections, 13 bindings and the
  complete fitted object match the baseline.
- The [ribbon study](../../tools/tests/test_game_ribbon_150b4710_study.py)
  checks the raw digest and each store with its cursor reload before
  comparing the instruction schedule. All 256 guest comparisons passed.
- The native fixture clears the red byte before each call and checks
  both texture coordinates and the red output for 256 phases with and
  without a live head. Incorrect phase and red values are rejected.
  The edge tests and 28,400 fade cases passed at -O0, -O2 and -O3.
  Helpers are modeled. No gameplay or hardware test ran.
- Production Make preserved all 1,475 object hashes, ELF, map, binary
  and progress CSV. All 5,919 converted functions match without drift.
  Native names, guard counts, Debugger floating-point and assembly
  retention checks passed.
- scripts/verify-us-rom.py verified 67,108,864 bytes with SHA-1
  `4cbadd3c4e0729dec46af64ad018050eada4f47a`.

Game has 4,503 guard-free functions and 743 guarded functions,
with 58,932 modifying guards and 2,673 checks. The project has 5,129
guard-free functions and 790 guarded functions, with 65,576 modifying
guards and 2,704 checks. No assembly classification changed.
