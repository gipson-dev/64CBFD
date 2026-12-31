# Game jump and swim input - 2026-12-31

[updatePlayerJumpAndSwimInput](../../conker/src/game_83300.c#L3336)
(func_1505F298) now emits 994 of 1,137 words directly, up from 936.
An IDO-only label before the A-button test stops the temporary register
rotation at the tail-spin gate. The frame remains 144 bytes. All 100
raw relocation sites are unchanged.

Tools commit f23aedb6 derives the remaining 143 guards from the new raw
object. At words 950 through 955 retail tests the masked button through
t5 directly, hoists the 1.0 constant and leaves the branch delay slot
empty. Independent changes to the input words and relocations were
both rejected. The linked caller at 0x1504EF30 and the full handler at
0x1505F298 match the US ROM. The other 85 raw functions in this object
and the protected literal pools passed the rebuild checks.

The guest replay compared raw IDO against retail for 6,000 cases over
231 blocks and observed 126 stack-sensitive cases. The native harness
now extracts the jump handler separately from neighboring actor code.
Its 6,000 cleared-stack cases passed at -O0 and -O2. The water branch
described in [Note 3612](3612-game-player-jump-input-match-20261221.md)
still depends on prior stack contents in retail. Native replay does
not establish arbitrary-stack equivalence. Gameplay and hardware were
not tested.

Production preserved all 1,475 object hashes, ELF, map, binary and
progress CSV. All 5,919 linked functions match without address drift.
The ledger contains 66,154 modifying rows and 2,704 checks. The US ROM
matched all 67,108,864 bytes and SHA-1
`4cbadd3c4e0729dec46af64ad018050eada4f47a`.
