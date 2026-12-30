# Game camera command direct match

[dispatchCameraScriptCommand](../../conker/src/game/generated_C3E20.c#L184)
is the slot 8 handler covered by [Note 3540](3540-game-camera-commands-match-20261220.md).
Case 10 now holds a local pointer to the camera setup record. IDO folds
the jumps to the zero returns in cases 10 and 21. These boundaries
recover the pointer allocation in the subsequent cases. All 521 words
and 62 relocation sites match directly with a 40-byte frame.

The [native check](../../tools/tests/game_camera_commands_15096d78_native.py)
requires an empty ledger for this function. It compares the bound raw
bytes directly with retail, checks slot 8 and all 26 switch destinations,
and runs 58 calls per profile at -O0, -O2 and -O3. The [guest check](../../tools/tests/game_camera_commands_15096d78_guest.py)
compares 450 cases and rejects an invalid-view return mutation.
The [query switch check](../../scripts/verify-query-switches.py)
also requires an unguarded camera handler. Only the separate scene
dispatcher has an insertion adjustment. The helper calls are simulated.
No gameplay or hardware test ran.

The other six functions in the primary unit stayed unchanged. Private
padding and linking reproduced the object and ELF. Focused Make retained
all 1,475 object hashes, ELF, binary, map and progress CSV. The complete
US ROM retained SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`.
The PC port uses separate generated code. No port or Release files changed.
