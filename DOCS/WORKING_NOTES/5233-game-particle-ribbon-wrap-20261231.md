# Particle ribbon wrap checks - 2026-12-31

[drawParticleRingRibbon](../../conker/src/game/generated_E1280.c#L277)
(func_150B4710) uses explicit boolean comparisons for the three
negative-index checks in its initial sample selection. Each negative
index still wraps to capacity minus one. This source shape changes
which temporary registers IDO assigns on the two sample paths.

IDO now emits 397 of 596 words directly, up from 390. Of the previous
206 guard sites, 43 now match directly and 36 new sites need guards.
The remaining 199 guards all modify words. All 204 changed instructions
differ only in temporary register fields. The branch targets, memory
offsets and 13 relocation bindings stayed fixed.

## Verification

- The 288-byte frame, nine neighboring functions and data sections
  stayed intact. The fitted object matches the baseline.
- The [ribbon study](../../tools/tests/test_game_ribbon_150b4710_study.py)
  checks the bound raw digest before comparing the register assignments
  with the existing instruction schedule. All three tests passed,
  including 256 guest comparisons with modeled helpers.
- Native fade checks passed 28,400 cases each at -O0, -O2 and -O3.
  No live rendering or hardware test ran.
- Production Make preserved all 1,475 object hashes, ELF, map, binary
  and progress CSV. All 5,919 converted functions match without drift.
  Native names, guard counts, Debugger floating-point and assembly
  retention checks passed.
- scripts/verify-us-rom.py verified 67,108,864 bytes with SHA-1
  `4cbadd3c4e0729dec46af64ad018050eada4f47a`.

Game has 4,503 guard-free functions and 743 guarded functions,
with 58,947 modifying guards and 2,673 checks. The project has 5,129
guard-free functions and 790 guarded functions, with 65,591 modifying
guards and 2,704 checks. No assembly classification changed.
