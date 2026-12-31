# Path history and wave segment length ? 2026-12-31

[clipPathHistoryAndUpdateWave](../../conker/src/game/generated_1FA770.c#L437)
(func_151CF120) now uses separate locals for the clipping length and
the segment length read after the sine call. This gives IDO independent
register lifetimes for the two traversals. The interpolation expressions,
XYZ store order, helper calls and wave arithmetic are unchanged.

Compared with [Note 5207](5207-game-path-history-wave-20261231.md),
the compiler now emits 99 of 152 words directly. Words 43, 44, 57, 62,
63 and 74 no longer require guards. Eight existing guards have updated
expected register fields. No replacement words or relocations changed.

## Verification

- The 96-byte frame and nine relocation sites are intact. All 48 other
  primary functions and data sections matched. The combined object with
  motion sampler, height fade and ground emitter matched the baseline.
- The private replay in conker/build/asm-5230-private/verify.py used the
  path history model and native harness from tools. The guest runs covered
  all 152 instructions in both versions across 1,104 cases. Public state,
  helper observations, return values and preserved registers agreed.
  The native dispatcher passed the same vectors at -O0, -O2 and -O3.
  The replay depends on local build artifacts. No live gameplay test ran.
- Production Make preserved all 1,475 object hashes, ELF, map, binary
  and progress CSV. All 5,919 converted functions match without drift.
  Native names, guard counts, Debugger floating-point and assembly
  retention checks passed.
- scripts/verify-us-rom.py verified 67,108,864 bytes with SHA-1
  `4cbadd3c4e0729dec46af64ad018050eada4f47a`.

Game has 4,503 guard-free functions and 743 guarded functions,
with 58,999 modifying guards and 2,673 checks. The project has 5,129
guard-free functions and 790 guarded functions, with 65,643 modifying
guards and 2,704 checks. No assembly classification changed.
