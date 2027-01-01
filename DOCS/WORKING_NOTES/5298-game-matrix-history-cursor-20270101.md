# Actor matrix history cursor scheduling

[drawActorMatrixHistory](../../conker/src/game/generated_1B5CC0.c#L467)
(func_151895F4) now emits 53 of 108 retail words directly. The IDO-only
label after the matrix index update recovers the load at +0x158.
The two stack loads at words 85 and 86 exchange positions. The matrix
index increment and cursor move also trade places around an ordinary
bne. Neither writes a branch operand, and the delay slot runs on both
paths. The [verifier](../../scripts/verify-actor-matrix-history.py)
checks the exact loop sequence and reverses both swaps to reproduce
the [Note 4948](4948-game-matrix-history-index-20261229.md) raw hash.
All 12 bindings, the 144-byte frame and 14 neighbors are unchanged.

Private replay used the current candidate, fitted object, linked ELF
and retail slot with the existing guest model. The 1,974 cases reached
all 108 raw words and 107 retail words. The caller ran 144 times.
The 279 fault-prefix executions compared retail, fitted and linked
instructions only. Native SDK32 checks passed 1,629 cases per profile
at -O0, -O2 and -O3 with strict aliasing and trapping UBSan. Eight
negative controls were detected at -O2. These checks model helpers
and do not verify live rendering.

All 1,475 production objects, ELF, binary, map and progress matched 7749acbba.
The 67,108,864-byte US ROM retained SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.
