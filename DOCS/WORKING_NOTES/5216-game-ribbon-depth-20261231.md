# Particle ribbon scheduling ? 2026-12-31

[drawParticleRingRibbon](../../conker/src/game/generated_E1280.c#L277)
(func_150B4710, selector 7) now emits 388 of 596 retail words directly,
up from 382. The remaining 208 guards all modify words. No other
function's guard rows changed.

On the path that starts from a previous sample, the renderer reads the
phase before calculating opacity. The IDO-only computeRibbonDepth label
separates the initial Z delta. This changes how IDO schedules the alpha
and vector calculations and gives both normal calculations the retail
floating-point registers. Vertex writes keep their order. An alternative
that reversed the texture-coordinate stores was left out.

## Evidence

- IDO preserved the 288-byte frame, 13 relocations, all nine neighboring
  functions and the data sections. The padded object matched its baseline.
- Tools commit 5abef36c pins the relocated body digest and checks the
  instruction permutation and register lifetimes against retail.
  The test_game_ribbon_150b4710_study suite passed all three tests.
  Its 256 guest comparisons include helper calls, samples, vertices
  and display lists. The native fixture checks both starting vertices
  across 256 phases and two head states at -O0, -O2 and -O3. A deliberately
  wrong phase shift failed as expected.
- scripts/verify-ribbon-fades.py passed 28,400 cases per optimization level.
  No live rendering or hardware test ran.
- Production Make preserved all 1,475 object hashes, the ELF, map, binary
  and progress CSV. All 5,919 converted functions match with zero drift.
  Guard counts, native names, Debugger floating point and assembly
  retention checks passed.
- The rebuilt US ROM is 67,108,864 bytes with SHA-1
  `4cbadd3c4e0729dec46af64ad018050eada4f47a`.

Game now has 59,077 modifying guards and 2,673 checks. Across the project
65,721 modifying guards and 2,704 checks remain. Conversion and assembly
counts are unchanged.
