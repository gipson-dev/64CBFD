# Game particle ring stride - 2026-12-31

[updateParticleRingState](../../conker/src/game/generated_1C2C60.c#L2022)
(func_15199A10) now emits 134 of 137 words directly. An IDO-only label
after the backwards scan moves the 40-byte stride initialization ahead
of the attachment load. Only words 67 and 68 exchanged positions in
the raw function. The 56-byte frame and seven relocation sites remain.

The [effect ring verifier](../../scripts/verify-game-effect-ring.py)
checks the stride and the three remaining guards. Only the attachment
pointer register changes from a1 to a2 at words 68, 69 and 76. The
verifier also compares the linked slot and callback table entry 12
against the US ROM. Only the raw function and text hashes changed in
the owner manifest.

The private [ring fixture](2923-game-particle-ring-state-match-20261207.md)
passed 1,544 cases per stream, including 72 parent cases, and 1,152
connected executions overall. All 135 reachable words were covered.
SDK32 passed 1,920 cases at each of -O0, -O2 and -O3. Tools commit
d5c47b89 supports the current width field in the rate mutation. All
five controls were detected. Audio and release services were modeled.
No gameplay or hardware test ran.

The other 68 raw functions and read-only data stayed identical across
three profiles. Production preserved all 1,475 object hashes, ELF, map,
binary and progress CSV. All 5,919 linked functions match without drift.
The ledger contains 66,463 modifying rows and 2,704 checks. The 67,108,864-byte
US ROM matched SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`.
