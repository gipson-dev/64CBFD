# Main loader cleanup - 2026-12-31

[loadMainResource](../../conker/src/game/generated_6A3D0.c#L50)
(func_1503CF20) now emits 269 of 274 words directly. Its C body,
120-byte frame, two retail call sites and 47 relocation bindings are unchanged.

The screen in [Note 5171](5171-game-actor-bound-burst-profile-20261231.md)
left the primary profile in place pending a closer look. Separating the
cleanup branches and changing local pointer lifetimes did not recover
the register transfers. Compiling with `-Wo,-noprecolor` now produces
the two repeated load, test and argument sequences directly. Only the
initial D_800C6360 cleanup needs guards at 0x388, 0x38C, 0x390, 0x394
and 0x3A0. IDO uses v0 and copies it to a0, while retail uses a0 throughout.

This costs one extra compilation when rebuilding generated_6A3D0.
Applying the flag globally would also change func_1503D510, func_1503D5F0,
func_1503DA9C and func_1503DD1C. Make selects only the main loader from
that object and keeps the vertex copy on the unrolled profile.

## Verification

- [Loader verifier](../../scripts/verify-main-resource-loader.py) now
  reads both compiler commands from Make. It verifies the original six
  differences, the selected five and every expected word, replacement
  and binding. It passed 1,021 guest cases, 30 mutations and 6,048 native
  cases per profile at -O0, -O2 and -O3. Both negative controls failed
  as expected.
- The indexed loader and vertex copy passed their separate checks.
  The private object and all 1,475 production objects matched the baseline.
  ELF, link map, binary and progress CSV were unchanged.
- The recount confirmed all 5,919 linked functions match with zero drift.
  Guard counts, native symbols, Debugger floating point and assembly
  retention passed. The 67,108,864-byte US ROM matched SHA-1
  `4cbadd3c4e0729dec46af64ad018050eada4f47a`.
- This is compiler and execution-model evidence. No gameplay or hardware
  test was performed.
