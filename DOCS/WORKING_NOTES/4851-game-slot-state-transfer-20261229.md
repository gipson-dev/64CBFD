# Game slot state transfer

[transferSlotState](../../conker/src/game/generated_B3020.c#L4015) (func_1508E89C) now emits 178 of 189 retail words directly from C. The [previous match](1584-slot-state-transfer-complete-match-20261019.md) needed 100 modifying rows. Eleven remain, so this change reduces the guard count by 89 while the guarded function count stays the same.

## Compiler output

Capture the destination actor inside the successful slot gate before calling the score helpers. Keep the positive destination bit live, form the source bit where used and test each computed context address directly. This recovers the 80-byte frame's spill locations and the order of the actor byte store. The linked US range is 0xBBD4C through 0xBC040 exclusive.

The [verifier](../../scripts/verify-slot-state-transfer.py) independently replays the remaining changes using zero-based word indices. Words 19, 23, 26, 27 and 29 rename mask temporaries and schedule the OR before the store. Words 141 through 146 interleave actor base setup with linked slot arithmetic. The two address relocations move with their instructions. All 26 bindings are accounted for and no instructions are inserted or omitted.

## Evidence and limits

- Compared 950 guest fixtures at two stack alignments, including private memory and ordered events. The runs reached 185 of 189 words. Separate checks covered 46 guest-only boundary cases and 844 modeled access cuts on the fitted routine.
- Exercised 16 cases at the three-word caller window starting at 0x1509E14C with a synthetic stop. The tests model providers and do not execute the entire caller.
- Checked 71 observations per native fixture at O0, O2 and O2 with undefined behavior checks. Three mutations failed as expected.
- Production Make preserved all 1,475 object hashes, the ELF, map, progress CSV and ROM. The linked recount still matches all 5,919 converted functions. The 67,108,864-byte US ROM matches SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.
- The PC port uses a separate implementation. No host-port code changed. Gameplay and hardware were not tested.
