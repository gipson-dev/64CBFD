# Game weighted event emitter - 2026-12-28

[emitWeightedEvents](../../conker/src/game/generated_113D60.c#L1049)
(func_150E8B1C) now matches 140 of 144 words directly with all 21 relocation
sites and the original 200-byte frame. This removes 40 of the 44 guards in
[Note 2004](2004-game-weighted-event-emitter-guarded-match-20261102.md).

The target-sized subtraction gives IDO a separate base register for the
payload at record + 0x28. Declaring the child earlier restores its stack
offset of 0xA0. Keeping the three snapshots and loop header on one source
line preserves the load schedule before the selection callbacks.
The remaining offsets +0xBC, +0xD0, +0x15C and +0x170 exchange f22 and
f26 for the squared distance limit and second child parameter.

## Verification

All 16 emitter tests passed. The [guard tests](../../tools/tests/test_game_weighted_event_emitter_guard_match.py)
compare raw production and isolated instructions and bindings, reject eight
stale guard variants and exercise 14 scenarios on both guest implementations.
They cover 143 words, excluding the division trap. Native tests used SDK32
at O2. External services were modeled. The child pool verifier also passed.

All 27 other raw definitions and 28 fitted neighbors retained their bytes
and bindings. Independent fitting and linking reproduced the previous
object and ELF. Production verified 1,475 objects, 20,292 symbols, 840
native names, 132 retained assembly entries and 5,919 linked matches.
The complete 67,108,864-byte US ROM matches SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.
