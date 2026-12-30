# Timed attachment trails match directly

[updateTimedAttachmentTrails](../../conker/src/game/generated_1228D0.c#L554)
(`func_150F64DC`) now emits all 221 words and 19 relocation sites directly.
IDO folds the jump to attachment setup and finishes the signed particle count
before reloading the owner. This resolves words 70?74 from
[Note 4655](4655-game-timed-attachment-trails-20261228.md). The 200-byte
frame and random draw order are unchanged.

The [regression](../../tools/tests/test_game_timed_attachment_trails.py)
at tools revision `6dc4833f` requires an empty guard list and equal raw
and padded code and bindings. It verifies callback slot 85, the dispatch
code, point data and the linked ROM slot. Fresh and retail MIPS executions
each passed 1,259 cases with modeled helpers. Native SDK32 passed 174 cases
at each of -O0, -O2 and -O3 and rejected reversed duration and spread draws.

Run `python3 -B -m unittest -v tools.tests.test_game_timed_attachment_trails tools.tests.test_game_surface_effect tools.tests.test_game_ground_contact`.
All eight tests passed. Existing pointer and integer warnings elsewhere
in the owner remain. No live gameplay or hardware test was run.

All 22 compact neighbors, the padded object, 1,475 production object
hashes, ELF, map, binary and progress stayed identical. All 5,919 converted
functions match with zero drift. The 67,108,864-byte US ROM retained SHA-1
`4cbadd3c4e0729dec46af64ad018050eada4f47a`.
