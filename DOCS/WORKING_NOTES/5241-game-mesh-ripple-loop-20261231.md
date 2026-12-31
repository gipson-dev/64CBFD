# Mesh ripple response loop - 2026-12-31

[updateMeshRipple](../../conker/src/game/generated_142560.c#L2405)
(func_1511A838) now checks for a positive vertex count before entering
the response loop. Each iteration indexes height and response with
the same vertex number. The advanceRippleVertex label keeps IDO from
moving the increments ahead of the height store. The emitted loop
advances the response pointer at word 271 and the height pointer in
the branch delay slot at word 274. The displacement reset still
precedes the active flag clear.

IDO now emits 424 of 446 words directly, up from 401. Words 239
through 295 match as a continuous span. Only 22 guards remain.
The ledger loses 23 rows without adding or changing any others.

## Verification

- Both owner profiles preserved the other 79 definitions. The four
  literal units built, the 23 bindings remained intact and the fitted
  object matched. The frame remains 296 bytes.
- The [native harness](../../tools/tests/game_mesh_ripple_1511a838_native.py)
  exercised setup, reset and damping at -O0, -O2 and -O3. It checked
  the preset, both dispatchers, the complete ledger and the new span.
- The [guest replay](../../tools/tests/game_mesh_ripple_1511a838_guest.py)
  matched retail in 1,024 paired runs covering counts zero through 12.
  Seed 61 isolates a missing response increment to the second height
  in state. The allocation-size mutation was also rejected. Helpers
  are modeled. No gameplay or hardware test ran.
- Production Make preserved all 1,475 object hashes, ELF, map, binary
  and progress CSV. All 5,919 converted functions match without drift.
  Native names, guard counts, Debugger floating-point and assembly
  retention checks passed.
- scripts/verify-us-rom.py verified 67,108,864 bytes with SHA-1
  `4cbadd3c4e0729dec46af64ad018050eada4f47a`.

Game has 4,503 guard-free functions and 743 guarded functions,
with 58,893 modifying guards and 2,673 checks. The project has 5,129
guard-free functions and 790 guarded functions, with 65,537 modifying
guards and 2,704 checks. No assembly classification changed.
