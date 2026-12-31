# Projected particle renderer ? 2026-12-31

[drawProjectedParticle](../../conker/src/game/generated_15D730.c#L266)
is the native alias for func_15130A9C. This callback projects a particle
into a view, clips it and draws a depth-tested texture rectangle.

Reading the low material mode first recovers words 20?24. Keeping the
result cursor in function scope and the texture coordinates and gradients
in the projection block restores the retail stack offsets. Of 23 affected
stack instructions, 18 now match directly. Five also have register differences.
This leaves 168 modifying guards, down from 191. No other function's
guard rows changed.

## Verification

- IDO preserved 568 words, a 256-byte frame and 26 relocations.
  All 30 neighbors, data sections and the fitted object matched the baseline.
- Tools commit 9e0ff469 removes the old register and stack corrections
  from test_game_particle_draw_15130a9c. The suite verifies the three
  callback registrations and compares the full scheduled body to retail.
- All 768 guest traces matched, including 322 long traces. Native outputs
  matched at -O0 and -O2 with and without the alias header. Changes to
  depth scaling, environment color and texture flipping were rejected.
  No live graphics or hardware test ran.
- The production rebuild preserved all 1,475 object hashes, ELF, map,
  binary and progress CSV. All 5,919 converted functions match without
  address drift. Guard counts, native symbols, Debugger float tests and
  assembly retention checks passed.
- scripts/verify-us-rom.py verified 67,108,864 bytes with SHA-1
  `4cbadd3c4e0729dec46af64ad018050eada4f47a`.

Game retains 59,054 modifying guards and 2,673 checks. The project retains
65,698 modifying guards and 2,704 checks. Conversion and assembly counts
are unchanged.
