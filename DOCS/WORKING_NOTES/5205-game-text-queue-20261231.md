# Game text queue - 2026-12-31

[drawQueuedTextAndIcons](../../conker/src/game_70200.c#L254)
(func_15043384) emits 378 of 415 words directly, up from 367.
An IDO-only label keeps the tick address calculation after the saved
register stores. The frame stays at 232 bytes. IDO shares the tick
address between load and store. Retail uses two address pairs and
updates the tick in the branch delay slot even when the queue is empty.
Of 37 guards, seven cover the opening schedule and the others cover
register allocation for drawing state, icon resources and pulsing.

Tools commit e8f2ada7 tracks the origins of all 65 fitted relocation
sites from the 63 raw sites and checks every ledger word and binding.
The verifier checked all three direct callers, 179 guest cases and
the corresponding native fixtures at -O0 and -O2. Seven native
mutations were rejected. Gameplay and hardware were not tested.

The other 15 raw functions and data sections were unchanged.
Production preserved all 1,475 object hashes, ELF, map, binary and
progress CSV. All 5,919 linked functions match without address drift.
The ledger contains 65,963 modifying rows and 2,704 checks. The US ROM
matched all 67,108,864 bytes and SHA-1
`4cbadd3c4e0729dec46af64ad018050eada4f47a`.
