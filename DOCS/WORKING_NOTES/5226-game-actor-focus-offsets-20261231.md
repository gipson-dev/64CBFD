# Sequence actor focus offsets ? 2026-12-31

[querySequenceActorFocus](../../conker/src/game/generated_49D30.c#L1623)
(func_15021DB8) computes the column offset before the independent group
row offset. The table addresses, memory access order and six arguments
are unchanged. The compiler now matches retail at words 46, 51, 88 and
96. Six other expected register encodings changed within existing guards.
All replacement words and relocation bindings are unchanged.

## Verification

- The [focus check](../../scripts/verify-sequence-actor-focus.py) verifies
  the four recovered words, the 62 remaining guards, 24 relocation sites,
  sentinel literal, loop tail and full 155-word linked slot. All three
  compiler profiles preserved the other 55 routines and data sections.
  The separate sequence-reset input was unchanged. The combined object
  matches the baseline.
- The existing focus model passed 188 cases each for raw and retail code,
  including ordered writes, return values and preserved registers. Both
  visited 154 of 155 words. The unconditional return branch at word 145
  skips word 147 after its delay slot. All three loop continuation branches
  target word 148 and increment the index in their own delay slots.
- Symbolic comparisons passed on 46 bounded paths. The SDK32 harness
  passed 63 vectors through three call paths at -O0, -O2 and -O3 for
  567 calls and detected six deliberate mutations. No live gameplay
  or hardware test ran.
- Production Make preserved all 1,475 object hashes, ELF, map, binary
  and progress CSV. All 5,919 converted functions match without drift.
  Native names, guard counts, Debugger floating-point and assembly
  retention checks passed.
- scripts/verify-us-rom.py verified 67,108,864 bytes with SHA-1
  `4cbadd3c4e0729dec46af64ad018050eada4f47a`.

Game has 4,503 guard-free functions and 743 guarded functions,
with 59,005 modifying guards and 2,673 checks. The project has 5,129
guard-free functions and 790 guarded functions, with 65,649 modifying
guards and 2,704 checks. No assembly classification changed.
