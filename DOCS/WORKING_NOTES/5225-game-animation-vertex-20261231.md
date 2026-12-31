# Animation vertex direct match ? 2026-12-31

[updateAnimationVertex](../../conker/src/game/generated_63A20.c#L13)
(func_15036570) places vertex zero at an animation anchor or moves it
toward the transformed midpoint of vertices two and three. Computing
the signed XYZ history address before the midpoint calculation lets IDO
select the retail floating-point registers for all three axes. History
loads and writes still occur after the transform. The anchor path is
unchanged.

## Verification

- All 213 instructions match directly with 12 relocation sites and a
  96-byte frame. Only nine floating-point register fields changed.
  The neighboring renderer and data sections were unchanged. The fitted
  object matches the baseline.
- The [vertex tests](../../tools/tests/test_game_animation_vertex.py)
  require the unpatched compiler result to match retail and reject any
  guard for this function. All 288 guest cases passed, covering the
  vertex routine and all 40 instructions of the transform. The caller
  check exercised 96 slot-zero cases with both null and valid matrices.
  Native 32-bit checks passed at -O0 and -O2. Six deliberate mutations
  were detected. No live gameplay test ran.
- Production Make preserved all 1,475 object hashes, ELF, map, binary
  and progress CSV. All 5,919 converted functions match without drift.
  Native names, guard counts, Debugger floating-point and assembly
  retention checks passed.
- scripts/verify-us-rom.py verified 67,108,864 bytes with SHA-1
  `4cbadd3c4e0729dec46af64ad018050eada4f47a`.

Game has 4,503 guard-free functions and 743 guarded functions,
with 59,009 modifying guards and 2,673 checks. The project has 5,129
guard-free functions and 790 guarded functions, with 65,653 modifying
guards and 2,704 checks. No assembly classification changed.
