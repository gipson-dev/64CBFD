# Joint ray direction scheduling ? 2026-12-31

[emitJointRayEffects](../../conker/src/game/generated_119370.c#L32)
(func_150EBEC0) computes an adjusted direction after a collision.
An IDO-only label separates the three component assignments from
selection of the direction pointer. No expressions, helper arguments
or random draws changed.

Compared with [Note 4878](4878-game-joint-ray-setup-20261229.md),
IDO now emits 213 of 325 words directly. Words 125 through 129 match
retail without guards. Four existing guards have revised expected
instructions at words 122, 124, 130 and 132. All replacement words
and relocation bindings remain unchanged.

## Verification

- The 272-byte frame, 45 relocation sites, both neighboring routines
  and data sections are intact. The fitted object matches the baseline.
- The [joint ray check](../../scripts/verify-joint-ray-effects.py) now
  requires the five direct words and verifies the remaining 112 rows.
  The raw and retail traces agreed on 67 cases covering 324 instructions.
  Word 133 is unreachable. The joint effect tests passed at -O0, -O2
  and -O3 and rejected five deliberate mutations. The helper calls are
  modeled. No live gameplay or hardware test ran.
- Production Make preserved all 1,475 object hashes, ELF, map, binary
  and progress CSV. All 5,919 converted functions match without drift.
  Native names, guard counts, Debugger floating-point and assembly
  retention checks passed.
- scripts/verify-us-rom.py verified 67,108,864 bytes with SHA-1
  `4cbadd3c4e0729dec46af64ad018050eada4f47a`.

Game has 4,503 guard-free functions and 743 guarded functions,
with 58,986 modifying guards and 2,673 checks. The project has 5,129
guard-free functions and 790 guarded functions, with 65,630 modifying
guards and 2,704 checks. No assembly classification changed.
