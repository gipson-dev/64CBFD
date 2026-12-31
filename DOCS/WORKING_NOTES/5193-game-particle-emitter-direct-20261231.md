# Game particle emitter - 2026-12-31

[updateParticleEmitter](../../conker/src/game/generated_19A8B0.c#L334)
(func_1516DB90) now matches all 762 words and 38 relocation sites
directly. [Note 3597](3597-game-particle-emitter-match-20261221.md)
describes the two packed position paths and the original 33 guards.

An IDO-only label at the end of each position read moves the packed
velocity address calculation into the outgoing branch delay slot.
Words 116 and 145 now contain the retail address calculation. The
392-byte frame, 29 neighboring functions and data sections are intact.

The [emitter test](../../tools/tests/test_game_particle_emitter_1516db90.py)
at tools commit 2546b19e requires an empty guard set, compares raw and
fitted bytes and relocations, and checks the linked slot and both ROM
callback entries. Across 1,024 guest cases the test observed 8,031 calls
and covered 733 words. SDK32 matched all 512 cases at each of -O0, -O2
and -O3. Speed, lifetime and coordinate mutations were detected. The
test models external helpers. Gameplay and hardware were not tested.

All 1,475 production object hashes, ELF, map, binary and progress CSV
were unchanged. All 5,919 linked functions match without address drift.
The ledger now contains 66,317 modifying rows and 2,704 checks.
The US ROM matched all 67,108,864 bytes and SHA-1
`4cbadd3c4e0729dec46af64ad018050eada4f47a`.
