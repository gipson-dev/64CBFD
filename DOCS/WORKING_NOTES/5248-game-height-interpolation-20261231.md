# Height interpolation and endpoint holds - 2026-12-31

[interpolateHeightWithHold](../../conker/src/game/generated_142560.c#L202)
(func_151155C0) retains the initial height for the final delta while
using the record field for the reverse step and origin comparison.
Moving the origin declaration and separating hold assignments lets IDO
match 54 of 103 words directly, up from 32. The remaining 49 guards
cover register allocation and instruction scheduling.

## Verification

- The compact callback remains 412 bytes with no relocations. All 79
  neighboring definitions, the paired object override, data and read-only
  data matched. Four literal units passed pool validation. The fitted
  object remained byte-identical.
- [Height verifier](../../scripts/verify-height-interpolation.py)
  compared 1,979 cases per MIPS stream. Both symbolic runs covered 132
  paths each and visited 100 words per body, including the run with
  a changed hold value between reads. An alternative that skipped the
  final sign check failed the symbolic comparison and was discarded.
- Native direct and typed callback checks passed 4,482 cases per profile
  at -O0, -O2 and -O3 with seven effective negative controls. The verifier
  now compares the installed owner to the snapshot taken before IDO
  compilation. The historical experiment manifest remains unchanged.
  Zero divisors are excluded from portable C. No hardware test ran.
- Production Make preserved all 1,475 object hashes, ELF, map, binary
  and progress CSV. All 5,919 converted functions match without drift.
  Native names, guard counts, Debugger floating-point and assembly
  retention checks passed.
- scripts/verify-us-rom.py verified 67,108,864 bytes with SHA-1
  `4cbadd3c4e0729dec46af64ad018050eada4f47a`.

Game has 4,505 guard-free functions and 741 guarded functions,
with 58,818 modifying guards and 2,673 checks. The project has 5,131
guard-free functions and 788 guarded functions, with 65,462 modifying
guards and 2,704 checks. No assembly classification changed.
