# Height interpolation callback - 2026-12-31

[interpolateHeightWithHold](../../conker/src/game/generated_142560.c#L202)
(func_151155C0) now extracts the hold length before the divisor from
the same packed word. Neither initializer writes the record. This order
lets IDO emit 32 of 103 words directly, up from 27. Five guard sites
disappear and none are added. The callback still has 71 guards.

## Verification

- The two owner compiler profiles preserved the other 79 definitions.
  The four additional literal units built and the fitted object matched.
- The [height verifier](../../scripts/verify-height-interpolation.py)
  checks the raw digest, guard offsets and values, and linked retail bytes.
  Both the ordinary and perturbed hold-read proofs covered 132 paths.
  The unsigned divisor byte excludes the minus-one guard at words 34?36.
- Guest checks passed 1,979 cases per stream including divide-by-zero
  traps. Native direct and typed callback tests passed 4,482 cases each
  at -O0, -O2 and -O3. Seven mutation controls were detected. Native
  cases exclude division by zero. The native harness reports
  source_installed against its historical whole-file hash. This verifier
  supplies the current source directly, so that historical flag is false.
  No gameplay or hardware test ran.
- Production Make preserved all 1,475 object hashes, ELF, map, binary
  and progress CSV. All 5,919 converted functions match without drift.
  Native names, guard counts, Debugger floating-point and assembly
  retention checks passed.
- scripts/verify-us-rom.py verified 67,108,864 bytes with SHA-1
  `4cbadd3c4e0729dec46af64ad018050eada4f47a`.

Game has 4,503 guard-free functions and 743 guarded functions,
with 58,939 modifying guards and 2,673 checks. The project has 5,129
guard-free functions and 790 guarded functions, with 65,583 modifying
guards and 2,704 checks. No assembly classification changed.
