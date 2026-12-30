# Context-2 entity height queries match directly

[findLowestContext2EntityTriangle](../../conker/src/game/generated_71820.c#L668)
(`func_15045880`) and
[findHighestContext2EntityTriangle](../../conker/src/game/generated_71820.c#L732)
(`func_15045AE4`) each emit 153 words and 16 relocation sites directly.
IDO folds the jump after the result flags store. It now loads the 0x80
mask at word 118, preserving the candidate index and entity table reloads
after result publication. This matters when the result overlaps input.
Both functions set the low bit directly through the result structure.

The [triangle regression](../../scripts/verify-highest-triangle.py) checks
the complete code and relocation maps, the empty guard lists and the linked
US slots. Run `python3 -B scripts/verify-highest-triangle.py` with tools
revision `5d04719f`. Both context-2 queries and the two state-3 queries
now match directly across all 596 words.

The private replay compared the preceding compact object, the new compact
object and the fitted object. It passed 5,424 guest executions and 48
rebases. Word 111 in each query remained unvisited in all three streams.
The 1,296 caller runs covered all 164 words of `func_150461D0` and 166 of
`func_15046460`. Spatial helpers were modeled. No hardware test was run.

The SDK32 harness uses the current candidate index name in the unsigned
height mutation. Each of -O0, -O2 and -O3 passed 1,728 cases and 24
mutation controls. The two query unittest modules passed 30 tests.
All 41 neighboring functions and the padded object matched the baseline.
Production preserved 1,475 object hashes, ELF, map, binary and progress.
All 5,919 linked functions match with zero drift. The 67,108,864-byte
US ROM retained SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`.
