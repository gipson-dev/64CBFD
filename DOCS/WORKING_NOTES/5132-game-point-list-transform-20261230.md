# Point-list transform register allocation

[transformPointList](../../conker/src/game_16EE20.c#L1771) builds a rotation
matrix, reads three signed translation components after the rotation call
and transforms each point in order. [One-point](../../conker/src/game_18D770.c#L1735)
and [two-point](../../conker/src/game/generated_10E240.c#L184) callers retain
the same pointer-list ABI. A nonpositive count skips list access.

IDO folds the label after the rotation call without emitting a branch.
It now uses s1 first for the descriptor and then for the input cursor.
The remaining guards exchange the output cursor and count in s0 and s2,
and reorder independent saves and argument moves. Nine old sites retired
and one new save-order site appeared at offset 0xC. Raw IDO matches
46 of 57 words. Both calls and the 136-byte frame are unchanged.

Run `python3 -B scripts/verify-point-list-transform.py` from the repository
root with the US inputs and tools revision `e3a2d55a`. The [verifier](../../scripts/verify-point-list-transform.py)
compiles the full owner, resolves both calls and derives the schedule from
the raw words before comparing against the US slot at 0x173180.
The replay covered all 57 words in 1,344 cases, plus 580 connected and
nonpositive-count cases, 16 missing-memory checks and 131,076 native
32-bit cases at -O2. The rotation provider is a bounded hook. The connected
test executes the original 40-word point helper.

The other 83 compiler functions, padded owner, 1,475 production object hashes,
ELF, map, binary and progress matched the baseline. The recount found
5,919/5,919 exact and no drift. The 67,108,864-byte US ROM retained
SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`.
