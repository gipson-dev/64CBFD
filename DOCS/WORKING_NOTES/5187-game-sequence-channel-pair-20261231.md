# Game sequence and actor channels - 2026-12-31

[applySequenceChannels](../../conker/src/game/generated_49D30.c#L1298)
(func_15020EC4) now emits 165 of 562 words directly. The reference
camera path stores the two captured adjustments around heading and
rotation. An IDO-only label separates position stores from the lookup.
The D_800C3671 address pair moved to words 153 and 218. This reduces
the [previous 405 guards](4985-game-sequence-channel-scheduling-20261229.md)
to 397 with the 200-byte frame intact.

[applyActorGroupChannels](../../conker/src/game/generated_49D30.c#L1485)
(func_1502178C) now emits 160 of 395 words directly. IDO-only labels
separate the Z capture and Y history update. The 232-byte frame and 34
relocation sites remain. The [previous 238 guards](5074-game-actor-channel-schedule-20261230.md)
fall to 235.

## Verification

The [channel verifier](../../scripts/verify-sequence-actor-focus.py)
checks both routines, the focus query, all their guards and their
linked US slots. The [heading verifier](../../scripts/verify-game-heading-literals.py)
now checks the actor routine's current raw quarter-turn register and
guard count. The other 54 raw functions and read-only data matched
across the normal, catch-up and unrolled profiles.

| Routine | Guest cases | Caller cases | Native vectors per profile | Mutations caught |
| --- | ---: | ---: | ---: | ---: |
| Sequence | 352 | 156 | 85 | 8 |
| Actor | 152 | 156 | 78 | 9 |

The private replay used four sequence and 13 actor call windows.
Native SDK32 ran three invocation paths per vector at -O0, -O2 and
-O3. The actor harness used the frozen collision wrapper. The guest
bridge checked the current linked wrapper against retail. Helpers
were modeled. No gameplay or hardware test was run.

Production preserved all 1,475 object hashes, ELF, map, binary and
progress CSV. All 5,919 linked functions match without drift. The ledger
contains 66,490 modifying rows and 2,704 checks. The 67,108,864-byte
US ROM matched SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`.
