# Game queued camera event return

[stepQueuedCameraEvent](../../conker/src/game/generated_C3E20.c#L92)
(`func_15096A68`) advances one queued camera event. State 1 sets up the
camera, sends commands 5 and 7, then marks the event as running. The
dedicated success exit lets IDO put the return value in the branch delay
slot after storing state 2.

The [previous version](3083-game-queued-camera-event-match-20261215.md)
produced 167 words. IDO now emits the entire 168-word slot, including
the MFC1 interlock. Words 17, 19, 102, 104 and 105 no longer need
replacements, and word 106 no longer needs insertion. The seven remaining
guards change only register assignments for the point index, byte offset
and table base. All 29 relocation sites agree. The function remains guarded.

## Verification

Run `PYTHONPATH=. python3 -B -m unittest tools.tests.test_game_camera_event_step`
in WSL. Tools commit `20988005` verifies the raw instructions, all seven
ledger entries and the complete linked slot against the US image.
The test compares 270 cases for each of raw IDO, fitted MIPS and native
32-bit O2. It covers three event slots, flags, timer expiry, actor health
and callback mutations. The command queue is modeled.

The private and production objects matched. All 1,475 production object
hashes, ELF, map, binary and progress CSV were unchanged. The linked
recount remains 5,919/5,919 with no drift. The US ROM retained SHA-1
`4cbadd3c4e0729dec46af64ad018050eada4f47a`.
