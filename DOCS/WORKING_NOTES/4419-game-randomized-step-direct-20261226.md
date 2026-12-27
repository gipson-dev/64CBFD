# Randomized attachment step direct match

advanceRandomizedAttachmentStep (func_1518F7C4) now emits all 37 words and six relocation sites directly from generated_1BA1D0.c. This removes the 22 guards from [Note 707](707-game-randomized-step-callback-match-20261002.md), including seven insertions and two omissions.

Initializing a cursor from the owner before sampling, then advancing it by 0x30 when binding the step record, recovers the 0x28-byte frame and the pointer save at SP+0x1C. Reading the signed selector after func_1518F8E0 and dispatching when it differs from -1 recovers both return paths. The sentinel returns one. The indirect path propagates the callback result.

## Verification

Run python3 -B scripts/verify-game-randomized-step.py with Unicorn in WSL. The test checks the fresh IDO slot, production object, ELF, retail bytes at ROM offset 0x1BCC74 and registration at 0x23470C. The decompressed image had no aligned direct JAL to this callback.

- 1,728 guest executions reached all 37 instructions across both stack phases. The harness checks the accumulated value at emission, changes the selector during emission and checks the owner argument, call order and return. Synthetic table entries exercise signed indexing and do not imply additional real callbacks.
- Native SDK32 UBSan tested 65,536 cases at each of -O0, -O2 and -O3 using the sentinel and slot zero.
- All three tools.tests.test_game_attachment_emitter_1518f8e0 tests passed, including the JAL and saved pointer in the delay slot. The harness models sampling, emission and dispatch. No gameplay or hardware testing was performed.
- Private event-record matcher probes did not improve the existing guard set for func_151D7538. Its source and guards remain unchanged.

The private padded object including 60 neighbors and independently linked ELF matched the baseline byte for byte. Focused production Make preserved all 1,475 object hashes, ELF, map, decompressed image and progress CSV. Existing duplicate Make recipe warnings remain.

All 5,919 linked functions match without drift. The audit retained 132 assembly slots. The full 67,108,864-byte US ROM matched SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a. The 90,215 remaining guards cover 1,078 Game, 57 Init and one Debugger function.
