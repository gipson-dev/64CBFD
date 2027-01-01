# Direct reference event handler

[handleReferenceEvent](../../conker/src/game/generated_105FC0.c#L654)
(`func_150DA50C`) emits 56 words with a 24-byte frame and one JAL
relocation to func_1516972C. This removes all seven guards recorded in
[Note 3779](3779-game-reference-event-20261222.md).

A folded boundary after the 0x44 value copy keeps the float store ahead
of the return branch. Expressing 0x2D as the alternative to command zero
lets IDO share the comparison constant. The order of the two endpoint
comparisons is significant when both words match.

The [regression check](../../scripts/verify-reference-event.py) compiles
the current source, requires zero guard rows for this symbol and compares
the raw object with its fitted slot and retail bytes. It checks the linked
pointer at 0x8008A398, then exercises 4,096 direct calls and 4,096 through
the original dispatcher at 0x15147D1C. A stub records the owner passed to
the release callback. The harness checks the state, input buffers and
return stack. Each SDK32 profile (-O0, -O2, -O3) passed 65,536 cases
covering all byte commands. Negative controls for the replacement ID,
float destination and key comparison were rejected.

All 15 neighboring raw routines and the complete fitted object match the
baseline. Private linking and the targeted production build reproduced the
ELF and binary. The 1,475 production object hashes, map and progress.csv
are unchanged. All 5,919 converted functions match. The 67,108,864-byte
US image matches SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`.
The test does not exercise release internals or gameplay.

Game reaches 4,525 of 5,246 direct matches (86.26%) and 60,787 guard rows
across 721 functions. Overall, 5,154 of 5,919 functions are guard-free
(87.08%). Reaching 90% requires 174 additional matches at this denominator.
