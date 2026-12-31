# Game attachment velocity - 2026-12-31

[updateBoneAttachmentEmitter](../../conker/src/game/generated_1BA1D0.c#L2068)
(func_15190898) now emits 353 of 449 words directly, up from 231 in
[Note 4998](4998-game-attachment-emitter-scheduling-20261229.md).
An IDO-only label separates the X and Z displacement calculations from
the velocity scale load. With this schedule, simple expiry and empty-tail
conditions improve register allocation. The label alone needed 202 guards.
The combined change needs 96. The frame remains 392 bytes with 36
relocation sites. The callback at 0x8008BB28 and linked slot match retail.

The [verifier](../../scripts/verify-bone-attachment-emitter.py) compares
1,024 raw guest cases with retail using eight modeled helpers. Its new
32-bit native harness checks slot links, child assignments, timers,
velocities, emitter state and helper counts against retail snapshots
at -O0, -O2 and -O3. Private mutations changing the expiry boundary,
negating Z velocity and linking a slot to itself each failed at -O0.
The linked spawn and detach test passed. Gameplay and hardware were
not tested.

The other 60 raw functions were unchanged in each of three compiler
profiles. Production preserved all 1,475 object hashes, ELF, map, binary
and progress CSV. All 5,919 linked functions match without address drift.
The ledger contains 66,032 modifying rows and 2,704 checks. The US ROM
matched all 67,108,864 bytes and SHA-1
`4cbadd3c4e0729dec46af64ad018050eada4f47a`.
