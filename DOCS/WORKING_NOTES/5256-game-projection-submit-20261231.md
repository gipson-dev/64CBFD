# Actor projection submission scheduling - 2026-12-31

[queueActorProjection](../../conker/src/game/generated_61D10.c#L484)
(func_15035808) reuses the distance limit after the fade computation.
The linked descriptor loop assigns it a fresh matrix count before use,
defaulting to one when there is no attachment. The initial actor matrix
count and the fade calculation are unchanged.

The raw object now matches 60 of 345 words directly, up from 29.
47 differences disappeared and 16 appeared elsewhere. All 285 remaining
rows were checked against the new compiler output and fitted object,
including relocation changes. Raw relocation sites increased from 32 to
34. Fitting restores the retail 32 and preserves all ten direct calls in
order.

## Verification

- The 216-byte frame, nine neighboring definitions, data and read-only
  sections were checked. The fitted object stayed byte-identical.
- The [guest comparison](../../tools/tests/game_projection_submit_15035808_guest.py)
  covered all 345 instructions on both sides across 1,084 cases, 6,908
  calls and 877 allocations. Public memory, calls and actual private
  pointer arguments agreed. Private frame contents matched at 3,986
  calls and 286 returns. Raw private scratch bytes still differ.
- The [SDK32 fixture](../../tools/tests/game_projection_submit_15035808_native.py)
  passed 1,084 cases per profile at -O0, -O2 and -O3 with strict aliasing.
  Six negative controls were rejected. No hardware run was performed.
- Production Make preserved all 1,475 object hashes, ELF, map, binary
  and progress CSV. All 5,919 converted functions match without drift.
  Native names, guard counts, Debugger floating-point and assembly
  retention checks passed.
- scripts/verify-us-rom.py verified 67,108,864 bytes with SHA-1
  `4cbadd3c4e0729dec46af64ad018050eada4f47a`.

Game has 4,505 guard-free functions and 741 guarded functions,
with 58,721 modifying guards and 2,673 checks. The project has 5,131
guard-free functions and 788 guarded functions, with 65,365 modifying
guards and 2,704 checks. No assembly classification changed.
