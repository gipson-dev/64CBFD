# Live record flag scheduling

[updateLiveRecordGeometry](../../conker/src/game/generated_1B0740.c#L274)
(`func_15183D28`) now emits 226 of 252 words directly. Two boundaries
around the signed flag update fold away in IDO and recover 40 words from
[the previous match](1792-live-record-dispatcher-match-20261028.md).
Positive flags become zero, zero becomes -1, -1 becomes -2 and lower values
remain unchanged. Provider calls still precede the final eleven flag updates.

The remaining 26 guards cover two bounded loop comparisons (four words),
timer address scheduling (three) and the final flag cursor and end pointer
(nineteen). The latter use a distinct retail symbol at D_800DDF73 for
the one-past address of D_800DDF68. The 64-byte frame and 65 relocation
sites remain accounted for. No instruction is inserted or omitted.

[The regression check](../../scripts/verify-live-record-dispatch.py)
recompiles and fits the live source. It compares the differing offsets,
the linked caller, dispatcher and cleanup code, and the current C body
against the existing dispatcher test suite. Results include 3,332 MIPS
cases, all 252 retail instructions visited, 64 caller cases and 128 with
the linked cleanup routine. SDK32 passed 780 cases and 12 negative controls
per profile at -O0, -O2 and -O3. Geometry providers are modeled. Gameplay,
rendering and actual heap behavior were outside these checks.

All eight neighboring raw functions match the previous object. The fitted
object and private link reproduce the baseline. Targeted production Make
preserves 1,475 object hashes, ELF, map, code image and progress.csv.
All 5,919 converted functions match. The full US ROM matches SHA-1
`4cbadd3c4e0729dec46af64ad018050eada4f47a`.

Game now has 60,747 guard rows across 721 functions. The US total is
67,093 rows across 765. Guard-free C remains 5,154 of 5,919 (87.08%).
