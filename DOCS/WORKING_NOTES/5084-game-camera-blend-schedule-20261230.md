# Game camera blend scheduling

[advanceCameraBlend](../../conker/src/game_14FF90.c#L2033) is
`func_15128030`. IDO folds a jump immediately after the completion
test. It now emits 219 of 226 words directly with all 19 relocation
sites unchanged. The frame remains 48 bytes. All 43 neighboring
functions were unchanged in the primary compiler object.

The [camera regression](../../tools/tests/test_game_camera_blend_transition.py)
checks the call from `func_15128540`, all seven residual words and the
fitted object. The likely delay slot at word 23 substitutes for word 64
on state 2. Words 64 through 69 prepare the countdown, zero, camera
argument, completion flag and 1.0 constant. Both branches reach word 75
on a zero flag. The constant in $at is only used on the forced path.
Word 77 overwrites it before use on the countdown path.

The native fixture reproduced the 1,536-case retail digest at -O0,
-O2 and -O3. The return audit covered 180 connected helper cases and
120 tail cases and detected the v0 clobber control. The fixture uses
simulated helpers. No gameplay or hardware result is claimed.

Private padding and linking reproduced the object and ELF. Focused Make
rebuilt the primary unit and camera literal companion. All 1,475 object
hashes, ELF, binary, map and progress CSV were preserved. The complete
US ROM retained SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`.
The PC port has separate generated sources. No port or Release files changed.
